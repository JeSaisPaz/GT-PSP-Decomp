//! Deterministic upload/installation scanner (C20).
//!
//! This is a **filter, not a guarantee**: it validates the manifest/resolver/
//! recipes, rejects archives that violate package limits and programs for a
//! computer or the PSP; moderation/reports remain necessary. Files of the game
//! are not refused: the review text names them ([`game_file`]).

use std::collections::{BTreeMap, BTreeSet, HashSet};
use std::fs;
use std::io::Read;
use std::path::{Path, PathBuf};

use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};

use crate::archive::{self, Archive, Limits, MAX_MANIFEST_BYTES};
use crate::job::Job;
use crate::manifest::{MAX_CONVERTER_BYTES, exports_main, is_game_script};
use crate::package::{self, Content, decode_entry};
use crate::recipe::Recipe;
use crate::table_patch::{self, MAX_ROWS, Op, TablePatch};
use crate::{
    CoreError, E_PACKAGE_DUPLICATE, E_PACKAGE_LIMIT, E_PACKAGE_PATH, E_PACKAGE_SIZE,
    E_PACKAGE_SYMLINK, E_PACKAGE_ZSTD, Manifest, Result, areas, disc_content, livery, picture, sha256_hex, shortened, sound, texts, track,
};

/// More say nothing new to the author, and a mod may have a thousand files.
const MAX_VIOLATIONS: usize = 100;

pub const SCAN_SCHEMA: &str = "gt.scan.v1";

pub const E_SCAN_MANIFEST: &str = "E_SCAN_MANIFEST";
pub const E_SCAN_RECIPE: &str = "E_SCAN_RECIPE";
pub const E_SCAN_ARCHIVE: &str = "E_SCAN_ARCHIVE";
pub const E_SCAN_LIMIT: &str = "E_SCAN_LIMIT";
pub const E_SCAN_PATH: &str = "E_SCAN_PATH";
pub const E_SCAN_PATCH: &str = "E_SCAN_PATCH";
pub const E_SCAN_PICTURE: &str = "E_SCAN_PICTURE";
pub const E_SCAN_SOUND: &str = "E_SCAN_SOUND";
/// A car model or paint design the game would not draw.
pub const E_SCAN_CAR: &str = "E_SCAN_CAR";
/// A track file that is damaged, in the wrong place or for a newer library than the mod asks for.
pub const E_SCAN_TRACK: &str = "E_SCAN_TRACK";
pub const E_SCAN_TEXTS: &str = "E_SCAN_TEXTS";
pub const E_SCAN_EXECUTABLE: &str = "E_SCAN_EXECUTABLE";
pub const E_SCAN_ADHOC: &str = "E_SCAN_ADHOC";
/// Something of a game disc, or converted from one.
pub const E_SCAN_DISC: &str = "E_SCAN_DISC";
/// A script whose built file is missing: `gtmod build` was forgotten.
pub const E_SCAN_UNBUILT: &str = "E_SCAN_UNBUILT";
pub const E_SCAN_IO: &str = "E_SCAN_IO";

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
    /// Where the mod says its models and pictures come from.
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub source: Option<String>,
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
    /// The mods it needs, as `mod.toml` names them.
    #[serde(default)]
    pub depends: Vec<String>,
    /// The ids of the new cars it adds; the Workshop keeps each to one author.
    #[serde(default)]
    pub cars: Vec<String>,
    pub files_scanned: usize,
    pub bytes_scanned: u64,
    pub violations: Vec<ScanViolation>,
    /// What the author should know and no reason to refuse the mod.
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub warnings: Vec<ScanViolation>,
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
        source: None,
        unsafe_flag: false,
        enhancement: false,
        permissions: Vec::new(),
        recipes: Vec::new(),
        areas: None,
        areas_rules: 0,
        needs_approval: Vec::new(),
        depends: Vec::new(),
        cars: Vec::new(),
        files_scanned: 0,
        bytes_scanned: 0,
        violations: Vec::new(),
        warnings: Vec::new(),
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
    /// A program for a computer or the PSP, which no mod may carry. The others are files of the game.
    pub fn is_program(self) -> bool {
        matches!(self, AssetSignatures::PspExecutable | AssetSignatures::Elf | AssetSignatures::HostProgram)
    }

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

/// The kind of game file that the mod file `logical` has the form of, if any. A mod's own sound is none.
pub fn game_file(logical: &str, bytes: &[u8]) -> Option<&'static str> {
    let found = detect_asset_signature(logical, bytes).filter(|found| !found.is_program())?;
    let own_sound = sound::file_name(&logical.to_ascii_lowercase()).is_some_and(|name| sound::check(name, bytes).is_ok());
    (!own_sound).then(|| found.kind())
}

