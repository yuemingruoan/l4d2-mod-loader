// Copyright 2026 GameHub — Apache-2.0
// Internal lifecycle contract between GameHub's clean-room d3d9.dll proxy
// and gamehub_l4d2_runtime.dll.

#ifndef GH_L4D2_RUNTIME_IFACE_H
#define GH_L4D2_RUNTIME_IFACE_H

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (__cdecl *PfnGhL4d2Init)(HMODULE proxy_module);
typedef void (__cdecl *PfnGhL4d2Shutdown)(void);
typedef void (__cdecl *PfnGhL4d2OnDeviceCreated)(IDirect3DDevice9* device, const D3DPRESENT_PARAMETERS* pp);
typedef void (__cdecl *PfnGhL4d2OnEndScene)(IDirect3DDevice9* device);
typedef void (__cdecl *PfnGhL4d2OnPresent)(IDirect3DDevice9* device);
typedef void (__cdecl *PfnGhL4d2OnReset)(IDirect3DDevice9* device);
typedef void (__cdecl *PfnGhL4d2OnAfterReset)(IDirect3DDevice9* device, const D3DPRESENT_PARAMETERS* pp, HRESULT reset_hr);

#ifdef __cplusplus
}
#endif

#endif // GH_L4D2_RUNTIME_IFACE_H
