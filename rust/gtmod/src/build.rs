//! `gtmod build`: compile scripts, execute the declared gtts:data entry in the
//! gtts-vm sandbox, and write table patches into the package build dir.

use std::collections::BTreeMap;
use std::fs;
use std::path::Path;

use gtcore::Manifest;

use crate::data::{check_engines, run_data_entry};
use crate::json::{
    to_json, Artifacts, BuildData, BuildMod, BuildResponse, Diagnostic, PatchFile, PatchGroup,
    E_BUILD_ONLY_MODULE, E_COMPILE, E_SANDBOX_IMPORT, E_UNSAFE_REQUIRED, E_USAGE,
};
use crate::paths::{compile_with_parts, load_api_manifest, module_imports, normalize_rel};

pub fn run_build(args: &[String]) -> (String, i32) {
    let mut positional = Vec::new();
    for arg in args {
        if arg == "--json" {
            continue;
        }
        if arg.starts_with('-') {
            return (
                to_json(&BuildResponse {
                    ok: false,
                    command: "build".to_string(),
                    mod_info: None,
                    artifacts: Artifacts { scripts: Vec::new(), patches: None },
                    data: BuildData { entry: None, patches: Vec::new(), patch_count: 0 },
                    diagnostics: vec![Diagnostic::simple(E_USAGE, format!("unknown option: {arg}"))],
                }),
                2,
            );
        }
        positional.push(arg.clone());
    }
    if positional.len() > 1 {
        return (
            to_json(&BuildResponse {
                ok: false,
                command: "build".to_string(),
                mod_info: None,
                artifacts: Artifacts { scripts: Vec::new(), patches: None },
                data: BuildData { entry: None, patches: Vec::new(), patch_count: 0 },
                diagnostics: vec![Diagnostic::simple(E_USAGE, "usage: gtmod build [dir] [--json]")],
            }),
            2,
        );
    }
    let dir_arg = positional.first().cloned().unwrap_or_else(|| ".".to_string());
    let mod_root = Path::new(&dir_arg).to_path_buf();

    let manifest = match Manifest::load(&mod_root) {
        Ok(m) => m,
        Err(e) => {
            return (
                to_json(&BuildResponse {
                    ok: false,
                    command: "build".to_string(),
                    mod_info: None,
                    artifacts: Artifacts { scripts: Vec::new(), patches: None },
                    data: BuildData { entry: None, patches: Vec::new(), patch_count: 0 },
                    diagnostics: vec![Diagnostic {
                        code: e.code,
                        message: e.message,
                        mod_id: e.mod_id,
                        file: None,
                        line: None,
                        col: None,
                        key: None,
                    }],
                }),
                1,
            );
        }
    };

    let response_fail = |mod_info: Option<BuildMod>, artifacts: Artifacts, data: BuildData, diagnostics: Vec<Diagnostic>| {
        (
            to_json(&BuildResponse {
                ok: false,
                command: "build".to_string(),
                mod_info,
                artifacts,
                data,
                diagnostics,
            }),
            1,
        )
    };
    let mut mod_info = BuildMod { id: manifest.id.clone(), version: manifest.version.clone(), areas: Vec::new() };
    let mut artifacts = Artifacts { scripts: Vec::new(), patches: None };
    let mut data = BuildData { entry: manifest.data_entry.clone(), patches: Vec::new(), patch_count: 0 };
    let api = match load_api_manifest() {
        Ok(a) => a,
        Err(d) => return response_fail(Some(mod_info), artifacts, data, vec![d.with_mod(manifest.id.clone())]),
    };

    // Scripts plus the declared data entry, sorted for deterministic artifacts.
    let mut scripts = manifest.scripts.clone();
    if let Some(entry) = &manifest.data_entry {
        if !scripts.iter().any(|s| s == entry) {
            scripts.push(entry.clone());
        }
    }
    scripts.sort();
    scripts.dedup();

    // Clear previous build artifacts owned by gtmod.
    for sub in ["build/adc", "build/patches"] {
        let p = mod_root.join(sub);
        if p.exists() {
            let _ = fs::remove_dir_all(&p);
        }
    }

    let mut diagnostics: Vec<Diagnostic> = Vec::new();
    let mut compiled: BTreeMap<String, Vec<u8>> = BTreeMap::new();
    let mut imported: Vec<String> = Vec::new();
    for script in &scripts {
        let out_rel = gtcore::package::built_path(script);
        let out = mod_root.join(&out_rel);
        match compile_with_parts(&mod_root, &manifest.id, script, &out, &manifest.permissions, manifest.effective_unsafe(), Some(&api), None) {
            Ok((bytes, parts)) => {
                imported.extend(parts);
                artifacts.scripts.push(out_rel);
                compiled.insert(script.clone(), bytes);
            }
            Err(diags) => diagnostics.extend(diags),
        }
    }
    artifacts.scripts.sort();
    if diagnostics.is_empty() {
        for file in gtcore::manifest::script_parts(&mod_root, &manifest).unwrap_or_default() {
            if !imported.contains(&file) {
                eprintln!("{file}: warning: it has no main() and no script imports it, so the game does not run it");
            }
        }
    }

    // Static import-path checks on compiled bytecode.
    let data_entry = manifest.data_entry.clone();
    for (script, bytes) in &compiled {
        let imports = match module_imports(bytes) {
            Ok(i) => i,
            Err(_) => continue,
        };
        let is_data_entry = data_entry.as_deref() == Some(script.as_str());
        for (module, name) in imports {
            if module.is_empty() || module == "nil" {
                continue;
            }
            if is_data_entry {
                if module != "gtts:data" {
                    diagnostics.push(
                        Diagnostic::simple(
                            E_SANDBOX_IMPORT,
                            format!("data entry may only use gtts:data; imported {module}/{name}"),
                        )
                        .with_mod(manifest.id.clone())
                        .with_file(script.clone(), None, None),
                    );
                }
            } else if module == "gtts:data" {
                diagnostics.push(
                    Diagnostic::simple(
                        E_BUILD_ONLY_MODULE,
                        format!("{script} imports build-only gtts:data; use it only from data_entry"),
                    )
                    .with_mod(manifest.id.clone())
                    .with_file(script.clone(), None, None),
                );
            } else if let Some(api_mod) = api.module(&module) {
                if api_mod.is_unsafe && !manifest.effective_unsafe() {
                    diagnostics.push(
                        Diagnostic::simple(
                            E_UNSAFE_REQUIRED,
                            format!("importing {module} requires unsafe = true in mod.toml"),
                        )
                        .with_mod(manifest.id.clone())
                        .with_file(script.clone(), None, None),
                    );
                }
            }
        }
    }

    diagnostics.extend(crate::pictures::build(&mod_root).into_iter().map(|d| d.with_mod(manifest.id.clone())));
    diagnostics.extend(crate::texts::check(&mod_root).into_iter().map(|d| d.with_mod(manifest.id.clone())));
    diagnostics.extend(crate::sounds::check(&mod_root).into_iter().map(|d| d.with_mod(manifest.id.clone())));

    if !diagnostics.is_empty() {
        return response_fail(Some(mod_info), artifacts, data, diagnostics);
    }

    if let Some(entry) = &data_entry {
        let Some(bytes) = compiled.get(entry) else {
            return response_fail(
                Some(mod_info),
                artifacts,
                data,
                vec![Diagnostic::simple(
                    E_COMPILE,
                    format!("data entry {entry} was not compiled"),
                )
                .with_mod(manifest.id.clone())],
            );
        };
        let patches: Vec<PatchGroup> = match run_data_entry(entry, bytes) {
            Ok(p) => p,
            Err(diags) => {
                let diags = diags
                    .into_iter()
                    .map(|d| d.with_mod(manifest.id.clone()))
                    .collect();
                return response_fail(Some(mod_info), artifacts, data, diags);
            }
        };
        let mut faults = check_engines(&mod_root, entry, &patches);
        faults.extend(crate::pictures::check_cars(&mod_root, &patches));
        if !faults.is_empty() {
            let faults = faults.into_iter().map(|d| d.with_mod(manifest.id.clone())).collect();
            return response_fail(Some(mod_info), artifacts, data, faults);
        }
        if !patches.is_empty() {
            let patch_file = PatchFile {
                format: "gt.patches.v1".to_string(),
                r#mod: manifest.id.clone(),
                patches: patches.clone(),
            };
            let path = mod_root.join("build/patches/patches.json");
            if let Some(parent) = path.parent() {
                if let Err(e) = fs::create_dir_all(parent) {
                    return response_fail(
                        Some(mod_info),
                        artifacts,
                        data,
                        vec![Diagnostic::simple(
                            crate::json::E_COMPILER,
                            format!("cannot create patch directory: {e}"),
                        )
                        .with_mod(manifest.id.clone())],
                    );
                }
            }
            let mut text = serde_json::to_string_pretty(&patch_file).expect("patch file serializes");
            text.push('\n');
            if let Err(e) = fs::write(&path, text) {
                return response_fail(
                    Some(mod_info),
                    artifacts,
                    data,
                    vec![Diagnostic::simple(
                        crate::json::E_COMPILER,
                        format!("cannot write {}: {e}", normalize_rel(&path)),
                    )
                    .with_mod(manifest.id.clone())],
                );
            }
            artifacts.patches = Some("build/patches/patches.json".to_string());
        }
        data.patch_count = patches.iter().map(|g| g.ops.len()).sum();
        data.patches = patches;
    }

    // `pack` refuses what was changed after this.
    if let Err(e) = gtcore::package::note_built_from(&mod_root, &manifest) {
        let failed = Diagnostic::simple(&e.code, e.message).with_mod(manifest.id.clone());
        return response_fail(Some(mod_info), artifacts, data, vec![failed]);
    }
    mod_info.areas = gtcore::areas::of_dir(&mod_root);
    (
        to_json(&BuildResponse {
            ok: true,
            command: "build".to_string(),
            mod_info: Some(mod_info),
            artifacts,
            data,
            diagnostics: Vec::new(),
        }),
        0,
    )
}
