//! Shared mod platform core: `mod.toml` manifest, mod resolver and the
//! persisted `profile.resolved.json` format.

pub mod approval;
pub mod archive;
pub mod areas;
pub mod art;
pub mod car_numbers;
pub mod controls;
pub mod converters;
pub mod delta;
pub mod disc;
pub mod disc_content;
pub mod disc_image;
pub mod engine;
pub mod installer;
pub mod job;
pub mod kept;
pub mod launch;
pub mod livery;
pub mod manifest;
pub mod mod_cars;
pub mod package;
pub mod picture;
pub mod profile;
pub mod psp_module;
pub mod recipe;
pub mod resolver;
pub mod saves;
pub mod scan;
pub mod sound;
pub mod stamp;
pub mod settings;
pub mod table_patch;
pub mod texts;
pub mod track;

use std::fmt;

use serde::Serialize;
use sha2::{Digest, Sha256};

pub use manifest::{HookMode, Manifest, PatchLevel, RawHook, ScriptPatch};
pub use profile::{PROFILE_VERSION, ResolvedMod, ResolvedProfile};
pub use resolver::resolve;

/// The only supported game profile (EU UCES01245 v2.00).
pub const GAME_ID: &str = "UCES01245@2.00";
/// The version of the gtts library (apiVersion in gtts/lib/manifest.json); a mod's `api` must match it.
pub const API_VERSION: &str = include!("../../../api/gtts-version.inc");

// Stable error codes.
pub const E_MANIFEST_IO: &str = "E_MANIFEST_IO";
pub const E_MANIFEST_PARSE: &str = "E_MANIFEST_PARSE";
pub const E_MANIFEST_FIELD: &str = "E_MANIFEST_FIELD";
pub const E_GAME_MISMATCH: &str = "E_GAME_MISMATCH";
pub const E_API_INCOMPATIBLE: &str = "E_API_INCOMPATIBLE";
pub const E_DUPLICATE_ID: &str = "E_DUPLICATE_ID";
pub const E_DEP_MISSING: &str = "E_DEP_MISSING";
pub const E_CONFLICT: &str = "E_CONFLICT";
/// Two mods add a car of one id: only one of the two can be on.
pub const E_CAR_ID: &str = "E_CAR_ID";
pub const E_ORDER_CYCLE: &str = "E_ORDER_CYCLE";
pub const E_PATCH_OVERLAP: &str = "E_PATCH_OVERLAP";
pub const E_PATCH_CONFLICT: &str = "E_PATCH_CONFLICT";
pub const E_PATCH_FILE: &str = "E_PATCH_FILE";
pub const E_PROFILE_UNKNOWN: &str = "E_PROFILE_UNKNOWN";
pub const E_PROFILE_ORDER_DUP: &str = "E_PROFILE_ORDER_DUP";
pub const E_PACKAGE_IO: &str = "E_PACKAGE_IO";
pub const E_PACKAGE_ZIP: &str = "E_PACKAGE_ZIP";
pub const E_PACKAGE_PATH: &str = "E_PACKAGE_PATH";
pub const E_PACKAGE_SYMLINK: &str = "E_PACKAGE_SYMLINK";
pub const E_PACKAGE_DUPLICATE: &str = "E_PACKAGE_DUPLICATE";
pub const E_PACKAGE_LIMIT: &str = "E_PACKAGE_LIMIT";
pub const E_PACKAGE_SIZE: &str = "E_PACKAGE_SIZE";
pub const E_PACKAGE_ZSTD: &str = "E_PACKAGE_ZSTD";
pub const E_PACKAGE_LAYOUT: &str = "E_PACKAGE_LAYOUT";
pub const E_PACKAGE_TARGET: &str = "E_PACKAGE_TARGET";
pub const E_PACKAGE_MANIFEST: &str = "E_PACKAGE_MANIFEST";

/// Error with a stable machine-readable code.
#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
pub struct CoreError {
    pub code: String,
    pub message: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub mod_id: Option<String>,
}

impl CoreError {
    pub fn new(code: &str, message: impl Into<String>) -> Self {
        Self {
            code: code.to_string(),
            message: message.into(),
            mod_id: None,
        }
    }

    pub fn with_mod(mut self, mod_id: impl Into<String>) -> Self {
        self.mod_id = Some(mod_id.into());
        self
    }
}

impl fmt::Display for CoreError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match &self.mod_id {
            Some(id) => write!(f, "{} [{}]: {}", self.code, id, self.message),
            None => write!(f, "{}: {}", self.code, self.message),
        }
    }
}

impl std::error::Error for CoreError {}

/// `text`, cut to 300 characters if it is longer. An error about a mod quotes what its author wrote,
/// which may be megabytes: whatever is stored, logged or sent goes through here.
pub fn shortened(text: String) -> String {
    match text.char_indices().map(|(at, _)| at).nth(300) {
        None => text,
        Some(_) => text.chars().take(299).chain(['…']).collect(),
    }
}

pub type Result<T, E = CoreError> = std::result::Result<T, E>;

/// [`sha256_hex`] of a file, without holding it in memory.
pub fn sha256_file(path: &std::path::Path) -> std::io::Result<String> {
    sha256_file_with_job(path, &job::Job::default())
}

/// [`sha256_file`], where `job` hears how much is read and can stop it.
pub fn sha256_file_with_job(path: &std::path::Path, job: &job::Job) -> std::io::Result<String> {
    let mut digest = Sha256::new();
    let mut file = std::fs::File::open(path)?;
    let whole = file.metadata()?.len();
    let mut done = 0;
    let mut chunk = vec![0; 64 * 1024];
    loop {
        job.check().map_err(|e| std::io::Error::other(e.message))?;
        let read = std::io::Read::read(&mut file, &mut chunk)?;
        if read == 0 {
            return Ok(digest.finalize().iter().map(|b| format!("{b:02x}")).collect());
        }
        digest.update(&chunk[..read]);
        done += read as u64;
        job.report(done, whole);
    }
}

/// Lowercase SHA-256 hex digest, used for mod content integrity.
pub fn sha256_hex(bytes: &[u8]) -> String {
    let digest = Sha256::digest(bytes);
    digest.iter().map(|b| format!("{b:02x}")).collect()
}
