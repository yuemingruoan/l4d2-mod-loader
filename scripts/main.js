/// <reference path="../../../mod-sdk/Mod-SDK/types/loader.d.ts" />

const plugins = [];
const assetMounts = [];
const writebacks = [];
const configs = [];
const shaders = [];
const memoryPatches = [];

const byOrder = (a, b) => a.order - b.order;

function basename(relPath) {
  const parts = String(relPath).replaceAll("\\", "/").split("/");
  return parts[parts.length - 1];
}

function normalizeRel(relPath) {
  return String(relPath || "")
    .replaceAll("\\", "/")
    .replace(/^\/+|\/+$/g, "");
}

function sanitizeCfgToken(raw) {
  return String(raw).replace(/[\r\n]+/g, " ").trim();
}

function formatCfgValue(value) {
  if (typeof value === "boolean") return value ? "1" : "0";
  if (typeof value === "number") return Number.isFinite(value) ? String(value) : "0";
  const text = sanitizeCfgToken(value).replaceAll('"', "");
  if (text === "" || /[\s;\/]/.test(text)) {
    return `"${text}"`;
  }
  return text;
}

function toFiniteNumber(value, fallback) {
  if (typeof value === "boolean") return value ? 1.0 : 0.0;
  if (typeof value === "number" && Number.isFinite(value)) return value;
  if (typeof value === "string") {
    const parsed = Number(value);
    if (Number.isFinite(parsed)) return parsed;
  }
  return fallback;
}

function extractVec4(candidate, defaults) {
  if (Array.isArray(candidate) && candidate.length > 0) {
    return [
      toFiniteNumber(candidate[0], defaults[0]),
      toFiniteNumber(candidate[1], defaults[1]),
      toFiniteNumber(candidate[2], defaults[2]),
      toFiniteNumber(candidate[3], defaults[3]),
    ];
  }
  return [...defaults];
}

function buildShaderParams(uniforms) {
  const u = uniforms && typeof uniforms === "object" ? uniforms : {};
  const fxaaDefault =
    "fxaa_enabled" in u ? (u.fxaa_enabled ? 1.0 : 0.0) : 1.0;

  const params0 = Array.isArray(u.params0)
    ? extractVec4(u.params0, [1.0, 0.75, 0.25, 0.15])
    : [
        toFiniteNumber(u.fxaa_strength, fxaaDefault),
        toFiniteNumber(
          "sharpen_strength" in u ? u.sharpen_strength : u.sharpness,
          0.75,
        ),
        toFiniteNumber(u.hdr_strength, 0.25),
        toFiniteNumber(u.vibrancy, 0.15),
      ];

  const params1 = Array.isArray(u.params1)
    ? extractVec4(u.params1, [0.02, 0.10, 3.0, 1.0])
    : [
        toFiniteNumber(u.fxaa_bias, 0.02),
        toFiniteNumber(u.max_sharp_diff, 0.10),
        toFiniteNumber(u.tone_map, 3.0),
        toFiniteNumber(u.edge_detect_sharpen, 1.0),
      ];

  return { params0, params1 };
}

function listModFiles(modId, dirPath) {
  const root = `mod:${modId}`;
  const cleanDir = normalizeRel(dirPath);
  try {
    if (!sdk.fs.exists(root, cleanDir)) return [];
    const items = sdk.fs.listDir(root, cleanDir);
    return Array.isArray(items) ? items : [];
  } catch {
    return [];
  }
}

function readOriginalGameInfo() {
  try {
    if (sdk.fs.exists("game", "left4dead2/gameinfo.txt")) {
      return sdk.fs.readText("game", "left4dead2/gameinfo.txt");
    }
  } catch {
    // Fallback to stock L4D2 gameinfo.txt template when running without game dir.
  }
  return [
    '"GameInfo"',
    "{",
    '\tgame\t\t\t\t"Left 4 Dead 2"',
    "\ttype\t\t\t\tmultiplayer_only",
    "\tnomodels\t\t\t1",
    "\tnohimodel\t\t\t1",
    "\tl4d2_dlc\t\t\t1",
    "\tFileSystem",
    "\t{",
    "\t\tSteamAppId\t\t\t550",
    "\t\tToolsAppId\t\t\t563",
    "\t\tSearchPaths",
    "\t\t{",
    "\t\t\tGame\t\t\t\tupdate",
    "\t\t\tGame\t\t\t\tleft4dead2_dlc3",
    "\t\t\tGame\t\t\t\tleft4dead2_dlc2",
    "\t\t\tGame\t\t\t\tleft4dead2_dlc1",
    "\t\t\tGame\t\t\t\t|gameinfo_path|.",
    "\t\t\tGame\t\t\t\thl2",
    "\t\t}",
    "\t}",
    "}",
    "",
  ].join("\n");
}

