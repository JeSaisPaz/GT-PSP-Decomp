//! `gtmod check`: manifest, API/permissions, data sandbox and C4-style table
//! patch conflict checks. Reads emitted patches when present, otherwise runs
//! the mod's build-time gtts:data entry in the sandbox.

use std::collections::BTreeMap;
use std::fs;
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicU64, Ordering};

use gtcore::Manifest;
use gtts_vm::cost::{CostCounts, CostModel};

use crate::budget::measure_mod;
use crate::data::{check_engines, run_data_entry};
use crate::json::{
    to_json, BudgetReport, CheckMod, CheckPatches, CheckResponse, Checks, Conflict, Diagnostic,
    PatchFile, E_API_INCOMPATIBLE, E_API_MANIFEST, E_BUDGET_OVER, E_BUDGET_VM,
    E_BUILD_ONLY_MODULE, E_DATA_ENTRY_MISSING, E_INTERNAL_INTRINSIC, E_MISSING_PERMISSION,
    E_MOD_NOT_FOUND, E_PATCH_CONFLICT, E_PATCH_FILE, E_REQUIRE_FORBIDDEN, E_SANDBOX_IMPORT,
    E_UNSAFE_REQUIRED, E_USAGE, W_RAW_HOOKS,
};
use crate::paths::{
    compile_script, load_api_manifest, module_imports, normalize_rel, repo_root, ApiManifest,
};

static TEMP_COUNTER: AtomicU64 = AtomicU64::new(1);

fn temp_root() -> PathBuf {
    let n = TEMP_COUNTER.fetch_add(1, Ordering::Relaxed);
    std::env::temp_dir().join(format!("gtmod-check-{}-{n}", std::process::id()))
}

fn table_target_path(format: &str, table: &str) -> Option<String> {
    match format {
        "gt.specdb.row.v1" => Some(if table.starts_with("specdb/") {
            table.to_string()
        } else {
            format!("specdb/GT_PSP_JP2817/{table}.dbt")
        }),
        "gt.strdb.v1" => Some(if table.starts_with("specdb/") {
            table.to_string()
        } else {
            format!("specdb/GT_PSP_JP2817/{table}.sdb")
        }),
        "gt.xmllist.v1" => Some(if table.starts_with("textdata/") {
            table.to_string()
        } else {
            format!("textdata/gt5m/{table}.xml")
        }),
        "gt.content.v1" => Some(format!("content/{table}")),
        _ => None,
    }
}

fn source_scan_internal_intrinsics(
    source: &str,
    script: &str,
    mod_id: &str,
    state: &mut State,
) {
    let bytes = source.as_bytes();
    let mut i = 0usize;
    let mut line = 1u32;
    let mut col = 1u32;
    let mut seen = std::collections::BTreeSet::new();
    while i < bytes.len() {
        let b = bytes[i];
        if b == b'\n' {
            i += 1;
            line += 1;
            col = 1;
            continue;
        }
        // Line comment.
        if b == b'/' && i + 1 < bytes.len() && bytes[i + 1] == b'/' {
            while i < bytes.len() && bytes[i] != b'\n' {
                i += 1;
                col += 1;
            }
            continue;
        }
        // Block comment.
        if b == b'/' && i + 1 < bytes.len() && bytes[i + 1] == b'*' {
            i += 2;
            col += 2;
            while i + 1 < bytes.len() && !(bytes[i] == b'*' && bytes[i + 1] == b'/') {
                if bytes[i] == b'\n' {
                    line += 1;
                    col = 1;
                } else {
                    col += 1;
                }
                i += 1;
            }
            if i + 1 < bytes.len() {
                i += 2;
                col += 2;
            }
            continue;
        }
        // String literals / template literals.
        if b == b'"' || b == b'\'' || b == b'`' {
            let quote = b;
            i += 1;
            col += 1;
            while i < bytes.len() {
                if bytes[i] == b'\\' && i + 1 < bytes.len() {
                    i += 2;
                    col += 2;
                    continue;
                }
                if bytes[i] == quote {
                    i += 1;
                    col += 1;
                    break;
                }
                if bytes[i] == b'\n' {
                    // Unterminated single-line string: stop at newline.
                    if quote != b'`' {
                        break;
                    }
                    line += 1;
                    col = 1;
                } else {
                    col += 1;
                }
                i += 1;
            }
            continue;
        }
        if b.is_ascii_alphabetic() || b == b'_' || b == b'$' {
            let start = i;
            let start_col = col;
            while i < bytes.len()
                && (bytes[i].is_ascii_alphanumeric() || bytes[i] == b'_' || bytes[i] == b'$')
            {
                i += 1;
                col += 1;
            }
            let ident = &source[start..i];
            if ident.starts_with("__") && seen.insert(ident.to_string()) {
                state.add(
                    Cat::Sandbox,
                    Diagnostic::simple(
                        E_INTERNAL_INTRINSIC,
                        format!("internal compiler intrinsic '{ident}' is not allowed in mod scripts"),
                    )
                    .with_mod(mod_id.to_string())
                    .with_file(script.to_string(), Some(line), Some(start_col)),
                );
            }
            continue;
        }
        i += 1;
        col += 1;
    }
}

