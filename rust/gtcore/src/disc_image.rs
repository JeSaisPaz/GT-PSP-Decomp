//! Which disc an image the player picked is: its boot program, its `VER` and the hash that names one version of it
//! (`[[disc.versions]] part` in `mod.toml`). Only plain `.iso` images of PlayStation 2 discs are read, and no more
//! of one than a few hundred KiB, however large the image says its files are.

use std::fs::File;
use std::io::{Read, Seek, SeekFrom};
use std::path::Path;

use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};

use crate::converters::iso_lookup;
use crate::{CoreError, Result};

/// The file cannot be read at all: moved, or its drive is not there.
pub const E_DISC_GONE: &str = "E_DISC_GONE";
/// Not an `.iso` image; the player is told to turn it into one.
pub const E_DISC_NOT_ISO: &str = "E_DISC_NOT_ISO";
/// An image, but not of a PlayStation 2 disc.
pub const E_DISC_NOT_GAME: &str = "E_DISC_NOT_GAME";

const SECTOR: u64 = 2048;
/// What of the boot program counts.
const MAX_BOOT: u64 = 8 << 20;
/// What of the volume counts: the start of the largest file of the root folder, where its index begins.
const VOLUME: u64 = 128 << 10;

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct DiscImage {
    /// The boot program's name, such as `SCES_502.94`.
    pub boot: String,
    /// `VER` of SYSTEM.CNF, or empty.
    pub version: String,
    /// The volume's name, such as `GRANTURISMO3`.
    pub volume: String,
    /// SHA-256 of the volume descriptor, SYSTEM.CNF, the boot program (at most 8 MiB of it) and the first 128 KiB of
    /// the largest file of the root folder, one after the other.
    pub part: String,
}

impl DiscImage {
    /// The game as the player knows it; for a game we have no name for, the volume's.
    pub fn title(&self) -> String {
        match self.volume.as_str() {
            "GRANTURISMO3" => "Gran Turismo 3".into(),
            "GRANTURISMO4" => "Gran Turismo 4".into(),
            other => other.into(),
        }
    }

    /// `europe`, `america`, `japan` or empty, by the boot program's product code.
    pub fn region(&self) -> &'static str {
        match self.boot.get(..4) {
            Some("SCES" | "SLES") => "europe",
            Some("SCUS" | "SLUS") => "america",
            Some("SCPS" | "SLPS" | "SLPM") => "japan",
            _ => "",
        }
    }
}

