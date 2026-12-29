use std::collections::BTreeMap;
use std::fs;
use std::path::{Path, PathBuf};

use gtcore::launch::{
    E_PROFILE_FIELD, E_PROFILE_MOD_MISSING, E_SAVE_DIR_OVERLAP, LAUNCH_PLAN_SCHEMA,
    GameFiles, LaunchPaths, ProfileConfig, ProfileStore,
    build_launch_plan, load_library, profile_badges, resolve_profile, save_dir_for,
    valid_profile_id,
};
use gtcore::settings::{BuildTarget, RendererMode, Settings};
use gtcore::{Manifest, sha256_hex};

fn temp_dir(name: &str) -> PathBuf {
    let dir = std::env::temp_dir().join(format!("gtcore-launch-{}-{name}", std::process::id()));
    let _ = fs::remove_dir_all(&dir);
    dir
}

fn manifest(id: &str, extra: &str) -> Manifest {
    let text = format!(
        "id = \"{id}\"\nname = \"{id} name\"\nversion = \"0.1.0\"\nauthor = \"test\"\ngame = \"{}\"\napi = \"^1\"\n{extra}",
        gtcore::GAME_ID
    );
    Manifest::parse_str(&text)
        .unwrap_or_else(|e| panic!("manifest {id}: {e}"))
        .with_root_label(format!("mods/samples/{id}"))
}

fn sample_manifests() -> Vec<Manifest> {
    vec![
        manifest("alpha", ""),
        manifest("beta", "enhancement = true\n"),
        manifest("gamma", "unsafe = true\npermissions = [\"fs\", \"net\"]\n"),
    ]
}

#[test]
fn profile_config_enable_disable_order_and_validation() {
    assert!(valid_profile_id("samples"));
    assert!(valid_profile_id("a.b-c_1"));
    assert!(!valid_profile_id(""));
    assert!(!valid_profile_id(".."));
    assert!(!valid_profile_id("bad id"));
    assert!(!valid_profile_id(&"a".repeat(65)));

    let mut profile = ProfileConfig::new("samples", "Samples");
    profile.enable("alpha");
    profile.enable("beta");
    profile.enable("gamma");
    assert_eq!(profile.enabled, ["alpha", "beta", "gamma"]);
    assert_eq!(profile.order, ["alpha", "beta", "gamma"]);
    profile.move_mod("gamma", -2).unwrap();
    assert_eq!(profile.order, ["gamma", "alpha", "beta"]);
    profile.set_order(&["beta".into(), "alpha".into(), "gamma".into()]).unwrap();
    assert_eq!(profile.order[0], "beta");
    profile.disable("alpha");
    assert_eq!(profile.enabled, ["beta", "gamma"]);
    assert_eq!(profile.order, ["beta", "gamma"]);
    assert_eq!(
        profile.set_order(&["missing".into()]).unwrap_err().code,
        E_PROFILE_FIELD
    );
    assert!(profile.validate().is_ok());

    let mut bad = ProfileConfig::new("", "Bad");
    assert_eq!(bad.validate().unwrap_err().code, E_PROFILE_FIELD);
    bad = ProfileConfig::new("ok", " ");
    assert_eq!(bad.validate().unwrap_err().code, E_PROFILE_FIELD);
    bad = ProfileConfig::new("ok", "Ok");
    bad.enabled = vec!["x".into(), "x".into()];
    assert_eq!(bad.validate().unwrap_err().code, E_PROFILE_FIELD);
    bad = ProfileConfig::new("ok", "Ok");
    bad.enabled = vec!["x".into()];
    bad.order = vec!["y".into()];
    assert_eq!(bad.validate().unwrap_err().code, E_PROFILE_FIELD);
    bad.order = vec!["x".into(), "x".into()];
    assert_eq!(bad.validate().unwrap_err().code, E_PROFILE_FIELD);
}

