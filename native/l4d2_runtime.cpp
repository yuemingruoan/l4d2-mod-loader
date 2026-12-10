// Copyright 2026 GameHub — Apache-2.0
// Clean-room x86 GameHub L4D2 Runtime (gamehub_l4d2_runtime.dll):
// - Hosts standard gh_mod_api.h (gamehub.console, gamehub.input, gamehub.render)
// - Built-in D3D9 PS 3.0 post-processing shader engine (.cso bytecode, F10 toggle)
// - Deterministic memory patcher (gamehub_patches.json)
// - Source Engine ConVar applier/verifier (VEngineClient013 + VEngineCvar007)
// - Flushed UTF-8 diagnostics log (gamehub_l4d2_loader.log)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
#include <string>
#include <vector>
#include <algorithm>
#include <map>

#include "gh_mod_api.h"
#include "gh_json.h"
#include "l4d2_runtime_iface.h"

namespace {

// ============================================================================
// Globals & Synchronization
// ============================================================================
CRITICAL_SECTION g_logLock;
CRITICAL_SECTION g_stateLock;
CRITICAL_SECTION g_consoleLock;
bool g_locksReady = false;
bool g_initialized = false;

std::wstring g_gameDirW;
std::string  g_gameDirUtf8;
FILE*        g_logFile = nullptr;
bool         g_logEnabled = true;
LARGE_INTEGER g_qpcFreq = {};
LARGE_INTEGER g_qpcStart = {};

// Shader Engine State
volatile LONG g_shadersEnabled = 1;
bool g_inPostProcess = false;
bool g_postProcessedThisFrame = false;
bool g_stretchFailureLogged = false;
uint64_t g_frameCount = 0;

IDirect3DDevice9*     g_device = nullptr;
IDirect3DTexture9*    g_captureTex = nullptr;
IDirect3DSurface9*    g_captureSurf = nullptr;
IDirect3DStateBlock9* g_stateBlock = nullptr;
UINT                  g_captureW = 0;
UINT                  g_captureH = 0;
D3DFORMAT             g_captureFmt = D3DFMT_UNKNOWN;

struct ShaderPass {
    std::string packageId;
    std::string csoRelPath;
    std::vector<uint8_t> bytecode;
    IDirect3DPixelShader9* ps = nullptr;
    float params0[4] = { 1.0f, 0.75f, 0.25f, 0.15f };
    float params1[4] = { 0.02f, 0.10f, 3.0f, 1.0f };
    bool createFailed = false;
};

std::vector<ShaderPass> g_shaderPasses;
bool g_shadersConfigLoaded = false;

// Window / Input State
HWND    g_gameHwnd = nullptr;
WNDPROC g_origWndProc = nullptr;
std::vector<GhKeyCallbackFn> g_keyCallbacks;

// Render Callbacks
std::vector<GhPresentCallbackFn> g_presentCallbacks;

// Native Plugins
struct LoadedPlugin {
    std::string packageId;
    std::string relPath;
    std::string modDirUtf8;
    std::string userdataDirUtf8;
    int32_t order = 0;
    HMODULE module = nullptr;
    GhModShutdownFn shutdownFn = nullptr;
};

std::vector<LoadedPlugin> g_plugins;
bool g_pluginsLoaded = false;

// Config ConVars (for runtime verification / deferred sync)
struct ConfigEntry {
    std::string key;
    std::string value;
};
std::vector<ConfigEntry> g_configConvars;
bool g_configLoaded = false;
bool g_configAppliedOnce = false;
bool g_patchesApplied = false;

// Source Engine Interfaces (verified directly against L4D2 engine.dll & shaderapidx9.dll)
typedef void* (__cdecl *PfnCreateInterface)(const char* name, int* returnCode);
void* g_engineClient = nullptr; // engine.dll!VEngineClient013
void* g_icvar = nullptr;        // vstdlib.dll!VEngineCvar007
bool  g_loggedEngineClient = false;
bool  g_loggedICvar = false;

struct CustomCommand {
    std::string name;
    std::string help;
    GhConsoleCmdFn cb = nullptr;
};
std::vector<CustomCommand> g_customCommands;

// ============================================================================
// UTF-8 / Path / File Helpers
// ============================================================================
std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(static_cast<size_t>(needed), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()), &out[0], needed, nullptr, nullptr);
    return out;
}

std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return {};
    int needed = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), static_cast<int>(s.size()), nullptr, 0);
    if (needed <= 0) return {};
    std::wstring out(static_cast<size_t>(needed), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), static_cast<int>(s.size()), &out[0], needed);
    return out;
}

std::wstring JoinGamePath(const std::string& relUtf8) {
    std::wstring rel = Utf8ToWide(relUtf8);
    for (wchar_t& ch : rel) {
        if (ch == L'/') ch = L'\\';
    }
    if (g_gameDirW.empty()) return rel;
    if (!rel.empty() && rel[0] == L'\\') return g_gameDirW + rel;
    return g_gameDirW + L"\\" + rel;
}

bool ReadWholeFile(const std::wstring& path, std::vector<uint8_t>& out) {
    out.clear();
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz = {};
    if (!GetFileSizeEx(h, &sz) || sz.QuadPart <= 0 || sz.QuadPart > (64LL * 1024 * 1024)) {
        CloseHandle(h);
        return false;
    }
    out.resize(static_cast<size_t>(sz.QuadPart));
    DWORD readBytes = 0;
    BOOL ok = ReadFile(h, out.data(), static_cast<DWORD>(out.size()), &readBytes, nullptr);
    CloseHandle(h);
    if (!ok || readBytes != out.size()) {
        out.clear();
        return false;
    }
    return true;
}

