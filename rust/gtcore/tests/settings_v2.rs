//! `gt.settings` (v1 and v2 files too), `update()` and `controls.ini`: the files the launcher
//! and the game share.

use std::fs;
use std::path::{Path, PathBuf};

use gtcore::art::Lang;
use gtcore::controls::{E_CONTROLS_FIELD, E_CONTROLS_PARSE, read_controls, write_controls};
use gtcore::settings::{
    CarLighting, E_SETTINGS_PARSE, RendererMode, ScreenMode, Settings, TrackDetail, language_of, system_language, update,
};

fn temp(name: &str) -> PathBuf {
    let dir = Path::new(env!("CARGO_TARGET_TMPDIR")).join("settings_v2").join(name);
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(&dir).unwrap();
    dir
}

const V1: &str = r#"{"schema":"gt.settings.v1","renderer":"gpu","resolution_scale":3,"enhancements":true,
"ram_mb":128,"controls":"my.ini","build_target":"recompiled"}"#;

#[test]
fn old_files_load_as_v3_and_keep_their_values() {
    for schema in ["gt.settings.v1", "gt.settings.v2"] {
        let path = temp(schema).join("settings.json");
        fs::write(&path, V1.replace("gt.settings.v1", schema)).unwrap();
        let settings = Settings::load(&path).unwrap();
        assert_eq!(settings.schema, "gt.settings.v3");
        assert_eq!((settings.renderer, settings.ram_mb), (RendererMode::Gpu, 128));
        assert_eq!((settings.enhancements, settings.controls.as_str()), (true, "my.ini"));
        assert_eq!((settings.screen_mode, settings.language), (ScreenMode::Windowed, system_language()));
        // The old multiple of the PSP's picture gives way to the monitor's own resolution.
        assert_eq!((settings.resolution, settings.monitor, settings.clear_air), (0, 0, true));
        update(&path, |_| {}).unwrap();
        let saved = fs::read_to_string(&path).unwrap();
        assert!(saved.contains("gt.settings.v3") && !saved.contains("resolution_scale"), "{saved}");
    }
}

#[test]
fn a_file_with_only_the_games_members_loads() {
    let text = r#"{"schema":"gt.settings.v3","renderer":"gpu","resolution":1080,"clear_air":false}"#;
    let settings = Settings::from_json(text).unwrap();
    assert_eq!((settings.resolution, settings.clear_air, settings.pad_deadzone), (1080, false, 20));
    // Clear air was a level for a while: far and farthest are on.
    for (stored, on) in [("0", false), ("1", true), ("2", true)] {
        let settings = Settings::from_json(&text.replace("false", stored)).unwrap();
        assert_eq!(settings.clear_air, on);
    }
    assert!(Settings::from_json(&text.replace("false", "3")).is_err());
    assert_eq!((settings.antialiasing, settings.bloom, settings.hd_textures.as_str()), (2, 0, ""));
    assert_eq!(settings.graphics_card, "");
    assert_eq!(settings.track_detail, TrackDetail::Full);
    let lower = text.replace("1080", "1080,\"track_detail\":\"lower\"");
    assert_eq!(Settings::from_json(&lower).unwrap().track_detail, TrackDetail::Lower);
    assert!(Settings::from_json(&lower.replace("lower", "none")).is_err());
    assert_eq!(settings.car_lighting, CarLighting::Original);
    let modern = text.replace("1080", "1080,\"car_lighting\":\"modern\"");
    assert_eq!(Settings::from_json(&modern).unwrap().car_lighting, CarLighting::Modern);
    assert!(Settings::from_json(&modern.replace("modern", "none")).is_err());
    let picked = text.replace("1080", "1080,\"graphics_card\":\"RTX 2070\"");
    assert_eq!(Settings::from_json(&picked).unwrap().graphics_card, "RTX 2070");
    assert_eq!((settings.ram_mb, settings.controls.as_str()), (32, "controls.ini"));
}

