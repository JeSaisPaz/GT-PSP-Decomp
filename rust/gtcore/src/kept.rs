//! What the launcher makes for the game from a mod and keeps for the next start: the cars of liveries, the files of tracks.
//!
//! In the cache folder each lies under the hash of all it is made from, `<sha256>/...`, and `<mod id>.<its id>.txt` names
//! that folder to the game. Several launchers may be at it.

use std::collections::BTreeMap;
use std::fs::{self, File};
use std::io::{self, Write};
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicU32, Ordering};
use std::time::{Duration, SystemTime};

use sha2::{Digest, Sha256};

use crate::settings::write_atomic;
use crate::{CoreError, Result};

/// The names and lengths of the other files: written last.
const LIST: &str = "files.json";
/// Of the files that say why something was not made.
const FAILED: &str = ".failed.log";
/// What no start has used for so long goes.
const KEPT: Duration = Duration::from_secs(30 * 24 * 3600);
/// What failed is tried again after so long.
const TRIED: Duration = Duration::from_secs(7 * 24 * 3600);

/// What took too long: the PC may only have been busy, so it is tried again after a day.
const SLOW: Duration = Duration::from_secs(24 * 3600);
/// A folder of a launcher that did not finish.
const UNFINISHED: Duration = Duration::from_secs(24 * 3600);

/// A cache folder, and the code of what could not be written there.
#[derive(Debug, Clone, Copy)]
pub struct Kept<'a> {
    pub folder: &'a Path,
    pub io: &'static str,
}

impl Kept<'_> {
    /// Whether all of `key` is there.
    pub fn whole(&self, key: &str) -> bool {
        let folder = self.folder.join(key);
        let list = fs::read(folder.join(LIST)).ok().and_then(|text| serde_json::from_slice::<BTreeMap<String, u64>>(&text).ok());
        list.is_some_and(|list| list.iter().all(|(name, length)| fs::metadata(folder.join(name)).is_ok_and(|m| m.is_file() && m.len() == *length)))
    }

    /// Writes `files` beside the place of `key` and moves them there as a whole. Their names may have one folder.
    pub fn keep(&self, key: &str, files: &[(String, &[u8])]) -> Result<()> {
        static NEXT: AtomicU32 = AtomicU32::new(0);
        let place = self.folder.join(key);
        let part = self.folder.join(format!("{key}.{}-{}.part", std::process::id(), NEXT.fetch_add(1, Ordering::Relaxed)));
        let list: BTreeMap<&str, u64> = files.iter().map(|(name, bytes)| (name.as_str(), bytes.len() as u64)).collect();
        let list = serde_json::to_vec(&list).expect("names and numbers");
        let write = || -> io::Result<()> {
            fs::create_dir_all(&part)?;
            // On the disk before the folder has its name: the PC may be switched off at any time.
            for (name, bytes) in files.iter().map(|(name, bytes)| (name.as_str(), *bytes)).chain([(LIST, &list[..])]) {
                let path = part.join(name);
                fs::create_dir_all(path.parent().expect("in the folder"))?;
                let mut file = File::create(path)?;
                file.write_all(bytes)?;
                file.sync_all()?;
            }
            if place.exists() && !self.whole(key) {
                fs::remove_dir_all(&place)?;
            }
            fs::rename(&part, &place)
        };
        let written = write();
        if written.is_err() {
            let _ = fs::remove_dir_all(&part);
            // Another launcher was first.
            if self.whole(key) {
                return Ok(());
            }
        }
        written.map_err(|e| self.failed(&place, e))
    }

    fn pointer(&self, mod_id: &str, id: &str) -> PathBuf {
        self.folder.join(format!("{mod_id}.{id}.txt"))
    }

    /// Tells the game where `id` of the mod is, and notes that it is in use.
    pub fn point(&self, mod_id: &str, id: &str, key: &str) -> Result<()> {
        let pointer = self.pointer(mod_id, id);
        let said = || fs::read(&pointer).is_ok_and(|text| text == key.as_bytes());
        // Another launcher may write the same at the same moment.
        if !said() && let Err(e) = write_atomic(&pointer, key.as_bytes()) && !said() {
            return Err(self.failed(&pointer, e));
        }
        let list = self.folder.join(key).join(LIST);
        // Not being able to is no reason to leave it out.
        let _ = File::options().write(true).open(&list).and_then(|file| file.set_modified(SystemTime::now()));
        Ok(())
    }

    /// The game must not find what was `id` of the mod before.
    pub fn unpoint(&self, mod_id: &str, id: &str) {
        let _ = fs::remove_file(self.pointer(mod_id, id));
    }

    /// Nor anything else of the mod.
    pub fn unpoint_all(&self, mod_id: &str) {
        for path in entries(self.folder) {
            let name = path.file_name().unwrap_or_default().to_string_lossy();
            let id = name.strip_prefix(mod_id).and_then(|rest| rest.strip_prefix('.')).and_then(|rest| rest.strip_suffix(".txt"));
            // An id of a mod may have dots, one of what it holds has none.
            if id.is_some_and(|id| !id.contains('.')) {
                let _ = fs::remove_file(&path);
            }
        }
    }

    fn note(&self, key: &str) -> PathBuf {
        self.folder.join(format!("{key}{FAILED}"))
    }

    /// The next starts say the same of `key` without trying. When this cannot be written they try again.
    pub fn failed_for(&self, key: &str, error: &CoreError) {
        let _ = write_atomic(&self.note(key), format!("{}\n{}", error.code, error.message).as_bytes());
    }


    /// `Err` when an earlier start could not make it.
    pub fn tried(&self, key: &str) -> Result<()> {
        self.tried_slow(key, "")
    }

    /// `Err` when an earlier start could not make it; an error of the code `slow` is remembered for a day only.
    pub fn tried_slow(&self, key: &str, slow: &str) -> Result<()> {
        let note = self.note(key);
        match fs::read_to_string(&note).ok().as_deref().and_then(|text| text.split_once('\n')) {
            Some((code, why))
                if !older(&note, SystemTime::now(), if code == slow { SLOW } else { TRIED }) =>
            {
                Err(CoreError::new(code, why))
            }
            _ => Ok(()),
        }
    }

    /// Removes what no start used for [`KEPT`], what was left half written, and the names of what is gone.
    pub fn forget(&self) {
        let now = SystemTime::now();
        let older = |path: &Path, than: Duration| older(path, now, than);
        for path in entries(self.folder) {
            let name = path.file_name().unwrap_or_default().to_string_lossy().into_owned();
            let half = name.ends_with(".part") && older(&path, UNFINISHED);
            let unused = is_key(&name) && (older(&path.join(LIST), KEPT) || !path.join(LIST).is_file() && older(&path, UNFINISHED));
            if half || unused {
                let _ = fs::remove_dir_all(&path);
            } else if name.ends_with(FAILED) && older(&path, TRIED) {
                let _ = fs::remove_file(&path);
            }
        }
        for path in entries(self.folder).into_iter().filter(|path| path.extension().is_some_and(|end| end == "txt")) {
            let there = fs::read_to_string(&path).is_ok_and(|key| is_key(&key) && self.folder.join(key).is_dir());
            if !there {
                let _ = fs::remove_file(&path);
            }
        }
    }

    fn failed(&self, path: &Path, e: io::Error) -> CoreError {
        CoreError::new(self.io, format!("{}: {e}", path.display()))
    }
}

