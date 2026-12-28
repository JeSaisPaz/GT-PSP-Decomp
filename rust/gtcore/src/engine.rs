//! The engine sound a mod gives a car (`engine` of gtts:data's addCar and setCarModel): an engine of the game, changed, or
//! the mod's own recordings. What the game would refuse (`runtime/mod/tables/engine_files.cpp`) is refused here first.

use serde_json::{Map, Value};

use crate::sound;

pub const MAX_LOOPS: usize = 16;
pub const MAX_GEARS: usize = 8;
pub const MIN_LOOP_SECONDS: f64 = 0.05;

/// A recording an engine names, and what for (`on[2]`).
#[derive(Debug, PartialEq)]
pub struct Recording {
    pub place: String,
    pub file: String,
    /// It plays round and round; not the sound of a gear change.
    pub looped: bool,
}

fn number(value: &Value, place: &str, low: f64, high: f64) -> Result<f64, String> {
    value
        .as_f64()
        .filter(|n| (low..=high).contains(n))
        .ok_or_else(|| format!("{place} must be a number from {low} to {high}"))
}

fn file(value: Option<&Value>, place: &str, looped: bool, out: &mut Vec<Recording>) -> Result<(), String> {
    let path = value.and_then(Value::as_str).unwrap_or_default();
    if sound::engine_name(path).is_none_or(|name| !name.split('/').all(sound::valid_name)) {
        return Err(format!("{place} must be a recording of the mod: \"sounds/engine/<name>.wav\" or \".ogg\", one folder in between is allowed"));
    }
    out.push(Recording { place: place.to_string(), file: path.to_string(), looped });
    Ok(())
}

fn loops(value: &Value, place: &str, out: &mut Vec<Recording>) -> Result<(), String> {
    let list = value
        .as_array()
        .filter(|l| (1..=MAX_LOOPS).contains(&l.len()))
        .ok_or_else(|| format!("{place} must be a list of 1 to {MAX_LOOPS} recordings, each {{ rpm, file }}"))?;
    let mut speeds = Vec::new();
    for (i, one) in list.iter().enumerate() {
        let place = format!("{place}[{i}]");
        let one = one.as_object().ok_or_else(|| format!("{place} must be {{ rpm, file }}"))?;
        if let Some(name) = one.keys().find(|k| !matches!(k.as_str(), "rpm" | "file")) {
            return Err(format!("{place} has no field {name}"));
        }
        let rpm = one.get("rpm").and_then(Value::as_i64).filter(|n| (200..=20000).contains(n));
        let rpm = rpm.ok_or_else(|| format!("{place}.rpm must be the engine speed of the recording, a whole number from 200 to 20000"))?;
        if speeds.contains(&rpm) {
            return Err(format!("{place}.rpm: there is a recording at {rpm} already"));
        }
        speeds.push(rpm);
        file(one.get("file"), &format!("{place}.file"), true, out)?;
    }
    Ok(())
}

fn set(object: &Map<String, Value>, place: &str, out: &mut Vec<Recording>) -> Result<(), String> {
    let on = object.get("on").ok_or_else(|| format!("{place}on is missing: the recordings with the foot on the gas"))?;
    loops(on, &format!("{place}on"), out)?;
    object.get("off").map_or(Ok(()), |off| loops(off, &format!("{place}off"), out))
}

/// The recordings the engine names, or why it is none.
pub fn check(engine: &Value) -> Result<Vec<Recording>, String> {
    let object = engine.as_object().ok_or("it must be an object")?;
    let mut out = Vec::new();
    if let Some(like) = object.get("like") {
        if like.as_str().is_none_or(|id| id.is_empty() || id.len() > 64) {
            return Err("like must be the id of a car of the game".to_string());
        }
        for (name, value) in object {
            match name.as_str() {
                "like" => {}
                "pitch" => _ = number(value, name, 0.25, 4.0)?,
                "volume" | "exhaust" => _ = number(value, name, 0.0, 2.0)?,
                "turbo" => _ = number(value, name, 0.0, 4.0).map_err(|e| format!("{e}; a recording of a turbo goes with your own recordings, without like"))?,
                "shiftRpm" => _ = number(value, name, -10000.0, 10000.0)?,
                "on" | "off" | "gears" | "shift" | "blowOff" => {
                    return Err(format!("{name} does not go with like: an engine is one of the game or made of your own recordings"));
                }
                _ => return Err(format!("there is no field {name}")),
            }
        }
        return Ok(out);
    }
    if !object.contains_key("on") {
        return Err("it needs like, a car of the game, or on, your own recordings".to_string());
    }
    set(object, "", &mut out)?;
    for (name, value) in object {
        match name.as_str() {
            "on" | "off" => {}
            "volume" => _ = number(value, name, 0.0, 2.0)?,
            "gears" => {
                let gears = value.as_object().ok_or("gears must be an object: { 1: { on, off }, 2: ... }")?;
                for (gear, one) in gears {
                    if !matches!(gear.as_bytes(), [b'1'..=b'8']) {
                        return Err(format!("gears: a gear is 1 to {MAX_GEARS}, not {gear}"));
                    }
                    let one = one.as_object().ok_or_else(|| format!("gears.{gear} must be {{ on, off }}"))?;
                    if let Some(name) = one.keys().find(|k| !matches!(k.as_str(), "on" | "off")) {
                        return Err(format!("gears.{gear} has no field {name}"));
                    }
                    set(one, &format!("gears.{gear}."), &mut out)?;
                }
            }
            "shift" | "blowOff" => file(Some(value), name, false, &mut out)?,
            "turbo" => file(Some(value), name, true, &mut out)?,
            "pitch" | "exhaust" | "shiftRpm" => return Err(format!("{name} changes an engine of the game: it needs like")),
            _ => return Err(format!("there is no field {name}")),
        }
    }
    Ok(out)
}