fn unsafe_native_requirement(native: &str) -> Option<(&'static str, &'static str)> {
    let rest = native.strip_prefix("gtts_unsafe_")?;
    if rest.starts_with("fs_") || rest == "fs" {
        Some(("fs", "gtts:unsafe/fs"))
    } else if rest.starts_with("json_") || rest == "json" {
        Some(("json", "gtts:unsafe/json"))
    } else if rest.starts_with("mem_") || rest == "mem" {
        Some(("mem", "gtts:unsafe/mem"))
    } else if rest.starts_with("net_") || rest == "net" {
        Some(("net", "gtts:unsafe/net"))
    } else {
        Some(("", "gtts:unsafe"))
    }
}

fn check_unsafe_native_use(
    native: &str,
    script: &str,
    manifest: &Manifest,
    state: &mut State,
    seen: &mut std::collections::BTreeSet<String>,
) {
    let Some((permission, module)) = unsafe_native_requirement(native) else { return };
    if !seen.insert(native.to_string()) {
        return;
    }
    if !manifest.effective_unsafe() {
        state.add(
            Cat::Permissions,
            Diagnostic::simple(
                E_UNSAFE_REQUIRED,
                format!("referencing unsafe native '{native}' ({module}) requires unsafe = true in mod.toml"),
            )
            .with_mod(manifest.id.clone())
            .with_file(script.to_string(), None, None),
        );
    }
    if !permission.is_empty() && !manifest.permissions.iter().any(|p| p == permission) {
        state.add(
            Cat::Permissions,
            Diagnostic::simple(
                E_MISSING_PERMISSION,
                format!("referencing unsafe native '{native}' ({module}) requires declared permission \"{permission}\""),
            )
            .with_mod(manifest.id.clone())
            .with_file(script.to_string(), None, None),
        );
    }
}

fn scan_bytecode_operand_strings(
    operands: &gtts_vm::Operands,
    mut on_string: impl FnMut(&str),
) {
    use gtts_vm::Operands;
    match operands {
        Operands::Symbol(s) | Operands::Named(s) => on_string(s),
        Operands::SymList(list) => {
            for s in list {
                on_string(s);
            }
        }
        Operands::NameBases { name, bases } => {
            on_string(name);
            for b in bases {
                on_string(b);
            }
        }
        Operands::Import { mods, name, extra } => {
            for m in mods {
                on_string(m);
            }
            on_string(name);
            on_string(extra);
        }
        Operands::SymsIdx { syms, .. } => {
            for s in syms {
                on_string(s);
            }
        }
        _ => {}
    }
}

fn scan_bytecode_walk(
    frame: &gtts_vm::FrameDef,
    script: &str,
    manifest: &Manifest,
    unsafe_seen: &mut std::collections::BTreeSet<String>,
    require_seen: &mut bool,
    state: &mut State,
) {
    for ins in &frame.instructions {
        if ins.op == gtts_vm::Opcode::Require && !*require_seen {
            *require_seen = true;
            state.add(
                Cat::Sandbox,
                Diagnostic::simple(
                    E_REQUIRE_FORBIDDEN,
                    "REQUIRE opcode is forbidden in mod scripts; use explicit gtts:* imports",
                )
                .with_mod(manifest.id.clone())
                .with_file(script.to_string(), Some(ins.line), None),
            );
        }
        let mut native_hits: Vec<String> = Vec::new();
        scan_bytecode_operand_strings(&ins.operands, |s| {
            if s.contains("gtts_unsafe_") {
                // Extract the native identifier substring from a bare string/symbol.
                let start = s.find("gtts_unsafe_").unwrap_or(0);
                let rest = &s[start..];
                let end = rest
                    .find(|c: char| !(c.is_ascii_alphanumeric() || c == '_'))
                    .unwrap_or(rest.len());
                native_hits.push(rest[..end].to_string());
            }
        });
        for native in native_hits {
            check_unsafe_native_use(&native, script, manifest, state, unsafe_seen);
        }
        if let Some(child) = &ins.child {
            scan_bytecode_walk(child, script, manifest, unsafe_seen, require_seen, state);
        }
    }
}