/// Reads which disc `path` is.
pub fn identify(path: &Path) -> Result<DiscImage> {
    let gone = |e: std::io::Error| CoreError::new(E_DISC_GONE, format!("{}: {e}", path.display()));
    let not_iso = || CoreError::new(E_DISC_NOT_ISO, format!("{} is not an .iso image", path.display()));
    let not_game = |why: &str| {
        CoreError::new(
            E_DISC_NOT_GAME,
            format!("{} is no PlayStation 2 disc: {why}", path.display()),
        )
    };
    // A pipe or a device would block or never end.
    if !std::fs::metadata(path).map_err(gone)?.is_file() {
        return Err(not_iso());
    }
    let mut file = File::open(path).map_err(gone)?;
    let size = file.metadata().map_err(gone)?.len();
    if size < 17 * SECTOR {
        return Err(not_iso());
    }
    let pvd = bytes(&mut file, 16 * SECTOR, SECTOR, size).ok_or_else(not_iso)?;
    if &pvd[1..6] != b"CD001" {
        return Err(not_iso());
    }
    let (at, length) = find(&mut file, "SYSTEM.CNF", size).ok_or_else(|| not_game("it has no SYSTEM.CNF"))?;
    if length > SECTOR {
        return Err(not_game("its SYSTEM.CNF is too large"));
    }
    let cnf = bytes(&mut file, at, length, size).ok_or_else(|| not_game("it is cut short"))?;
    let text = String::from_utf8_lossy(&cnf);
    let value = |key: &str| {
        text.lines()
            .filter_map(|line| line.split_once('='))
            .find(|(k, _)| k.trim() == key)
            .map(|(_, v)| v.trim().to_string())
    };
    // `cdrom0:\SCES_502.94;1`
    let boot = value("BOOT2").ok_or_else(|| not_game("it names no program"))?;
    let boot = boot
        .rsplit(['\\', ':', '/'])
        .next()
        .unwrap_or_default()
        .split(';')
        .next()
        .unwrap_or_default();
    if !boot_name(boot) {
        return Err(not_game("the name of its program is none"));
    }
    let (at, length) = find(&mut file, boot, size).ok_or_else(|| not_game("its program is missing"))?;
    let program = bytes(&mut file, at, length.min(MAX_BOOT), size).ok_or_else(|| not_game("it is cut short"))?;
    let (at, length) = largest(&mut file, &pvd, size).ok_or_else(|| not_game("its folder cannot be read"))?;
    let volume = bytes(&mut file, at, length.min(VOLUME), size).ok_or_else(|| not_game("it is cut short"))?;

    let mut hash = Sha256::new();
    for part in [&pvd, &cnf, &program, &volume] {
        hash.update(part);
    }
    let shown = |text: &[u8]| {
        let text = String::from_utf8_lossy(text);
        text.chars()
            .filter(|c| c.is_ascii_graphic() || *c == ' ')
            .take(32)
            .collect::<String>()
            .trim()
            .to_string()
    };
    Ok(DiscImage {
        boot: boot.to_string(),
        version: shown(value("VER").unwrap_or_default().as_bytes()),
        volume: shown(&pvd[40..72]),
        part: hash.finalize().iter().map(|b| format!("{b:02x}")).collect(),
    })
}

/// A boot program's name: what a mod's version list may hold.
pub fn boot_name(name: &str) -> bool {
    (1..=32).contains(&name.len())
        && name
            .bytes()
            .all(|b| b.is_ascii_uppercase() || b.is_ascii_digit() || b"_.".contains(&b))
}

/// Place and length in bytes of a file of the image.
fn find(file: &mut File, name: &str, size: u64) -> Option<(u64, u64)> {
    let (sector, length) = iso_lookup(file, name).ok()?;
    let at = sector.checked_mul(SECTOR)?;
    let length = length as u64;
    (at.checked_add(length)? <= size).then_some((at, length))
}

/// `length` bytes at `at`, where the image has them. `length` is bounded by the caller.
fn bytes(file: &mut File, at: u64, length: u64, size: u64) -> Option<Vec<u8>> {
    if at.checked_add(length)? > size {
        return None;
    }
    let mut out = vec![0; usize::try_from(length).ok()?];
    file.seek(SeekFrom::Start(at)).ok()?;
    file.read_exact(&mut out).ok()?;
    Some(out)
}

/// The largest file of the root folder.
fn largest(file: &mut File, pvd: &[u8], size: u64) -> Option<(u64, u64)> {
    let u32_at = |b: &[u8], at: usize| {
        b.get(at..at + 4)
            .map(|v| u32::from_le_bytes(v.try_into().expect("4 bytes")))
    };
    let root = &pvd[156..190];
    let length = u64::from(u32_at(root, 10)?);
    // As `iso_lookup` bounds folders.
    if length > 4 << 20 {
        return None;
    }
    let folder = bytes(file, u64::from(u32_at(root, 2)?) * SECTOR, length, size)?;
    let (mut at, mut found) = (0, None::<(u64, u64)>);
    while at < folder.len() {
        let record = usize::from(folder[at]);
        if record == 0 {
            at = (at / SECTOR as usize + 1) * SECTOR as usize;
            continue;
        }
        let entry = folder.get(at..at + record).filter(|_| record >= 34)?;
        let (place, length) = (u64::from(u32_at(entry, 2)?) * SECTOR, u64::from(u32_at(entry, 10)?));
        let is_file = entry[25] & 2 == 0;
        if is_file && place.saturating_add(length) <= size && found.is_none_or(|(_, most)| length > most) {
            found = Some((place, length));
        }
        at += record;
    }
    found
}