#[test]
fn screen_modes_and_languages_are_spelled_as_agreed() {
    for (text, mode) in
        [("windowed", ScreenMode::Windowed), ("borderless", ScreenMode::Borderless), ("fullscreen", ScreenMode::Fullscreen)]
    {
        let json = V1.replace("v1\"", "v2\",\"screen_mode\":\"SCREEN\",\"language\":\"zh\"").replace("SCREEN", text);
        let settings = Settings::from_json(&json).unwrap();
        assert_eq!((settings.screen_mode, settings.language), (mode, Lang::Zh));
    }
    for bad in [r#""screen_mode":"tv""#, r#""language":"de""#, r#""surprise":1"#] {
        let json = V1.replace("v1\"", &format!("v2\",{bad}"));
        assert_eq!(Settings::from_json(&json).unwrap_err().code, E_SETTINGS_PARSE, "{bad}");
    }
}

#[test]
fn the_locale_picks_the_language() {
    for (locale, lang) in [
        ("fr_FR.UTF-8", Lang::Fr),
        ("es-AR", Lang::Es),
        ("zh_CN.UTF-8", Lang::Zh),
        ("de_DE", Lang::En),
        ("C.UTF-8", Lang::En),
        ("", Lang::En),
    ] {
        assert_eq!(language_of(locale), lang, "{locale}");
    }
}

#[test]
fn original_has_no_enhancements() {
    let path = temp("original").join("settings.json");
    fs::write(&path, V1).unwrap();
    let settings = update(&path, |s| s.renderer = RendererMode::Exact).unwrap();
    assert!(!settings.enhancements);
    assert_eq!(Settings::load(&path).unwrap(), settings);
}

#[test]
fn update_keeps_what_was_written_in_between_and_sets_a_damaged_file_aside() {
    let path = temp("update").join("data/settings.json");
    update(&path, |s| s.screen_mode = ScreenMode::Borderless).unwrap();
    // The game writes the file.
    let outside = fs::read_to_string(&path).unwrap().replace("\"ram_mb\": 32", "\"ram_mb\": 64");
    fs::write(&path, outside).unwrap();
    let settings = update(&path, |s| s.language = Lang::Fr).unwrap();
    assert_eq!((settings.ram_mb, settings.screen_mode, settings.language), (64, ScreenMode::Borderless, Lang::Fr));
    fs::write(&path, "{broken").unwrap();
    let settings = update(&path, |s| s.fps = 120).unwrap();
    assert_eq!((settings.fps, settings.ram_mb), (120, Settings::default().ram_mb));
    assert_eq!(fs::read_to_string(path.with_extension("json.bad")).unwrap(), "{broken");
}

#[test]
fn a_missing_controls_file_means_the_defaults() {
    let bindings = read_controls(&temp("missing").join("controls.ini")).unwrap();
    assert_eq!(bindings.get("cross"), ["Return", "Z", "PadA"]);
    assert_eq!(bindings.get("circle"), ["Escape", "X", "PadB"]);
    assert_eq!(bindings.get("start"), ["P", "PadStart"]);
    assert_eq!(bindings.get("up"), ["Up", "PadDpadUp"]);
}

#[test]
fn a_bound_source_has_one_owner() {
    let mut bindings = read_controls(Path::new("no such controls.ini")).unwrap();
    // W for cross, then for square: cross loses it and is named.
    assert_eq!(bindings.bind("cross", "w").unwrap(), Vec::<&str>::new());
    assert_eq!(bindings.get("cross"), ["PadA", "W"], "the new key replaces every key of the button");
    assert_eq!(bindings.bind("square", "W").unwrap(), ["cross"]);
    assert_eq!(bindings.get("cross"), ["PadA"]);
    assert_eq!(bindings.get("square"), ["PadX", "W"], "a key replaces the key, the pad button stays");
    assert_eq!(bindings.bind("square", "padr1").unwrap(), ["r"]);
    assert_eq!(bindings.get("square"), ["W", "PadRightShoulder"]);
}