fn scan_bytecode_security(
    bytes: &[u8],
    script: &str,
    manifest: &Manifest,
    state: &mut State,
) {
    let module = match gtts_vm::decode_module(bytes) {
        Ok(m) => m,
        Err(_) => return, // compile/decode diagnostics are reported elsewhere
    };
    let mut unsafe_seen = std::collections::BTreeSet::new();
    let mut require_seen = false;
    scan_bytecode_walk(
        &module.root,
        script,
        manifest,
        &mut unsafe_seen,
        &mut require_seen,
        state,
    );
}

#[derive(Clone, Copy)]
enum Cat {
    Manifest,
    Api,
    Permissions,
    Sandbox,
    Patches,
    Pictures,
    Texts,
    Sounds,
    Workshop,
    Budget,
}

struct State {
    checks: Checks,
    diagnostics: Vec<Diagnostic>,
}

impl State {
    fn add(&mut self, cat: Cat, diag: Diagnostic) {
        match cat {
            Cat::Manifest => self.checks.manifest = false,
            Cat::Api => self.checks.api = false,
            Cat::Permissions => self.checks.permissions = false,
            Cat::Sandbox => self.checks.sandbox = false,
            Cat::Patches => self.checks.patches = false,
            Cat::Pictures => self.checks.pictures = false,
            Cat::Texts => self.checks.texts = false,
            Cat::Sounds => self.checks.sounds = false,
            Cat::Workshop => self.checks.workshop = false,
            Cat::Budget => self.checks.budget = Some(false),
        }
        self.diagnostics.push(diag);
    }
}

struct Loaded {
    label: String,
    dir: PathBuf,
    manifest: Manifest,
}

struct PatchRecord {
    mod_id: String,
    format: String,
    table: String,
    record: String,
}

fn expand_inputs(inputs: &[String], diags: &mut Vec<Diagnostic>) -> Vec<(String, PathBuf)> {
    let mut out = Vec::new();
    for input in inputs {
        let path = PathBuf::from(input);
        if path.join("mod.toml").is_file() {
            out.push((normalize_rel(Path::new(input)), path));
            continue;
        }
        if path.is_dir() {
            let mut found = false;
            let mut children: Vec<PathBuf> = match fs::read_dir(&path) {
                Ok(rd) => rd.filter_map(|e| e.ok().map(|e| e.path())).collect(),
                Err(_) => Vec::new(),
            };
            children.sort();
            for child in children {
                if child.is_dir() && child.join("mod.toml").is_file() {
                    found = true;
                    let name = child.file_name().and_then(|n| n.to_str()).unwrap_or_default();
                    let label = normalize_rel(&path.join(name));
                    out.push((label, child));
                }
            }
            if found {
                continue;
            }
        }
        diags.push(Diagnostic::simple(
            E_MOD_NOT_FOUND,
            format!("no mod.toml in '{input}' and no mod subdirectories found"),
        ));
    }
    out
}

fn records_from_groups(
    manifest: &Manifest,
    dir: &Path,
    groups: &[crate::json::PatchGroup],
    records: &mut Vec<PatchRecord>,
    state: &mut State,
) {
    for d in crate::pictures::check_cars(dir, manifest, groups) {
        state.add(Cat::Pictures, d.with_mod(manifest.id.clone()));
    }
    for group in groups {
        for op in &group.ops {
            let Some(record) = op.record_key() else {
                state.add(
                    Cat::Patches,
                    Diagnostic::simple(
                        E_PATCH_FILE,
                        format!("patch {} in table {} is missing a record key", op.op, group.table),
                    )
                    .with_mod(manifest.id.clone()),
                );
                continue;
            };
            // Another model and another engine for one car go together.
            let fields = op.fields.iter().flat_map(|fields| fields.keys()).filter(|name| ["model", "engine"].contains(&name.as_str()));
            let changed: Vec<String> = match group.table.as_str() {
                "model" => fields.map(|name| format!("{name} of {record}")).collect(),
                _ => vec![record.to_string()],
            };
            records.extend(changed.into_iter().map(|record| PatchRecord {
                mod_id: manifest.id.clone(),
                format: group.format.clone(),
                table: group.table.clone(),
                record,
            }));
        }
    }
}