#[test]
fn profile_store_roundtrip_and_listing() {
    let root = temp_dir("profile-store");
    let store = ProfileStore::new(&root);
    assert!(store.list().unwrap().is_empty());
    let profile = store.create("samples", "Samples").unwrap();
    assert_eq!(profile.id, "samples");
    assert_eq!(
        store.create("samples", "Again").unwrap_err().code,
        gtcore::launch::E_PROFILE_EXISTS
    );
    let mut loaded = store.load("samples").unwrap();
    loaded.enable("alpha");
    loaded.enable("beta");
    store.save(&loaded).unwrap();
    let store2 = ProfileStore::new(&root);
    assert_eq!(store2.load("samples").unwrap(), loaded);
    assert_eq!(store2.list().unwrap().len(), 1);
    assert_eq!(store2.load("Bad Id").unwrap_err().code, E_PROFILE_FIELD);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn profile_ordering_badges_and_save_dirs() {
    let manifests = sample_manifests();
    let mut profile = ProfileConfig::new("samples", "Samples");
    profile.enable("alpha");
    profile.enable("beta");
    profile.enable("gamma");
    profile.set_order(&["beta".into(), "gamma".into(), "alpha".into()]).unwrap();
    let data_root = PathBuf::from("work/launcher-unit");
    let resolved = resolve_profile(&profile, &manifests, &data_root.join("profiles/samples/data")).unwrap();
    let ids: Vec<&str> = resolved.mods.iter().map(|m| m.id.as_str()).collect();
    assert_eq!(ids, ["beta", "gamma", "alpha"]);
    assert_eq!(resolved.mods[0].order, 0);
    assert_eq!(resolved.mods[2].order, 2);
    assert_eq!(
        resolved.mods[2].data_dir,
        "work/launcher-unit/profiles/samples/data/alpha"
    );

    let badges = profile_badges(&resolved, &manifests);
    assert_eq!(badges.mods.len(), 3);
    assert_eq!(badges.enhancement_ids, ["beta"]);
    assert_eq!(badges.unsafe_ids, ["gamma"]);
    assert_eq!(badges.permission_ids.get("gamma").unwrap(), &vec!["fs".to_string(), "net".to_string()]);
    assert!(badges.any_enhancement && badges.any_unsafe && badges.any_permissions);
    assert!(!badges.mods[0].is_unsafe && badges.mods[0].enhancement);
    assert_eq!(badges.mods[1].permissions, ["fs", "net"]);

    // Missing enabled mod is a typed error.
    let mut missing = ProfileConfig::new("missing", "Missing");
    missing.enable("nope");
    assert_eq!(
        resolve_profile(&missing, &manifests, Path::new("data")).unwrap_err().code,
        E_PROFILE_MOD_MISSING
    );

    // Save dirs: vanilla uses standard memstick; modded profiles are isolated.
    let standard = PathBuf::from("work/recomp/memstick");
    assert_eq!(
        save_dir_for("vanilla", &data_root, &standard, false).unwrap(),
        standard
    );
    assert_eq!(
        save_dir_for("samples", &data_root, &standard, true).unwrap(),
        PathBuf::from("work/launcher-unit/profiles/samples/memstick")
    );
    assert_eq!(
        save_dir_for("vanilla", &data_root, &standard, true).unwrap(),
        PathBuf::from("work/launcher-unit/profiles/modded/memstick")
    );
    let overlap = save_dir_for("samples", &standard, &standard, true).unwrap_err();
    assert_eq!(overlap.code, E_SAVE_DIR_OVERLAP);
    assert_eq!(
        save_dir_for("bad id", &data_root, &standard, true).unwrap_err().code,
        E_PROFILE_FIELD
    );
}

#[test]
fn load_library_scans_sample_library() {
    let repo = Path::new(env!("CARGO_MANIFEST_DIR")).join("../..");
    let library = load_library(&repo.join("mods/samples"));
    assert!(library.errors.is_empty(), "{:?}", library.errors);
    for id in ["sample-championship", "car-price-spec", "custom-menu-page", "gameplay-tweak", "dev-overlay", "prize-randomizer"] {
        assert!(library.mods.contains_key(id), "{id}");
    }
    let missing = load_library(Path::new("definitely-missing-dir"));
    assert!(missing.mods.is_empty() && missing.errors.is_empty());
}

fn paths(data_root: &str) -> LaunchPaths {
    LaunchPaths {
        data_root: PathBuf::from(data_root),
        standard_memstick: PathBuf::from("work/recomp/memstick"),
        settings: Path::new(data_root).join("state/settings.json"),
        game: GameFiles::built(Path::new(data_root)).unwrap(),
    }
}

#[test]
fn golden_launch_plan_argv_env_and_resolved_profile() {
    let manifests = vec![manifest("alpha", ""), manifest("beta", "")];
    let mut profile = ProfileConfig::new("samples", "Samples");
    profile.enable("alpha");
    profile.enable("beta");
    profile.set_order(&["beta".into(), "alpha".into()]).unwrap();
    let settings = Settings::default();
    let paths = paths("work/launcher-golden");
    let plan = build_launch_plan(&profile, &manifests, &settings, &paths).unwrap();
    assert_eq!(plan.schema, LAUNCH_PLAN_SCHEMA);
    assert_eq!(plan.profile_id, "samples");
    assert!(plan.mods_enabled);
    assert!(!plan.forced_gpu_by_enhancement);
    assert_eq!(plan.settings.renderer, RendererMode::Gpu);
    assert_eq!(plan.settings.resolution, 0);
    assert_eq!(plan.settings.ram_mb, 32);
    assert_eq!(plan.save_dir, "work/launcher-golden/profiles/samples/memstick");
    assert_eq!(
        plan.profile_resolved_path,
        "work/launcher-golden/profiles/samples/profile.resolved.json"
    );
    assert_eq!((plan.cwd.as_str(), plan.log.as_str()), ("work/launcher-golden/game", "work/launcher-golden/logs/play.log"));
    assert_eq!(
        plan.argv,
        vec![
            "work/launcher-golden/build/gt_native",
            "--game",
            "work/launcher-golden/disc",
            "--elf",
            "work/launcher-golden/build/EBOOT.dec.BIN",
            "--log",
            "work/launcher-golden/logs/play.log",
            "--ge-backend",
            "gpu",
            "--settings",
            "work/launcher-golden/state/settings.json",
            "--controls",
            "work/launcher-golden/game/controls.ini",
            "--music-dir",
            "work/launcher-golden/music",
            "--psp-language",
            "1",
            "--ms0",
            "work/recomp/memstick",
            "--save-dir",
            "work/launcher-golden/profiles/samples/memstick",
            "--profile",
            "samples",
            "--profile-resolved",
            "work/launcher-golden/profiles/samples/profile.resolved.json",
            "--mods-enabled",
            "--window",
        ]
    );
    let env = BTreeMap::from([
        ("GT_FONT_DIR".to_string(), "work/launcher-golden/build/fonts".to_string()),
        ("GT_GE_RECIP_TABLES".to_string(), "work/launcher-golden/build/recip_tables.txt".to_string()),
    ]);
    assert_eq!(plan.env, env);

    // Resolved profile is written deterministically and its hash matches.
    let resolved_path = Path::new(&plan.profile_resolved_path);
    let text = fs::read_to_string(resolved_path).unwrap();
    assert_eq!(sha256_hex(text.as_bytes()), plan.profile_resolved_sha256);
    let resolved: gtcore::ResolvedProfile = serde_json::from_str(&text).unwrap();
    let ids: Vec<&str> = resolved.mods.iter().map(|m| m.id.as_str()).collect();
    assert_eq!(ids, ["beta", "alpha"]);
    let _ = fs::remove_dir_all("work/launcher-golden");

    // A second call is deterministic apart from the written file.
    let again = build_launch_plan(&profile, &manifests, &settings, &paths).unwrap();
    assert_eq!(again.to_json(), plan.to_json());
    let _ = fs::remove_dir_all("work/launcher-golden");
}

#[test]
fn enhancement_profile_forces_gpu_in_launch_plan() {
    let manifests = sample_manifests();
    let mut profile = ProfileConfig::new("enh", "Enhanced");
    profile.enable("beta");
    let mut settings = Settings::default();
    settings.renderer = RendererMode::Exact;
    let paths = paths("work/launcher-enh");
    let plan = build_launch_plan(&profile, &manifests, &settings, &paths).unwrap();
    assert!(plan.forced_gpu_by_enhancement);
    assert_eq!(plan.settings.renderer, RendererMode::Gpu);
    let idx = plan.argv.iter().position(|a| a == "--ge-backend").unwrap();
    assert_eq!(plan.argv[idx + 1], "gpu");
    assert!(plan.badges.enhancement_ids.contains(&"beta".to_string()));
    let _ = fs::remove_dir_all("work/launcher-enh");
}

#[test]
fn vanilla_profile_and_native_build_plan() {
    let manifests = sample_manifests();
    let profile = ProfileConfig::new("vanilla", "Vanilla");
    let mut settings = Settings::default_for(BuildTarget::Native64);
    settings.ram_mb = 2048;
    settings.renderer = RendererMode::Gpu;
    settings.resolution = 1080;
    settings.enhancements = true;
    let paths = paths("work/launcher-vanilla");
    let plan = build_launch_plan(&profile, &manifests, &settings, &paths).unwrap();
    assert!(!plan.mods_enabled);
    assert_eq!(plan.save_dir, "work/recomp/memstick");
    assert!(!plan.argv.iter().any(|a| a == "--mods-enabled"));
    let idx = plan.argv.iter().position(|a| a == "--ge-backend").unwrap();
    assert_eq!(plan.argv[idx + 1], "gpu");
    assert!(!plan.argv.iter().any(|a| a == "--scale" || a == "--fullscreen"), "the settings file says those");
    let _ = fs::remove_dir_all("work/launcher-vanilla");
}

/// The game or a second launcher may be reading the old one: it is replaced, not written over.
#[test]
fn the_resolved_profile_is_replaced_whole() {
    let root = temp_dir("replaced");
    let paths = paths(root.to_str().unwrap());
    let plan = |profile: &ProfileConfig| build_launch_plan(profile, &sample_manifests(), &Settings::default(), &paths).unwrap();
    let mut profile = ProfileConfig::new("one", "One");
    let path = PathBuf::from(plan(&profile).profile_resolved_path);
    let (old, reader) = (fs::read(&path).unwrap(), root.join("reader"));
    fs::hard_link(&path, &reader).unwrap();
    profile.enable("alpha");
    plan(&profile);
    assert_ne!(fs::read(&path).unwrap(), old);
    assert_eq!(fs::read(&reader).unwrap(), old);
    let _ = fs::remove_dir_all(root);
}

/// A mod folder that adds the new car `car`, as `gtmod build` writes it.
fn car_mod(root: &Path, id: &str, car: &str) -> Manifest {
    content_mod(root, id, "car", car)
}

/// The same for the row `row` of `table`, "car" or "maker".
fn content_mod(root: &Path, id: &str, table: &str, row: &str) -> Manifest {
    let dir = root.join("mods").join(id);
    fs::create_dir_all(dir.join("build/patches")).unwrap();
    let toml = format!(
        "id = \"{id}\"\nname = \"{id} name\"\nversion = \"0.1.0\"\nauthor = \"t\"\ngame = \"{}\"\napi = \"^1\"\n",
        gtcore::GAME_ID
    );
    fs::write(dir.join("mod.toml"), toml).unwrap();
    let patch = format!(
        r#"{{"format":"gt.patches.v1","mod":"{id}","patches":[{{"format":"gt.content.v1","table":"{table}","ops":[{{"op":"upsert","row":"{row}","fields":{{"name":"X"}}}}]}}]}}"#
    );
    fs::write(dir.join("build/patches/patches.json"), patch).unwrap();
    Manifest::load(&dir).unwrap()
}

#[test]
fn a_car_that_comes_later_is_moved_for_good_and_the_first_keeps_its_number() {
    use gtcore::car_numbers::{FILE, natural_car};

    let number = natural_car("gt_288");
    assert_eq!(number, natural_car("gt_510"), "the pair of runtime/mod/tests/merge_tests.cpp");
    let root = temp_dir("numbers");
    // The first one played is the one whose id sorts later: not the order of the ids decides.
    let (first, later) = (car_mod(&root, "first", "gt_510"), car_mod(&root, "later", "gt_288"));
    let data = root.join("data");
    let start = |data: &Path, mods: &[&Manifest]| {
        let mut profile = ProfileConfig::new("p", "P");
        mods.iter().for_each(|m| profile.enable(&m.id));
        let all = [first.clone(), later.clone()];
        let settings = Settings::default();
        let plan = build_launch_plan(&profile, &all, &settings, &paths(data.to_str().unwrap())).unwrap();
        let resolved: serde_json::Value =
            serde_json::from_slice(&fs::read(plan.profile_resolved_path).unwrap()).unwrap();
        resolved.get("car_numbers").cloned()
    };
    assert_eq!(start(&data, &[&first]), None, "no clash, nothing to tell the game");
    let both = start(&data, &[&first, &later]).unwrap();
    let moved = both["gt_288"].as_u64().unwrap() as u32;
    assert!(moved != number && (0x4000..0xff00).contains(&moved) && both.get("gt_510").is_none());
    // The first mod removed, and the data folder moved: the later car keeps the number its replays know.
    let elsewhere = root.join("elsewhere");
    fs::rename(&data, &elsewhere).unwrap();
    assert_eq!(start(&elsewhere, &[&later]).unwrap()["gt_288"].as_u64(), Some(u64::from(moved)));
    // A damaged file is made anew, and the game still starts with two numbers.
    fs::write(elsewhere.join(FILE), b"{\"schema\":\"gt.car_numbers.v1\",\"cars\":{\"gt_2").unwrap();
    let anew = start(&elsewhere, &[&first, &later]).unwrap();
    assert!(anew["gt_510"].as_u64().is_some() && anew.get("gt_288").is_none(), "{anew}");
    assert_eq!(start(&elsewhere, &[&first, &later]).unwrap(), anew);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn brands_are_shared_and_one_that_clashes_keeps_its_number_for_good() {
    use gtcore::car_numbers::natural_brand;

    let number = natural_brand("brand_35");
    assert_eq!(number, natural_brand("brand_40"), "the pair of runtime/mod/tests/merge_tests.cpp");
    let root = temp_dir("brands");
    let first = content_mod(&root, "first", "maker", "brand_40");
    let same = content_mod(&root, "same", "maker", "brand_40");
    let later = content_mod(&root, "later", "maker", "brand_35");
    let data = root.join("data");
    let start = |mods: &[&Manifest]| {
        let mut profile = ProfileConfig::new("p", "P");
        mods.iter().for_each(|m| profile.enable(&m.id));
        let all = [first.clone(), same.clone(), later.clone()];
        let settings = Settings::default();
        let plan = build_launch_plan(&profile, &all, &settings, &paths(data.to_str().unwrap())).unwrap();
        let resolved: serde_json::Value =
            serde_json::from_slice(&fs::read(plan.profile_resolved_path).unwrap()).unwrap();
        resolved.get("brand_numbers").cloned()
    };
    // Two mods with one brand are no clash and need no number told.
    assert_eq!(start(&[&first, &same]), None);
    let moved = start(&[&later, &first]).unwrap();
    let moved_to = moved["brand_35"].as_u64().unwrap() as u32;
    assert!(moved_to != number && (128..256).contains(&moved_to) && moved.get("brand_40").is_none(), "{moved}");
    assert_eq!(start(&[&later]).unwrap()["brand_35"].as_u64(), Some(u64::from(moved_to)));
    let _ = fs::remove_dir_all(root);
}
