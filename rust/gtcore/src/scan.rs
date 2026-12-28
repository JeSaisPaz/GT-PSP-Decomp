//! Deterministic upload/installation scanner (C20).
//!
//! This is a **filter, not a guarantee**: it validates the manifest/resolver/
//! recipes, rejects archives that violate package limits, rejects known game
//! asset containers by structural signature, and rejects files whose SHA-256 is
//! in the local hash-only deny-list (`scan/known_hashes.json`). Re-encoded or
//! modified assets can still pass; moderation/reports remain necessary.

use std::collections::{BTreeSet, HashSet};
use std::fs;
use std::path::{Path, PathBuf};

use serde::{Deserialize, Serialize};

use crate::archive::{self, Limits};
use crate::manifest::{exports_main, is_game_script};
use crate::package::{self, decode_entry};
use crate::recipe::Recipe;
use crate::table_patch::{MAX_ROWS, Op, TablePatch};
use crate::{
    CoreError, E_PACKAGE_DUPLICATE, E_PACKAGE_LIMIT, E_PACKAGE_PATH, E_PACKAGE_SIZE,
    E_PACKAGE_SYMLINK, Manifest, Result, areas, picture, sha256_hex, shortened, sound, texts,
};

/// More say nothing new to the author, and a mod may have a thousand files.
const MAX_VIOLATIONS: usize = 100;

pub const SCAN_SCHEMA: &str = "gt.scan.v1";
pub const KNOWN_HASHES_SCHEMA: &str = "gt.known_hashes.v1";

pub const E_SCAN_MANIFEST: &str = "E_SCAN_MANIFEST";
pub const E_SCAN_RECIPE: &str = "E_SCAN_RECIPE";
pub const E_SCAN_ASSET_FORMAT: &str = "E_SCAN_ASSET_FORMAT";
pub const E_SCAN_KNOWN_HASH: &str = "E_SCAN_KNOWN_HASH";
pub const E_SCAN_ARCHIVE: &str = "E_SCAN_ARCHIVE";
pub const E_SCAN_LIMIT: &str = "E_SCAN_LIMIT";
pub const E_SCAN_PATH: &str = "E_SCAN_PATH";
pub const E_SCAN_PATCH: &str = "E_SCAN_PATCH";
pub const E_SCAN_PICTURE: &str = "E_SCAN_PICTURE";
pub const E_SCAN_SOUND: &str = "E_SCAN_SOUND";
pub const E_SCAN_TEXTS: &str = "E_SCAN_TEXTS";
pub const E_SCAN_EXECUTABLE: &str = "E_SCAN_EXECUTABLE";
pub const E_SCAN_ADHOC: &str = "E_SCAN_ADHOC";
pub const E_SCAN_KNOWN_HASHES: &str = "E_SCAN_KNOWN_HASHES";
/// A script whose built file is missing: `gtmod build` was forgotten.
pub const E_SCAN_UNBUILT: &str = "E_SCAN_UNBUILT";
pub const E_SCAN_IO: &str = "E_SCAN_IO";

/// Hash-only deny-list file. No asset bytes or asset paths are stored.
#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct KnownHashesFile {
    pub schema: String,
    pub algorithm: String,
    pub description: String,
    pub count: usize,
    pub hashes: Vec<String>,
}

/// Loaded hash-only deny-list.
#[derive(Debug, Clone, Default)]
pub struct KnownHashes {
    hashes: HashSet<String>,
}

impl KnownHashes {
    pub fn load(path: &Path) -> Result<Self> {
        let text = fs::read_to_string(path).map_err(|e| {
            CoreError::new(
                E_SCAN_KNOWN_HASHES,
                format!("{}: {e}", path.display()),
            )
        })?;
        Self::from_json(&text)
    }