#[test]
fn untouched_triggers_of_the_first_release_become_pedals() {
    let path = temp("triggers").join("controls.ini");
    let read = |l: &str, r: &str| {
        fs::write(&path, format!("[controls]\nl = {l}\nr = {r}\n")).unwrap();
        let bindings = read_controls(&path).unwrap();
        (bindings.get("l").join(", "), bindings.get("r").join(", "))
    };
    let (l, r) = ("Q, PadLeftShoulder, PadLeftTrigger", "E, PadRightShoulder, PadRightTrigger");
    assert_eq!(read(l, r), ("Q, PadLeftShoulder".into(), "E, PadRightShoulder".into()));
    assert_eq!(read("W, PadLeftTrigger", r), ("W, PadLeftTrigger".into(), r.into()), "a changed file stays");
}

#[test]
fn every_key_and_button_can_be_bound_and_unknown_names_are_refused() {
    let mut bindings = read_controls(Path::new("no such controls.ini")).unwrap();
    assert_eq!(bindings.bind("square", "PadA").unwrap(), ["cross"]);
    assert_eq!(bindings.get("cross"), ["Return", "Z"]);
    assert_eq!(bindings.get("square"), ["A", "PadA"], "a pad button replaces the pad button of the row");
    assert_eq!(bindings.bind("square", "Return").unwrap(), ["cross"]);
    assert_eq!(bindings.get("cross"), ["Z"]);
    assert_eq!(bindings.get("square"), ["PadA", "Return"]);

    let mut bindings = read_controls(Path::new("no such controls.ini")).unwrap();
    assert_eq!(bindings.bind("square", "Escape").unwrap(), ["circle"]);
    assert_eq!(bindings.get("circle"), ["X", "PadB"]);
    assert_eq!(bindings.get("square"), ["PadX", "Escape"]);

    let mut bindings = read_controls(Path::new("no such controls.ini")).unwrap();
    assert_eq!(bindings.bind("square", "PadDpadLeft").unwrap(), ["left"]);
    assert_eq!(bindings.get("left"), ["Left"]);
    assert_eq!(bindings.get("square"), ["A", "PadDpadLeft"]);

    let mut bindings = read_controls(Path::new("no such controls.ini")).unwrap();
    let before = bindings.clone();
    for source in ["Numpad0", "PadFoo", ";", ",", "!", "#", "None", ""] {
        assert_eq!(bindings.bind("square", source).unwrap_err().code, E_CONTROLS_FIELD, "{source}");
    }
    assert_eq!(bindings.bind("turbo", "W").unwrap_err().code, E_CONTROLS_FIELD);
    assert_eq!(bindings, before);
}

#[test]
fn a_written_file_reads_back_and_a_hand_edit_is_kept() {
    let path = temp("controls").join("game/controls.ini");
    fs::create_dir_all(path.parent().unwrap()).unwrap();
    fs::write(
        &path,
        "; mine\n[controls]\nCross = space # no Return\nstart = enter, pad south\nL1 = keypad 1, Left Shift\nsquare = none\n",
    )
    .unwrap();
    let bindings = read_controls(&path).unwrap();
    assert_eq!(bindings.get("cross"), ["Space"], "nothing is forced onto cross");
    assert_eq!(bindings.get("start"), ["Return", "PadA"]);
    assert_eq!(bindings.get("l"), ["Keypad 1", "Left Shift"]);
    assert_eq!(bindings.get("circle"), [""; 0], "a button the file leaves out has nothing else");
    write_controls(&path, &bindings).unwrap();
    assert_eq!(read_controls(&path).unwrap(), bindings);
    assert!(fs::read_to_string(&path).unwrap().contains("\nsquare = None\n"));
    for bad in ["[controls]\nturbo = Z\n", "cross = Numpad0\n", "cross Z\n"] {
        fs::write(&path, bad).unwrap();
        assert_eq!(read_controls(&path).unwrap_err().code, E_CONTROLS_PARSE, "{bad}");
    }
}