/// Scan a dev mod folder before upload/install.
pub fn scan_mod_dir(dir: &Path) -> Result<ScanReport> {
    scan_mod_dir_with_limits(dir, &Limits::default())
}

pub fn scan_mod_dir_with_limits(dir: &Path, limits: &Limits) -> Result<ScanReport> {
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
    let mut toml = String::new();
    let manifest = fs::File::open(dir.join("mod.toml"))
        .and_then(|file| file.take(MAX_MANIFEST_BYTES).read_to_string(&mut toml))
        .ok()
        .and_then(|_| Manifest::parse_str(&toml).ok());
    let limits = &limits.allowing(manifest.as_ref());
    let most = limits.total(entries.iter().any(|(rel, _)| track::id(rel).is_some()));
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
        let limit = limits.entry(&rel);
        if meta.len() > limit {
            let why = format!("file exceeds {limit} byte entry limit{}", package::track_note(&rel, limits));
            report.violation(rel, E_SCAN_LIMIT, why, None);
            continue;
        }
        if report.bytes_scanned.saturating_add(meta.len()) > most {
            report.violation(
                rel,
                E_SCAN_LIMIT,
                format!("total scanned bytes would exceed {most}"),
                None,
            );
            break;
        }
        let unread = |e: std::io::Error| CoreError::new(E_SCAN_IO, format!("{}: {e}", path.display()));
        if track::id(&rel).is_some() {
            let mut file = fs::File::open(&path).map_err(unread)?;
            scan_track(&rel, &mut file, &mut ctx, &mut report).map_err(unread)?;
            continue;
        }
        scan_bytes(&rel, &fs::read(&path).map_err(unread)?, most, &mut ctx, &mut report);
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
pub fn scan_package(package: &Path) -> Result<ScanReport> {
    scan_package_with_limits(package, &Limits::default())
}

pub fn scan_package_with_limits(package: &Path, limits: &Limits) -> Result<ScanReport> {
    scan_package_with_job(package, limits, &Job::default())
}

/// [`scan_package_with_limits`], where `job` hears how much of the package is read and can stop it.
pub fn scan_package_with_job(package: &Path, limits: &Limits, job: &Job) -> Result<ScanReport> {
    let mut report = new_report();
    let mut ctx = ScanContext::default();
    let archive = match Archive::open(package, limits) {
        Ok(archive) => archive,
        Err(e) => {
            report.violation("", map_archive_code(&e.code), format!("invalid package: {}", e.message), Some(e.code));
            return Ok(report);
        }
    };
    if archive.names().len() == 0 {
        report.violation("", E_SCAN_ARCHIVE, "package is empty", None);
        return Ok(report);
    }
    let (limits, most) = (archive.limits, archive.total_limit());
    let result = archive.extract(job, |name, reader| {
        let remaining = most.saturating_sub(report.bytes_scanned);
        if remaining == 0 {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("decompressed total exceeds {most} bytes before {name}"),
            ));
        }
        decode_entry(name, reader, &limits, remaining, |logical, content| match content {
            Content::Whole(bytes) => {
                scan_bytes(&logical, &bytes, most, &mut ctx, &mut report);
                Ok(())
            }
            Content::Track(track) => scan_track(&logical, track, &mut ctx, &mut report)
                .map_err(|e| CoreError::new(E_PACKAGE_ZSTD, format!("{name}: {e}"))),
        })
    });
    // Stopped, it says nothing about the package.
    job.check()?;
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
    cars: BTreeSet<String>,
    pictures: usize,
    replaced_pictures: usize,
    sounds: usize,
    engine_sounds: usize,
    areas: BTreeSet<&'static str>,
    /// The PNG files that new cars name as their pictures, and why a PNG outside `pictures/` cannot be one.
    car_pictures: BTreeSet<String>,
    car_models: BTreeSet<String>,
    /// The cars of other mods that its new cars are like.
    likes: BTreeSet<String>,
    models: BTreeSet<String>,
    pngs: BTreeMap<String, Result<(), String>>,
    /// Each `.ts` under `scripts/`, and whether the game starts it.
    scripts: Vec<(String, bool)>,
    built: HashSet<String>,
    /// The paint designs in the mod, and those its cars ask for: the car and the number of its colour.
    designs: BTreeSet<String>,
    designs_asked: BTreeMap<String, (String, usize)>,
    /// What a damaged car asks for is not known.
    car_damaged: bool,
    liveries: livery::Gathered,
    /// Car files and paint designs that a GT Beyond before `gtcar::SINCE` refuses.
    newer_cars: Vec<String>,
    tracks: Vec<String>,
    /// The WebAssembly modules and their sizes: a converter is one of them.
    modules: BTreeMap<String, u64>,
    /// A car model, a track or a replaced picture: the mod has to say where it is from.
    needs_source: Option<String>,
}