fn entries(folder: &Path) -> Vec<PathBuf> {
    fs::read_dir(folder).into_iter().flatten().flatten().map(|entry| entry.path()).collect()
}

fn older(path: &Path, now: SystemTime, than: Duration) -> bool {
    let changed = fs::metadata(path).and_then(|m| m.modified());
    changed.is_ok_and(|at| now.duration_since(at).is_ok_and(|age| age > than))
}

fn is_key(name: &str) -> bool {
    name.len() == 64 && name.bytes().all(|b| matches!(b, b'0'..=b'9' | b'a'..=b'f'))
}

/// The hash of what something is made from, `maker` being the number of what makes it.
pub struct Key(Sha256);

impl Key {
    pub fn new(maker: u32) -> Self {
        let mut key = Self(Sha256::new());
        key.add(&maker.to_le_bytes());
        key
    }

    pub fn add(&mut self, bytes: &[u8]) {
        self.0.update((bytes.len() as u64).to_le_bytes());
        self.0.update(bytes);
    }

    pub fn text(self) -> String {
        self.0.finalize().iter().map(|b| format!("{b:02x}")).collect()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn what_was_only_slow_is_tried_again_the_next_day() {
        let folder = std::env::temp_dir().join(format!("gt-kept-{}", std::process::id()));
        fs::create_dir_all(&folder).unwrap();
        let kept = Kept { folder: &folder, io: "E_IO" };
        for (code, after_a_day) in [("E_SLOW", true), ("E_BROKEN", false)] {
            kept.failed_for(code, &CoreError::new(code, "why"));
            assert_eq!(kept.tried_slow(code, "E_SLOW").unwrap_err().code, code);
            let yesterday = SystemTime::now() - SLOW - Duration::from_secs(60);
            File::options().write(true).open(kept.note(code)).unwrap().set_modified(yesterday).unwrap();
            assert_eq!(kept.tried_slow(code, "E_SLOW").is_ok(), after_a_day, "{code}");
        }
        fs::remove_dir_all(&folder).unwrap();
    }
}