    pub fn from_json(text: &str) -> Result<Self> {
        let file: KnownHashesFile = serde_json::from_str(text)
            .map_err(|e| CoreError::new(E_SCAN_KNOWN_HASHES, format!("invalid deny-list JSON: {e}")))?;
        if file.schema != KNOWN_HASHES_SCHEMA {
            return Err(CoreError::new(
                E_SCAN_KNOWN_HASHES,
                format!("unsupported deny-list schema '{}'", file.schema),
            ));
        }
        if file.algorithm != "sha256" {
            return Err(CoreError::new(
                E_SCAN_KNOWN_HASHES,
                format!("unsupported deny-list algorithm '{}'", file.algorithm),
            ));
        }
        if file.count != file.hashes.len() {
            return Err(CoreError::new(
                E_SCAN_KNOWN_HASHES,
                format!("deny-list count {} does not match hashes length {}", file.count, file.hashes.len()),
            ));
        }
        let mut hashes = HashSet::with_capacity(file.hashes.len());
        for hash in file.hashes {
            if hash.len() != 64
                || !hash
                    .bytes()
                    .all(|b| b.is_ascii_hexdigit() && !b.is_ascii_uppercase())
            {
                return Err(CoreError::new(
                    E_SCAN_KNOWN_HASHES,
                    format!("invalid SHA-256 hex in deny-list: {hash:?}"),
                ));
            }
            hashes.insert(hash);
        }
        Ok(Self { hashes })
    }

    pub fn from_hashes<I, S>(iter: I) -> Result<Self>
    where
        I: IntoIterator<Item = S>,
        S: AsRef<str>,
    {
        let mut hashes = HashSet::new();
        for hash in iter {
            let hash = hash.as_ref();
            if hash.len() != 64
                || !hash
                    .bytes()
                    .all(|b| b.is_ascii_hexdigit() && !b.is_ascii_uppercase())
            {
                return Err(CoreError::new(
                    E_SCAN_KNOWN_HASHES,
                    format!("invalid SHA-256 hex in deny-list: {hash:?}"),
                ));
            }
            hashes.insert(hash.to_string());
        }
        Ok(Self { hashes })
    }

    pub fn contains(&self, hash: &str) -> bool {
        self.hashes.contains(hash)
    }

    pub fn len(&self) -> usize {
        self.hashes.len()
    }

    pub fn is_empty(&self) -> bool {
        self.hashes.is_empty()
    }
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct ScanViolation {
    pub path: String,
    pub code: String,
    pub message: String,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub detail: Option<String>,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct ScanReport {
    pub schema: String,
    pub ok: bool,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub mod_id: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub name: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub version: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub author: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub description: Option<String>,
    #[serde(default)]
    pub unsafe_flag: bool,
    #[serde(default)]
    pub enhancement: bool,
    #[serde(default)]
    pub permissions: Vec<String>,
    #[serde(default)]
    pub recipes: Vec<String>,
    /// What the mod changes (`areas.rs`), worked out from its files. `None` only in a report stored before there
    /// was such a list.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub areas: Option<Vec<String>>,
    /// The rules it was worked out by (`areas::RULES`).
    #[serde(default)]
    pub areas_rules: u32,
    /// `<sha256>  <path>` of every file that is not plain text or that the game itself reads, and of `mod.toml`
    /// without its version. Only the owner's approval makes such a file known; an update with a new one waits.
    #[serde(default)]
    pub needs_approval: Vec<String>,
    pub files_scanned: usize,
    pub bytes_scanned: u64,
    pub violations: Vec<ScanViolation>,
}

impl ScanReport {
    pub fn to_json(&self) -> String {
        let mut out = serde_json::to_string_pretty(self).expect("scan report serialize");
        out.push('\n');
        out
    }

    /// Reject the mod. The first violations are kept, each cut to a readable length.
    fn violation(&mut self, path: impl Into<String>, code: &str, message: impl Into<String>, detail: Option<String>) {
        self.ok = false;
        if self.violations.len() < MAX_VIOLATIONS {
            self.violations.push(ScanViolation {
                path: shortened(path.into()),
                code: code.to_string(),
                message: shortened(message.into()),
                detail,
            });
        }
    }
}

fn new_report() -> ScanReport {
    ScanReport {
        schema: SCAN_SCHEMA.to_string(),
        ok: true,
        mod_id: None,
        name: None,
        version: None,
        author: None,
        description: None,
        unsafe_flag: false,
        enhancement: false,
        permissions: Vec::new(),
        recipes: Vec::new(),
        areas: None,
        areas_rules: 0,
        needs_approval: Vec::new(),
        files_scanned: 0,
        bytes_scanned: 0,
        violations: Vec::new(),
    }
}

/// Structural game-asset / container signature classification.
///
/// Detection is header/extension based so it is fast and deterministic; it is
/// deliberately conservative and is not an ownership proof.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum AssetSignatures {
    GtVol,
    Iso9660,
    Txs3,
    Model3Ldm,
    SpecDb,
    GtTableOrText,
    PspAudioVideo,
    PgfFont,
    PspExecutable,
    Elf,
    HostProgram,
}

impl AssetSignatures {
    pub fn kind(self) -> &'static str {
        match self {
            AssetSignatures::GtVol => "GT.VOL",
            AssetSignatures::Iso9660 => "ISO9660",
            AssetSignatures::Txs3 => "TXS3",
            AssetSignatures::Model3Ldm => "3LDM",
            AssetSignatures::SpecDb => "SpecDB",
            AssetSignatures::GtTableOrText => "GT table/text container",
            AssetSignatures::PspAudioVideo => "PSP audio/video container",
            AssetSignatures::PgfFont => "PGF font",
            AssetSignatures::PspExecutable => "PSP executable/PRX",
            AssetSignatures::Elf => "ELF executable",
            AssetSignatures::HostProgram => "Windows or macOS executable",
        }
    }
}