pub fn run_check(args: &[String]) -> (String, i32) {
    let mut inputs: Vec<String> = Vec::new();
    let mut budget_us: Option<f64> = None;
    let mut i = 0;
    while i < args.len() {
        let arg = &args[i];
        if arg == "--json" {
            i += 1;
        } else if arg == "--mod" {
            if i + 1 >= args.len() {
                return usage_error("--mod requires a directory");
            }
            inputs.push(args[i + 1].clone());
            i += 2;
        } else if arg == "--budget-us" {
            if i + 1 >= args.len() {
                return usage_error("--budget-us requires a non-negative number");
            }
            let parsed = args[i + 1].parse::<f64>().ok().filter(|v| v.is_finite() && *v >= 0.0);
            match parsed {
                Some(v) => budget_us = Some(v),
                None => return usage_error("--budget-us requires a non-negative number"),
            }
            i += 2;
        } else if let Some(value) = arg.strip_prefix("--budget-us=") {
            let parsed = value.parse::<f64>().ok().filter(|v| v.is_finite() && *v >= 0.0);
            match parsed {
                Some(v) => budget_us = Some(v),
                None => return usage_error("--budget-us requires a non-negative number"),
            }
            i += 1;
        } else if arg.starts_with('-') {
            return usage_error(&format!("unknown option: {arg}"));
        } else {
            inputs.push(arg.clone());
            i += 1;
        }
    }
    if inputs.is_empty() {
        return usage_error("usage: gtmod check [dir]... [--mod <dir>] [--json]");
    }
    let mut state = State { checks: Checks::default(), diagnostics: Vec::new() };
    let cost_model: Option<CostModel> = if budget_us.is_some() {
        let path = repo_root().join("runtime/bench/cost_model.json");
        match CostModel::from_file(&path) {
            Ok(model) => Some(model),
            Err(message) => {
                state.add(
                    Cat::Budget,
                    Diagnostic::simple(E_BUDGET_VM, format!("cost model: {message}")),
                );
                None
            }
        }
    } else {
        None
    };
    let dirs = expand_inputs(&inputs, &mut state.diagnostics);
    if !state.diagnostics.is_empty() && dirs.is_empty() {
        state.checks.manifest = false;
    }

    let mut loaded: Vec<Loaded> = Vec::new();
    for (label, dir) in dirs {
        match Manifest::load(&dir) {
            Ok(manifest) => loaded.push(Loaded { label, dir, manifest }),
            Err(e) => state.add(
                Cat::Manifest,
                Diagnostic {
                    code: e.code,
                    message: e.message,
                    mod_id: e.mod_id,
                    file: None,
                    line: None,
                    col: None,
                    key: None,
                },
            ),
        }
    }

    let api: Option<ApiManifest> = match load_api_manifest() {
        Ok(a) => Some(a),
        Err(d) => {
            state.add(Cat::Api, d);
            None
        }
    };

    // Manifest/dependency/conflict/script-patch resolution through gtcore.
    let mut api_failed: std::collections::BTreeSet<String> = std::collections::BTreeSet::new();
    if !loaded.is_empty() {
        let manifests: Vec<Manifest> = loaded.iter().map(|l| l.manifest.clone()).collect();
        if let Err(e) = gtcore::resolve(&manifests, &[], "") {
            let cat = match e.code.as_str() {
                gtcore::E_API_INCOMPATIBLE => Cat::Api,
                _ => Cat::Manifest,
            };
            if e.code == gtcore::E_API_INCOMPATIBLE {
                if let Some(id) = &e.mod_id {
                    api_failed.insert(id.clone());
                }
            }
            state.add(
                cat,
                Diagnostic {
                    code: e.code,
                    message: e.message,
                    mod_id: e.mod_id,
                    file: None,
                    line: None,
                    col: None,
                    key: None,
                },
            );
        }
    }

    // API range against the generated GTTS API manifest (skip mods already
    // reported by gtcore::resolve against the same host API version).
    if let Some(api_manifest) = &api {
        if let Ok(api_version) = semver::Version::parse(&api_manifest.api_version) {
            for l in &loaded {
                if api_failed.contains(&l.manifest.id) {
                    continue;
                }
                let ok = semver::VersionReq::parse(&l.manifest.api)
                    .map(|req| req.matches(&api_version))
                    .unwrap_or(false);
                if !ok {
                    state.add(
                        Cat::Api,
                        Diagnostic::simple(
                            E_API_INCOMPATIBLE,
                            format!(
                                "mod '{}' requires api '{}', GTTS API is {}",
                                l.manifest.id, l.manifest.api, api_manifest.api_version
                            ),
                        )
                        .with_mod(l.manifest.id.clone()),
                    );
                }
            }
        }
    }

    let temp = temp_root();
    let mut records: Vec<PatchRecord> = Vec::new();
    let mut mods_out: Vec<CheckMod> = Vec::new();
    let mut whole_files: Vec<(String, String)> = Vec::new();
    let mut budget_scripts: Vec<(String, Vec<(String, Vec<u8>)>)> = Vec::new();

    for (idx, l) in loaded.iter().enumerate() {
        for d in crate::pictures::check(&l.dir) {
            state.add(Cat::Pictures, d.with_mod(l.manifest.id.clone()));
        }
        for d in crate::texts::check(&l.dir) {
            state.add(Cat::Texts, d.with_mod(l.manifest.id.clone()));
        }
        for d in crate::sounds::check(&l.dir) {
            state.add(Cat::Sounds, d.with_mod(l.manifest.id.clone()));
        }
        let vol_dir = l.dir.join("GT.VOL");
        if vol_dir.is_dir() {
            for path in gtcore::resolver::volume_files(&vol_dir) {
                whole_files.push((l.manifest.id.clone(), path));
            }
        }
        mods_out.push(CheckMod {
            id: l.manifest.id.clone(),
            version: l.manifest.version.clone(),
            path: l.label.clone(),
            scripts: l.manifest.scripts.len(),
            data_entry: l.manifest.data_entry.clone(),
        });
        let mut scripts = l.manifest.scripts.clone();
        if let Some(entry) = &l.manifest.data_entry {
            if !scripts.iter().any(|s| s == entry) {
                scripts.push(entry.clone());
            }
        }
        scripts.sort();
        scripts.dedup();
        let mut data_bytes: Option<Vec<u8>> = None;
        let mut compiled_for_budget: Vec<(String, Vec<u8>)> = Vec::new();
        for script in &scripts {
            let is_data_entry = l.manifest.data_entry.as_deref() == Some(script.as_str());
            let script_path = l.dir.join(script);
            if is_data_entry && !script_path.is_file() {
                state.add(
                    Cat::Sandbox,
                    Diagnostic::simple(
                        E_DATA_ENTRY_MISSING,
                        format!("data entry not found: {script}"),
                    )
                    .with_mod(l.manifest.id.clone()),
                );
                continue;
            }
            let out = temp.join(format!("{idx}")).join(format!(
                "{}.adc",
                script.strip_suffix(".ts").unwrap_or(script.as_str())
            ));
            if let Ok(source) = fs::read_to_string(l.dir.join(script)) {
                source_scan_internal_intrinsics(&source, script, &l.manifest.id, &mut state);
            }
            match compile_script(&l.dir, &l.manifest.id, script, &out, &l.manifest.permissions, l.manifest.effective_unsafe(), api.as_ref(), None) {
                Ok(bytes) => {
                    let imports = module_imports(&bytes).unwrap_or_default();
                    for (module, name) in &imports {
                        if module.is_empty() || module == "nil" {
                            continue;
                        }
                        if is_data_entry {
                            if module != "gtts:data" {
                                state.add(
                                    Cat::Sandbox,
                                    Diagnostic::simple(
                                        E_SANDBOX_IMPORT,
                                        format!("data entry may only use gtts:data; imported {module}/{name}"),
                                    )
                                    .with_mod(l.manifest.id.clone())
                                    .with_file(script.clone(), None, None),
                                );
                            }
                        } else if module == "gtts:data" {
                            state.add(
                                Cat::Sandbox,
                                Diagnostic::simple(
                                    E_BUILD_ONLY_MODULE,
                                    format!("{script} imports build-only gtts:data; use it only from data_entry"),
                                )
                                .with_mod(l.manifest.id.clone())
                                .with_file(script.clone(), None, None),
                            );
                        }
                        if let Some(api_manifest) = &api {
                            if let Some(api_mod) = api_manifest.module(module) {
                                if module != "gtts:data" {
                                    if api_mod.is_unsafe && !l.manifest.effective_unsafe() {
                                        state.add(
                                            Cat::Permissions,
                                            Diagnostic::simple(
                                                E_UNSAFE_REQUIRED,
                                                format!("importing {module} requires unsafe = true in mod.toml"),
                                            )
                                            .with_mod(l.manifest.id.clone())
                                            .with_file(script.clone(), None, None),
                                        );
                                    }
                                    for perm in &api_mod.permissions {
                                        if !l.manifest.permissions.contains(perm) {
                                            state.add(
                                                Cat::Permissions,
                                                Diagnostic::simple(
                                                    E_MISSING_PERMISSION,
                                                    format!("importing {module} requires declared permission \"{perm}\""),
                                                )
                                                .with_mod(l.manifest.id.clone())
                                                .with_file(script.clone(), None, None),
                                            );
                                        }
                                    }
                                }
                            }
                        }
                    }
                    // V11 security: reject REQUIRE/raw unsafe native references
                    // in emitted mod bytecode (source intrinsics scanned above).
                    scan_bytecode_security(&bytes, script, &l.manifest, &mut state);
                    if is_data_entry {
                        data_bytes = Some(bytes);
                    } else {
                        if budget_us.is_some() {
                            compiled_for_budget.push((script.clone(), bytes));
                        }
                    }
                }
                Err(diags) => {
                    for d in diags {
                        let cat = match d.code.as_str() {
                            E_MISSING_PERMISSION => Cat::Permissions,
                            _ => Cat::Api,
                        };
                        state.add(cat, d);
                    }
                }
            }
        }

        if budget_us.is_some() {
            budget_scripts.push((l.manifest.id.clone(), compiled_for_budget));
        }

        // Emitted patches when built and no livery is newer, otherwise execute the data entry in the sandbox.
        let patch_file = l.dir.join("build/patches/patches.json");
        if patch_file.is_file() && !newer_livery(&l.dir, &l.manifest) {
            match fs::read_to_string(&patch_file)
                .map_err(|e| format!("cannot read {}: {e}", normalize_rel(&patch_file)))
                .and_then(|text| {
                    serde_json::from_str::<PatchFile>(&text)
                        .map_err(|e| format!("invalid patch JSON: {e}"))
                }) {
                Ok(pf) => {
                    if pf.format != "gt.patches.v1" || pf.r#mod != l.manifest.id {
                        state.add(
                            Cat::Patches,
                            Diagnostic::simple(
                                E_PATCH_FILE,
                                format!(
                                    "patch file header mismatch: format='{}' mod='{}' (expected mod '{}')",
                                    pf.format, pf.r#mod, l.manifest.id
                                ),
                            )
                            .with_mod(l.manifest.id.clone()),
                        );
                    } else {
                        records_from_groups(&l.manifest, &l.dir, &pf.patches, &mut records, &mut state);
                    }
                }
                Err(msg) => state.add(
                    Cat::Patches,
                    Diagnostic::simple(E_PATCH_FILE, msg).with_mod(l.manifest.id.clone()),
                ),
            }
        } else if !l.manifest.patches.is_empty() {
            // Declared table patch files (patches/**/*.json, A4/C1-C3).
            for rel in &l.manifest.patches {
                let path = l.dir.join(rel);
                let text = match fs::read_to_string(&path) {
                    Ok(t) => t,
                    Err(e) => {
                        state.add(
                            Cat::Patches,
                            Diagnostic::simple(
                                E_PATCH_FILE,
                                format!("cannot read {}: {e}", normalize_rel(&path)),
                            )
                            .with_mod(l.manifest.id.clone()),
                        );
                        continue;
                    }
                };
                let value: serde_json::Value = match serde_json::from_str(&text) {
                    Ok(v) => v,
                    Err(e) => {
                        state.add(
                            Cat::Patches,
                            Diagnostic::simple(E_PATCH_FILE, format!("invalid patch JSON in {rel}: {e}"))
                                .with_mod(l.manifest.id.clone()),
                        );
                        continue;
                    }
                };
                let is_grouped = value.get("format").and_then(|v| v.as_str()) == Some("gt.patches.v1");
                if is_grouped {
                    match serde_json::from_value::<PatchFile>(value) {
                        Ok(pf) => {
                            if pf.r#mod != l.manifest.id {
                                state.add(
                                    Cat::Patches,
                                    Diagnostic::simple(
                                        E_PATCH_FILE,
                                        format!(
                                            "patch file header mismatch: mod='{}' (expected mod '{}')",
                                            pf.r#mod, l.manifest.id
                                        ),
                                    )
                                    .with_mod(l.manifest.id.clone()),
                                );
                            } else {
                                records_from_groups(&l.manifest, &l.dir, &pf.patches, &mut records, &mut state);
                            }
                        }
                        Err(e) => state.add(
                            Cat::Patches,
                            Diagnostic::simple(
                                E_PATCH_FILE,
                                format!("invalid patch file {rel}: {e}"),
                            )
                            .with_mod(l.manifest.id.clone()),
                        ),
                    }
                } else {
                    match serde_json::from_value::<crate::json::PatchGroup>(value) {
                        Ok(group) => {
                            records_from_groups(&l.manifest, &l.dir, &[group], &mut records, &mut state);
                        }
                        Err(e) => state.add(
                            Cat::Patches,
                            Diagnostic::simple(
                                E_PATCH_FILE,
                                format!("invalid patch file {rel}: {e}"),
                            )
                            .with_mod(l.manifest.id.clone()),
                        ),
                    }
                }
            }
        } else if let Some(entry) = &l.manifest.data_entry {
            if let Some(bytes) = data_bytes.as_ref() {
                match run_data_entry(entry, bytes) {
                    Ok(groups) => {
                        for d in check_engines(&l.dir, entry, &groups) {
                            state.add(Cat::Patches, d.with_mod(l.manifest.id.clone()));
                        }
                        records_from_groups(&l.manifest, &l.dir, &groups, &mut records, &mut state);
                    }
                    Err(diags) => {
                        for d in diags {
                            state.add(Cat::Sandbox, d.with_mod(l.manifest.id.clone()));
                        }
                    }
                }
            }
        }
    }
    let _ = fs::remove_dir_all(&temp);

    // C4-style record-level conflict detection across all collected patch ops.
    let mut by_key: BTreeMap<(String, String, String), Vec<String>> = BTreeMap::new();
    for rec in &records {
        by_key
            .entry((rec.format.clone(), rec.table.clone(), rec.record.clone()))
            .or_default()
            .push(rec.mod_id.clone());
    }
    let mut conflicts: Vec<Conflict> = Vec::new();
    for ((format, table, record), mods) in &by_key {
        if mods.len() <= 1 {
            continue;
        }
        // As the launcher and the game have it: many mods may add cars of one brand and sell them at its dealer.
        if format == "gt.content.v1" && table != "car" {
            if table == "maker" && mods.iter().any(|m| m != &mods[0]) {
                eprintln!(
                    "warning: '{}' and others define the brand '{record}': the first of them in the preset's order gives \
                     its name, country and logo",
                    mods[0]
                );
            }
            if table == "model" && mods.iter().any(|m| m != &mods[0]) {
                eprintln!("warning: '{}' and others change the {record}: the last of them in the preset's order wins", mods[0]);
            }
            continue;
        }
        let first = mods[0].clone();
        let other = mods.iter().find(|m| *m != &first).cloned();
        let key = format!("{format}:{table}:{record}");
        let message = match &other {
            Some(other_mod) => {
                format!("table patch conflict on {key} between '{first}' and '{other_mod}'")
            }
            None => format!("intra-mod table patch conflict on {key} in '{first}'"),
        };
        conflicts.push(Conflict {
            code: E_PATCH_CONFLICT.to_string(),
            key: key.clone(),
            mod_id: first.clone(),
            other_mod: other.clone(),
            format: format.clone(),
            table: table.clone(),
            record: record.clone(),
        });
        state.add(
            Cat::Patches,
            Diagnostic::simple(E_PATCH_CONFLICT, message)
                .with_mod(first)
                .with_key(key),
        );
    }

    // Whole-file table override (mod/GT.VOL/<path>) vs another mod's record patch.
    whole_files.sort();
    for (override_mod, path) in &whole_files {
        let Some(target) = records
            .iter()
            .find(|r| r.mod_id != *override_mod
                && table_target_path(&r.format, &r.table).as_deref() == Some(path.as_str()))
        else {
            continue;
        };
        let key = format!("vfs:{path}");
        if conflicts.iter().any(|c| c.key == key) {
            continue;
        }
        let message = format!(
            "whole-file override of table '{path}' by '{override_mod}' conflicts with record patch from '{}'",
            target.mod_id
        );
        conflicts.push(Conflict {
            code: E_PATCH_CONFLICT.to_string(),
            key: key.clone(),
            mod_id: override_mod.clone(),
            other_mod: Some(target.mod_id.clone()),
            format: "vfs".to_string(),
            table: path.clone(),
            record: "whole-file".to_string(),
        });
        state.add(
            Cat::Patches,
            Diagnostic::simple(E_PATCH_CONFLICT, message)
                .with_mod(override_mod.clone())
                .with_key(key),
        );
    }

    let mut budget_report: Option<BudgetReport> = None;
    if let (Some(model), Some(budget)) = (cost_model.as_ref(), budget_us) {
        let mut handlers = Vec::new();
        let mut total = CostCounts::default();
        for (mod_id, scripts) in &budget_scripts {
            let res = measure_mod(mod_id, scripts, model, Some(budget));
            for (rel, message) in res.errors {
                state.add(
                    Cat::Budget,
                    Diagnostic::simple(
                        E_BUDGET_VM,
                        format!("budget VM error in {rel}: {message}"),
                    )
                    .with_mod(mod_id.clone()),
                );
            }
            total.instructions = total.instructions.saturating_add(res.total.instructions);
            total.steps = total.steps.saturating_add(res.total.steps);
            total.native_calls = total.native_calls.saturating_add(res.total.native_calls);
            total.allocations = total.allocations.saturating_add(res.total.allocations);
            total.calls = total.calls.saturating_add(res.total.calls);
            total.binary_ops = total.binary_ops.saturating_add(res.total.binary_ops);
            total.attr_ops = total.attr_ops.saturating_add(res.total.attr_ops);
            total.string_bytes = total.string_bytes.saturating_add(res.total.string_bytes);
            handlers.extend(res.handlers);
        }
        let estimate = model.estimate_with_budget(&total, Some(budget));
        let over = estimate.over_budget.unwrap_or(false);
        if over {
            let mut offenders: Vec<&crate::json::BudgetHandler> =
                handlers.iter().filter(|h| h.estimated_us > budget).collect();
            if offenders.is_empty() {
                if let Some(max) = handlers.iter().max_by(|a, b| {
                    a.estimated_us
                        .partial_cmp(&b.estimated_us)
                        .unwrap_or(std::cmp::Ordering::Equal)
                }) {
                    offenders.push(max);
                }
            }
            let detail = if offenders.is_empty() {
                "no handlers".to_string()
            } else {
                offenders
                    .iter()
                    .map(|h| {
                        format!(
                            "mod '{}' handler '{}' ({:.3}us > budget {:.3}us)",
                            h.mod_id, h.handler, h.estimated_us, budget
                        )
                    })
                    .collect::<Vec<_>>()
                    .join(", ")
            };
            let message = format!(
                "frame budget exceeded: aggregate estimated {:.3}us > budget {:.3}us; offending {}",
                estimate.script_us, budget, detail
            );
            let first = offenders.first().copied();
            let diag = match first {
                Some(h) => {
                    Diagnostic::simple(E_BUDGET_OVER, message)
                        .with_mod(h.mod_id.clone())
                        .with_file(h.script.clone(), None, None)
                }
                None => Diagnostic::simple(E_BUDGET_OVER, message),
            };
            state.add(Cat::Budget, diag);
        } else if state.checks.budget.is_none() {
            state.checks.budget = Some(true);
        }
        budget_report = Some(BudgetReport {
            budget_us: budget,
            estimated_us: estimate.script_us,
            over_budget: over,
            native_body_included: false,
            model_version: model.model_version.clone(),
            note: estimate.note.to_string(),
            handlers,
        });
    }

    let mut warnings: Vec<Diagnostic> = Vec::new();
    for l in loaded.iter().filter(|l| !l.manifest.raw_hooks.is_empty()) {
        let message = "raw_hooks do nothing: GT Beyond runs no code of a mod in place of the game's. The numbers and formulas the game drives \
                       with are changed by gtts:physics (setPhysics, setTyreForces)";
        warnings.push(Diagnostic::simple(W_RAW_HOOKS, message).with_mod(l.manifest.id.clone()).with_file("mod.toml", None, None));
    }
    // With all else in order: what the Workshop's server would refuse.
    if state.diagnostics.is_empty() {
        for l in &loaded {
            let (refused, noted) = workshop_check(&l.dir, &l.manifest);
            warnings.extend(noted.into_iter().map(|d| d.with_mod(l.manifest.id.clone())));
            for d in refused {
                state.add(Cat::Workshop, d.with_mod(l.manifest.id.clone()));
            }
        }
    }

    let ok = state.diagnostics.is_empty();
    let response = CheckResponse {
        ok,
        command: "check".to_string(),
        mods: mods_out,
        checks: state.checks,
        patches: CheckPatches { count: records.len(), conflicts },
        budget: budget_report,
        diagnostics: state.diagnostics,
        warnings,
    };
    (to_json(&response), if ok { 0 } else { 1 })
}

