//! Is this disc image the one GT Beyond runs? Reads only; nothing is written anywhere.
//!
//! The only supported disc is the EU Gran Turismo PSP, `UCES01245` version 2.00: the UMD, or a
//! release in the PlayStation Store. Those hold the same program and data, but Sony packed the
//! executable anew for each, and `PARAM.SFO` asks for another firmware. Another disc is named from
//! its `PARAM.SFO`; what the game runs on is then checked against known sizes and SHA-256 values,
//! so a damaged or half-made copy is caught before anything is built from it.

use std::fs::File;
use std::io::{Read, Seek, SeekFrom};
use std::path::Path;
use std::sync::atomic::{AtomicBool, Ordering};

use serde::Serialize;
use sha2::{Digest, Sha256};

use crate::converters::{E_SOURCE_IO, iso_lookup};
use crate::job::E_CANCELLED;
use crate::psp_module::unpack_executable;
use crate::{CoreError, Result, sha256_hex};

pub const DISC_ID: &str = "UCES01245";
pub const DISC_VERSION: &str = "2.00";

#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
pub struct DiscInfo {
    pub disc_id: String,
    pub version: String,
    pub title: String,
}

/// A file the right disc must hold: path under `PSP_GAME/` and size.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct DiscFile {
    pub path: &'static str,
    pub size: u64,
    pub content: Content,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Content {
    /// The same in every release: its SHA-256.
    Exact(&'static str),
    /// An encrypted executable: the SHA-256 of the program inside.
    Program(&'static str),
    /// Differs between the releases and matters to nobody; `size` is only the usual one.
    Any,
}

impl DiscFile {
    /// Whether a file of `size` bytes can be this one.
    pub fn fits(&self, size: u64) -> bool {
        size == self.size || self.content == Content::Any
    }
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
#[serde(tag = "result", rename_all = "snake_case")]
pub enum DiscCheck {
    Ok(DiscInfo),
    WrongDisc(DiscInfo),
    NotPsp,
    Damaged { file: String },
}

pub const EXECUTABLE: DiscFile = DiscFile {
    path: "SYSDIR/EBOOT.BIN",
    size: 7_058_320,
    content: Content::Program(PROGRAM),
};
const PROGRAM: &str = "c180bce289ca61a90b0f71255656922960f17e544f2bce98acacacff6c92ad3c";

/// Whether `elf` is the program the game is made from.
pub fn is_the_executable(elf: &[u8]) -> bool {
    sha256_hex(elf) == PROGRAM
}

pub const REQUIRED_FILES: &[DiscFile] = &[
    DiscFile { path: "PARAM.SFO", size: 564, content: Content::Any },
    EXECUTABLE,
    DiscFile {
        path: "USRDIR/GT.VOL",
        size: 1_053_487_104,
        content: Content::Exact("cec270722e48f713a5773701b0cd34486764ff0edcb9f54827c72870e73b335b"),
    },
];

/// Whether `encrypted` opens and holds the program with this SHA-256.
pub fn holds_program(encrypted: &[u8], sha256: &str) -> bool {
    unpack_executable(encrypted).is_ok_and(|elf| sha256_hex(&elf) == sha256)
}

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
        if !wanted.fits(length as u64) || file.seek(SeekFrom::Start(extent * 2048)).is_err() {
            return damaged();
        }
        let mut hasher = Sha256::new();
        let mut program = Vec::new();
        let mut left = length as u64;
        while left > 0 {
            cancelled()?;
            let part = &mut chunk[..left.min(1 << 20) as usize];
            // A short read is a truncated image.
            if file.read_exact(part).is_err() {
                return damaged();
            }
            match wanted.content {
                Content::Exact(_) => hasher.update(&*part),
                Content::Program(_) => program.extend_from_slice(part),
                Content::Any => {}
            }
            left -= part.len() as u64;
            done += part.len() as u64;
            progress(done, total);
        }
        let right = match wanted.content {
            Content::Exact(sha256) => hasher.finalize().iter().map(|b| format!("{b:02x}")).collect::<String>() == sha256,
            Content::Program(sha256) => holds_program(&program, sha256),
            Content::Any => true,
        };
        if !right {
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