function injectGameInfoSearchPaths(originalText, mountPathsDesc) {
  if (!mountPathsDesc.length) return originalText;
  const injectedBlock = mountPathsDesc
    .map((p) => `\t\t\tGame\t\t\t\t${p}`)
    .join("\n");

  // Prepend above "Game update" if present inside SearchPaths, otherwise right after SearchPaths {
  const spRegex = /(SearchPaths\s*\{)([\s\S]*?)(\})/i;
  const match = spRegex.exec(originalText);
  if (!match) {
    return originalText;
  }

  const header = match[1];
  const body = match[2];
  const footer = match[3];

  let nextBody;
  const updateRe = /^([ \t]*Game[ \t]+(?:"update"|update)\b)/im;
  if (updateRe.test(body)) {
    nextBody = body.replace(updateRe, `${injectedBlock}\n$1`);
  } else {
    nextBody = `\n${injectedBlock}${body}`;
  }

  return (
    originalText.slice(0, match.index) +
    header +
    nextBody +
    footer +
    originalText.slice(match.index + match[0].length)
  );
}

export function init(ctx) {
  const modCount = Array.isArray(ctx.mods) ? ctx.mods.length : 0;
  sdk.log.info(
    `com.gamehub.l4d2.loader initialized for ${ctx.game.id} (${modCount} active mod(s))`,
  );
}

export function handle(call) {
  const payload = call.payload || {};
  switch (call.interface) {
    case "gamehub.plugin": {
      const entry = normalizeRel(payload.entry);
      const ext = entry.toLowerCase();
      let kind = payload.kind;
      if (!kind) {
        if (ext.endsWith(".nut")) kind = "script";
        else kind = "native";
      }
      const enabled = payload.enabled_by_default !== false;
      const base = basename(entry);
      let runtimePath = "";
      let registered = false;

      if (kind === "native") {
        runtimePath = `gamehub_mods/${call.from}/${base}`;
        registered = enabled;
      } else if (kind === "script") {
        runtimePath = `left4dead2/scripts/vscripts/gamehub/${call.from}/${base}`;
        registered = enabled;
      } else {
        sdk.diag.warn({
          code: "UNSUPPORTED_PLUGIN_KIND",
          message: `Managed plugins are not supported on native x86 L4D2 (${call.from}: ${entry}).`,
          packages: [call.from],
        });
        return { registered: false, runtime_path: "" };
      }

      plugins.push({
        from: call.from,
        order: call.order,
        entry,
        dir: payload.dir ? normalizeRel(payload.dir) : "",
        kind,
        enabled,
        config_file: payload.config_file || "",
        runtime_path: runtimePath,
        basename: base,
      });

      return { registered, runtime_path: runtimePath };
    }

    case "gamehub.assets":
      assetMounts.push({
        from: call.from,
        order: call.order,
        dir: normalizeRel(payload.dir),
        mount: payload.mount ? normalizeRel(payload.mount) : "",
        include: Array.isArray(payload.include) ? payload.include : [],
        exclude: Array.isArray(payload.exclude) ? payload.exclude : [],
      });
      return null;

    case "gamehub.writeback":
      writebacks.push({
        from: call.from,
        order: call.order,
        path: payload.path,
        root: payload.root || "game_dir",
        subtree: Boolean(payload.subtree),
        persist: payload.persist !== false,
      });
      return null;

    case "gamehub.config":
      configs.push({
        from: call.from,
        order: call.order,
        section: payload.section || "",
        entries: payload.entries || {},
      });
      return null;

    case "gamehub.shader":
      shaders.push({
        from: call.from,
        order: call.order,
        shaders_dir: payload.shaders_dir ? normalizeRel(payload.shaders_dir) : "",
        textures_dir: payload.textures_dir ? normalizeRel(payload.textures_dir) : "",
        preset: payload.preset ? normalizeRel(payload.preset) : "",
        techniques: Array.isArray(payload.techniques) ? payload.techniques : [],
        uniforms: payload.uniforms && typeof payload.uniforms === "object" ? payload.uniforms : {},
      });
      return null;

    case "gamehub.memory_patch":
      memoryPatches.push({
        from: call.from,
        order: call.order,
        id: payload.id,
        module: payload.module,
        arch: payload.arch || "x86",
        locator: payload.locator,
        expected: payload.expected || "",
        replace: payload.replace,
        fail_on_mismatch: Boolean(payload.fail_on_mismatch),
      });
      return { queued: 1 };

    default:
      throw new Error(`Unsupported interface: ${call.interface}`);
  }
}

