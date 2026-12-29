use std::fs;
use std::path::PathBuf;

use gtcore::{
    E_API_INCOMPATIBLE, E_CONFLICT, E_DEP_MISSING, E_GAME_MISMATCH, E_ORDER_CYCLE,
    E_PATCH_CONFLICT, E_PATCH_OVERLAP, GAME_ID, Manifest, resolve,
};

fn crate_dir() -> PathBuf {
    PathBuf::from(env!("CARGO_MANIFEST_DIR"))
}

fn fixture_root() -> PathBuf {
    crate_dir().join("tests/fixtures/mods")
}

fn load_fixture(rel: &str) -> Manifest {
    let abs = fixture_root().join(rel);
    let manifest = Manifest::load(&abs).unwrap_or_else(|e| panic!("{rel}: {e}"));
    manifest.with_root_label(format!("tests/fixtures/mods/{rel}"))
}

fn load_group(kind: &str) -> Vec<Manifest> {
    let mut entries: Vec<PathBuf> = fs::read_dir(fixture_root().join(kind))
        .unwrap()
        .map(|e| e.unwrap().path())
        .filter(|p| p.is_dir())
        .collect();
    entries.sort();
    entries
        .into_iter()
        .map(|path| {
            let name = path.file_name().unwrap().to_string_lossy();
            load_fixture(&format!("{kind}/{name}"))
        })
        .collect()
}

fn fixtures_of(kind: &str) -> Vec<Manifest> {
    match kind {
        "missing_dep" | "bad_api" | "raw_hook_unsafe" => vec![load_fixture(kind)],
        "valid" | "cycle" | "conflict" | "overlap" | "overlap_module_inner"
        | "table_patch_disjoint" | "table_patch_overlap" | "table_patch_whole_file" => {
            load_group(kind)
        }
        other => panic!("unknown fixture group {other}"),
    }
}

fn many_mod_toml() -> Vec<PathBuf> {
    let mut out = Vec::new();
    let mut stack = vec![fixture_root()];
    while let Some(dir) = stack.pop() {
        for entry in fs::read_dir(&dir).unwrap() {
            let path = entry.unwrap().path();
            if path.is_dir() {
                stack.push(path);
            } else if path.file_name().and_then(|n| n.to_str()) == Some("mod.toml") {
                out.push(path);
            }
        }
    }
    out.sort();
    out
}

#[test]
fn schema_validates_all_fixture_manifests() {
    let schema_path = crate_dir().join("../../schemas/mod.schema.json");
    let schema: serde_json::Value =
        serde_json::from_str(&fs::read_to_string(&schema_path).unwrap()).unwrap();
    let validator = jsonschema::validator_for(&schema).unwrap();

    let manifests = many_mod_toml();
    assert!(!manifests.is_empty(), "no fixture manifests found");
    for path in &manifests {
        let text = fs::read_to_string(path).unwrap();
        let table: toml::Table = toml::from_str(&text).unwrap();
        let json_value = serde_json::to_value(table).unwrap();
        if !validator.is_valid(&json_value) {
            let errors: Vec<String> = validator
                .iter_errors(&json_value)
                .map(|e| e.to_string())
                .collect();
            panic!(
                "{} failed schema validation: {}",
                path.display(),
                errors.join("; ")
            );
        }
    }
}

#[test]
fn valid_two_mod_order_is_resolved_by_dependency() {
    let mods = fixtures_of("valid");
    // Explicit profile order asks for addon first, but addon depends on base.
    let profile = resolve(&mods, &["addon".into(), "base".into()], "data").unwrap();
    assert_eq!(profile.version, 1);
    assert_eq!(profile.game, GAME_ID);
    assert_eq!(profile.api_version, gtcore::API_VERSION);
    let ids: Vec<&str> = profile.mods.iter().map(|m| m.id.as_str()).collect();
    assert_eq!(ids, ["base", "addon"]);
    assert_eq!(profile.mods[0].order, 0);
    assert_eq!(profile.mods[1].order, 1);
    assert_eq!(profile.mods[0].path, "tests/fixtures/mods/valid/base");
    assert_eq!(profile.mods[0].data_dir, "data/base");
    assert!(!profile.mods[0].is_unsafe);
    assert_eq!(
        profile.mods[0].scripts,
        ["scripts/hello.ts", "scripts/nested/log.ts"]
    );
    assert_eq!(profile.mods[0].patches, ["patches/car.json"]);
    assert_eq!(profile.mods[0].script_patches.len(), 1);
    assert!(profile.mods[1].enhancement);
}

