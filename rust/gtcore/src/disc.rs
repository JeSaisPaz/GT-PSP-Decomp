//! Is this disc image the one GT Beyond runs? Reads only; nothing is written anywhere.
//!
//! The only supported disc is the EU Gran Turismo PSP, `UCES01245` version 2.00. Another disc is
//! named from its `PARAM.SFO`; the right disc is then checked file by file against known sizes and
//! SHA-256 values, so a damaged or half-made copy is caught before anything is built from it.

use std::fs::File;
use std::io::{Read, Seek, SeekFrom};
use std::path::Path;
use std::sync::atomic::{AtomicBool, Ordering};

use serde::Serialize;
use sha2::{Digest, Sha256};

use crate::converters::{E_SOURCE_IO, iso_lookup};
use crate::job::E_CANCELLED;
use crate::{CoreError, Result};

pub const DISC_ID: &str = "UCES01245";
pub const DISC_VERSION: &str = "2.00";

#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
pub struct DiscInfo {
    pub disc_id: String,
    pub version: String,
    pub title: String,
}

/// A file the right disc must hold: path under `PSP_GAME/`, size and SHA-256.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct DiscFile {
    pub path: &'static str,
    pub size: u64,
    pub sha256: &'static str,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
#[serde(tag = "result", rename_all = "snake_case")]
pub enum DiscCheck {
    Ok(DiscInfo),
    WrongDisc(DiscInfo),
    NotPsp,
    Damaged { file: String },
}

pub const REQUIRED_FILES: &[DiscFile] = &[
    DiscFile {
        path: "PARAM.SFO",
        size: 564,
        sha256: "75b48b7a230eb74e8e36546066ae6d153369e9e2cbda0b7fe160cf75f6bea426",
    },
    DiscFile {
        path: "SYSDIR/EBOOT.BIN",
        size: 7_058_320,
        sha256: "fb9d1832394d5692a550ef568ea6b472b5643532bdc1e2be9625382086b59932",
    },
    DiscFile {
        path: "USRDIR/GT.VOL",
        size: 1_053_487_104,
        sha256: "cec270722e48f713a5773701b0cd34486764ff0edcb9f54827c72870e73b335b",
    },
];

/// Check `iso`. `progress(done, total)` counts the bytes of `expected` hashed so far.
pub fn check_disc(
    iso: &Path,
    expected: &[DiscFile],
    progress: &mut dyn FnMut(u64, u64),
    cancel: &AtomicBool,
) -> Result<DiscCheck> {
    let cancelled = || -> Result<()> {
        if cancel.load(Ordering::Relaxed) {
            return Err(CoreError::new(E_CANCELLED, "cancelled"));
        }
        Ok(())
    };
    cancelled()?;
    let mut file = File::open(iso).map_err(|e| CoreError::new(E_SOURCE_IO, format!("{}: {e}", iso.display())))?;
    let Some(info) = disc_info(&mut file) else {
        return Ok(DiscCheck::NotPsp);
    };
    if info.disc_id != DISC_ID || info.version != DISC_VERSION {
        return Ok(DiscCheck::WrongDisc(info));
    }

    let total = expected.iter().map(|f| f.size).sum();
    let mut done = 0;
    let mut chunk = vec![0u8; 1 << 20];
    for wanted in expected {
        let damaged = || Ok(DiscCheck::Damaged { file: wanted.path.to_string() });
        let Ok((extent, length)) = iso_lookup(&mut file, &format!("PSP_GAME/{}", wanted.path)) else {
            return damaged();
        };
        if length as u64 != wanted.size || file.seek(SeekFrom::Start(extent * 2048)).is_err() {
            return damaged();
        }
        let mut hasher = Sha256::new();
        let mut left = wanted.size;
        while left > 0 {
            cancelled()?;
            let part = &mut chunk[..left.min(1 << 20) as usize];
            // A short read is a truncated image.
            if file.read_exact(part).is_err() {
                return damaged();
            }
            hasher.update(&*part);
            left -= part.len() as u64;
            done += part.len() as u64;
            progress(done, total);
        }
        let digest: String = hasher.finalize().iter().map(|b| format!("{b:02x}")).collect();
        if digest != wanted.sha256 {
            return damaged();
        }
    }
    Ok(DiscCheck::Ok(info))
}

/// `PSP_GAME/PARAM.SFO` of a PSP disc image; `None` for anything else.
fn disc_info(file: &mut File) -> Option<DiscInfo> {
    let (extent, length) = iso_lookup(file, "PSP_GAME/PARAM.SFO").ok()?;
    if length > 64 << 10 {
        return None;
    }
    let mut sfo = vec![0u8; length];
    file.seek(SeekFrom::Start(extent * 2048)).ok()?;
    file.read_exact(&mut sfo).ok()?;
    Some(DiscInfo {
        disc_id: sfo_string(&sfo, "DISC_ID")?,
        version: sfo_string(&sfo, "DISC_VERSION")?,
        title: sfo_string(&sfo, "TITLE").unwrap_or_default(),
    })
}

/// A string value of a PARAM.SFO. Every offset comes from the disc and is bounds-checked.
fn sfo_string(sfo: &[u8], name: &str) -> Option<String> {
    let u16_at = |at: usize| Some(u16::from_le_bytes(sfo.get(at..at.checked_add(2)?)?.try_into().ok()?) as usize);
    let u32_at = |at: usize| Some(u32::from_le_bytes(sfo.get(at..at.checked_add(4)?)?.try_into().ok()?) as usize);
    if sfo.get(..4)? != b"\0PSF" {
        return None;
    }
    let (keys, data) = (u32_at(8)?, u32_at(12)?);
    for entry in 0..u32_at(16)? {
        let at = entry.checked_mul(16)?.checked_add(20)?;
        let key = sfo.get(keys.checked_add(u16_at(at)?)?..)?.split(|&b| b == 0).next()?;
        if key == name.as_bytes() {
            let start = data.checked_add(u32_at(at + 12)?)?;
            let value = sfo.get(start..start.checked_add(u32_at(at + 4)?)?)?.split(|&b| b == 0).next()?;
            return Some(String::from_utf8_lossy(value).into_owned());
        }
    }
    None
}