export function prepare(ctx) {
  const self = ctx.self.package_id;
  const options = ctx.self.options || {};

  // 1. Overlay clean-room x86 iphlpapi.dll bootstrap proxy (leaves DXVK d3d9.dll untouched)
  //    and gamehub_l4d2_runtime.dll into both game_dir/ and game_dir/bin/.
  for (const dst of ["iphlpapi.dll", "bin/iphlpapi.dll"]) {
    sdk.vfs.overlay({
      owner: self,
      from: { root: "package", path: "files/iphlpapi.dll" },
      target: { root: "game_dir", path: dst },
    });
  }
  for (const dst of ["gamehub_l4d2_runtime.dll", "bin/gamehub_l4d2_runtime.dll"]) {
    sdk.vfs.overlay({
      owner: self,
      from: { root: "package", path: "files/gamehub_l4d2_runtime.dll" },
      target: { root: "game_dir", path: dst },
    });
  }

  sdk.launch.setDllOverride("iphlpapi", "n,b");
  sdk.launch.setDllOverride("gamehub_l4d2_runtime", "n,b");

  // Launch arguments & environment flags.
  sdk.launch.appendArgs("-console", "+exec", "gamehub_autoexec.cfg");
  if (options.skip_intro !== false) {
    sdk.launch.appendArgs("-novid");
  }
  if (options.enable_insecure !== false) {
    sdk.launch.appendArgs("-insecure");
  }

  const enableLog = options.enable_loader_log !== false;
  const enableShaders = options.enable_shaders !== false;
  sdk.launch.setEnv("GAMEHUB_L4D2_LOG", enableLog ? "1" : "0");
  sdk.launch.setEnv("GAMEHUB_L4D2_SHADERS", enableShaders ? "1" : "0");

  // Always register Band 2 persistent writeback for loader diagnostics log.
  sdk.vfs.writeback({
    owner: self,
    root: "game_dir",
    path: "gamehub_l4d2_loader.log",
    subtree: false,
    persist: true,
  });

  // 2. Mount gamehub.assets into game_dir/gamehub_mods/<from>/<mount> and emit left4dead2/gameinfo.txt.
  const sortedAssets = [...assetMounts].sort(byOrder);
  const mountedModOrderAsc = [];
  const seenMountedMods = new Set();

  for (const asset of sortedAssets) {
    const targetPath = asset.mount
      ? `gamehub_mods/${asset.from}/${asset.mount}`
      : `gamehub_mods/${asset.from}`;
    const excludes = [...asset.exclude, "**/.DS_Store", "**/Thumbs.db"];
    sdk.vfs.overlay({
      owner: asset.from,
      from: { root: `mod:${asset.from}`, path: asset.dir },
      target: { root: "game_dir", path: targetPath },
      include: asset.include,
      exclude: excludes,
    });
    if (seenMountedMods.has(asset.from)) {
      const idx = mountedModOrderAsc.indexOf(asset.from);
      if (idx !== -1) mountedModOrderAsc.splice(idx, 1);
    } else {
      seenMountedMods.add(asset.from);
    }
    mountedModOrderAsc.push(asset.from);
  }

  // Source SearchPaths gives precedence to EARLIER lines, so prepend in reverse OverrideOrder.
  const searchPathsDesc = [...mountedModOrderAsc]
    .reverse()
    .map((pkgId) => `gamehub_mods/${pkgId}`);
  const originalGameInfo = readOriginalGameInfo();
  const patchedGameInfo = injectGameInfoSearchPaths(originalGameInfo, searchPathsDesc);
  sdk.fs.writeText("session", "left4dead2/gameinfo.txt", patchedGameInfo);
  sdk.vfs.overlay({
    owner: self,
    from: { root: "session", path: "left4dead2/gameinfo.txt" },
    target: { root: "game_dir", path: "left4dead2/gameinfo.txt" },
  });

  // 3. Process gamehub.plugin (native *.ghmod.dll & VScript *.nut).
  const activePlugins = plugins.filter((p) => p.enabled).sort(byOrder);
  const nativeManifest = [];
  const vscriptPaths = [];

  for (const p of activePlugins) {
    if (p.kind === "native") {
      if (p.dir) {
        sdk.vfs.overlay({
          owner: p.from,
          from: { root: `mod:${p.from}`, path: p.dir },
          target: { root: "game_dir", path: `gamehub_mods/${p.from}` },
          exclude: ["**/.DS_Store", "**/Thumbs.db"],
        });
      }
      sdk.vfs.overlay({
        owner: p.from,
        from: { root: `mod:${p.from}`, path: p.entry },
        target: { root: "game_dir", path: p.runtime_path },
      });
      nativeManifest.push({
        package_id: p.from,
        order: p.order,
        path: p.runtime_path,
        mod_dir: `gamehub_mods/${p.from}`,
        config_file: p.config_file,
      });
    } else if (p.kind === "script") {
      sdk.vfs.overlay({
        owner: p.from,
        from: { root: `mod:${p.from}`, path: p.entry },
        target: { root: "game_dir", path: p.runtime_path },
      });
      vscriptPaths.push(`gamehub/${p.from}/${p.basename}`);
    }
  }

  sdk.fs.writeJson("session", "gamehub_plugins.json", {
    schema_version: 1,
    plugins: nativeManifest,
  });
  sdk.vfs.overlay({
    owner: self,
    from: { root: "session", path: "gamehub_plugins.json" },
    target: { root: "game_dir", path: "gamehub_plugins.json" },
  });

  // Emit VScript bootstrapper cleanly.
  const vscriptListLiteral = vscriptPaths
    .map((sp) => `    "${sp.replaceAll('"', '\\"')}"`)
    .join(",\n");
  const bootstrapNut = [
    "// Generated by com.gamehub.l4d2.loader",
    'printl("[GameHub] L4D2 VScript bootstrap initialized");',
    "local __gh_scripts = [",
    vscriptListLiteral,
    "];",
    "foreach (__gh_path in __gh_scripts)",
    "{",
    "    try",
    "    {",
    "        DoIncludeScript(__gh_path, getroottable());",
    '        printl("[GameHub] Executed VScript: " + __gh_path);',
    "    }",
    "    catch (__gh_err)",
    "    {",
    '        printl("[GameHub] VScript error in " + __gh_path + ": " + __gh_err);',
    "    }",
    "}",
    "",
  ].join("\n");
  sdk.fs.writeText("session", "left4dead2/scripts/vscripts/gamehub_bootstrap.nut", bootstrapNut);
  sdk.vfs.overlay({
    owner: self,
    from: { root: "session", path: "left4dead2/scripts/vscripts/gamehub_bootstrap.nut" },
    target: { root: "game_dir", path: "left4dead2/scripts/vscripts/gamehub_bootstrap.nut" },
  });

  // 4. Process gamehub.config -> left4dead2/cfg/gamehub_autoexec.cfg & gamehub_config.json.
  const sortedConfigs = [...configs].sort(byOrder);
  const cfgLines = [
    "// Generated by com.gamehub.l4d2.loader",
    'echo "[GameHub] L4D2 Loader active"',
  ];
  const mergedConvars = {};

  for (const cfg of sortedConfigs) {
    const label = cfg.section ? `${cfg.from} (${cfg.section})` : cfg.from;
    cfgLines.push(`// --- ${label} ---`);
    for (const [rawKey, rawVal] of Object.entries(cfg.entries)) {
      const key = sanitizeCfgToken(rawKey);
      if (!key) continue;
      const formatted = formatCfgValue(rawVal);
      cfgLines.push(`${key} ${formatted}`);
      mergedConvars[key] = typeof rawVal === "boolean" ? (rawVal ? "1" : "0") : String(rawVal);
    }
  }
  if (vscriptPaths.length > 0) {
    cfgLines.push("script_execute gamehub_bootstrap");
  }
  cfgLines.push("");

  sdk.fs.writeText("session", "left4dead2/cfg/gamehub_autoexec.cfg", cfgLines.join("\n"));
  sdk.vfs.overlay({
    owner: self,
    from: { root: "session", path: "left4dead2/cfg/gamehub_autoexec.cfg" },
    target: { root: "game_dir", path: "left4dead2/cfg/gamehub_autoexec.cfg" },
  });

  sdk.fs.writeJson("session", "gamehub_config.json", {
    schema_version: 1,
    convars: mergedConvars,
    sources: sortedConfigs,
  });
  sdk.vfs.overlay({
    owner: self,
    from: { root: "session", path: "gamehub_config.json" },
    target: { root: "game_dir", path: "gamehub_config.json" },
  });

  // 5. Process gamehub.shader -> game_dir/gamehub_shaders/<from>/ + gamehub_shaders.json.
  const sortedShaders = [...shaders].sort(byOrder);
  const shaderPasses = [];

  for (const sh of sortedShaders) {
    const baseDst = `gamehub_shaders/${sh.from}`;
    const csoFiles = [];
    const hlslFiles = [];

    if (sh.shaders_dir) {
      sdk.vfs.overlay({
        owner: sh.from,
        from: { root: `mod:${sh.from}`, path: sh.shaders_dir },
        target: { root: "game_dir", path: `${baseDst}/shaders` },
        exclude: ["**/.DS_Store", "**/Thumbs.db"],
      });
      const entries = listModFiles(sh.from, sh.shaders_dir).sort();
      for (const name of entries) {
        const lower = name.toLowerCase();
        if (lower.endsWith(".cso")) csoFiles.push(`${baseDst}/shaders/${name}`);
        else if (lower.endsWith(".hlsl") || lower.endsWith(".fx")) {
          hlslFiles.push(`${baseDst}/shaders/${name}`);
        }
      }
    }

    if (sh.textures_dir) {
      sdk.vfs.overlay({
        owner: sh.from,
        from: { root: `mod:${sh.from}`, path: sh.textures_dir },
        target: { root: "game_dir", path: `${baseDst}/textures` },
        exclude: ["**/.DS_Store", "**/Thumbs.db"],
      });
    }

    let presetDst = "";
    if (sh.preset) {
      presetDst = `${baseDst}/${basename(sh.preset)}`;
      sdk.vfs.overlay({
        owner: sh.from,
        from: { root: `mod:${sh.from}`, path: sh.preset },
        target: { root: "game_dir", path: presetDst },
      });
    }

    const { params0, params1 } = buildShaderParams(sh.uniforms);
    const passCount = Math.max(csoFiles.length, hlslFiles.length, 1);
    for (let i = 0; i < passCount; i++) {
      const csoPath = csoFiles[i] || "";
      const hlslPath = hlslFiles[i] || "";
      if (!csoPath && !hlslPath) continue;
      shaderPasses.push({
        package_id: sh.from,
        order: sh.order,
        cso_path: csoPath,
        hlsl_path: hlslPath,
        preset_path: presetDst,
        techniques: sh.techniques,
        params0,
        params1,
        uniforms: sh.uniforms,
      });
    }
  }

  sdk.fs.writeJson("session", "gamehub_shaders.json", {
    schema_version: 1,
    enabled: enableShaders,
    passes: shaderPasses,
  });
  sdk.vfs.overlay({
    owner: self,
    from: { root: "session", path: "gamehub_shaders.json" },
    target: { root: "game_dir", path: "gamehub_shaders.json" },
  });

  // 6. Process gamehub.memory_patch -> gamehub_patches.json.
  const sortedPatches = [...memoryPatches].sort(byOrder);
  sdk.fs.writeJson("session", "gamehub_patches.json", {
    schema_version: 1,
    patches: sortedPatches,
  });
  sdk.vfs.overlay({
    owner: self,
    from: { root: "session", path: "gamehub_patches.json" },
    target: { root: "game_dir", path: "gamehub_patches.json" },
  });

  // 7. Register all mod-declared Band 2 writebacks.
  for (const wb of [...writebacks].sort(byOrder)) {
    sdk.vfs.writeback({
      owner: wb.from,
      root: wb.root || "game_dir",
      path: wb.path,
      subtree: Boolean(wb.subtree),
      persist: wb.persist !== false,
    });
  }

  sdk.log.info(
    `prepared l4d2 loader: native_plugins=${nativeManifest.length} vscripts=${vscriptPaths.length} assets=${sortedAssets.length} configs=${sortedConfigs.length} shader_passes=${shaderPasses.length} patches=${sortedPatches.length} writebacks=${writebacks.length}`,
  );
}