fn ext_of(path: &str) -> String {
    Path::new(path)
        .extension()
        .and_then(|e| e.to_str())
        .unwrap_or("")
        .to_ascii_lowercase()
}

/// Detect known game asset containers and executable signatures in `bytes`.
/// `path` is used only for the SpecDB extension check.
pub fn detect_asset_signature(path: &str, bytes: &[u8]) -> Option<AssetSignatures> {
    // GT.VOL header magic 0x71D319F3 (and the documented variant 0x515111D3), little-endian.
    if bytes.starts_with(&[0xF3, 0x19, 0xD3, 0x71]) || bytes.starts_with(&[0xD3, 0x11, 0x51, 0x51]) {
        return Some(AssetSignatures::GtVol);
    }
    // ISO9660 primary volume descriptor at sector 16 + 1.
    if bytes.len() >= 0x8006 && &bytes[0x8001..0x8006] == b"CD001" {
        return Some(AssetSignatures::Iso9660);
    }
    if bytes.starts_with(b"3SXT") || bytes.starts_with(b"TXS3") {
        return Some(AssetSignatures::Txs3);
    }
    if bytes.starts_with(b"3LDM") {
        return Some(AssetSignatures::Model3Ldm);
    }
    if bytes.starts_with(b"GTDB") || bytes.starts_with(b"GTID") || bytes.starts_with(b"GTST") {
        return Some(AssetSignatures::SpecDb);
    }
    let ext = ext_of(path);
    if matches!(ext.as_str(), "dbt" | "idi" | "sdb" | "tbi") {
        return Some(AssetSignatures::SpecDb);
    }
    if bytes.starts_with(b"PSMF") || bytes.starts_with(b"PSMF001") {
        return Some(AssetSignatures::PspAudioVideo);
    }
    if bytes.len() >= 12 && bytes.starts_with(b"RIFF") && &bytes[8..12] == b"WAVE" {
        return Some(AssetSignatures::PspAudioVideo);
    }
    if bytes.starts_with(b"ESGX") || bytes.starts_with(b"SGXD") || bytes.starts_with(b"BGML") {
        return Some(AssetSignatures::PspAudioVideo);
    }
    // PGF header: u16 header offset (normally 0), u16 size, magic "PGF0" at 0x04.
    if bytes.len() >= 8 && &bytes[4..8] == b"PGF0" {
        return Some(AssetSignatures::PgfFont);
    }
    if bytes.len() >= 4 && bytes[0] == 0x7f && &bytes[1..4] == b"ELF" {
        return Some(AssetSignatures::Elf);
    }
    // "MZ" alone could begin any picture; a Windows program also says where its PE header is.
    let pe = bytes.get(0x3c..0x40).map(|at| u32::from_le_bytes(at.try_into().expect("4 bytes")) as usize);
    if bytes.starts_with(b"MZ") && pe.is_some_and(|at| bytes.get(at..).is_some_and(|h| h.starts_with(b"PE\0\0"))) {
        return Some(AssetSignatures::HostProgram);
    }
    if let Some(&[a, b, c, d]) = bytes.first_chunk()
        && matches!(
            u32::from_be_bytes([a, b, c, d]),
            0xFEED_FACE | 0xFEED_FACF | 0xCEFA_EDFE | 0xCFFA_EDFE | 0xCAFE_BABE
        )
    {
        return Some(AssetSignatures::HostProgram);
    }
    if bytes.starts_with(b"~PSP") || bytes.starts_with(b"~SCE") {
        return Some(AssetSignatures::PspExecutable);
    }
    // Other GT asset containers observed in the owner's volume inventory.
    if bytes.starts_with(b"CAR4")
        || bytes.starts_with(b"GTCM")
        || bytes.starts_with(b"RT03")
        || bytes.starts_with(b"ADLN")
        || bytes.starts_with(b"MPNT")
        || bytes.starts_with(b"Gcif")
        || bytes.starts_with(b"GCam")
        || bytes.starts_with(b"SDEF")
        || bytes.starts_with(b"PACL")
        || bytes.starts_with(b"GADL")
        || bytes.starts_with(b"3bpg")
        || bytes.starts_with(b"LGO\0")
        || bytes.starts_with(b"Project{")
        || bytes.starts_with(b"MComposi")
    {
        return Some(AssetSignatures::GtTableOrText);
    }
    None
}