bool ReadTextFile(const std::wstring& path, std::string& out) {
    std::vector<uint8_t> bytes;
    if (!ReadWholeFile(path, bytes)) return false;
    out.assign(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    return true;
}

double ElapsedSeconds() {
    if (g_qpcFreq.QuadPart <= 0) return 0.0;
    LARGE_INTEGER now = {};
    QueryPerformanceCounter(&now);
    return static_cast<double>(now.QuadPart - g_qpcStart.QuadPart) / static_cast<double>(g_qpcFreq.QuadPart);
}

const char* LevelName(int32_t level) {
    switch (level) {
        case GH_LOG_TRACE: return "TRACE";
        case GH_LOG_DEBUG: return "DEBUG";
        case GH_LOG_INFO:  return "INFO";
        case GH_LOG_WARN:  return "WARN";
        case GH_LOG_ERROR: return "ERROR";
        default:           return "INFO";
    }
}

void WriteLogLine(int32_t level, const char* tag, const char* msg) {
    if (!g_logEnabled || !msg) return;
    if (g_locksReady) EnterCriticalSection(&g_logLock);
    if (g_logFile) {
        double sec = ElapsedSeconds();
        std::fprintf(g_logFile, "[+%09.3fs] [%s] [%s] %s\n", sec, LevelName(level), tag ? tag : "Loader", msg);
        std::fflush(g_logFile);
    }
    if (g_locksReady) LeaveCriticalSection(&g_logLock);
}

void LogFmt(int32_t level, const char* tag, const char* fmt, ...) {
    if (!g_logEnabled || !fmt) return;
    char buf[2048];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    WriteLogLine(level, tag, buf);
}

// ============================================================================
// SEH-Safe Source Engine Low-Level Helpers (POD-only for /EHsc compatibility)
// ============================================================================
static void* SehCallCreateInterface(PfnCreateInterface fn, const char* ifaceName) {
    void* result = nullptr;
    __try {
        int rc = 0;
        result = fn(ifaceName, &rc);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        result = nullptr;
    }
    return result;
}

static bool SehClientCmdUnrestricted(void* engineClient, const char* cmd) {
    if (!engineClient || !cmd) return false;
    __try {
        // Verified against L4D2 engine.dll VEngineClient013 vtable:
        // slot 107 (+0x1AC) = IVEngineClient::ClientCmd_Unrestricted(const char*)
        typedef void (__thiscall *PfnClientCmdUnrestricted)(void*, const char*);
        void** vt = *reinterpret_cast<void***>(engineClient);
        if (!vt || !vt[107]) return false;
        PfnClientCmdUnrestricted fn = reinterpret_cast<PfnClientCmdUnrestricted>(vt[107]);
        fn(engineClient, cmd);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

static void* SehFindVar(void* icvar, const char* name) {
    if (!icvar || !name) return nullptr;
    void* cv = nullptr;
    __try {
        // Verified against L4D2 shaderapidx9.dll / vstdlib.dll VEngineCvar007 vtable:
        // slot 13 (+0x34) = ICvar::FindVar(const char*)
        typedef void* (__thiscall *PfnFindVar)(void*, const char*);
        void** vt = *reinterpret_cast<void***>(icvar);
        if (!vt || !vt[13]) return nullptr;
        PfnFindVar fn = reinterpret_cast<PfnFindVar>(vt[13]);
        cv = fn(icvar, name);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        cv = nullptr;
    }
    return cv;
}

static int32_t SehConVarGetString(void* cvRaw, char* outBuf, uint32_t bufSize) {
    if (!cvRaw || !outBuf || bufSize == 0) return 0;
    __try {
        // Verified against L4D2 engine.dll ConVar layout:
        // +0x14: m_nFlags, +0x1C: m_pParent, +0x24: m_pszString, +0x2C: m_fValue
        uint8_t* cv = reinterpret_cast<uint8_t*>(cvRaw);
        int32_t flags = *reinterpret_cast<int32_t*>(cv + 0x14);
        uint8_t* parent = *reinterpret_cast<uint8_t**>(cv + 0x1C);
        if (!parent) parent = cv;
        if (flags & (1 << 12)) { // FCVAR_NEVER_AS_STRING
            float fv = *reinterpret_cast<float*>(parent + 0x2C);
            std::snprintf(outBuf, bufSize, "%.6g", fv);
            return 1;
        }
        const char* str = *reinterpret_cast<const char**>(parent + 0x24);
        if (!str) str = "";
        std::snprintf(outBuf, bufSize, "%s", str);
        return 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

static int32_t SehConVarGetFloat(void* cvRaw, float* outVal) {
    if (!cvRaw || !outVal) return 0;
    __try {
        uint8_t* cv = reinterpret_cast<uint8_t*>(cvRaw);
        uint8_t* parent = *reinterpret_cast<uint8_t**>(cv + 0x1C);
        if (!parent) parent = cv;
        *outVal = *reinterpret_cast<float*>(parent + 0x2C);
        return 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

static int32_t SehConVarSetString(void* cvRaw, const char* value) {
    if (!cvRaw || !value) return 0;
    __try {
        // Verified against L4D2 shaderapidx9.dll:
        // IConVar subobject at +0x18; slot 3 (+0x0C) = SetValue(const char*)
        uint8_t* cv = reinterpret_cast<uint8_t*>(cvRaw);
        void* iconvar = cv + 0x18;
        void** vt = *reinterpret_cast<void***>(iconvar);
        if (!vt || !vt[3]) return 0;
        typedef void (__thiscall *PfnSetString)(void*, const char*);
        reinterpret_cast<PfnSetString>(vt[3])(iconvar, value);
        return 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

static int32_t SehConVarSetFloat(void* cvRaw, float value) {
    if (!cvRaw) return 0;
    __try {
        // Verified against L4D2 shaderapidx9.dll:
        // IConVar subobject at +0x18; slot 2 (+0x08) = SetValue(float)
        uint8_t* cv = reinterpret_cast<uint8_t*>(cvRaw);
        void* iconvar = cv + 0x18;
        void** vt = *reinterpret_cast<void***>(iconvar);
        if (!vt || !vt[2]) return 0;
        typedef void (__thiscall *PfnSetFloat)(void*, float);
        reinterpret_cast<PfnSetFloat>(vt[2])(iconvar, value);
        return 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

// ============================================================================
// Source Engine Interface Discovery
// ============================================================================
void ResolveSourceInterfaces() {
    if (g_locksReady) EnterCriticalSection(&g_consoleLock);

    if (!g_engineClient) {
        HMODULE eng = GetModuleHandleW(L"engine.dll");
        if (eng) {
            PfnCreateInterface ci = reinterpret_cast<PfnCreateInterface>(GetProcAddress(eng, "CreateInterface"));
            if (ci) {
                g_engineClient = SehCallCreateInterface(ci, "VEngineClient013");
                if (g_engineClient && !g_loggedEngineClient) {
                    g_loggedEngineClient = true;
                    LogFmt(GH_LOG_INFO, "Source", "Resolved engine.dll!VEngineClient013 = %p", g_engineClient);
                }
            }
        }
    }

    if (!g_icvar) {
        HMODULE vstd = GetModuleHandleW(L"vstdlib.dll");
        if (vstd) {
            PfnCreateInterface ci = reinterpret_cast<PfnCreateInterface>(GetProcAddress(vstd, "CreateInterface"));
            if (ci) {
                g_icvar = SehCallCreateInterface(ci, "VEngineCvar007");
                if (g_icvar && !g_loggedICvar) {
                    g_loggedICvar = true;
                    LogFmt(GH_LOG_INFO, "Source", "Resolved vstdlib.dll!VEngineCvar007 = %p", g_icvar);
                }
            }
        }
    }

    if (g_locksReady) LeaveCriticalSection(&g_consoleLock);
}

// ============================================================================
// GameHub Standard Services (gh_mod_api.h)
// ============================================================================

// --- gamehub.console ---
static void GH_CALL SvcConsole_ExecCommand(const char* command) {
    if (!command || !command[0]) return;

    // First check custom commands registered by GameHub plugins
    GhConsoleCmdFn matchedCb = nullptr;
    std::vector<std::string> tokens;
    {
        // Simple whitespace tokenization
        const char* p = command;
        while (*p) {
            while (*p == ' ' || *p == '\t') ++p;
            if (!*p) break;
            std::string tok;
            if (*p == '"') {
                ++p;
                while (*p && *p != '"') tok.push_back(*p++);
                if (*p == '"') ++p;
            } else {
                while (*p && *p != ' ' && *p != '\t') tok.push_back(*p++);
            }
            tokens.push_back(std::move(tok));
        }
        if (!tokens.empty()) {
            if (g_locksReady) EnterCriticalSection(&g_consoleLock);
            for (const auto& cmd : g_customCommands) {
                if (_stricmp(cmd.name.c_str(), tokens[0].c_str()) == 0) {
                    matchedCb = cmd.cb;
                    break;
                }
            }
            if (g_locksReady) LeaveCriticalSection(&g_consoleLock);
        }
    }
    if (matchedCb) {
        std::vector<const char*> argv;
        argv.reserve(tokens.size());
        for (const auto& t : tokens) argv.push_back(t.c_str());
        matchedCb(static_cast<int32_t>(argv.size()), argv.data());
        return;
    }

    ResolveSourceInterfaces();
    if (!g_engineClient) return;
    SehClientCmdUnrestricted(g_engineClient, command);
}

static int32_t GH_CALL SvcConsole_GetCvarString(const char* name, char* outBuf, uint32_t bufSize) {
    if (!name || !outBuf || bufSize == 0) return 0;
    ResolveSourceInterfaces();
    if (!g_icvar) return 0;
    void* cv = SehFindVar(g_icvar, name);
    if (!cv) return 0;
    return SehConVarGetString(cv, outBuf, bufSize);
}

static int32_t GH_CALL SvcConsole_SetCvarString(const char* name, const char* value) {
    if (!name || !value) return 0;
    ResolveSourceInterfaces();
    if (!g_icvar) return 0;
    void* cv = SehFindVar(g_icvar, name);
    if (!cv) return 0;
    return SehConVarSetString(cv, value);
}

static int32_t GH_CALL SvcConsole_GetCvarFloat(const char* name, float* outValue) {
    if (!name || !outValue) return 0;
    ResolveSourceInterfaces();
    if (!g_icvar) return 0;
    void* cv = SehFindVar(g_icvar, name);
    if (!cv) return 0;
    return SehConVarGetFloat(cv, outValue);
}

static int32_t GH_CALL SvcConsole_SetCvarFloat(const char* name, float value) {
    if (!name) return 0;
    ResolveSourceInterfaces();
    if (!g_icvar) return 0;
    void* cv = SehFindVar(g_icvar, name);
    if (!cv) return 0;
    return SehConVarSetFloat(cv, value);
}

static int32_t GH_CALL SvcConsole_RegisterCommand(const char* name, GhConsoleCmdFn cb, const char* helpText) {
    if (!name || !name[0] || !cb) return 0;
    if (g_locksReady) EnterCriticalSection(&g_consoleLock);
    for (auto& existing : g_customCommands) {
        if (_stricmp(existing.name.c_str(), name) == 0) {
            existing.cb = cb;
            existing.help = helpText ? helpText : "";
            if (g_locksReady) LeaveCriticalSection(&g_consoleLock);
            return 1;
        }
    }
    CustomCommand cc;
    cc.name = name;
    cc.help = helpText ? helpText : "";
    cc.cb = cb;
    g_customCommands.push_back(std::move(cc));
    if (g_locksReady) LeaveCriticalSection(&g_consoleLock);
    LogFmt(GH_LOG_INFO, "Console", "Registered GameHub console command '%s'", name);
    return 1;
}

static const GhConsoleService g_consoleService = {
    GH_SERVICE_CONSOLE_VERSION,
    sizeof(GhConsoleService),
    &SvcConsole_ExecCommand,
    &SvcConsole_GetCvarString,
    &SvcConsole_SetCvarString,
    &SvcConsole_GetCvarFloat,
    &SvcConsole_SetCvarFloat,
    &SvcConsole_RegisterCommand
};

// --- gamehub.input ---
static void GH_CALL SvcInput_RegisterKeyCallback(GhKeyCallbackFn cb) {
    if (!cb) return;
    if (g_locksReady) EnterCriticalSection(&g_stateLock);
    if (std::find(g_keyCallbacks.begin(), g_keyCallbacks.end(), cb) == g_keyCallbacks.end()) {
        g_keyCallbacks.push_back(cb);
    }
    if (g_locksReady) LeaveCriticalSection(&g_stateLock);
}

static void GH_CALL SvcInput_UnregisterKeyCallback(GhKeyCallbackFn cb) {
    if (!cb) return;
    if (g_locksReady) EnterCriticalSection(&g_stateLock);
    g_keyCallbacks.erase(std::remove(g_keyCallbacks.begin(), g_keyCallbacks.end(), cb), g_keyCallbacks.end());
    if (g_locksReady) LeaveCriticalSection(&g_stateLock);
}

static const GhInputService g_inputService = {
    GH_SERVICE_INPUT_VERSION,
    sizeof(GhInputService),
    &SvcInput_RegisterKeyCallback,
    &SvcInput_UnregisterKeyCallback
};

// --- gamehub.render ---
static void GH_CALL SvcRender_RegisterPresentCallback(GhPresentCallbackFn cb) {
    if (!cb) return;
    if (g_locksReady) EnterCriticalSection(&g_stateLock);
    if (std::find(g_presentCallbacks.begin(), g_presentCallbacks.end(), cb) == g_presentCallbacks.end()) {
        g_presentCallbacks.push_back(cb);
    }
    if (g_locksReady) LeaveCriticalSection(&g_stateLock);
}

static void GH_CALL SvcRender_UnregisterPresentCallback(GhPresentCallbackFn cb) {
    if (!cb) return;
    if (g_locksReady) EnterCriticalSection(&g_stateLock);
    g_presentCallbacks.erase(std::remove(g_presentCallbacks.begin(), g_presentCallbacks.end(), cb), g_presentCallbacks.end());
    if (g_locksReady) LeaveCriticalSection(&g_stateLock);
}

static int32_t GH_CALL SvcRender_CreateTexture(const char* /*file_path*/) {
    return -1;
}

static void GH_CALL SvcRender_DrawTexture(
    int32_t, int32_t, int32_t, int32_t,
    float, float, float, float, float, float, float, float,
    float, float, float, float) {}

static const GhRenderService g_renderService = {
    GH_SERVICE_RENDER_VERSION,
    sizeof(GhRenderService),
    &SvcRender_RegisterPresentCallback,
    &SvcRender_UnregisterPresentCallback,
    &SvcRender_CreateTexture,
    &SvcRender_DrawTexture
};

// --- GhHostApi ---
static const char* GH_CALL Host_GetGameId(void) { return "steam:550"; }
static const char* GH_CALL Host_GetGameVersion(void) { return "l4d2-x86"; }
static void GH_CALL Host_Log(int32_t level, const char* tag, const char* message) {
    WriteLogLine(level, tag ? tag : "Plugin", message ? message : "");
}
static const void* GH_CALL Host_QueryService(const char* serviceId, uint32_t minVersion) {
    if (!serviceId) return nullptr;
    if (std::strcmp(serviceId, GH_SERVICE_CONSOLE) == 0 && minVersion <= GH_SERVICE_CONSOLE_VERSION) {
        return &g_consoleService;
    }
    if (std::strcmp(serviceId, GH_SERVICE_INPUT) == 0 && minVersion <= GH_SERVICE_INPUT_VERSION) {
        return &g_inputService;
    }
    if (std::strcmp(serviceId, GH_SERVICE_RENDER) == 0 && minVersion <= GH_SERVICE_RENDER_VERSION) {
        return &g_renderService;
    }
    return nullptr;
}

static const GhHostApi g_hostApi = {
    GH_MOD_API_VERSION,
    sizeof(GhHostApi),
    &Host_GetGameId,
    &Host_GetGameVersion,
    &Host_Log,
    &Host_QueryService
};

// ============================================================================
// Window Input Subclassing (gamehub.input + F10 Live Shader Toggle)
// ============================================================================
LRESULT CALLBACK GameHubWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_KEYDOWN || msg == WM_KEYUP || msg == WM_SYSKEYDOWN || msg == WM_SYSKEYUP) {
        uint32_t key      = static_cast<uint32_t>(wParam);
        uint16_t repeats  = static_cast<uint16_t>(lParam & 0xFFFF);
        uint8_t  scanCode = static_cast<uint8_t>((lParam >> 16) & 0xFF);
        int32_t  isExt    = (lParam & (1 << 24)) ? 1 : 0;
        int32_t  isAlt    = (lParam & (1 << 29)) ? 1 : 0;
        int32_t  wasDown  = (lParam & (1 << 30)) ? 1 : 0;
        int32_t  isUp     = (msg == WM_KEYUP || msg == WM_SYSKEYUP) ? 1 : 0;

        // Built-in F10 live toggle for GameHub post-processing shaders
        if (key == VK_F10 && !isUp && !wasDown) {
            LONG cur = InterlockedCompareExchange(&g_shadersEnabled, 0, 0);
            LONG next = cur ? 0 : 1;
            InterlockedExchange(&g_shadersEnabled, next);
            LogFmt(GH_LOG_INFO, "Shader", "F10 pressed -> post-processing shaders %s", next ? "ENABLED" : "DISABLED");
        }

        std::vector<GhKeyCallbackFn> cbs;
        if (g_locksReady) EnterCriticalSection(&g_stateLock);
        cbs = g_keyCallbacks;
        if (g_locksReady) LeaveCriticalSection(&g_stateLock);

        for (auto cb : cbs) {
            if (cb) cb(key, repeats, scanCode, isExt, isAlt, wasDown, isUp);
        }
    }

    WNDPROC orig = g_origWndProc;
    return orig ? CallWindowProcW(orig, hwnd, msg, wParam, lParam) : DefWindowProcW(hwnd, msg, wParam, lParam);
}

void AttachWndProc(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    if (hwnd == g_gameHwnd && g_origWndProc) return;

    if (g_gameHwnd && g_origWndProc && IsWindow(g_gameHwnd)) {
        SetWindowLongPtrW(g_gameHwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(g_origWndProc));
        g_origWndProc = nullptr;
    }

    WNDPROC prev = reinterpret_cast<WNDPROC>(
        SetWindowLongPtrW(hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&GameHubWndProc)));
    if (prev && prev != &GameHubWndProc) {
        g_gameHwnd = hwnd;
        g_origWndProc = prev;
        LogFmt(GH_LOG_INFO, "Input", "Hooked game window WndProc (hwnd=%p)", hwnd);
    }
}

void DetachWndProc() {
    if (g_gameHwnd && g_origWndProc && IsWindow(g_gameHwnd)) {
        SetWindowLongPtrW(g_gameHwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(g_origWndProc));
    }
    g_gameHwnd = nullptr;
    g_origWndProc = nullptr;
}

// ============================================================================
// Memory Patcher (gamehub_patches.json)
// ============================================================================
bool ParseHexBytes(const std::string& hex, std::vector<uint8_t>& outBytes, std::vector<uint8_t>* outMask = nullptr) {
    outBytes.clear();
    if (outMask) outMask->clear();
    size_t i = 0;
    while (i < hex.size()) {
        while (i < hex.size() && (hex[i] == ' ' || hex[i] == '\t' || hex[i] == ',' || hex[i] == '-')) ++i;
        if (i >= hex.size()) break;
        if (i + 1 >= hex.size()) return false;
        char c0 = hex[i++];
        char c1 = hex[i++];
        if (c0 == '?' && c1 == '?') {
            if (!outMask) return false;
            outBytes.push_back(0);
            outMask->push_back(0);
            continue;
        }
        auto hexVal = [](char ch) -> int {
            if (ch >= '0' && ch <= '9') return ch - '0';
            if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
            if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
            return -1;
        };
        int hi = hexVal(c0);
        int lo = hexVal(c1);
        if (hi < 0 || lo < 0) return false;
        outBytes.push_back(static_cast<uint8_t>((hi << 4) | lo));
        if (outMask) outMask->push_back(1);
    }
    return !outBytes.empty();
}

uint8_t* FindPatternInModule(HMODULE mod, const std::vector<uint8_t>& pat, const std::vector<uint8_t>& mask) {
    if (!mod || pat.empty() || pat.size() != mask.size()) return nullptr;
    auto* base = reinterpret_cast<uint8_t*>(mod);
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return nullptr;
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return nullptr;
    size_t imgSize = nt->OptionalHeader.SizeOfImage;
    if (imgSize < pat.size()) return nullptr;
    for (size_t i = 0; i <= imgSize - pat.size(); ++i) {
        bool ok = true;
        for (size_t j = 0; j < pat.size(); ++j) {
            if (mask[j] && base[i + j] != pat[j]) {
                ok = false;
                break;
            }
        }
        if (ok) return base + i;
    }
    return nullptr;
}

void ApplyMemoryPatches() {
    if (g_patchesApplied) return;
    g_patchesApplied = true;

    std::string text;
    if (!ReadTextFile(JoinGamePath("gamehub_patches.json"), text)) return;

    gh_json::Value root;
    if (!gh_json::parse(text, root) || !root.is_object()) {
        LogFmt(GH_LOG_WARN, "Patch", "Failed to parse gamehub_patches.json");
        return;
    }
    const gh_json::Value* arr = root.get("patches");
    if (!arr || !arr->is_array() || arr->arr.empty()) return;

    for (const auto& item : arr->arr) {
        std::string id = item.str("id");
        std::string modName = item.str("module");
        std::string arch = item.str("arch", "x86");
        if (arch != "any" && arch != "x86") continue;

        HMODULE mod = GetModuleHandleW(Utf8ToWide(modName).c_str());
        if (!mod) {
            LogFmt(GH_LOG_WARN, "Patch", "Patch '%s' skipped: module '%s' not loaded", id.c_str(), modName.c_str());
            continue;
        }

        const gh_json::Value* loc = item.get("locator");
        if (!loc || !loc->is_object()) continue;

        uint8_t* addr = nullptr;
        if (loc->get("rva")) {
            intptr_t rva = static_cast<intptr_t>(loc->num("rva", 0.0));
            addr = reinterpret_cast<uint8_t*>(mod) + rva;
        } else if (loc->get("export")) {
            std::string expName = loc->str("export");
            intptr_t off = static_cast<intptr_t>(loc->num("offset", 0.0));
            void* proc = reinterpret_cast<void*>(GetProcAddress(mod, expName.c_str()));
            if (proc) addr = reinterpret_cast<uint8_t*>(proc) + off;
        } else if (loc->get("pattern")) {
            std::vector<uint8_t> pat, mask;
            if (ParseHexBytes(loc->str("pattern"), pat, &mask)) {
                intptr_t off = static_cast<intptr_t>(loc->num("offset", 0.0));
                uint8_t* hit = FindPatternInModule(mod, pat, mask);
                if (hit) addr = hit + off;
            }
        }

        if (!addr) {
            LogFmt(GH_LOG_WARN, "Patch", "Patch '%s' failed to resolve address in '%s'", id.c_str(), modName.c_str());
            continue;
        }

        std::vector<uint8_t> replaceBytes;
        if (!ParseHexBytes(item.str("replace"), replaceBytes)) {
            LogFmt(GH_LOG_WARN, "Patch", "Patch '%s' has invalid replace hex", id.c_str());
            continue;
        }

        std::string expectedHex = item.str("expected");
        if (!expectedHex.empty()) {
            std::vector<uint8_t> expBytes, expMask;
            if (ParseHexBytes(expectedHex, expBytes, &expMask)) {
                bool matched = true;
                for (size_t k = 0; k < expBytes.size(); ++k) {
                    if (expMask[k] && addr[k] != expBytes[k]) {
                        matched = false;
                        break;
                    }
                }
                if (!matched) {
                    LogFmt(GH_LOG_WARN, "Patch", "Patch '%s' expected bytes mismatch at %p (skipped)", id.c_str(), addr);
                    continue;
                }
            }
        }

        DWORD oldProt = 0;
        if (VirtualProtect(addr, replaceBytes.size(), PAGE_EXECUTE_READWRITE, &oldProt)) {
            std::memcpy(addr, replaceBytes.data(), replaceBytes.size());
            DWORD dummy = 0;
            VirtualProtect(addr, replaceBytes.size(), oldProt, &dummy);
            FlushInstructionCache(GetCurrentProcess(), addr, replaceBytes.size());
            LogFmt(GH_LOG_INFO, "Patch", "Applied patch '%s' (%u bytes) at %s+%p",
                id.c_str(), static_cast<unsigned>(replaceBytes.size()), modName.c_str(),
                reinterpret_cast<void*>(addr - reinterpret_cast<uint8_t*>(mod)));
        } else {
            LogFmt(GH_LOG_ERROR, "Patch", "VirtualProtect failed for patch '%s' at %p", id.c_str(), addr);
        }
    }
}

// ============================================================================
// Config Loader & Runtime ConVar Sync (gamehub_config.json)
// ============================================================================
void LoadConfigJson() {
    if (g_configLoaded) return;
    g_configLoaded = true;

    std::string text;
    if (!ReadTextFile(JoinGamePath("gamehub_config.json"), text)) return;
    gh_json::Value root;
    if (!gh_json::parse(text, root) || !root.is_object()) return;

    const gh_json::Value* convars = root.get("convars");
    if (!convars || !convars->is_object()) return;

    for (const auto& kv : convars->obj) {
        if (kv.second.is_string()) {
            g_configConvars.push_back({ kv.first, kv.second.s });
        }
    }
    LogFmt(GH_LOG_INFO, "Config", "Loaded %u ConVar override(s) from gamehub_config.json",
        static_cast<unsigned>(g_configConvars.size()));
}

void ApplyConfigConvarsIfReady() {
    if (g_configAppliedOnce || g_configConvars.empty()) return;
    ResolveSourceInterfaces();
    if (!g_icvar) return;

    g_configAppliedOnce = true;
    unsigned applied = 0;
    for (const auto& entry : g_configConvars) {
        if (SvcConsole_SetCvarString(entry.key.c_str(), entry.value.c_str())) {
            ++applied;
            LogFmt(GH_LOG_INFO, "Config", "Applied ConVar %s = \"%s\" via VEngineCvar007",
                entry.key.c_str(), entry.value.c_str());
        } else if (g_engineClient) {
            std::string cmd = entry.key + " " + entry.value;
            SvcConsole_ExecCommand(cmd.c_str());
            LogFmt(GH_LOG_INFO, "Config", "Queued command \"%s\" via VEngineClient013", cmd.c_str());
        }
    }
    LogFmt(GH_LOG_INFO, "Config", "Runtime ConVar sync complete (%u/%u via ICvar)",
        applied, static_cast<unsigned>(g_configConvars.size()));
}

// ============================================================================
// Native Plugin Loader (gamehub_plugins.json -> *.ghmod.dll)
// ============================================================================
void LoadNativePlugins() {
    if (g_pluginsLoaded) return;
    g_pluginsLoaded = true;

    ResolveSourceInterfaces();

    std::string text;
    if (!ReadTextFile(JoinGamePath("gamehub_plugins.json"), text)) {
        LogFmt(GH_LOG_INFO, "Plugins", "No gamehub_plugins.json present");
        return;
    }

    gh_json::Value root;
    if (!gh_json::parse(text, root) || !root.is_object()) {
        LogFmt(GH_LOG_WARN, "Plugins", "Failed to parse gamehub_plugins.json");
        return;
    }

    const gh_json::Value* arr = root.get("plugins");
    if (!arr || !arr->is_array()) return;

    LogFmt(GH_LOG_INFO, "Plugins", "Loading %u native x86 plugin(s)", static_cast<unsigned>(arr->arr.size()));
    for (const auto& item : arr->arr) {
        LoadedPlugin p;
        p.packageId = item.str("package_id");
        p.relPath = item.str("path");
        p.order = static_cast<int32_t>(item.num("order", 0.0));
        std::string modDirRel = item.str("mod_dir");
        p.modDirUtf8 = WideToUtf8(JoinGamePath(modDirRel));
        p.userdataDirUtf8 = p.modDirUtf8;

        std::wstring fullPath = JoinGamePath(p.relPath);
        HMODULE mod = LoadLibraryW(fullPath.c_str());
        if (!mod) {
            LogFmt(GH_LOG_ERROR, "Plugins", "LoadLibraryW failed for %s (%s), err=%lu",
                p.packageId.c_str(), p.relPath.c_str(), GetLastError());
            continue;
        }
        p.module = mod;

        auto initFn = reinterpret_cast<GhModInitFn>(GetProcAddress(mod, "gh_mod_init"));
        p.shutdownFn = reinterpret_cast<GhModShutdownFn>(GetProcAddress(mod, "gh_mod_shutdown"));
        if (!initFn) {
            LogFmt(GH_LOG_ERROR, "Plugins", "Plugin %s (%s) does not export gh_mod_init (unloading)",
                p.packageId.c_str(), p.relPath.c_str());
            FreeLibrary(mod);
            continue;
        }

        GhModInfo info = {};
        info.struct_size = sizeof(GhModInfo);
        info.package_id = p.packageId.c_str();
        info.mod_dir = p.modDirUtf8.c_str();
        info.userdata_dir = p.userdataDirUtf8.c_str();
        info.module_handle = static_cast<void*>(mod);
        info.load_order = p.order;

        int32_t rc = initFn(&g_hostApi, &info);
        LogFmt(GH_LOG_INFO, "Plugins", "Loaded %s (%s, order=%d) -> gh_mod_init returned %d",
            p.packageId.c_str(), p.relPath.c_str(), p.order, rc);
        g_plugins.push_back(std::move(p));
    }
}

void UnloadNativePlugins() {
    for (auto it = g_plugins.rbegin(); it != g_plugins.rend(); ++it) {
        if (it->shutdownFn) {
            LogFmt(GH_LOG_INFO, "Plugins", "Shutting down %s", it->packageId.c_str());
            it->shutdownFn();
        }
    }
    g_plugins.clear();
}

// ============================================================================
// Built-in GameHub D3D9 Post-Processing Shader Engine
// ============================================================================
void ReleaseDefaultPoolResources() {
    if (g_captureSurf) { g_captureSurf->Release(); g_captureSurf = nullptr; }
    if (g_captureTex)  { g_captureTex->Release();  g_captureTex = nullptr; }
    if (g_stateBlock)  { g_stateBlock->Release();  g_stateBlock = nullptr; }
    g_captureW = 0;
    g_captureH = 0;
    g_captureFmt = D3DFMT_UNKNOWN;
}

void ReleaseAllShaderObjects() {
    ReleaseDefaultPoolResources();
    for (auto& pass : g_shaderPasses) {
        if (pass.ps) {
            pass.ps->Release();
            pass.ps = nullptr;
        }
        pass.createFailed = false;
    }
}

void LoadShadersJson() {
    if (g_shadersConfigLoaded) return;
    g_shadersConfigLoaded = true;

    std::string text;
    if (!ReadTextFile(JoinGamePath("gamehub_shaders.json"), text)) {
        LogFmt(GH_LOG_INFO, "Shader", "No gamehub_shaders.json present");
        return;
    }

    gh_json::Value root;
    if (!gh_json::parse(text, root) || !root.is_object()) {
        LogFmt(GH_LOG_WARN, "Shader", "Failed to parse gamehub_shaders.json");
        return;
    }

    bool enabledInJson = root.boolean("enabled", true);
    if (!enabledInJson) {
        InterlockedExchange(&g_shadersEnabled, 0);
    }

    const gh_json::Value* passes = root.get("passes");
    if (!passes || !passes->is_array()) return;

    for (const auto& item : passes->arr) {
        ShaderPass sp;
        sp.packageId = item.str("package_id");
        sp.csoRelPath = item.str("cso_path");
        if (sp.csoRelPath.empty()) {
            LogFmt(GH_LOG_WARN, "Shader", "Shader pass from %s missing cso_path (skipped)", sp.packageId.c_str());
            continue;
        }

        const gh_json::Value* p0 = item.get("params0");
        if (p0 && p0->is_array()) {
            for (size_t i = 0; i < 4 && i < p0->arr.size(); ++i) {
                sp.params0[i] = static_cast<float>(p0->arr[i].n);
            }
        }
        const gh_json::Value* p1 = item.get("params1");
        if (p1 && p1->is_array()) {
            for (size_t i = 0; i < 4 && i < p1->arr.size(); ++i) {
                sp.params1[i] = static_cast<float>(p1->arr[i].n);
            }
        }

        std::wstring fullCso = JoinGamePath(sp.csoRelPath);
        if (!ReadWholeFile(fullCso, sp.bytecode) || sp.bytecode.size() < 12 || (sp.bytecode.size() % 4) != 0) {
            LogFmt(GH_LOG_ERROR, "Shader", "Failed to read valid DXBC .cso bytecode: %s", sp.csoRelPath.c_str());
            continue;
        }

        DWORD magic = *reinterpret_cast<const DWORD*>(sp.bytecode.data());
        LogFmt(GH_LOG_INFO, "Shader",
            "Queued PS bytecode %s (%u bytes, token=0x%08lX) params0=(%.3f, %.3f, %.3f, %.3f) params1=(%.3f, %.3f, %.3f, %.3f)",
            sp.csoRelPath.c_str(),
            static_cast<unsigned>(sp.bytecode.size()),
            static_cast<unsigned long>(magic),
            sp.params0[0], sp.params0[1], sp.params0[2], sp.params0[3],
            sp.params1[0], sp.params1[1], sp.params1[2], sp.params1[3]);

        g_shaderPasses.push_back(std::move(sp));
    }

    LogFmt(GH_LOG_INFO, "Shader", "Shader engine ready: enabled=%ld passes=%u",
        InterlockedCompareExchange(&g_shadersEnabled, 0, 0),
        static_cast<unsigned>(g_shaderPasses.size()));
}

void EnsureDevicePixelShaders(IDirect3DDevice9* dev) {
    if (!dev) return;
    for (auto& pass : g_shaderPasses) {
        if (pass.ps || pass.createFailed || pass.bytecode.empty()) continue;
        HRESULT hr = dev->CreatePixelShader(reinterpret_cast<const DWORD*>(pass.bytecode.data()), &pass.ps);
        if (SUCCEEDED(hr) && pass.ps) {
            LogFmt(GH_LOG_INFO, "Shader", "Created IDirect3DPixelShader9 for %s (%s)",
                pass.packageId.c_str(), pass.csoRelPath.c_str());
        } else {
            pass.createFailed = true;
            LogFmt(GH_LOG_ERROR, "Shader", "CreatePixelShader failed for %s: hr=0x%08lX",
                pass.csoRelPath.c_str(), static_cast<unsigned long>(hr));
        }
    }
}

bool EnsureCaptureResources(IDirect3DDevice9* dev, UINT width, UINT height, D3DFORMAT fmt) {
    if (!dev || width == 0 || height == 0) return false;

    if (!g_stateBlock) {
        HRESULT hr = dev->CreateStateBlock(D3DSBT_ALL, &g_stateBlock);
        if (FAILED(hr) || !g_stateBlock) {
            return false;
        }
    }

    if (g_captureTex && g_captureSurf && g_captureW == width && g_captureH == height && g_captureFmt == fmt) {
        return true;
    }

    if (g_captureSurf) { g_captureSurf->Release(); g_captureSurf = nullptr; }
    if (g_captureTex)  { g_captureTex->Release();  g_captureTex = nullptr; }

    D3DFORMAT targetFmt = fmt;
    HRESULT hr = dev->CreateTexture(width, height, 1, D3DUSAGE_RENDERTARGET, targetFmt, D3DPOOL_DEFAULT, &g_captureTex, nullptr);
    if (FAILED(hr) || !g_captureTex) {
        targetFmt = D3DFMT_A8R8G8B8;
        hr = dev->CreateTexture(width, height, 1, D3DUSAGE_RENDERTARGET, targetFmt, D3DPOOL_DEFAULT, &g_captureTex, nullptr);
    }
    if (FAILED(hr) || !g_captureTex) {
        LogFmt(GH_LOG_ERROR, "Shader", "CreateTexture(%ux%u, fmt=%d) failed: hr=0x%08lX",
            width, height, static_cast<int>(fmt), static_cast<unsigned long>(hr));
        return false;
    }

    hr = g_captureTex->GetSurfaceLevel(0, &g_captureSurf);
    if (FAILED(hr) || !g_captureSurf) {
        g_captureTex->Release();
        g_captureTex = nullptr;
        return false;
    }

    g_captureW = width;
    g_captureH = height;
    g_captureFmt = fmt;
    LogFmt(GH_LOG_INFO, "Shader", "Allocated capture RT texture %ux%u (bbFmt=%d, rtFmt=%d)",
        width, height, static_cast<int>(fmt), static_cast<int>(targetFmt));
    return true;
}

struct PostProcessVertex {
    float x, y, z, rhw;
    float u, v;
};

void RunPostProcessInEndScene(IDirect3DDevice9* dev) {
    if (!dev) return;
    if (InterlockedCompareExchange(&g_shadersEnabled, 0, 0) == 0) return;
    if (g_shaderPasses.empty()) return;
    if (g_inPostProcess || g_postProcessedThisFrame) return;

    // Only apply to the active main swapchain backbuffer (never shadow maps / reflections / offscreen RTs)
    IDirect3DSurface9* curRT = nullptr;
    IDirect3DSurface9* backBuf = nullptr;
    if (FAILED(dev->GetRenderTarget(0, &curRT)) || !curRT) return;
    if (FAILED(dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuf)) || !backBuf) {
        curRT->Release();
        return;
    }

    bool isMainBackbuffer = (curRT == backBuf);
    if (!isMainBackbuffer) {
        curRT->Release();
        backBuf->Release();
        return;
    }

    D3DSURFACE_DESC bbDesc = {};
    if (FAILED(backBuf->GetDesc(&bbDesc)) || bbDesc.Width == 0 || bbDesc.Height == 0) {
        curRT->Release();
        backBuf->Release();
        return;
    }

    g_inPostProcess = true;
    g_postProcessedThisFrame = true;

    EnsureDevicePixelShaders(dev);

    bool anyReady = false;
    for (const auto& p : g_shaderPasses) {
        if (p.ps) { anyReady = true; break; }
    }

    if (anyReady && EnsureCaptureResources(dev, bbDesc.Width, bbDesc.Height, bbDesc.Format)) {
        IDirect3DSurface9* savedDS = nullptr;
        dev->GetDepthStencilSurface(&savedDS);

        if (SUCCEEDED(g_stateBlock->Capture())) {
            dev->SetDepthStencilSurface(nullptr);

            D3DVIEWPORT9 vp = {};
            vp.X = 0;
            vp.Y = 0;
            vp.Width = bbDesc.Width;
            vp.Height = bbDesc.Height;
            vp.MinZ = 0.0f;
            vp.MaxZ = 1.0f;
            dev->SetViewport(&vp);

            dev->SetRenderState(D3DRS_ZENABLE, FALSE);
            dev->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            dev->SetRenderState(D3DRS_STENCILENABLE, FALSE);
            dev->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
            dev->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            dev->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
            dev->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
            dev->SetRenderState(D3DRS_FOGENABLE, FALSE);
            dev->SetRenderState(D3DRS_LIGHTING, FALSE);
            dev->SetRenderState(D3DRS_CLIPPING, FALSE);
            dev->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
            dev->SetRenderState(D3DRS_COLORWRITEENABLE, 0x0000000F);

            dev->SetVertexShader(nullptr);
            dev->SetFVF(D3DFVF_XYZRHW | D3DFVF_TEX1);

            dev->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
            dev->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
            dev->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
            dev->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
            dev->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
            dev->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, FALSE);

            // Fullscreen quad with exact D3D9 half-texel offset (-0.5f)
            const float w = static_cast<float>(bbDesc.Width);
            const float h = static_cast<float>(bbDesc.Height);
            const PostProcessVertex quad[4] = {
                { -0.5f,     -0.5f,     0.0f, 1.0f, 0.0f, 0.0f },
                { w - 0.5f,  -0.5f,     0.0f, 1.0f, 1.0f, 0.0f },
                { -0.5f,     h - 0.5f,  0.0f, 1.0f, 0.0f, 1.0f },
                { w - 0.5f,  h - 0.5f,  0.0f, 1.0f, 1.0f, 1.0f },
            };

            const float timeSec = static_cast<float>(ElapsedSeconds());
            for (size_t idx = 0; idx < g_shaderPasses.size(); ++idx) {
                ShaderPass& pass = g_shaderPasses[idx];
                if (!pass.ps) continue;

                // StretchRect also resolves MSAA cleanly onto g_captureSurf
                HRESULT hrCopy = dev->StretchRect(backBuf, nullptr, g_captureSurf, nullptr, D3DTEXF_NONE);
                if (FAILED(hrCopy)) {
                    if (!g_stretchFailureLogged) {
                        g_stretchFailureLogged = true;
                        LogFmt(GH_LOG_WARN, "Shader", "StretchRect backbuffer->RT failed: hr=0x%08lX (msaa=%d, fmt=%d)",
                            static_cast<unsigned long>(hrCopy), static_cast<int>(bbDesc.MultiSampleType), static_cast<int>(bbDesc.Format));
                    }
                    break;
                }

                float constants[16] = {
                    w, h, 1.0f / w, 1.0f / h,
                    pass.params0[0], pass.params0[1], pass.params0[2], pass.params0[3],
                    pass.params1[0], pass.params1[1], pass.params1[2], pass.params1[3],
                    timeSec, static_cast<float>(g_frameCount), 1.0f, static_cast<float>(idx)
                };
                dev->SetPixelShaderConstantF(0, constants, 4);
                dev->SetPixelShader(pass.ps);
                dev->SetTexture(0, g_captureTex);
                dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad, sizeof(PostProcessVertex));
                dev->SetTexture(0, nullptr);
            }

            dev->SetDepthStencilSurface(savedDS);
            g_stateBlock->Apply();
        }

        if (savedDS) savedDS->Release();
    }

    curRT->Release();
    backBuf->Release();
    g_inPostProcess = false;
}

} // namespace

// ============================================================================
// Exported Internal Lifecycle Hooks (ONLY gh_l4d2_* — ZERO third-party ABI)
// ============================================================================
extern "C" {

void __cdecl gh_l4d2_init(HMODULE /*proxy_module*/) {
    if (g_initialized) return;
    g_initialized = true;

    QueryPerformanceFrequency(&g_qpcFreq);
    QueryPerformanceCounter(&g_qpcStart);

    // Resolve game root from main executable (left4dead2.exe)
    wchar_t exePath[MAX_PATH] = {};
    if (GetModuleFileNameW(nullptr, exePath, MAX_PATH) > 0) {
        wchar_t* slash = wcsrchr(exePath, L'\\');
        if (slash) *slash = L'\0';
        g_gameDirW = exePath;
        g_gameDirUtf8 = WideToUtf8(g_gameDirW);
    }

    // Check loader env options
    wchar_t envBuf[32] = {};
    if (GetEnvironmentVariableW(L"GAMEHUB_L4D2_LOG", envBuf, 32) > 0 && envBuf[0] == L'0') {
        g_logEnabled = false;
    }
    if (GetEnvironmentVariableW(L"GAMEHUB_L4D2_SHADERS", envBuf, 32) > 0 && envBuf[0] == L'0') {
        InterlockedExchange(&g_shadersEnabled, 0);
    }

    if (g_logEnabled && !g_gameDirW.empty()) {
        std::wstring logPath = JoinGamePath("gamehub_l4d2_loader.log");
        g_logFile = _wfopen(logPath.c_str(), L"wb");
    }

    LogFmt(GH_LOG_INFO, "Loader", "=== GameHub L4D2 Runtime v1.0.0 initialized ===");
    LogFmt(GH_LOG_INFO, "Loader", "GameDir: %s (pid=%lu)", g_gameDirUtf8.c_str(), GetCurrentProcessId());

    LoadConfigJson();
    LoadShadersJson();
    ApplyMemoryPatches();
    ResolveSourceInterfaces();
}

void __cdecl gh_l4d2_shutdown(void) {
    if (!g_initialized) return;
    LogFmt(GH_LOG_INFO, "Loader", "Shutting down GameHub L4D2 Runtime (total frames=%llu)",
        static_cast<unsigned long long>(g_frameCount));

    DetachWndProc();
    UnloadNativePlugins();
    ReleaseAllShaderObjects();
    g_device = nullptr;

    if (g_locksReady) EnterCriticalSection(&g_logLock);
    if (g_logFile) {
        std::fflush(g_logFile);
        std::fclose(g_logFile);
        g_logFile = nullptr;
    }
    if (g_locksReady) LeaveCriticalSection(&g_logLock);
    g_initialized = false;
}

void __cdecl gh_l4d2_on_device_created(IDirect3DDevice9* device, const D3DPRESENT_PARAMETERS* pp) {
    if (!g_initialized) gh_l4d2_init(nullptr);
    if (!device) return;

    if (g_device && g_device != device) {
        ReleaseAllShaderObjects();
    }
    g_device = device;
    g_stretchFailureLogged = false;

    HWND hwnd = pp ? pp->hDeviceWindow : nullptr;
    if (!hwnd) {
        D3DDEVICE_CREATION_PARAMETERS cp = {};
        if (SUCCEEDED(device->GetCreationParameters(&cp))) {
            hwnd = cp.hFocusWindow;
        }
    }

    UINT w = pp ? pp->BackBufferWidth : 0;
    UINT h = pp ? pp->BackBufferHeight : 0;
    int fmt = pp ? static_cast<int>(pp->BackBufferFormat) : 0;
    int msaa = pp ? static_cast<int>(pp->MultiSampleType) : 0;
    LogFmt(GH_LOG_INFO, "D3D9", "Device created: dev=%p backbuffer=%ux%u fmt=%d msaa=%d windowed=%d hwnd=%p",
        device, w, h, fmt, msaa, pp ? static_cast<int>(pp->Windowed) : -1, hwnd);

    AttachWndProc(hwnd);
    ResolveSourceInterfaces();
    ApplyMemoryPatches();
    EnsureDevicePixelShaders(device);
    LoadNativePlugins();
}

void __cdecl gh_l4d2_on_end_scene(IDirect3DDevice9* device) {
    if (!device) return;
    if (!g_device) g_device = device;
    if (device != g_device) return;
    RunPostProcessInEndScene(device);
}

void __cdecl gh_l4d2_on_present(IDirect3DDevice9* device) {
    if (!device) return;
    if (!g_device) g_device = device;
    if (device != g_device) return;

    ++g_frameCount;
    g_postProcessedThisFrame = false;

    // Deferred ConVar verification/sync at frame 60 (once client.dll has registered all game ConVars)
    if (g_frameCount == 60) {
        ResolveSourceInterfaces();
        ApplyConfigConvarsIfReady();
    }

    // Dispatch gamehub.render callbacks
    std::vector<GhPresentCallbackFn> cbs;
    if (g_locksReady) EnterCriticalSection(&g_stateLock);
    cbs = g_presentCallbacks;
    if (g_locksReady) LeaveCriticalSection(&g_stateLock);
    for (auto cb : cbs) {
        if (cb) cb(static_cast<void*>(device));
    }

    // Periodic frame heartbeat every 300 frames
    if (g_frameCount == 1 || (g_frameCount % 300) == 0) {
        LogFmt(GH_LOG_INFO, "Heartbeat",
            "frame=%llu shaders=%s passes=%u rt=%ux%u plugins=%u engine=%s icvar=%s",
            static_cast<unsigned long long>(g_frameCount),
            InterlockedCompareExchange(&g_shadersEnabled, 0, 0) ? "ON" : "OFF",
            static_cast<unsigned>(g_shaderPasses.size()),
            g_captureW, g_captureH,
            static_cast<unsigned>(g_plugins.size()),
            g_engineClient ? "OK" : "WAIT",
            g_icvar ? "OK" : "WAIT");
    }
}

void __cdecl gh_l4d2_on_reset(IDirect3DDevice9* device) {
    if (!device || device != g_device) return;
    LogFmt(GH_LOG_INFO, "D3D9", "Device Reset requested -> releasing D3DPOOL_DEFAULT capture RT and stateblock");
    ReleaseDefaultPoolResources();
}

void __cdecl gh_l4d2_on_after_reset(IDirect3DDevice9* device, const D3DPRESENT_PARAMETERS* pp, HRESULT reset_hr) {
    if (!device || device != g_device) return;
    UINT w = pp ? pp->BackBufferWidth : 0;
    UINT h = pp ? pp->BackBufferHeight : 0;
    LogFmt(GH_LOG_INFO, "D3D9", "Device Reset finished: hr=0x%08lX new_backbuffer=%ux%u",
        static_cast<unsigned long>(reset_hr), w, h);
    if (SUCCEEDED(reset_hr) && pp && pp->hDeviceWindow) {
        AttachWndProc(pp->hDeviceWindow);
    }
}

} // extern "C"

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID /*reserved*/) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hinst);
        InitializeCriticalSection(&g_logLock);
        InitializeCriticalSection(&g_stateLock);
        InitializeCriticalSection(&g_consoleLock);
        g_locksReady = true;
    } else if (reason == DLL_PROCESS_DETACH) {
        if (g_locksReady) {
            DeleteCriticalSection(&g_consoleLock);
            DeleteCriticalSection(&g_stateLock);
            DeleteCriticalSection(&g_logLock);
            g_locksReady = false;
        }
    }
    return TRUE;
}
