use std::fs;
use std::path::PathBuf;

use gtcore::ResolvedMod;
use gtcore::ResolvedProfile;
use gtcore::settings::{
    BuildTarget, E_ENHANCEMENT_REQUIRES_GPU, E_SETTINGS_EXACT, E_SETTINGS_RAM, RendererMode,
    Settings, SETTINGS_SCHEMA,
};

fn temp_path(name: &str) -> PathBuf {
    let dir = std::env::temp_dir().join(format!("gtcore-settings-{}-{name}", std::process::id()));
    let _ = fs::remove_dir_all(&dir);
    dir
}

fn profile_with(enhancement: bool) -> ResolvedProfile {
    ResolvedProfile {
        car_numbers: Default::default(),
        brand_numbers: Default::default(),
        version: 1,
        game: gtcore::GAME_ID.to_string(),
        api_version: gtcore::API_VERSION.to_string(),
        mods: vec![ResolvedMod {
            id: "sample".to_string(),
            name: "Sample".to_string(),
            version: "0.1.0".to_string(),
            path: "mods/sample".to_string(),
            converted: None,
            order: 0,
            is_unsafe: false,
            enhancement,
            permissions: Vec::new(),
            scripts: Vec::new(),
            patches: Vec::new(),
            script_patches: Vec::new(),
            raw_hooks: Vec::new(),
            recipes: Vec::new(),
            data_dir: "data/sample".to_string(),
        }],
    }
}

#[test]
fn default_settings_are_enhanced_and_valid() {
    let s = Settings::default();
    assert_eq!(s.schema, SETTINGS_SCHEMA);
    assert_eq!(s.renderer, RendererMode::Gpu);
    assert_eq!((s.resolution, s.monitor, s.clear_air), (0, 0, true));
    assert_eq!((s.mouse_menu, s.pad_deadzone, s.steer_sensitivity, s.pedal_full_at), (true, 20, 100, 100));
    assert!(!s.enhancements);
    assert_eq!(s.ram_mb, 32);
    assert_eq!(s.build_target, BuildTarget::Recompiled);
    assert_eq!(s.controls, "controls.ini");
    assert!(s.validate().is_ok());
    assert_eq!(Settings::default_for(BuildTarget::Native64).ram_mb, 1024);
    // A file that says Original keeps it.
    let mut original = s;
    original.renderer = RendererMode::Exact;
    assert_eq!(Settings::from_json(&original.to_json()).unwrap().renderer, RendererMode::Exact);
}

#[test]
fn exact_mode_rejects_enhancements_and_values_stay_in_range() {
    let mut s = Settings::default();
    s.renderer = RendererMode::Exact;
    s.enhancements = true;
    assert_eq!(s.validate().unwrap_err().code, E_SETTINGS_EXACT);
    let change = |edit: fn(&mut Settings)| {
        let mut s = Settings::default();
        edit(&mut s);
        s.validate().map_err(|e| e.code)
    };
    // The resolution is what the screen shows, so Original takes it too.
    assert!(change(|s| (s.renderer, s.resolution) = (RendererMode::Exact, 1080)).is_ok());
    for bad in [
        (|s: &mut Settings| s.resolution = 271) as fn(&mut Settings),
        |s| s.resolution = 4321,
        |s| s.monitor = 16,
        |s| s.anisotropy = 0,
        |s| s.anisotropy = 17,
        |s| s.fps = 1001,
        |s| s.upscale_textures = 3,
        |s| s.antialiasing = 3,
        |s| s.bloom = 2,
        |s| s.hd_textures = "a\nb".to_string(),
        |s| s.graphics_card = "a\nb".to_string(),
        |s| s.graphics_card = "a".repeat(257),
        |s| s.pad_deadzone = 51,
        |s| s.steer_sensitivity = 49,
        |s| s.steer_sensitivity = 201,
        |s| s.pedal_full_at = 29,
        |s| s.pedal_full_at = 101,
    ] {
        assert_eq!(change(bad).unwrap_err(), gtcore::settings::E_SETTINGS_FIELD);
    }
    let mut s = Settings::default();
    s.resolution = 2160;
    s.enhancements = true;
    assert!(s.validate().is_ok());
}