/// A file as plain text, or `None` when it is something else.
pub fn plain_text(bytes: &[u8]) -> Option<&str> {
    std::str::from_utf8(bytes).ok().filter(|text| !text.contains('\0'))
}

/// Scan a dev mod folder before upload/install.
pub fn scan_mod_dir(dir: &Path, known: &KnownHashes) -> Result<ScanReport> {
    scan_mod_dir_with_limits(dir, known, &Limits::default())
}

pub fn scan_mod_dir_with_limits(
    dir: &Path,
    known: &KnownHashes,
    limits: &Limits,
) -> Result<ScanReport> {
    if !dir.is_dir() {
        return Err(CoreError::new(
            E_SCAN_IO,
            format!("mod directory does not exist: {}", dir.display()),
        ));
    }
    let mut report = new_report();
    let mut entries = Vec::new();
    collect_files(dir, dir, limits, &mut entries, &mut report, 0)?;
    entries.sort_by(|a, b| a.0.cmp(&b.0));
    let mut ctx = ScanContext::default();
    for (rel, path) in entries {
        if let Err(e) = archive::validate_entry_name(&rel, limits) {
            report.violation(rel, E_SCAN_PATH, e.message, None);
            continue;
        }
        let meta = fs::symlink_metadata(&path).map_err(|e| {
            CoreError::new(E_SCAN_IO, format!("{}: {e}", path.display()))
        })?;
        if meta.file_type().is_symlink() {
            report.violation(rel, E_SCAN_PATH, "symlinks are forbidden", None);
            continue;
        }
        if meta.len() > limits.max_entry_size {
            report.violation(
                rel,
                E_SCAN_LIMIT,
                format!("file exceeds {} byte entry limit", limits.max_entry_size),
                None,
            );
            continue;
        }
        if report.bytes_scanned.saturating_add(meta.len()) > limits.max_total_size {
            report.violation(
                rel,
                E_SCAN_LIMIT,
                format!("total scanned bytes would exceed {}", limits.max_total_size),
                None,
            );
            break;
        }
        let bytes = fs::read(&path).map_err(|e| {
            CoreError::new(E_SCAN_IO, format!("{}: {e}", path.display()))
        })?;
        scan_bytes(&rel, &bytes, limits, known, &mut ctx, &mut report);
    }
    finish_scan(&mut ctx, &mut report);
    Ok(report)
}