/// Whether the file reaches the game's own parsers or the player's eyes: a table patch, a file put into its volume or
/// onto its disc (`runtime/vfs/vfs.cpp`, which ignores case), the mod's words or a livery.
fn read_by_the_game(logical: &str) -> bool {
    let lower = logical.to_ascii_lowercase();
    ["patches/", "build/patches/", "gt.vol/", "psp_game/", texts::FOLDER, livery::FOLDER].iter().any(|top| lower.starts_with(top))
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
    patch.new_ids("car", &mut ctx.cars);
    if let Ok(json) = serde_json::from_slice(bytes) {
        ctx.car_pictures.extend(table_patch::car_pictures(&json));
        ctx.car_models.extend(table_patch::car_models(&json));
        ctx.likes.extend(table_patch::likes_of_mods(&json));
    }
    // Cut, it is still no mod's id if it was none.
    ctx.patch_owners.extend(patch.owner.map(|owner| (logical.to_string(), shortened(owner))));
    Ok(())
}

/// Scans the track file `logical`, which is never in memory as a whole.
fn scan_track(
    logical: &str,
    file: &mut dyn Read,
    ctx: &mut ScanContext,
    report: &mut ScanReport,
) -> std::io::Result<()> {
    let mut hash = Sha256::new();
    let seen = track::read(file, &mut |piece| {
        hash.update(piece);
        Ok(())
    })?;
    report.files_scanned += 1;
    report.bytes_scanned = report.bytes_scanned.saturating_add(seen.bytes);
    areas::add_file(logical, &[], &mut ctx.areas);
    ctx.tracks.push(logical.to_string());
    if ctx.tracks.len() == track::MAX_TRACKS + 1 {
        report.violation(logical, E_SCAN_LIMIT, format!("more than {} tracks", track::MAX_TRACKS), None);
    }
    ctx.needs_source.get_or_insert_with(|| logical.to_string());
    refuse_program(logical, &seen.head, report);
    refuse_disc(logical, &seen.head, report);
    if let Err(why) = seen.checked {
        report.violation(logical, E_SCAN_TRACK, format!("track rejected: {why}"), None);
    }
    let hash: String = hash.finalize().iter().map(|b| format!("{b:02x}")).collect();
    report.needs_approval.push(format!("{hash}  {logical}"));
    Ok(())
}

fn refuse_disc(logical: &str, bytes: &[u8], report: &mut ScanReport) {
    if let Some(what) = disc_content::found(logical, bytes) {
        let why = format!("it is, or holds, {what}: that is never published");
        report.violation(logical, E_SCAN_DISC, why, None);
    }
}

fn refuse_program(logical: &str, bytes: &[u8], report: &mut ScanReport) {
    if let Some(sig) = detect_asset_signature(logical, bytes).filter(|sig| sig.is_program()) {
        let message = format!("host/PSP executable signature rejected: {}", sig.kind());
        report.violation(logical, E_SCAN_EXECUTABLE, message, Some(sig.kind().to_string()));
    }
}

