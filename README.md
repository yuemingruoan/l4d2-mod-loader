# Left 4 Dead 2 GameHub Mod Loader (`com.gamehub.l4d2.loader`)

Clean-room GameHub Standard Mod Loader for **Left 4 Dead 2** (`steam:550`, Windows x86 / Wine + DXVK).

## Standard Interfaces Provided

This loader implements **only** the official GameHub Standard Mod Interfaces (`v1.0.0`):

- `gamehub.plugin` — Native x86 `*.ghmod.dll` plugins (via `gh_mod_api.h`) and VScript `.nut` plugins (`left4dead2/scripts/vscripts/gamehub_bootstrap.nut`).
- `gamehub.assets` — Read-only mod asset overlays mounted via `left4dead2/gameinfo.txt` `SearchPaths` in reverse `OverrideOrder` above `Game update`.
- `gamehub.writeback` — Band 2 persistent or ephemeral writable paths.
- `gamehub.config` — Declarative Source ConVar and command overrides emitted to `left4dead2/cfg/gamehub_autoexec.cfg` and `gamehub_config.json`.
- `gamehub.shader` — Built-in D3D9 PS 3.0 post-processing shader engine executing precompiled `.cso` shaders in `EndScene` (toggle live with `F10`).
- `gamehub.memory_patch` — Deterministic x86 byte-level memory patches applied at runtime.

## Native Runtime Architecture

- `files/d3d9.dll`: Clean-room x86 D3D9 proxy forwarding to `%SystemRoot%\System32\d3d9.dll` (native Windows D3D9 or DXVK under Wine), hooking `CreateDevice` / `CreateDeviceEx` / `EndScene` / `Present` / `Reset` without wrapping COM identity or corrupting refcounts.
- `files/gamehub_l4d2_runtime.dll`: Hosts `GhHostApi` (`gamehub.console` via `VEngineClient013` & `VEngineCvar007`, `gamehub.input`, `gamehub.render`), executes D3D9 PS 3.0 `.cso` post-processing passes with full `IDirect3DStateBlock9` preservation and MSAA-safe `StretchRect` capture, loads `*.ghmod.dll` plugins, and writes flushed UTF-8 diagnostics to `gamehub_l4d2_loader.log`.

## Building Native Binaries

From an x86 MSVC Developer Command Prompt (`vcvarsall.bat x86`):

```bat
native\build.bat
```

## License

Apache License 2.0 (see [LICENSE](LICENSE)).