fn collect_files(
    root: &Path,
    dir: &Path,
    limits: &Limits,
    out: &mut Vec<(String, PathBuf)>,
    report: &mut ScanReport,
    depth: usize,
) -> Result<()> {
    if depth > 64 {
        report.violation(
            archive::rel_to_package(root, dir).unwrap_or_default(),
            E_SCAN_LIMIT,
            "directory nesting exceeds 64 levels",
            None,
        );
        return Ok(());
    }
    let mut entries: Vec<_> = fs::read_dir(dir)
        .map_err(|e| CoreError::new(E_SCAN_IO, format!("{}: {e}", dir.display())))?
        .collect::<std::result::Result<Vec<_>, _>>()
        .map_err(|e| CoreError::new(E_SCAN_IO, format!("{}: {e}", dir.display())))?;
    entries.sort_by_key(|e| e.file_name());
    for entry in entries {
        let path = entry.path();
        let name = entry.file_name();
        let name = name.to_string_lossy();
        if matches!(name.as_ref(), ".git" | "node_modules" | "target") {
            continue;
        }
        let meta = fs::symlink_metadata(&path)
            .map_err(|e| CoreError::new(E_SCAN_IO, format!("{}: {e}", path.display())))?;
        if meta.file_type().is_symlink() {
            let rel = archive::rel_to_package(root, &path).unwrap_or_else(|| name.to_string());
            report.violation(rel, E_SCAN_PATH, "symlinks are forbidden in mods", None);
            continue;
        }
        if meta.is_dir() {
            collect_files(root, &path, limits, out, report, depth + 1)?;
        } else if meta.is_file() {
            if out.len() >= limits.max_entries {
                report.violation(
                    "",
                    E_SCAN_LIMIT,
                    format!("mod has more than {} files", limits.max_entries),
                    None,
                );
                return Ok(());
            }
            let rel = archive::rel_to_package(root, &path).ok_or_else(|| {
                CoreError::new(E_SCAN_PATH, format!("cannot derive relative path for {}", path.display()))
            })?;
            out.push((rel, path));
        }
    }
    Ok(())
}

/// Scan an uploaded `.gtmod` package (without extracting it to disk).
pub fn scan_package(package: &Path, known: &KnownHashes) -> Result<ScanReport> {
    scan_package_with_limits(package, known, &Limits::default())
}

pub fn scan_package_with_limits(
    package: &Path,
    known: &KnownHashes,
    limits: &Limits,
) -> Result<ScanReport> {
    let mut report = new_report();
    let mut ctx = ScanContext::default();
    let names = match archive::validate_archive(package, limits) {
        Ok(names) => names,
        Err(e) => {
            report.violation("", map_archive_code(&e.code), format!("invalid package: {}", e.message), Some(e.code));
            return Ok(report);
        }
    };
    if names.is_empty() {
        report.violation("", E_SCAN_ARCHIVE, "package is empty", None);
        return Ok(report);
    }
    let mut decompressed_total: u64 = 0;
    let result = archive::extract_archive(package, limits, |name, reader| {
        let remaining = limits.max_total_size.saturating_sub(decompressed_total);
        if remaining == 0 {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("decompressed total exceeds {} bytes before {name}", limits.max_total_size),
            ));
        }
        let (logical, bytes) = decode_entry(name, reader, limits, remaining)?;
        decompressed_total = decompressed_total.saturating_add(bytes.len() as u64);
        if decompressed_total > limits.max_total_size {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("decompressed total exceeds {} bytes", limits.max_total_size),
            ));
        }
        scan_bytes(&logical, &bytes, limits, known, &mut ctx, &mut report);
        Ok(())
    });
    if let Err(e) = result {
        report.violation(
            "",
            map_archive_code(&e.code),
            format!("package rejected: {}", e.message),
            Some(e.code),
        );
        return Ok(report);
    }
    // A folder may be scanned before it is built; what is in a package runs as it is.
    // As in `Manifest::scripts`: without any `main()` each file counts.
    let parts = ctx.scripts.iter().any(|(_, starts)| *starts);
    for (script, starts) in &ctx.scripts {
        if (parts && !starts) || ctx.built.contains(&package::built_path(script)) {
            continue;
        }
        report.violation(script, E_SCAN_UNBUILT, "the script is not built; run `gtmod build` and pack again", None);
    }
    finish_scan(&mut ctx, &mut report);
    Ok(report)
}