fn scan_bytes(
    logical: &str,
    bytes: &[u8],
    most: u64,
    ctx: &mut ScanContext,
    report: &mut ScanReport,
) {
    report.files_scanned += 1;
    report.bytes_scanned = report.bytes_scanned.saturating_add(bytes.len() as u64);
    if report.bytes_scanned > most {
        report.violation(
            logical,
            E_SCAN_LIMIT,
            format!("total scanned bytes exceed {most}"),
            None,
        );
        return;
    }
    areas::add_file(logical, bytes, &mut ctx.areas);
    ctx.liveries.add_file(logical, bytes);
    if logical.starts_with("scripts/") && logical.ends_with(".ts") {
        let starts = std::str::from_utf8(bytes).map_or(true, exports_main);
        ctx.scripts.push((logical.to_string(), starts));
    } else if logical.starts_with("build/adc/") {
        ctx.built.insert(logical.to_string());
    }
    let logical_lower = logical.to_ascii_lowercase();
    if logical_lower.ends_with(".gtcar") || logical_lower.starts_with("pictures/replace/") {
        ctx.needs_source.get_or_insert_with(|| logical.to_string());
    }
    // The mod's own sounds (`runtime/mod/api/host_sound.cpp`). Windows reads `Sounds/A.OGG` as one too.
    let engine = sound::engine_name(&logical_lower).is_some();
    let sound = if engine {
        Some(sound::check_engine(&logical_lower, bytes).map(|_| ()))
    } else {
        sound::file_name(&logical_lower).map(|name| sound::check(name, bytes))
    };
    if let Some(result) = &sound {
        let (count, most, what) = if engine {
            (&mut ctx.engine_sounds, sound::MAX_ENGINE_SOUNDS, "engine recordings")
        } else {
            (&mut ctx.sounds, sound::MAX_SOUNDS, "sounds")
        };
        *count += 1;
        if let Err(why) = result {
            report.violation(logical, E_SCAN_SOUND, format!("sound rejected: {why}"), None);
        } else if *count == most + 1 {
            report.violation(logical, E_SCAN_LIMIT, format!("more than {most} {what}"), None);
        }
    }
    // Those in place of the game's (`runtime/mod/replace.cpp`); their names are the game's, so their number is too.
    if let Some(Err(why)) = sound::replace_file_name(&logical_lower).map(|name| sound::check_replacement(name, bytes)) {
        report.violation(logical, E_SCAN_SOUND, format!("sound rejected: {why}"), None);
    }
    refuse_program(logical, bytes, report);
    refuse_disc(logical, bytes, report);
    if logical_lower.ends_with(".wasm") {
        ctx.modules.insert(logical.to_string(), bytes.len() as u64);
    }
    if logical_lower.ends_with(".gttrack") {
        let why = "a track is tracks/<id>.gttrack, its id 2 to 40 of a-z, 0-9 and -, with a letter first";
        report.violation(logical, E_SCAN_TRACK, why, None);
    }
    if plain_text(bytes).is_none() || read_by_the_game(logical) {
        report.needs_approval.push(format!("{}  {logical}", sha256_hex(bytes)));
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
    // The game decodes these (`runtime/mod/script_mods.cpp`, and `replace.cpp` for those in place of its own).
    let shown = picture::stem(&logical_lower)
        .map(|name| (&mut ctx.pictures, picture::check(name, bytes), "pictures"))
        .or_else(|| {
            let key = picture::replace_stem(&logical_lower)?;
            Some((&mut ctx.replaced_pictures, picture::check_replacement(key, bytes), "replaced pictures"))
        });
    if let Some((count, checked, what)) = shown {
        *count += 1;
        if let Err(why) = checked {
            report.violation(logical, E_SCAN_PICTURE, format!("picture rejected: {why}"), None);
        } else if *count == picture::MAX_PICTURES + 1 {
            report.violation(logical, E_SCAN_LIMIT, format!("more than {} {what}", picture::MAX_PICTURES), None);
        }
    }
    // What a new car may name as its picture; which are is known once every patch is read.
    if logical.ends_with(".png") && picture::stem(&logical_lower).is_none() {
        ctx.pngs.insert(logical.to_string(), picture::check_file(bytes));
    }
    // The cars the game draws (`runtime/mod/gtcar.cpp`).
    if ext_of(logical) == "gtcar" {
        ctx.models.insert(logical.to_string());
    }
    let car = match ext_of(logical).as_str() {
        "gtcar" => gtcar::designs(bytes)
            .map(|colours| {
                let asked = colours.into_iter().map(|n| (gtcar::design_file(logical, n), (logical.to_string(), n)));
                ctx.designs_asked.extend(asked);
            })
            .map_err(|why| {
                ctx.car_damaged = true;
                format!("car model rejected: {why}")
            }),
        "gtpaint" => {
            ctx.designs.insert(logical.to_string());
            gtcar::check_design(bytes).map_err(|why| format!("paint design rejected: {why}"))
        }
        _ => Ok(()),
    };
    if let Err(why) = car {
        report.violation(logical, E_SCAN_CAR, why, None);
    } else if matches!(ext_of(logical).as_str(), "gtcar" | "gtpaint") && gtcar::is_newer(bytes) == Ok(true) {
        ctx.newer_cars.push(logical.to_string());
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
    if (logical_lower.starts_with("patches/") && logical_lower.ends_with(".json")) || logical_lower == "build/patches/patches.json" {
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
    for (design, (car, colour)) in ctx.designs_asked.iter().filter(|(design, _)| !ctx.designs.contains(*design)) {
        let why = format!("colour {colour} (counted from 0) of this car has a paint design, but its file {design} is missing");
        report.violation(car, E_SCAN_CAR, why, None);
    }
    for design in ctx.designs.iter().filter(|design| !ctx.car_damaged && !ctx.designs_asked.contains_key(*design)) {
        if report.warnings.len() < MAX_VIOLATIONS {
            report.warnings.push(ScanViolation {
                path: shortened(design.clone()),
                code: E_SCAN_CAR.to_string(),
                message: "no colour of a car asks for this paint design, so the game does not use it".to_string(),
                detail: None,
            });
        }
    }
    report.areas = Some(areas::listed(&ctx.areas));
    report.areas_rules = areas::RULES;
    report.cars = std::mem::take(&mut ctx.cars).into_iter().collect();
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
    if !manifest.asks_for(gtcar::SINCE) {
        for path in std::mem::take(&mut ctx.newer_cars) {
            report.violation(path, E_SCAN_CAR, table_patch::car_api_message(), None);
        }
    }
    if let Some(disc) = &manifest.disc {
        match ctx.modules.get(&disc.converter) {
            None => {
                let why = format!("the mod has no converter {}", disc.converter);
                report.violation("mod.toml", E_SCAN_MANIFEST, why, None);
            }
            Some(&bytes) if bytes > MAX_CONVERTER_BYTES => {
                report.violation(disc.converter.clone(), E_SCAN_LIMIT, "a converter is at most 16 MiB", None);
            }
            Some(_) => {}
        }
    }
    if !manifest.asks_for(track::SINCE) {
        let (major, minor) = track::SINCE;
        let why = format!("mod.toml needs api = \"^{major}.{minor}\" with a track, so that an older GT Beyond says why it cannot use it");
        for path in std::mem::take(&mut ctx.tracks) {
            report.violation(path, E_SCAN_TRACK, why.as_str(), None);
        }
    }
    for why in ctx.likes.iter().filter_map(|like| table_patch::check_like(like, &manifest).err()) {
        report.violation("mod.toml", E_SCAN_CAR, why, None);
    }
    let (liveries, wrong) = std::mem::take(&mut ctx.liveries).finish(&manifest);
    let too_many = wrong.iter().any(|(path, _)| path == livery::FOLDER);
    for (path, e) in wrong {
        report.violation(path, &e.code, e.message, None);
    }
    let painted = |name: &str| livery::made(name).map(|id| too_many || liveries.iter().any(|livery| livery.id == id));
    for livery in liveries.iter().filter(|livery| !ctx.car_models.contains(&format!("{}{}", livery::MADE, livery.id))) {
        let path = format!("{}{}.toml", livery::FOLDER, livery.id);
        report.violation(path, E_SCAN_UNBUILT, "no car has this livery yet; run `gtmod build` and pack again", None);
    }
    for path in ctx.car_models.difference(&ctx.models) {
        let why = match painted(path) {
            Some(true) => continue,
            Some(false) => "a car names this livery as its model, and the mod has no good one of that id",
            None => "a car names it as its model, and there is no such file",
        };
        report.violation(path, E_SCAN_CAR, why, None);
    }
    for path in ctx.car_pictures.iter().filter(|path| painted(path) != Some(true)) {
        let why = match ctx.pngs.get(path) {
            Some(Ok(())) => continue,
            Some(Err(why)) => why.as_str(),
            None => "a car names it as its picture, and there is no such PNG file",
        };
        report.violation(path, E_SCAN_PICTURE, format!("picture rejected: {why}"), None);
    }
    for (path, owner) in ctx.patch_owners.iter().filter(|(_, owner)| *owner != manifest.id) {
        report.violation(path, E_SCAN_PATCH, format!("table patch belongs to mod '{owner:.100}'"), None);
    }
    report.mod_id = Some(manifest.id.clone());
    report.name = Some(manifest.name.clone());
    report.version = Some(manifest.version.clone());
    report.author = Some(manifest.author.clone());
    report.description = manifest.description.clone();
    report.source = manifest.source.clone();
    if let Err(e) = manifest.check_publishable() {
        report.violation("mod.toml", E_SCAN_MANIFEST, e.message, Some(e.code));
    }
    if let Some(file) = &ctx.needs_source
        && manifest.source.as_deref().is_none_or(|source| source.trim().is_empty())
    {
        let message = format!("say in mod.toml where {file} comes from: source = \"...\"");
        report.violation("mod.toml", E_SCAN_MANIFEST, message, None);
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
    report.depends = manifest.depends.clone();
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