#[test]
fn explicit_order_breaks_ties_without_constraints() {
    let mods = fixtures_of("valid");
    // Remove the dependency constraint and verify explicit order is honoured.
    let mut unconstrained = mods.clone();
    for m in &mut unconstrained {
        m.depends.clear();
        m.load_after.clear();
    }
    let profile = resolve(&unconstrained, &["addon".into(), "base".into()], "data").unwrap();
    let ids: Vec<&str> = profile.mods.iter().map(|m| m.id.as_str()).collect();
    assert_eq!(ids, ["addon", "base"]);
    // Omitted mods are appended by id after the explicit list.
    let profile = resolve(&unconstrained, &["addon".into()], "data").unwrap();
    let ids: Vec<&str> = profile.mods.iter().map(|m| m.id.as_str()).collect();
    assert_eq!(ids, ["addon", "base"]);
}

#[test]
fn missing_dependency_is_rejected() {
    let err = resolve(&fixtures_of("missing_dep"), &[], "data").unwrap_err();
    assert_eq!(err.code, E_DEP_MISSING);
    assert_eq!(err.mod_id.as_deref(), Some("needs_missing"));
}

#[test]
fn dependency_cycle_is_rejected() {
    let err = resolve(&fixtures_of("cycle"), &[], "data").unwrap_err();
    assert_eq!(err.code, E_ORDER_CYCLE);
    assert!(err.message.contains("a") && err.message.contains("b"));
}

#[test]
fn conflict_is_rejected() {
    let err = resolve(&fixtures_of("conflict"), &[], "data").unwrap_err();
    assert_eq!(err.code, E_CONFLICT);
    assert_eq!(err.mod_id.as_deref(), Some("a"));
}

#[test]
fn api_ranges_of_this_and_older_versions_load() {
    let mut mods = fixtures_of("valid");
    for (range, loads) in [("^1", true), ("^1.0", true), ("^1.1", true), ("^1.99", false), ("^2", false)] {
        mods[0].api = range.into();
        assert_eq!(mods[0].check_api().is_ok(), loads, "{range}");
        assert_eq!(resolve(&mods, &[], "data").is_ok(), loads, "{range}");
    }
}

#[test]
fn incompatible_api_is_rejected() {
    let err = resolve(&fixtures_of("bad_api"), &[], "data").unwrap_err();
    assert_eq!(err.code, E_API_INCOMPATIBLE);
    assert_eq!(err.mod_id.as_deref(), Some("bad_api"));
}

#[test]
fn raw_hooks_force_unsafe_in_resolved_profile() {
    let mods = fixtures_of("raw_hook_unsafe");
    assert!(!mods[0].is_unsafe);
    let profile = resolve(&mods, &[], "profiles/p1/data").unwrap();
    let m = &profile.mods[0];
    assert!(m.is_unsafe);
    assert_eq!(m.data_dir, "profiles/p1/data/hook_mod");
    assert_eq!(m.raw_hooks.len(), 1);
    assert_eq!(m.raw_hooks[0].function, "GameMain");
    assert_eq!(m.raw_hooks[0].mode, gtcore::HookMode::Before);
}

#[test]
fn overlapping_script_patch_key_is_rejected() {
    let err = resolve(&fixtures_of("overlap"), &[], "data").unwrap_err();
    assert_eq!(err.code, E_PATCH_OVERLAP);
}

#[test]
fn module_patch_conflicts_with_inner_patch() {
    let err = resolve(&fixtures_of("overlap_module_inner"), &[], "data").unwrap_err();
    assert_eq!(err.code, E_PATCH_OVERLAP);
}

#[test]
fn disjoint_table_patches_resolve() {
    let mods = fixtures_of("table_patch_disjoint");
    let profile = resolve(&mods, &[], "data").unwrap();
    assert_eq!(profile.mods.len(), 2);
}

#[test]
fn overlapping_table_patch_record_is_rejected() {
    let err = resolve(&fixtures_of("table_patch_overlap"), &[], "data").unwrap_err();
    assert_eq!(err.code, E_PATCH_CONFLICT);
    assert!(err.message.contains("gt.specdb.row.v1:TEST:2"), "{}", err.message);
    assert_eq!(err.mod_id.as_deref(), Some("overlap_a"));
}