fn map_archive_code(code: &str) -> &'static str {
    match code {
        E_PACKAGE_SIZE | E_PACKAGE_LIMIT => E_SCAN_LIMIT,
        E_PACKAGE_PATH | E_PACKAGE_SYMLINK | E_PACKAGE_DUPLICATE => E_SCAN_PATH,
        _ => E_SCAN_ARCHIVE,
    }
}

#[derive(Default)]
struct ScanContext {
    manifest_text: Option<String>,
    recipe_ids: BTreeSet<String>,
    manifest_checked: bool,
    replaces_scripts: bool,
    unsafe_import: bool,
    /// Table patch files, each with the mod it says it belongs to.
    patch_owners: Vec<(String, String)>,
    patch_rows: usize,
    patched: HashSet<(String, String, String)>,
    pictures: usize,
    picture_bytes: usize,
    sounds: usize,
    areas: BTreeSet<&'static str>,
    /// Each `.ts` under `scripts/`, and whether the game starts it.
    scripts: Vec<(String, bool)>,
    built: HashSet<String>,
}

/// Whether the file reaches the game's own parsers or the player's eyes: a table patch, a file put into its volume or
/// onto its disc (`runtime/vfs/vfs.cpp`, which ignores case), or the mod's words.
fn read_by_the_game(logical: &str) -> bool {
    let lower = logical.to_ascii_lowercase();
    ["patches/", "build/patches/", "gt.vol/", "psp_game/", texts::FOLDER].iter().any(|top| lower.starts_with(top))
}

/// Check a table patch the way the game does when it starts, as far as that needs no game data.
fn scan_patch(logical: &str, bytes: &[u8], ctx: &mut ScanContext) -> std::result::Result<(), String> {
    let patch = TablePatch::parse(std::str::from_utf8(bytes).map_err(|e| e.to_string())?)?;
    ctx.patch_rows = ctx.patch_rows.saturating_add(patch.rows());
    if ctx.patch_rows > MAX_ROWS {
        return Err(format!("the mod changes more than {MAX_ROWS} table rows"));
    }
    if patch.groups.is_empty() {
        return Err("it changes nothing".to_string());
    }
    for group in &patch.groups {
        group.check()?;
        // The resolver compares the mod's own files only.
        for record in group.ops.iter().flatten().filter_map(Op::record).filter(|_| logical.starts_with("patches/")) {
            let row = (group.format.clone(), group.table.clone(), record);
            if let Some((_, table, record)) = ctx.patched.replace(row) {
                return Err(format!("row '{record:.100}' of table '{table:.100}' is changed twice"));
            }
        }
    }
    // Cut, it is still no mod's id if it was none.
    ctx.patch_owners.extend(patch.owner.map(|owner| (logical.to_string(), shortened(owner))));
    Ok(())
}

