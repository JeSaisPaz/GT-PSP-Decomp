//! What a mod changes, worked out from its files: what its compiled scripts call in the gtts library and what
//! the mod brings along. Nothing the author says counts. The launcher and the Workshop put each name into words
//! (`area.<name>` in the launcher's locales).

use std::collections::BTreeSet;
use std::fs;
use std::path::Path;

use crate::{picture, sound, texts};

/// Every area, in the order it is shown.
pub const AREAS: [&str; 16] = [
    "races", "menus", "race_display", "cars", "career", "physics", "camera", "sound", "storage", "tracks", "livery",
    "pictures", "sounds", "texts", "tables", "files",
];

/// The library's modules that change something a player notices.
const MODULES: [(&str, &str); 10] = [
    ("gameplay", "races"),
    ("ui", "menus"),
    ("hud", "race_display"),
    ("cars", "cars"),
    ("career", "career"),
    ("physics", "physics"),
    ("camera", "camera"),
    ("scene", "camera"),
    ("sound", "sound"),
    ("save", "storage"),
];

/// Their functions that only read, by the names of `docs/specs/2026-12-26-gtts-1.1.d.ts`. A function that is not
/// listed here counts.
const READS: [&str; 28] = [
    "gameplay::opponents", "gameplay::race", "gameplay::car", "gameplay::courses",
    "ui::text", "ui::language", "ui::menuTiles",
    "cars::currentCar", "cars::carSpec", "cars::carPrice", "cars::cars", "cars::makers", "cars::colours",
    "cars::dealers", "cars::setup", "cars::setupLimits",
    "career::credits", "career::day", "career::today", "career::history", "career::statistics", "career::playerName",
    "career::challenge", "career::record", "career::standing",
    "sound::tracks",
    "physics::telemetry", "physics::carSetup",
];

/// Raised whenever the rules of this file would name other areas for the same files, so that the Workshop's server
/// lists its stored mods again.
pub const RULES: u32 = 5;

/// What the argument of a function can reach into other areas, whatever the script shows of it: the race may come
/// from a text, from the storage or from another mod, and then no field of it is named in the script.
const REACHES: [(&str, &[&str]); 6] = [
    ("gameplay::launchRace", &["physics", "cars", "career"]),
    ("gameplay::launchTimeTrial", &["physics", "cars"]),
    ("gameplay::launchDriftTrial", &["physics", "cars"]),
    ("gameplay::launchChallenge", &["physics", "cars"]),
    ("gameplay::setOpponents", &["cars"]),
    ("career::defineChampionship", &["races", "physics", "cars"]),
];

/// The area of a full name of the library, `gtts:<module>::<function>`.
fn of_call(name: &[u8]) -> Option<&'static str> {
    let name = std::str::from_utf8(name).ok()?.strip_prefix("gtts:")?;
    let (module, _) = name.split_once("::")?;
    if READS.contains(&name) {
        return None;
    }
    // It puts a car into the garage, whatever module it lives in.
    if name == "career::addCar" {
        return Some("cars");
    }
    MODULES.iter().find(|(m, _)| *m == module).map(|(_, area)| *area)
}

fn varint(bytes: &mut &[u8]) -> Option<u32> {
    let mut next = || {
        let (first, rest) = bytes.split_first()?;
        *bytes = rest;
        Some(u32::from(*first))
    };
    let (mut value, mut mask) = (next()?, 0x80);
    for _ in 0..3 {
        if value & mask == 0 {
            return Some(value);
        }
        value = ((value - mask) << 8) | next()?;
        mask <<= 7;
    }
    (value & mask == 0).then_some(value)
}

/// What a compiled script says: the library's names in its symbol table, which the game's loader goes by
/// (`Script::read_symbols` and `variable` in `runtime/mod/script_mods.cpp`).
fn calls(adc: &[u8], found: &mut BTreeSet<&'static str>) {
    let Some(mut rest) = adc.strip_prefix(b"ADCH012\0") else { return };
    let Some(count) = varint(&mut rest) else { return };
    let mut names = Vec::with_capacity(count as usize);
    for _ in 0..count {
        let Some((name, after)) = varint(&mut rest).and_then(|n| rest.split_at_checked(n as usize)) else { return };
        rest = after;
        names.push(name);
    }
    for name in names {
        found.extend(of_call(name));
        let function = name.strip_prefix(b"gtts:").unwrap_or_default();
        found.extend(REACHES.iter().filter(|(f, _)| f.as_bytes() == function).flat_map(|(_, areas)| *areas));
    }
}

/// Adds what one file of a mod folder says about the mod. `path` is relative to the folder, with `/`.
pub fn add_file(path: &str, bytes: &[u8], found: &mut BTreeSet<&'static str>) {
    calls(bytes, found);
    // Windows does not tell upper from lower case, so neither does this.
    let path = path.to_ascii_lowercase();
    let top = path.split_once('/').map(|(top, _)| top);
    let brings = match top {
        Some("patches") => path.ends_with(".json").then_some("tables"),
        Some("build") => (path.starts_with("build/patches/") && path.ends_with(".json")).then_some("tables"),
        Some("recipes" | "gt.vol" | "psp_game") => Some("files"),
        Some("pictures") => picture::stem(&path).or_else(|| picture::replace_stem(&path)).map(|_| "pictures"),
        Some("sounds") => sound::file_name(&path).or_else(|| sound::replace_file_name(&path)).or_else(|| sound::engine_name(&path)).map(|_| "sounds"),
        Some("cars") => path.ends_with(".gtcar").then_some("cars"),
        Some("tracks") => path.ends_with(".gttrack").then_some("tracks"),
        Some("liveries") => path.ends_with(".toml").then_some("livery"),
        Some("texts") => texts::stem(&path).map(|_| "texts"),
        _ => None,
    };
    found.extend(brings);
}