#[test]
fn whole_file_table_override_conflicts_with_record_patch() {
    let err = resolve(&fixtures_of("table_patch_whole_file"), &[], "data").unwrap_err();
    assert_eq!(err.code, E_PATCH_CONFLICT);
    assert!(err.message.contains("textdata/gt5m/carlist.xml"), "{}", err.message);
    assert_eq!(err.mod_id.as_deref(), Some("whole_a"));
}

#[test]
fn deterministic_json_matches_golden() {
    let mods = fixtures_of("valid");
    let profile = resolve(&mods, &["addon".into(), "base".into()], "data").unwrap();
    let first = profile.to_json();
    let second = profile.to_json();
    assert_eq!(first.as_bytes(), second.as_bytes());
    let golden = fs::read_to_string(crate_dir().join("tests/golden/valid_two_mod.json")).unwrap();
    assert_eq!(first, golden);
    // The persisted profile round-trips through JSON without loss.
    let decoded: gtcore::ResolvedProfile = serde_json::from_str(&first).unwrap();
    assert_eq!(decoded, profile);
}

#[test]
fn bad_game_and_unknown_fields_are_rejected_at_manifest_parse() {
    let base = r#"
id = "x"
name = "X"
version = "1.0.0"
author = "test"
game = "UCES01245@2.00"
api = "^1"
"#;
    let ok = Manifest::parse_str(base).unwrap();
    assert_eq!(ok.id, "x");

    let bad_game = base.replace("UCES01245@2.00", "UCES99999@2.00");
    assert_eq!(Manifest::parse_str(&bad_game).unwrap_err().code, E_GAME_MISMATCH);

    let unknown = format!("{base}\nextra = true\n");
    assert!(Manifest::parse_str(&unknown).is_err());

    let bad_patch_shape = format!(
        "{base}\n[[script_patches]]\ntarget=\"t\"\nlevel=\"module\"\nclass=\"C\"\nscript=\"scripts/x.ts\"\nexport=\"f\"\n"
    );
    assert!(Manifest::parse_str(&bad_patch_shape).is_err());
}

#[test]
fn profile_json_decodes_expected_top_level_shape() {
    let mods = fixtures_of("valid");
    let profile = resolve(&mods, &[], "data").unwrap();
    let value: serde_json::Value = serde_json::from_str(&profile.to_json()).unwrap();
    assert_eq!(value["version"], 1);
    assert_eq!(value["game"], "UCES01245@2.00");
    assert_eq!(value["api_version"], gtcore::API_VERSION);
    assert!(value["mods"].is_array());
    let base = &value["mods"][0];
    for key in [
        "id", "name", "version", "path", "order", "unsafe", "enhancement", "scripts", "patches",
        "script_patches", "raw_hooks", "recipes", "data_dir",
    ] {
        assert!(base.get(key).is_some(), "missing profile field {key}");
    }
}

#[test]
fn sha256_hex_matches_known_vector() {
    assert_eq!(
        gtcore::sha256_hex(b"abc"),
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
    );
}