fn scan_bytes(
    logical: &str,
    bytes: &[u8],
    limits: &Limits,
    known: &KnownHashes,
    ctx: &mut ScanContext,
    report: &mut ScanReport,
) {
    report.files_scanned += 1;
    report.bytes_scanned = report.bytes_scanned.saturating_add(bytes.len() as u64);
    if report.bytes_scanned > limits.max_total_size {
        report.violation(
            logical,
            E_SCAN_LIMIT,
            format!("total scanned bytes exceed {}", limits.max_total_size),
            None,
        );
        return;
    }
    let hash = sha256_hex(bytes);
    if known.contains(&hash) {
        report.violation(
            logical,
            E_SCAN_KNOWN_HASH,
            "file matches a known game asset/script hash in the deny-list",
            Some(hash.clone()),
        );
    }
    areas::add_file(logical, bytes, &mut ctx.areas);
    if logical.starts_with("scripts/") && logical.ends_with(".ts") {
        let starts = std::str::from_utf8(bytes).map_or(true, exports_main);
        ctx.scripts.push((logical.to_string(), starts));
    } else if logical.starts_with("build/adc/") {
        ctx.built.insert(logical.to_string());
    }
    let logical_lower = logical.to_ascii_lowercase();
    // The mod's own sounds (`runtime/mod/api/host_sound.cpp`). A plain WAV is one, though the game's own
    // sound comes in the same container, so it is asked first. Windows reads `Sounds/A.OGG` as one too.
    let sound = sound::file_name(&logical_lower).map(|name| sound::check(name, bytes));
    if let Some(result) = &sound {
        ctx.sounds += 1;
        if let Err(why) = result {
            report.violation(logical, E_SCAN_SOUND, format!("sound rejected: {why}"), None);
        } else if ctx.sounds == sound::MAX_SOUNDS + 1 {
            report.violation(logical, E_SCAN_LIMIT, format!("more than {} sounds", sound::MAX_SOUNDS), None);
        }
    }
    if let Some(sig) = detect_asset_signature(logical, bytes)
        && !matches!(sound, Some(Ok(())))
    {
        let (code, msg) = match sig {
            AssetSignatures::Elf | AssetSignatures::PspExecutable | AssetSignatures::HostProgram => {
                (E_SCAN_EXECUTABLE, format!("host/PSP executable signature rejected: {}", sig.kind()))
            }
            _ => (
                E_SCAN_ASSET_FORMAT,
                format!("known game asset container signature rejected: {}", sig.kind()),
            ),
        };
        report.violation(logical, code, msg, Some(sig.kind().to_string()));
    }
    if plain_text(bytes).is_none() || read_by_the_game(logical) {
        report.needs_approval.push(format!("{hash}  {logical}"));
    }
    ctx.replaces_scripts |= is_game_script(logical, bytes);
    // A compiled module names what it calls; no need to believe the manifest.
    if (bytes.starts_with(b"ADCH") || logical.to_ascii_lowercase().ends_with(".adc"))
        && bytes.windows(b"gtts:unsafe".len()).any(|w| w == b"gtts:unsafe")
    {
        ctx.unsafe_import = true;
    }
    if logical_lower == "mod.toml" && logical != "mod.toml" {
        report.violation(
            logical,
            E_SCAN_PATH,
            "case alias of reserved path mod.toml is forbidden",
            None,
        );
    }
    if logical_lower.ends_with(".adc") && !bytes.starts_with(b"ADCH012\0") {
        report.violation(
            logical,
            E_SCAN_ADHOC,
            "compiled .adc module must have the ADCH012 header",
            None,
        );
    }
    if logical == "mod.toml" {
        ctx.manifest_text = Some(String::from_utf8_lossy(bytes).into_owned());
    }
    // The game decodes these (`runtime/mod/script_mods.cpp`).
    if let Some(name) = picture::stem(&logical_lower) {
        ctx.pictures += 1;
        let before = ctx.picture_bytes;
        ctx.picture_bytes = before.saturating_add(bytes.len());
        if before <= picture::MAX_TOTAL_BYTES && ctx.picture_bytes > picture::MAX_TOTAL_BYTES {
            let most = picture::MAX_TOTAL_BYTES >> 20;
            report.violation(logical, E_SCAN_LIMIT, format!("pictures larger than {most} MiB together"), None);
        }
        if let Err(why) = picture::check(name, bytes) {
            report.violation(logical, E_SCAN_PICTURE, format!("picture rejected: {why}"), None);
        } else if ctx.pictures == picture::MAX_PICTURES + 1 {
            report.violation(logical, E_SCAN_LIMIT, format!("more than {} pictures", picture::MAX_PICTURES), None);
        }
    }
    // The game's words of the mod (`runtime/mod/mod_texts.cpp`), checked as `gtmod build` checks them.
    if logical_lower.starts_with(texts::FOLDER) {
        let checked = match texts::stem(&logical_lower) {
            Some(name) => texts::check(name, bytes),
            None => Err("only <language>.json files belong here".to_string()),
        };
        if let Err(why) = checked {
            report.violation(logical, E_SCAN_TEXTS, format!("texts rejected: {why}"), None);
        }
    }
    // The files the game reads as patches (`runtime/mod/mod_host.cpp`).
    if (logical.starts_with("patches/") && logical.ends_with(".json")) || logical == "build/patches/patches.json" {
        if let Err(why) = scan_patch(logical, bytes, ctx) {
            report.violation(logical, E_SCAN_PATCH, format!("table patch rejected: {why}"), None);
        }
    }
    if logical_lower.starts_with("recipes/") && logical_lower.ends_with(".json") {
        match std::str::from_utf8(bytes) {
            Ok(text) => match Recipe::parse_str(text) {
                Ok(recipe) => {
                    ctx.recipe_ids.insert(recipe.id.clone());
                }
                Err(e) => {
                    report.violation(
                        logical,
                        E_SCAN_RECIPE,
                        format!("declarative recipe rejected: {}", e.message),
                        Some(e.code),
                    );
                }
            },
            Err(_) => {
                report.violation(
                    logical,
                    E_SCAN_RECIPE,
                    "recipe JSON is not valid UTF-8",
                    None,
                );
            }
        }
    }
    if matches!(
        ext_of(logical).as_str(),
        "exe" | "dll" | "so" | "dylib" | "bat" | "cmd" | "ps1" | "sh" | "com" | "scr" | "msi" | "lnk" | "vbs"
    ) {
        let code = if logical_lower.starts_with("recipes/") { E_SCAN_RECIPE } else { E_SCAN_EXECUTABLE };
        report.violation(logical, code, "host executable/script files are not allowed in a mod", None);
    }
}

