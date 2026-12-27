//! What a mod changes, worked out from its files: what its compiled scripts call in the gtts library and what
//! the mod brings along. Nothing the author says counts. The launcher and the Workshop put each name into words
//! (`area.<name>` in the launcher's locales).

use std::collections::BTreeSet;
use std::fs;
use std::path::Path;

use crate::{picture, sound, texts};

/// Every area, in the order it is shown.
pub const AREAS: [&str; 14] = [
    "races", "menus", "race_display", "cars", "career", "physics", "camera", "sound", "storage", "pictures", "sounds",
    "texts", "tables", "files",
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
const READS: [&str; 26] = [
    "gameplay::opponents", "gameplay::race", "gameplay::car", "gameplay::courses",
    "ui::text", "ui::language", "ui::menuTiles",
    "cars::currentCar", "cars::carSpec", "cars::carPrice", "cars::cars", "cars::makers", "cars::colours",
    "cars::dealers", "cars::setup", "cars::setupLimits",
    "career::credits", "career::day", "career::today", "career::history", "career::statistics", "career::playerName",
    "career::challenge", "career::record", "career::standing",
    "sound::tracks",
];

/// What the argument of a function reaches into another area, by the function's `gtts:` name and the field names
/// of its argument. The call counts for its own module already; here only the other areas it names are added.
const FIELDS: [(&str, &[(&str, &str)]); 6] = [
    ("gameplay::launchRace", &[
        ("physics", "physics"),
        ("playerSetup", "cars"),
        ("playerCarId", "cars"),
        ("prizes", "career"),
        ("setup", "cars"),
    ]),
    ("gameplay::launchTimeTrial", &[("physics", "physics"), ("playerSetup", "cars"), ("carId", "cars")]),
    ("gameplay::launchDriftTrial", &[("physics", "physics"), ("playerSetup", "cars"), ("carId", "cars")]),
    ("gameplay::launchChallenge", &[
        ("physics", "physics"),
        ("playerSetup", "cars"),
        ("carId", "cars"),
        ("setup", "cars"),
    ]),
    ("gameplay::setOpponents", &[("setup", "cars")]),
    ("career::defineChampionship", &[
        ("rounds", "races"),
        ("physics", "physics"),
        ("playerSetup", "cars"),
        ("playerCarId", "cars"),
        ("carId", "cars"),
        ("setup", "cars"),
    ]),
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
    for name in &names {
        found.extend(of_call(name));
    }
    for (function, fields) in FIELDS {
        if !names.iter().any(|n| n.strip_prefix(b"gtts:") == Some(function.as_bytes())) {
            continue;
        }
        for (field, area) in fields {
            if names.iter().any(|n| *n == field.as_bytes()) {
                found.insert(area);
            }
        }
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
        Some("pictures") => picture::stem(&path).map(|_| "pictures"),
        Some("sounds") => sound::file_name(&path).map(|_| "sounds"),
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

    fn of(name: &str, fields: &[&str]) -> Vec<String> {
        let mut names = vec![name];
        names.extend_from_slice(fields);
        areas(&[("build/adc/scripts/main.adc", script(&names))])
    }

    #[test]
    fn what_changes_something_counts_and_what_only_reads_does_not() {
        let reads = script(&["gtts:career", "gtts:career::credits", "gtts:ui::text", "gtts:gameplay::car", "gtts:events::on"]);
        assert_eq!(areas(&[("build/adc/scripts/main.adc", reads)]), [""; 0]);
        let changes = script(&["gtts:physics::setPhysics", "gtts:career::addCredits", "gtts:career::addCar", "gtts:scene::setScene"]);
        assert_eq!(areas(&[("build/adc/scripts/main.adc", changes)]), ["cars", "career", "physics", "camera"]);
    }

    #[test]
    fn the_fields_a_call_is_given_count_for_the_areas_they_reach() {
        for (name, field, area) in [
            ("gtts:gameplay::launchRace", "physics", "physics"),
            ("gtts:gameplay::launchRace", "playerSetup", "cars"),
            ("gtts:gameplay::launchRace", "playerCarId", "cars"),
            ("gtts:gameplay::launchRace", "prizes", "career"),
            ("gtts:gameplay::launchRace", "setup", "cars"),
            ("gtts:gameplay::launchTimeTrial", "physics", "physics"),
            ("gtts:gameplay::launchTimeTrial", "playerSetup", "cars"),
            ("gtts:gameplay::launchTimeTrial", "carId", "cars"),
            ("gtts:gameplay::launchDriftTrial", "physics", "physics"),
            ("gtts:gameplay::launchDriftTrial", "playerSetup", "cars"),
            ("gtts:gameplay::launchDriftTrial", "carId", "cars"),
            ("gtts:gameplay::launchChallenge", "physics", "physics"),
            ("gtts:gameplay::launchChallenge", "playerSetup", "cars"),
            ("gtts:gameplay::launchChallenge", "carId", "cars"),
            ("gtts:gameplay::launchChallenge", "setup", "cars"),
            ("gtts:gameplay::setOpponents", "setup", "cars"),
            ("gtts:career::defineChampionship", "rounds", "races"),
            ("gtts:career::defineChampionship", "physics", "physics"),
            ("gtts:career::defineChampionship", "playerSetup", "cars"),
            ("gtts:career::defineChampionship", "playerCarId", "cars"),
            ("gtts:career::defineChampionship", "carId", "cars"),
            ("gtts:career::defineChampionship", "setup", "cars"),
        ] {
            assert!(of(name, &[field]).contains(&area.to_string()), "{name} with {field} must count {area}");
        }
    }

    #[test]
    fn a_call_without_the_field_does_not_count_what_the_field_would() {
        for (name, area) in [
            ("gtts:gameplay::launchRace", "physics"),
            ("gtts:gameplay::launchTimeTrial", "physics"),
            ("gtts:gameplay::launchDriftTrial", "physics"),
            ("gtts:gameplay::launchChallenge", "physics"),
            ("gtts:career::defineChampionship", "races"),
        ] {
            assert!(!of(name, &[]).contains(&area.to_string()), "{name} without fields must not count {area}");
        }
        assert_eq!(of("gtts:gameplay::launchDriftTrial", &["physics"]), ["races", "physics"]);
        assert_eq!(of("gtts:career::defineChampionship", &["rounds"]), ["races", "career"]);
        assert_eq!(of("gtts:career::defineChampionship", &["carId"]), ["cars", "career"]);
    }

    #[test]
    fn what_a_mod_brings_counts() {
        let files = [
            ("pictures/a.png", Vec::new()),
            ("Sounds/a.ogg", Vec::new()),
            ("texts/en.json", Vec::new()),
            ("build/patches/patches.json", Vec::new()),
            ("GT.VOL/piece/a.gpb", Vec::new()),
            ("icon.png", Vec::new()),
            ("scripts/main.ts", b"gtts:physics::setPhysics".to_vec()),
        ];
        assert_eq!(areas(&files), ["pictures", "sounds", "texts", "tables", "files"]);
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