#[test]
fn ram_bounds_depend_on_build_target() {
    let mut s = Settings::default();
    for bad in [0u32, 31, 513, 2048] {
        s.ram_mb = bad;
        assert_eq!(s.validate().unwrap_err().code, E_SETTINGS_RAM, "recompiled {bad}");
    }
    for ok in [32u32, 64, 512] {
        s.ram_mb = ok;
        assert!(s.validate().is_ok(), "recompiled {ok}");
    }
    let mut native = Settings::default_for(BuildTarget::Native64);
    for bad in [0u32, 32, 1023] {
        native.ram_mb = bad;
        assert_eq!(native.validate().unwrap_err().code, E_SETTINGS_RAM, "native {bad}");
    }
    for ok in [1024u32, 4096, 65535] {
        native.ram_mb = ok;
        assert!(native.validate().is_ok(), "native {ok}");
    }
}

#[test]
fn controls_path_is_validated() {
    let mut s = Settings::default();
    s.controls.clear();
    assert_eq!(s.validate().unwrap_err().code, gtcore::settings::E_SETTINGS_FIELD);
    s.controls = "bad\0path".to_string();
    assert_eq!(s.validate().unwrap_err().code, gtcore::settings::E_SETTINGS_FIELD);
    s.controls = "a\nb".to_string();
    assert_eq!(s.validate().unwrap_err().code, gtcore::settings::E_SETTINGS_FIELD);
    s.controls = "x".repeat(261);
    assert_eq!(s.validate().unwrap_err().code, gtcore::settings::E_SETTINGS_FIELD);
    // The Options page writes this file: it stays in the game's folder.
    for outside in ["../settings.json", "/etc/passwd", "C:/Windows/win.ini", "a/../../b"] {
        s.controls = outside.to_string();
        assert_eq!(s.validate().unwrap_err().code, gtcore::settings::E_SETTINGS_FIELD, "{outside}");
    }
}

/// A file changed by hand: the other choices in it are the player's and stay.
#[test]
fn a_bad_controls_path_in_a_file_costs_nothing_else() {
    let dir = temp_path("bad-controls");
    let path = dir.join("settings.json");
    fs::create_dir_all(&dir).unwrap();
    for bad in ["./controls.ini", "../pads/wheel.ini", "C:\\Users\\me\\wheel.ini", ""] {
        let mut file = Settings::default();
        file.resolution = 1440;
        file.controls = bad.to_string();
        fs::write(&path, file.to_json()).unwrap();
        let read = Settings::load_or_default(&path, true).unwrap();
        assert_eq!((read.resolution, read.controls.as_str()), (1440, "controls.ini"), "{bad}");
        assert!(path.is_file(), "{bad}: set aside");
        assert!(file.save_atomic(&path).is_err(), "{bad}: saved");
    }
    let _ = fs::remove_dir_all(dir);
}

#[test]
fn settings_save_atomic_roundtrip_and_parse_errors() {
    let dir = temp_path("roundtrip");
    let path = dir.join("settings.json");
    let mut s = Settings::default();
    s.renderer = RendererMode::Gpu;
    s.resolution = 1440;
    s.enhancements = true;
    s.ram_mb = 128;
    s.controls = "config/controls.ini".to_string();
    s.save_atomic(&path).unwrap();
    let loaded = Settings::load(&path).unwrap();
    assert_eq!(loaded, s);
    // No temp file left next to the final file.
    let leftovers: Vec<_> = fs::read_dir(&dir)
        .unwrap()
        .filter_map(|e| e.ok())
        .map(|e| e.file_name().to_string_lossy().to_string())
        .filter(|n| n.contains("tmp"))
        .collect();
    assert!(leftovers.is_empty(), "temp files remain: {leftovers:?}");
    let error = Settings::from_json("{not json").unwrap_err();
    assert_eq!(error.code, gtcore::settings::E_SETTINGS_PARSE);
    let mut bad = Settings::default();
    bad.schema = "other".to_string();
    assert_eq!(bad.validate().unwrap_err().code, gtcore::settings::E_SETTINGS_FIELD);
    let _ = fs::remove_dir_all(dir);
}

#[test]
fn enhancement_profile_forces_gpu_and_strict_check_rejects_exact() {
    let mut exact = Settings::default();
    exact.renderer = RendererMode::Exact;
    let normal = profile_with(false);
    assert!(exact.validate_for_profile(&normal).is_ok());
    assert_eq!(exact.effective_for_profile(&normal).unwrap(), exact);

    let enhanced = profile_with(true);
    let err = exact.validate_for_profile(&enhanced).unwrap_err();
    assert_eq!(err.code, E_ENHANCEMENT_REQUIRES_GPU);
    let effective = exact.effective_for_profile(&enhanced).unwrap();
    assert_eq!(effective.renderer, RendererMode::Gpu);
    assert!(effective.validate().is_ok());

    let gpu = Settings::default();
    assert_eq!(gpu.effective_for_profile(&enhanced).unwrap(), gpu);
}