/// `found` in the order of [`AREAS`].
pub fn listed(found: &BTreeSet<&'static str>) -> Vec<String> {
    AREAS.iter().filter(|a| found.contains(*a)).map(|a| a.to_string()).collect()
}

/// The areas of a mod folder, installed or a developer's after `gtmod build`. Only compiled scripts are read;
/// what cannot be read adds nothing, and the game will not load it either.
pub fn of_dir(root: &Path) -> Vec<String> {
    let mut found = BTreeSet::new();
    let mut stack = vec![(root.to_path_buf(), String::new())];
    while let Some((dir, rel)) = stack.pop() {
        for entry in fs::read_dir(&dir).into_iter().flatten().flatten() {
            let name = entry.file_name().to_string_lossy().into_owned();
            let child = if rel.is_empty() { name.clone() } else { format!("{rel}/{name}") };
            let Ok(kind) = entry.file_type() else { continue };
            if kind.is_dir() {
                if !matches!(name.as_str(), ".git" | "node_modules" | "target") {
                    stack.push((entry.path(), child));
                }
            } else if kind.is_file() {
                let compiled = child.to_ascii_lowercase().ends_with(".adc");
                let bytes = compiled.then(|| fs::read(entry.path()).ok()).flatten().unwrap_or_default();
                add_file(&child, &bytes, &mut found);
            }
        }
    }
    listed(&found)
}

#[cfg(test)]
mod tests {
    use super::*;

    fn script(names: &[&str]) -> Vec<u8> {
        let mut out = b"ADCH012\0".to_vec();
        out.push(names.len() as u8);
        for name in names {
            // The two-byte form of a number, which names of 128 bytes and more use.
            out.extend([0x80, name.len() as u8]);
            out.extend(name.as_bytes());
        }
        out
    }

    fn areas(files: &[(&str, Vec<u8>)]) -> Vec<String> {
        let mut found = BTreeSet::new();
        for (path, bytes) in files {
            add_file(path, bytes, &mut found);
        }
        listed(&found)
    }

    #[test]
    fn what_changes_something_counts_and_what_only_reads_does_not() {
        let reads = script(&["gtts:career", "gtts:career::credits", "gtts:ui::text", "gtts:gameplay::car", "gtts:events::on", "gtts:physics::telemetry", "gtts:physics::carSetup"]);
        assert_eq!(areas(&[("build/adc/scripts/main.adc", reads)]), [""; 0]);
        assert_eq!(areas(&[("build/adc/scripts/main.adc", script(&["gtts:physics::setTyreForces"]))]), ["physics"]);
        let changes = script(&["gtts:physics::setPhysics", "gtts:career::addCredits", "gtts:career::addCar", "gtts:scene::setScene"]);
        assert_eq!(areas(&[("build/adc/scripts/main.adc", changes)]), ["cars", "career", "physics", "camera"]);
    }

    #[test]
    fn a_race_counts_for_all_it_can_change_however_it_is_described() {
        // The race may come from a text, from the storage or from another mod: no field is named in the script.
        let hidden = script(&["gtts:json::parse", "gtts:gameplay::launchRace"]);
        assert_eq!(areas(&[("build/adc/scripts/main.adc", hidden)]), ["races", "cars", "career", "physics"]);
        for (name, expected) in [
            ("gtts:gameplay::launchTimeTrial", &["races", "cars", "physics"][..]),
            ("gtts:gameplay::launchDriftTrial", &["races", "cars", "physics"]),
            ("gtts:gameplay::launchChallenge", &["races", "cars", "physics"]),
            ("gtts:gameplay::setOpponents", &["races", "cars"]),
            ("gtts:career::defineChampionship", &["races", "cars", "career", "physics"]),
            ("gtts:gameplay::setLapLimit", &["races"]),
        ] {
            assert_eq!(areas(&[("build/adc/scripts/main.adc", script(&[name]))]), expected, "{name}");
        }
    }

    #[test]
    fn what_a_mod_brings_counts() {
        let files = [
            ("pictures/a.png", Vec::new()),
            ("Sounds/a.ogg", Vec::new()),
            ("cars/a.gtcar", Vec::new()),
            ("tracks/harbour.gttrack", Vec::new()),
            ("Liveries/a.toml", Vec::new()),
            ("texts/en.json", Vec::new()),
            ("build/patches/patches.json", Vec::new()),
            ("GT.VOL/piece/a.gpb", Vec::new()),
            ("icon.png", Vec::new()),
            ("scripts/main.ts", b"gtts:physics::setPhysics".to_vec()),
        ];
        assert_eq!(areas(&files), ["cars", "tracks", "livery", "pictures", "sounds", "texts", "tables", "files"]);
    }

    #[test]
    fn a_damaged_script_says_nothing() {
        let mut cut = script(&["gtts:hud::show"]);
        cut.truncate(cut.len() - 1);
        for bad in [cut, b"ADCH012\0\xff".to_vec(), b"ADCH012\0\x05\xff\xff\xff\xff".to_vec()] {
            assert_eq!(areas(&[("a.adc", bad)]), [""; 0]);
        }
    }
}
