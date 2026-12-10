// Copyright 2026 GameHub — Apache-2.0
// Clean-room x86 iphlpapi.dll bootstrap proxy for Left 4 Dead 2 (Windows / Wine + DXVK).
// Forwards 100% of iphlpapi.dll exports (313 functions including NotifyAddrChange)
// via naked x86 jump thunks to %SystemRoot%\System32\iphlpapi.dll (Wine builtin),
// leaving DXVK's native d3d9.dll completely untouched.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <stdint.h>
#include <string.h>
#include "l4d2_runtime_iface.h"

namespace {

HMODULE g_selfModule = nullptr;
HMODULE g_realIphlpapi = nullptr;
HMODULE g_runtimeDll = nullptr;
HANDLE  g_watchThread = nullptr;
volatile LONG g_shuttingDown = 0;
CRITICAL_SECTION g_lock;
bool g_lockReady = false;

// Runtime hooks
PfnGhL4d2Init            g_rtInit = nullptr;
PfnGhL4d2Shutdown        g_rtShutdown = nullptr;
PfnGhL4d2OnDeviceCreated g_rtOnDeviceCreated = nullptr;
PfnGhL4d2OnEndScene      g_rtOnEndScene = nullptr;
PfnGhL4d2OnPresent       g_rtOnPresent = nullptr;
PfnGhL4d2OnReset         g_rtOnReset = nullptr;
PfnGhL4d2OnAfterReset    g_rtOnAfterReset = nullptr;

// Original Direct3DCreate9 / Ex resolved from DXVK's genuine d3d9.dll
typedef IDirect3D9* (WINAPI *PfnDirect3DCreate9)(UINT);
typedef HRESULT (WINAPI *PfnDirect3DCreate9Ex)(UINT, IDirect3D9Ex**);
PfnDirect3DCreate9   g_origDirect3DCreate9 = nullptr;
PfnDirect3DCreate9Ex g_origDirect3DCreate9Ex = nullptr;

constexpr size_t SLOT_D3D9_CREATEDEVICE     = 16;
constexpr size_t SLOT_D3D9EX_CREATEDEVICEEX = 20;
constexpr size_t SLOT_DEV_RESET             = 16;
constexpr size_t SLOT_DEV_PRESENT           = 17;
constexpr size_t SLOT_DEV_ENDSCENE          = 42;
constexpr size_t SLOT_DEVEX_PRESENTEX       = 121;
constexpr size_t SLOT_DEVEX_RESETEX         = 132;

typedef HRESULT (STDMETHODCALLTYPE *PfnCreateDevice)(
    IDirect3D9*, UINT, D3DDEVTYPE, HWND, DWORD, D3DPRESENT_PARAMETERS*, IDirect3DDevice9**);
typedef HRESULT (STDMETHODCALLTYPE *PfnCreateDeviceEx)(
    IDirect3D9Ex*, UINT, D3DDEVTYPE, HWND, DWORD, D3DPRESENT_PARAMETERS*, D3DDISPLAYMODEEX*, IDirect3DDevice9Ex**);
typedef HRESULT (STDMETHODCALLTYPE *PfnReset)(
    IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
typedef HRESULT (STDMETHODCALLTYPE *PfnPresent)(
    IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*);
typedef HRESULT (STDMETHODCALLTYPE *PfnEndScene)(IDirect3DDevice9*);
typedef HRESULT (STDMETHODCALLTYPE *PfnPresentEx)(
    IDirect3DDevice9Ex*, const RECT*, const RECT*, HWND, const RGNDATA*, DWORD);
typedef HRESULT (STDMETHODCALLTYPE *PfnResetEx)(
    IDirect3DDevice9Ex*, D3DPRESENT_PARAMETERS*, D3DDISPLAYMODEEX*);

constexpr size_t MAX_HOOKED_VTABLES = 16;

struct D3d9VtableEntry {
    void** vtable;
    PfnCreateDevice origCreateDevice;
    PfnCreateDeviceEx origCreateDeviceEx;
};

struct DevVtableEntry {
    void** vtable;
    PfnReset origReset;
    PfnPresent origPresent;
    PfnEndScene origEndScene;
    PfnPresentEx origPresentEx;
    PfnResetEx origResetEx;
    bool isEx;
};

D3d9VtableEntry g_d3d9Vtables[MAX_HOOKED_VTABLES] = {};
size_t g_d3d9VtableCount = 0;

DevVtableEntry g_devVtables[MAX_HOOKED_VTABLES] = {};
size_t g_devVtableCount = 0;

bool PatchPtr(void** slotAddr, void* replacement, void** outOriginal) {
    if (!slotAddr || !replacement) return false;
    if (*slotAddr == replacement) return true;
    DWORD oldProt = 0;
    if (!VirtualProtect(slotAddr, sizeof(void*), PAGE_EXECUTE_READWRITE, &oldProt)) {
        if (!VirtualProtect(slotAddr, sizeof(void*), PAGE_READWRITE, &oldProt)) {
            return false;
        }
    }
    if (outOriginal) *outOriginal = *slotAddr;
    *slotAddr = replacement;
    DWORD dummy = 0;
    VirtualProtect(slotAddr, sizeof(void*), oldProt, &dummy);
    FlushInstructionCache(GetCurrentProcess(), slotAddr, sizeof(void*));
    return true;
}

D3d9VtableEntry* FindD3d9Vtable(void** vt) {
    for (size_t i = 0; i < g_d3d9VtableCount; ++i) {
        if (g_d3d9Vtables[i].vtable == vt) return &g_d3d9Vtables[i];
    }
    return nullptr;
}

DevVtableEntry* FindDevVtable(void** vt) {
    for (size_t i = 0; i < g_devVtableCount; ++i) {
        if (g_devVtables[i].vtable == vt) return &g_devVtables[i];
    }
    return nullptr;
}

void EnsureRuntimeLoaded() {
    if (g_runtimeDll) return;
    if (g_lockReady) EnterCriticalSection(&g_lock);
    if (!g_runtimeDll) {
        HMODULE mod = nullptr;
        wchar_t selfPath[MAX_PATH] = {};
        if (g_selfModule && GetModuleFileNameW(g_selfModule, selfPath, MAX_PATH) > 0) {
            wchar_t* slash = wcsrchr(selfPath, L'\\');
            if (slash) {
                *(slash + 1) = L'\0';
                wchar_t rtPath[MAX_PATH] = {};
                wsprintfW(rtPath, L"%sgamehub_l4d2_runtime.dll", selfPath);
                mod = LoadLibraryW(rtPath);
            }
        }
        if (!mod) {
            mod = LoadLibraryW(L"gamehub_l4d2_runtime.dll");
        }
        if (mod) {
            g_runtimeDll        = mod;
            g_rtInit            = reinterpret_cast<PfnGhL4d2Init>(GetProcAddress(mod, "gh_l4d2_init"));
            g_rtShutdown        = reinterpret_cast<PfnGhL4d2Shutdown>(GetProcAddress(mod, "gh_l4d2_shutdown"));
            g_rtOnDeviceCreated = reinterpret_cast<PfnGhL4d2OnDeviceCreated>(GetProcAddress(mod, "gh_l4d2_on_device_created"));
            g_rtOnEndScene      = reinterpret_cast<PfnGhL4d2OnEndScene>(GetProcAddress(mod, "gh_l4d2_on_end_scene"));
            g_rtOnPresent       = reinterpret_cast<PfnGhL4d2OnPresent>(GetProcAddress(mod, "gh_l4d2_on_present"));
            g_rtOnReset         = reinterpret_cast<PfnGhL4d2OnReset>(GetProcAddress(mod, "gh_l4d2_on_reset"));
            g_rtOnAfterReset    = reinterpret_cast<PfnGhL4d2OnAfterReset>(GetProcAddress(mod, "gh_l4d2_on_after_reset"));
            if (g_rtInit) {
                g_rtInit(g_selfModule);
            }
        }
    }
    if (g_lockReady) LeaveCriticalSection(&g_lock);
}

HRESULT STDMETHODCALLTYPE Hook_Reset(IDirect3DDevice9* dev, D3DPRESENT_PARAMETERS* pp) {
    void** vt = *reinterpret_cast<void***>(dev);
    DevVtableEntry* entry = FindDevVtable(vt);
    PfnReset orig = entry ? entry->origReset : nullptr;
    if (g_rtOnReset) g_rtOnReset(dev);
    HRESULT hr = orig ? orig(dev, pp) : D3DERR_INVALIDCALL;
    if (g_rtOnAfterReset) g_rtOnAfterReset(dev, pp, hr);
    return hr;
}

HRESULT STDMETHODCALLTYPE Hook_ResetEx(
    IDirect3DDevice9Ex* dev, D3DPRESENT_PARAMETERS* pp, D3DDISPLAYMODEEX* mode)
{
    void** vt = *reinterpret_cast<void***>(dev);
    DevVtableEntry* entry = FindDevVtable(vt);
    PfnResetEx orig = entry ? entry->origResetEx : nullptr;
    if (g_rtOnReset) g_rtOnReset(dev);
    HRESULT hr = orig ? orig(dev, pp, mode) : D3DERR_INVALIDCALL;
    if (g_rtOnAfterReset) g_rtOnAfterReset(dev, pp, hr);
    return hr;
}

HRESULT STDMETHODCALLTYPE Hook_EndScene(IDirect3DDevice9* dev) {
    void** vt = *reinterpret_cast<void***>(dev);
    DevVtableEntry* entry = FindDevVtable(vt);
    PfnEndScene orig = entry ? entry->origEndScene : nullptr;
    if (g_rtOnEndScene) g_rtOnEndScene(dev);
    return orig ? orig(dev) : D3D_OK;
}

HRESULT STDMETHODCALLTYPE Hook_Present(
    IDirect3DDevice9* dev, const RECT* src, const RECT* dst, HWND wnd, const RGNDATA* dirty)
{
    void** vt = *reinterpret_cast<void***>(dev);
    DevVtableEntry* entry = FindDevVtable(vt);
    PfnPresent orig = entry ? entry->origPresent : nullptr;
    if (g_rtOnPresent) g_rtOnPresent(dev);
    return orig ? orig(dev, src, dst, wnd, dirty) : D3D_OK;
}

HRESULT STDMETHODCALLTYPE Hook_PresentEx(
    IDirect3DDevice9Ex* dev, const RECT* src, const RECT* dst, HWND wnd, const RGNDATA* dirty, DWORD flags)
{
    void** vt = *reinterpret_cast<void***>(dev);
    DevVtableEntry* entry = FindDevVtable(vt);
    PfnPresentEx orig = entry ? entry->origPresentEx : nullptr;
    if (g_rtOnPresent) g_rtOnPresent(dev);
    return orig ? orig(dev, src, dst, wnd, dirty, flags) : D3D_OK;
}

void HookDeviceVtable(IDirect3DDevice9* dev, bool isEx) {
    if (!dev) return;
    void** vt = *reinterpret_cast<void***>(dev);
    if (!vt) return;
    if (g_lockReady) EnterCriticalSection(&g_lock);
    DevVtableEntry* entry = FindDevVtable(vt);
    if (!entry && g_devVtableCount < MAX_HOOKED_VTABLES) {
        entry = &g_devVtables[g_devVtableCount++];
        entry->vtable = vt;
        entry->isEx = isEx;
        PatchPtr(&vt[SLOT_DEV_RESET],    reinterpret_cast<void*>(&Hook_Reset),    reinterpret_cast<void**>(&entry->origReset));
        PatchPtr(&vt[SLOT_DEV_PRESENT],  reinterpret_cast<void*>(&Hook_Present),  reinterpret_cast<void**>(&entry->origPresent));
        PatchPtr(&vt[SLOT_DEV_ENDSCENE], reinterpret_cast<void*>(&Hook_EndScene), reinterpret_cast<void**>(&entry->origEndScene));
    }
    if (entry && isEx && !entry->origPresentEx) {
        entry->isEx = true;
        PatchPtr(&vt[SLOT_DEVEX_PRESENTEX], reinterpret_cast<void*>(&Hook_PresentEx), reinterpret_cast<void**>(&entry->origPresentEx));
        PatchPtr(&vt[SLOT_DEVEX_RESETEX],   reinterpret_cast<void*>(&Hook_ResetEx),   reinterpret_cast<void**>(&entry->origResetEx));
    }
    if (g_lockReady) LeaveCriticalSection(&g_lock);
}

HRESULT STDMETHODCALLTYPE Hook_CreateDevice(
    IDirect3D9* d3d, UINT adapter, D3DDEVTYPE devType, HWND focusWnd,
    DWORD behaviorFlags, D3DPRESENT_PARAMETERS* pp, IDirect3DDevice9** outDev)
{
    void** vt = *reinterpret_cast<void***>(d3d);
    D3d9VtableEntry* entry = FindD3d9Vtable(vt);
    PfnCreateDevice orig = entry ? entry->origCreateDevice : nullptr;
    if (!orig) return D3DERR_INVALIDCALL;
    HRESULT hr = orig(d3d, adapter, devType, focusWnd, behaviorFlags, pp, outDev);
    if (SUCCEEDED(hr) && outDev && *outDev) {
        EnsureRuntimeLoaded();
        HookDeviceVtable(*outDev, false);
        if (g_rtOnDeviceCreated) g_rtOnDeviceCreated(*outDev, pp);
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE Hook_CreateDeviceEx(
    IDirect3D9Ex* d3dEx, UINT adapter, D3DDEVTYPE devType, HWND focusWnd,
    DWORD behaviorFlags, D3DPRESENT_PARAMETERS* pp, D3DDISPLAYMODEEX* fullscreenMode,
    IDirect3DDevice9Ex** outDevEx)
{
    void** vt = *reinterpret_cast<void***>(d3dEx);
    D3d9VtableEntry* entry = FindD3d9Vtable(vt);
    PfnCreateDeviceEx orig = entry ? entry->origCreateDeviceEx : nullptr;
    if (!orig) return D3DERR_INVALIDCALL;
    HRESULT hr = orig(d3dEx, adapter, devType, focusWnd, behaviorFlags, pp, fullscreenMode, outDevEx);
    if (SUCCEEDED(hr) && outDevEx && *outDevEx) {
        EnsureRuntimeLoaded();
        HookDeviceVtable(*outDevEx, true);
        if (g_rtOnDeviceCreated) g_rtOnDeviceCreated(*outDevEx, pp);
    }
    return hr;
}

void HookD3d9Vtable(IDirect3D9* d3d, bool isEx) {
    if (!d3d) return;
    void** vt = *reinterpret_cast<void***>(d3d);
    if (!vt) return;
    if (g_lockReady) EnterCriticalSection(&g_lock);
    D3d9VtableEntry* entry = FindD3d9Vtable(vt);
    if (!entry && g_d3d9VtableCount < MAX_HOOKED_VTABLES) {
        entry = &g_d3d9Vtables[g_d3d9VtableCount++];
        entry->vtable = vt;
        PatchPtr(&vt[SLOT_D3D9_CREATEDEVICE], reinterpret_cast<void*>(&Hook_CreateDevice), reinterpret_cast<void**>(&entry->origCreateDevice));
    }
    if (entry && isEx && !entry->origCreateDeviceEx) {
        PatchPtr(&vt[SLOT_D3D9EX_CREATEDEVICEEX], reinterpret_cast<void*>(&Hook_CreateDeviceEx), reinterpret_cast<void**>(&entry->origCreateDeviceEx));
    }
    if (g_lockReady) LeaveCriticalSection(&g_lock);
}

IDirect3D9* WINAPI Hook_Direct3DCreate9(UINT SDKVersion) {
    EnsureRuntimeLoaded();
    if (!g_origDirect3DCreate9) return nullptr;
    IDirect3D9* d3d = g_origDirect3DCreate9(SDKVersion);
    if (d3d) HookD3d9Vtable(d3d, false);
    return d3d;
}

HRESULT WINAPI Hook_Direct3DCreate9Ex(UINT SDKVersion, IDirect3D9Ex** ppD3D) {
    EnsureRuntimeLoaded();
    if (!g_origDirect3DCreate9Ex) return E_NOTIMPL;
    HRESULT hr = g_origDirect3DCreate9Ex(SDKVersion, ppD3D);
    if (SUCCEEDED(hr) && ppD3D && *ppD3D) HookD3d9Vtable(*ppD3D, true);
    return hr;
}

bool PatchModuleIat(HMODULE mod, const char* dllName, const char* fnName, void* replacement, void** outOrig) {
    if (!mod) return false;
    auto* base = reinterpret_cast<uint8_t*>(mod);
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;
    auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!dir.VirtualAddress || !dir.Size) return false;

    auto* desc = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + dir.VirtualAddress);
    for (; desc->Name; ++desc) {
        const char* curDll = reinterpret_cast<const char*>(base + desc->Name);
        if (_stricmp(curDll, dllName) != 0) continue;
        auto* origThunk = reinterpret_cast<IMAGE_THUNK_DATA*>(
            base + (desc->OriginalFirstThunk ? desc->OriginalFirstThunk : desc->FirstThunk));
        auto* iatThunk = reinterpret_cast<IMAGE_THUNK_DATA*>(base + desc->FirstThunk);
        for (; origThunk->u1.AddressOfData; ++origThunk, ++iatThunk) {
            if (IMAGE_SNAP_BY_ORDINAL(origThunk->u1.Ordinal)) continue;
            auto* imp = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base + origThunk->u1.AddressOfData);
            if (strcmp(reinterpret_cast<const char*>(imp->Name), fnName) == 0) {
                return PatchPtr(reinterpret_cast<void**>(&iatThunk->u1.Function), replacement, outOrig);
            }
        }
    }
    return false;
}

DWORD WINAPI WatchShaderApiThread(LPVOID) {
    EnsureRuntimeLoaded();
    bool hooked = false;
    for (int i = 0; i < 15000 && !InterlockedCompareExchange(&g_shuttingDown, 0, 0); ++i) {
        HMODULE shaderMod = GetModuleHandleA("shaderapidx9.dll");
        if (shaderMod) {
            if (PatchModuleIat(shaderMod, "d3d9.dll", "Direct3DCreate9",
                               reinterpret_cast<void*>(&Hook_Direct3DCreate9),
                               reinterpret_cast<void**>(&g_origDirect3DCreate9))) {
                hooked = true;
            }
            PatchModuleIat(shaderMod, "d3d9.dll", "Direct3DCreate9Ex",
                           reinterpret_cast<void*>(&Hook_Direct3DCreate9Ex),
                           reinterpret_cast<void**>(&g_origDirect3DCreate9Ex));
            if (hooked) break;
        }
        Sleep(1);
    }
    return 0;
}

} // namespace