/// What is wrong with the files an engine names. `read` gives the bytes of a file of the mod.
pub fn check_files(recordings: &[Recording], read: impl Fn(&str) -> Option<Vec<u8>>) -> Result<(), String> {
    let mut all = 0.0;
    for r in recordings {
        let bytes = read(&r.file).ok_or_else(|| format!("{}: the mod has no file {}", r.place, r.file))?;
        let seconds = sound::check_engine(&r.file, &bytes).map_err(|why| format!("{}: {}: {why}", r.place, r.file))?;
        if r.looped && seconds < MIN_LOOP_SECONDS {
            return Err(format!("{}: {}: a loop of {seconds:.3} seconds is too short; 1 to 3 seconds sound good", r.place, r.file));
        }
        all += seconds;
    }
    if all > sound::MAX_ENGINE_SECONDS {
        return Err(format!("its recordings are {all:.0} seconds long together; {} are allowed", sound::MAX_ENGINE_SECONDS));
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;
    use serde_json::json;

    fn refused(engine: Value) -> String {
        check(&engine).unwrap_err()
    }

    #[test]
    fn an_engine_of_the_game_or_own_recordings() {
        assert_eq!(check(&json!({ "like": "viper_gts_99", "pitch": 1.2, "turbo": 0, "shiftRpm": -500 })), Ok(vec![]));
        let own = check(&json!({
            "on": [{ "rpm": 1000, "file": "sounds/engine/v8/on_1000.wav" }], "shift": "sounds/engine/clack.ogg",
            "gears": { "2": { "on": [{ "rpm": 900, "file": "sounds/engine/v8/2_900.ogg" }] } }
        }));
        let own: Vec<_> = own.unwrap().into_iter().map(|r| (r.place, r.looped)).collect();
        assert_eq!(own, [("on[0].file".into(), true), ("gears.2.on[0].file".into(), true), ("shift".into(), false)]);
    }

    #[test]
    fn faults_name_their_place() {
        let one = |rpm: Value, file: &str| json!({ "on": [{ "rpm": rpm, "file": file }] });
        assert!(refused(json!({})).contains("like"));
        assert!(refused(one(json!(1000), "sounds/a.wav")).starts_with("on[0].file"));
        assert!(refused(one(json!(1000), "sounds/engine/../a.wav")).starts_with("on[0].file"));
        assert!(refused(one(json!(1000), "sounds/engine/a/b/c.wav")).starts_with("on[0].file"));
        assert!(refused(one(json!(100), "sounds/engine/a.wav")).starts_with("on[0].rpm"));
        assert!(refused(one(json!(1000.5), "sounds/engine/a.wav")).starts_with("on[0].rpm"));
        let twice = json!({ "rpm": 1000, "file": "sounds/engine/a.wav" });
        assert!(refused(json!({ "on": [twice, twice] })).starts_with("on[1].rpm"));
        assert!(refused(json!({ "on": [twice], "gears": { "9": { "on": [twice] } } })).contains("not 9"));
        assert!(refused(json!({ "on": [twice], "pitch": 2 })).contains("like"));
        assert!(refused(json!({ "like": "a", "pitch": 9 })).starts_with("pitch"));
        assert!(refused(json!({ "like": "a", "on": [twice] })).starts_with("on"));
    }

    #[test]
    fn files_are_there_and_short_enough() {
        let wave = |seconds: u32| {
            let mut out = b"RIFF\0\0\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x40\x1f\0\0\x80\x3e\0\0\x02\0\x10\0data".to_vec();
            out.extend((seconds * 16000).to_le_bytes());
            out.resize(out.len() + seconds as usize * 16000, 0);
            out
        };
        let many = |n: usize| -> Vec<_> {
            (0..n).map(|i| Recording { place: format!("on[{i}]"), file: "sounds/engine/a.wav".into(), looped: true }).collect()
        };
        assert_eq!(check_files(&many(30), |_| Some(wave(10))), Ok(()));
        assert!(check_files(&many(31), |_| Some(wave(10))).unwrap_err().contains("310"));
        assert!(check_files(&many(1), |_| Some(wave(11))).unwrap_err().contains("10 seconds"));
        assert!(check_files(&many(1), |_| Some(wave(0))).is_err());
        assert!(check_files(&many(1), |_| None).unwrap_err().contains("no file sounds/engine/a.wav"));
    }
}