fn finish_scan(ctx: &mut ScanContext, report: &mut ScanReport) {
    if ctx.manifest_checked {
        return;
    }
    ctx.manifest_checked = true;
    report.areas = Some(areas::listed(&ctx.areas));
    report.areas_rules = areas::RULES;
    let Some(text) = ctx.manifest_text.as_deref() else {
        report.violation("mod.toml", E_SCAN_MANIFEST, "mod.toml is required", None);
        return;
    };
    let manifest = match Manifest::parse_str(text) {
        Ok(m) => m,
        Err(e) => {
            report.violation("mod.toml", E_SCAN_MANIFEST, format!("invalid mod.toml: {}", e.message), Some(e.code));
            return;
        }
    };
    for (path, owner) in ctx.patch_owners.iter().filter(|(_, owner)| *owner != manifest.id) {
        report.violation(path, E_SCAN_PATCH, format!("table patch belongs to mod '{owner:.100}'"), None);
    }
    report.mod_id = Some(manifest.id.clone());
    report.name = Some(manifest.name.clone());
    report.version = Some(manifest.version.clone());
    report.author = Some(manifest.author.clone());
    report.description = manifest.description.clone();
    if let Err(e) = manifest.check_publishable() {
        report.violation("mod.toml", E_SCAN_MANIFEST, e.message, Some(e.code));
    }
    // Its name, author, words and dependencies are what players go by.
    let unversioned = Manifest { version: String::new(), ..manifest.clone() };
    let unversioned = serde_json::to_vec(&unversioned).expect("manifest serializes");
    report.needs_approval.push(format!("{}  mod.toml", sha256_hex(&unversioned)));
    // For review, asking for any power is unsafe, whatever the manifest calls itself.
    report.unsafe_flag = manifest.effective_unsafe()
        || ctx.replaces_scripts
        || ctx.unsafe_import
        || !manifest.permissions.is_empty()
        || !manifest.script_patches.is_empty();
    report.enhancement = manifest.enhancement;
    report.permissions = manifest.permissions.clone();
    report.recipes = manifest.recipes.clone();
    // A mod is scanned alone: the mods it depends on are not part of the package.
    let alone = Manifest { depends: Vec::new(), ..manifest.clone() };
    if let Err(e) = crate::resolver::resolve(&[alone], &[], "data") {
        report.violation(
            "mod.toml",
            E_SCAN_MANIFEST,
            format!("manifest/resolver validation failed: {}", e.message),
            Some(e.code),
        );
    }
    for recipe in &manifest.recipes {
        if !ctx.recipe_ids.contains(recipe) {
            report.violation(
                format!("recipes/{recipe}.json"),
                E_SCAN_RECIPE,
                format!("declared recipe '{recipe}' has no valid recipes/*.json file"),
                None,
            );
        }
    }
    // Ensure declared recipe ids are unique in manifest.
    let mut seen = BTreeSet::new();
    for recipe in &manifest.recipes {
        if !seen.insert(recipe.as_str()) {
            report.violation(
                "mod.toml",
                E_SCAN_MANIFEST,
                format!("duplicate declared recipe '{recipe}'"),
                None,
            );
        }
    }
}