// Auto-generated 313 naked jump thunks forwarding 100% of iphlpapi.dll exports
#include "iphlpapi_thunks.inc"

static void __cdecl EnsureRealIphlpapiLoaded() {
    if (g_realIphlpapi) return;
    if (g_lockReady) EnterCriticalSection(&g_lock);
    if (!g_realIphlpapi) {
        wchar_t sysDir[MAX_PATH] = {};
        UINT len = GetSystemDirectoryW(sysDir, MAX_PATH);
        if (len > 0 && len < MAX_PATH - 20) {
            wchar_t fullPath[MAX_PATH] = {};
            wsprintfW(fullPath, L"%s\\iphlpapi.dll", sysDir);
            HMODULE mod = LoadLibraryW(fullPath);
            if (mod && mod != g_selfModule) {
                g_realIphlpapi = mod;
            }
        }
        if (g_realIphlpapi) {
            for (size_t i = 0; i < kIphlpapiExportCount; ++i) {
                g_realIphlpapiFns[i] = reinterpret_cast<void*>(GetProcAddress(g_realIphlpapi, kIphlpapiExportNames[i]));
            }
        }
    }
    if (g_lockReady) LeaveCriticalSection(&g_lock);
}

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_selfModule = hinst;
        DisableThreadLibraryCalls(hinst);
        InitializeCriticalSection(&g_lock);
        g_lockReady = true;
        g_watchThread = CreateThread(nullptr, 0, WatchShaderApiThread, nullptr, 0, nullptr);
    } else if (reason == DLL_PROCESS_DETACH) {
        InterlockedExchange(&g_shuttingDown, 1);
        if (g_watchThread) {
            CloseHandle(g_watchThread);
            g_watchThread = nullptr;
        }
        if (!reserved && g_rtShutdown) {
            g_rtShutdown();
        }
        if (g_lockReady) {
            DeleteCriticalSection(&g_lock);
            g_lockReady = false;
        }
    }
    return TRUE;
}