fn mod_with_rows(root: &std::path::Path, id: &str, rows: usize) -> Manifest {
    let dir = root.join(id);
    std::fs::create_dir_all(dir.join("patches")).unwrap();
    let toml = format!("id = \"{id}\"\nname = \"n\"\nversion = \"1.0.0\"\nauthor = \"a\"\ngame = \"UCES01245@2.00\"\napi = \"^1\"\n");
    std::fs::write(dir.join("mod.toml"), toml).unwrap();
    let ops: Vec<String> = (0..rows).map(|i| format!(r#"{{"op":"delete","row":{i}}}"#)).collect();
    let patch = format!(r#"{{"format":"gt.specdb.row.v1","table":"T","ops":[{}]}}"#, ops.join(","));
    std::fs::write(dir.join("patches/a.json"), patch).unwrap();
    Manifest::load(&dir).unwrap()
}

#[test]
fn very_many_table_rows_are_refused_and_many_are_compared_quickly() {
    let root = std::env::temp_dir().join(format!("gtcore-rows-{}", std::process::id()));
    let _ = std::fs::remove_dir_all(&root);
    let (a, b) = (mod_with_rows(&root, "a", 10_000), mod_with_rows(&root, "b", 10_000));
    let start = std::time::Instant::now();
    let clashes = gtcore::resolver::find_clashes(&[a, b]).unwrap();
    assert_eq!(clashes.len(), 10_000);
    assert!(start.elapsed() < std::time::Duration::from_secs(3), "{:?}", start.elapsed());
    assert!(resolve(&[mod_with_rows(&root, "c", 20_000)], &[], "").is_err(), "a cap on rows");
    let _ = std::fs::remove_dir_all(&root);
}

#[test]
fn the_words_a_mod_page_shows_are_short_and_plain() {
    let toml = |name: &str, author: &str, text: &str| {
        let quote = |s: &str| serde_json::to_string(s).unwrap();
        Manifest::parse_str(&format!(
            "id = \"m\"\nname = {}\nversion = \"1.0.0\"\nauthor = {}\ndescription = {}\ngame = \"UCES01245@2.00\"\napi = \"^1\"\n",
            quote(name), quote(author), quote(text)
        ))
    };
    assert!(toml(&"é".repeat(100), &"é".repeat(100), &"é\n".repeat(2000)).is_ok());
    assert!(toml(&"n".repeat(101), "a", "d").is_err());
    assert!(toml("n", &"a".repeat(101), "d").is_err());
    assert!(toml("n", "a", &"d".repeat(4001)).is_err());
    for bad in ["a\nb", "a\u{1b}[2J", "a\u{9b}2J", "a\u{202e}b"] {
        assert!(toml(bad, "a", "d").is_err(), "{bad:?}");
    }
    assert!(toml("n", "a", "one\u{202e}two").is_err());
}

#[test]
fn two_built_mods_that_change_the_same_row_clash() {
    let root = std::env::temp_dir().join(format!("gtcore-built-{}", std::process::id()));
    let _ = std::fs::remove_dir_all(&root);
    let built = |id: &str| {
        let manifest = mod_with_rows(&root, id, 1);
        let dir = root.join(id);
        std::fs::create_dir_all(dir.join("build/patches")).unwrap();
        std::fs::rename(dir.join("patches/a.json"), dir.join("build/patches/patches.json")).unwrap();
        Manifest::load(&manifest.root).unwrap()
    };
    assert_eq!(gtcore::resolver::find_clashes(&[built("a"), built("b")]).unwrap().len(), 1);
    let _ = std::fs::remove_dir_all(&root);
}

/// The game refuses to start over such a file, so the mod is refused where it is read.
#[cfg(unix)] // Windows makes no file with such a name
#[test]
fn a_file_the_game_would_refuse_by_its_name_is_refused_when_the_mod_is_loaded() {
    let root = std::env::temp_dir().join(format!("gtcore-names-{}", std::process::id()));
    let toml = format!("id = \"names\"\nname = \"n\"\nversion = \"1.0.0\"\nauthor = \"a\"\ngame = \"{GAME_ID}\"\napi = \"^1\"\n");
    for file in ["patches/a..b.json", "scripts/what?.ts", "patches/deep/nul.json"] {
        let _ = fs::remove_dir_all(&root);
        fs::create_dir_all(root.join(file).parent().unwrap()).unwrap();
        fs::write(root.join("mod.toml"), &toml).unwrap();
        fs::write(root.join(file), "{}").unwrap();
        let error = Manifest::load(&root).unwrap_err();
        assert!(error.code == gtcore::E_MANIFEST_FIELD && error.message.contains(file), "{file}: {error}");
    }
    for field in ["data_entry = \"scripts/a..b.ts\"", "data_entry = \"./scripts/data.ts\""] {
        assert!(Manifest::parse_str(&format!("{toml}{field}\n")).is_err(), "{field}");
    }
    let _ = fs::remove_dir_all(root);
}

/// Neither the game nor a package follows a link, and two that lead upwards would never end.
#[cfg(unix)]
#[test]
fn a_linked_folder_in_a_mod_replaces_nothing() {
    let root = std::env::temp_dir().join(format!("gtcore-links-{}", std::process::id()));
    let _ = fs::remove_dir_all(&root);
    let (a, b) = (mod_with_rows(&root, "a", 1), mod_with_rows(&root, "b", 0));
    fs::create_dir_all(root.join("a/GT.VOL")).unwrap();
    fs::create_dir_all(root.join("b/GT.VOL/link")).unwrap();
    fs::write(root.join("b/GT.VOL/link/x.bin"), "x").unwrap();
    std::os::unix::fs::symlink(root.join("b/GT.VOL/link"), root.join("a/GT.VOL/link")).unwrap();
    assert_eq!(gtcore::resolver::find_clashes(&[a, b]).unwrap(), []);
    let _ = fs::remove_dir_all(&root);
}