/// Whether a livery is new, changed or gone since the last build. The next one makes its car anew: no reason to refuse the mod.
fn newer_livery(dir: &Path, manifest: &gtcore::Manifest) -> bool {
    matches!(gtcore::package::changed_since_build(dir, manifest), Ok(Some(file)) if file.starts_with(gtcore::livery::FOLDER))
}

/// What the server's own scan refuses and what it only notes, of the package `pack` would write, or of the folder of a mod that is not built yet.
fn workshop_check(dir: &Path, manifest: &gtcore::Manifest) -> (Vec<Diagnostic>, Vec<Diagnostic>) {
    let newer_livery = newer_livery(dir, manifest);
    let report = if dir.join("build/adc").is_dir() && !newer_livery {
        let name = temp_root().with_extension("gtmod");
        let package = gtcore::package::scratch(dir, &name.file_name().expect("a name").to_string_lossy());
        let report = gtcore::package::pack_dir(dir, &package).and_then(|_| gtcore::scan::scan_package(&package));
        let _ = fs::remove_file(&package);
        report
    } else {
        gtcore::scan::scan_mod_dir(dir)
    };
    let told = |found: Vec<gtcore::scan::ScanViolation>| {
        found.into_iter().map(|v| Diagnostic::simple(&v.code, v.message).with_file(v.path, None, None)).collect()
    };
    match report {
        Ok(mut report) => {
            report.violations.retain(|v| v.code != gtcore::scan::E_SCAN_UNBUILT && !(newer_livery && v.path.starts_with(gtcore::livery::MADE)));
            (told(report.violations), told(report.warnings))
        }
        Err(e) => (vec![Diagnostic::simple(&e.code, e.message)], Vec::new()),
    }
}

fn usage_error(message: &str) -> (String, i32) {
    let response = CheckResponse {
        ok: false,
        command: "check".to_string(),
        mods: Vec::new(),
        checks: Checks::default(),
        patches: CheckPatches { count: 0, conflicts: Vec::new() },
        budget: None,
        diagnostics: vec![Diagnostic::simple(E_USAGE, message)],
        warnings: Vec::new(),
    };
    (to_json(&response), 2)
}

// Reference E_API_MANIFEST for callers inspecting diagnostic codes.
pub const _API_MANIFEST_CODE: &str = E_API_MANIFEST;
