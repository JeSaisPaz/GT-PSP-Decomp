//! `.gtmod` package format: deterministic ZIP + zstd-compressed assets.
//!
//! Package layout (all paths `/` relative, validated by `archive`):
//! - `mod.toml`
//! - `scripts/**` — TypeScript mod sources (plain, Deflated in ZIP)
//! - `adc/**` — compiled `.adc` modules from `build/adc` (plain, Deflated)
//! - `patches/**` — table patches: generated `build/patches/patches.json`
//!   (format `gt.patches.v1`) and declared `patches/**/*.json`
//! - every other regular file is an asset, stored as `<path>.zst` (a zstd
//!   frame, Stored in the outer ZIP)
//!
//! Unpacking restores the dev-folder layout (`adc/**` -> `build/adc/**`,
//! generated patches -> `build/patches/**`, source patches -> `patches/**`,
//! `<asset>.zst` -> `<asset>`), so an installed folder is equivalent to a dev
//! folder. Archives are treated as hostile: names, symlinks, duplicates,
//! compression ratios, declared/actual sizes and entry counts are checked
//! before anything is written.

use std::collections::{BTreeMap, HashSet};
use std::fs::{self, File};
use std::io::{self, Read, Write};
use std::path::{Path, PathBuf};

use crate::disc_content;
use crate::archive::{
    self, Archive, CountingReader, Limits, MAX_MANIFEST_BYTES, ZipPart,
};
use crate::job::Job;
use crate::{
    CoreError, E_PACKAGE_DUPLICATE, E_PACKAGE_IO, E_PACKAGE_LAYOUT, E_PACKAGE_MANIFEST,
    E_PACKAGE_SIZE, E_PACKAGE_SYMLINK, E_PACKAGE_TARGET, E_PACKAGE_ZSTD, Manifest, Result, sha256_file, track,
};

pub const PACKAGE_FORMAT: &str = "gt.gtmod.v1";
pub const PACKAGE_EXTENSION: &str = "gtmod";
pub const ASSET_SUFFIX: &str = ".zst";
/// The list of the areas a mod changes (`areas.rs`), which packing writes.
pub const AREAS_FILE: &str = "areas.json";
pub const ZSTD_LEVEL: i32 = 3;

/// The most the file `name` of a package may hold. The manifest, recipes and table patches become
/// trees in memory many times their size, here or in the game, so they get less than the archive's
/// limits allow.
fn entry_limit(name: &str, limits: &Limits) -> u64 {
    let own = match name {
        "mod.toml" => MAX_MANIFEST_BYTES,
        _ if name.starts_with("patches/") => 4 * 1024 * 1024,
        _ if name.to_ascii_lowercase().starts_with("recipes/") => 64 * 1024,
        _ => u64::MAX,
    };
    limits.entry(name).min(own)
}

/// Whether `gtmod build` made this patch file. Reads that one field and builds no tree.
fn is_generated_patch(data: &[u8]) -> bool {
    #[derive(serde::Deserialize)]
    struct Head {
        format: String,
    }
    // Without the brace serde would take a list for the struct.
    data.trim_ascii_start().starts_with(b"{")
        && serde_json::from_slice::<Head>(data).is_ok_and(|head| head.format == "gt.patches.v1")
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct PackInfo {
    pub path: String,
    /// `sha256:<hex>` over the complete `.gtmod` bytes.
    pub hash: String,
    pub entries: usize,
    pub bytes: u64,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct UnpackInfo {
    pub path: String,
    pub entries: usize,
    pub files: Vec<String>,
}

/// Pack a mod directory into a deterministic `.gtmod`.
pub fn pack_dir(mod_dir: &Path, out_path: &Path) -> Result<PackInfo> {
    pack_dir_with_job(mod_dir, out_path, &Job::default())
}

/// [`pack_dir`], where `job` hears how many bytes of the mod are packed and can stop it.
pub fn pack_dir_with_job(mod_dir: &Path, out_path: &Path, job: &Job) -> Result<PackInfo> {
    pack(mod_dir, out_path, &Limits::default(), job)
}

pub fn pack_dir_with_limits(mod_dir: &Path, out_path: &Path, limits: &Limits) -> Result<PackInfo> {
    pack(mod_dir, out_path, limits, &Job::default())
}

/// Where a package of the mod in `mod_dir` may lie for a while. The system's folder for such files may be small, or in
/// memory: a mod with tracks gets its own `build` folder, of which nothing but the built files is packed.
pub fn scratch(mod_dir: &Path, name: &str) -> PathBuf {
    let build = mod_dir.join("build");
    let tracks = fs::read_dir(mod_dir.join(track::FOLDER)).into_iter().flatten().flatten();
    let large = tracks.into_iter().any(|entry| entry.path().extension().is_some_and(|e| e == "gttrack"));
    if large && build.is_dir() { build.join(name) } else { std::env::temp_dir().join(name) }
}

/// What an entry of the package is made of.
enum Part {
    File(Found),
    Text(Vec<u8>),
}

impl Part {
    fn len(&self) -> u64 {
        match self {
            Part::File(found) => found.len,
            Part::Text(text) => text.len() as u64,
        }
    }

    fn reader(&self) -> Result<Box<dyn Read + '_>> {
        Ok(match self {
            Part::File(found) => Box::new(File::open(&found.path).map_err(|e| archive::io_err(&found.path, e))?),
            Part::Text(text) => Box::new(&text[..]),
        })
    }
}

/// Tells `job` of each piece that is read, and stops with it.
struct Packing<'a> {
    inner: Box<dyn Read + 'a>,
    read: u64,
    /// What was packed before, and of how much.
    before: u64,
    whole: u64,
    job: &'a Job,
}

impl Read for Packing<'_> {
    fn read(&mut self, buf: &mut [u8]) -> io::Result<usize> {
        self.job.check().map_err(|e| io::Error::other(e.message))?;
        let read = self.inner.read(buf)?;
        self.read += read as u64;
        self.job.report(self.before + self.read, self.whole);
        Ok(read)
    }
}

/// Refuses to pack what is of a game disc or was converted from one.
fn refuse_disc(rel: &str, path: &Path) -> Result<()> {
    let mut file = fs::File::open(path).map_err(|e| archive::io_err(path, e))?;
    let mut bytes = Vec::new();
    let read = (&mut file).take(disc_content::HEAD as u64).read_to_end(&mut bytes);
    // A module is searched whole; the entry limits keep it small.
    let read = read.and_then(|n| if bytes.starts_with(b"\0asm") { file.read_to_end(&mut bytes) } else { Ok(n) });
    read.map_err(|e| archive::io_err(path, e))?;
    match disc_content::found(rel, &bytes) {
        Some(what) => Err(CoreError::new(
            crate::scan::E_SCAN_DISC,
            format!("{rel} is, or holds, {what}: that is never published"),
        )),
        None => Ok(()),
    }
}

fn pack(mod_dir: &Path, out_path: &Path, limits: &Limits, job: &Job) -> Result<PackInfo> {
    let manifest = Manifest::load(mod_dir).map_err(|e| {
        CoreError::new(E_PACKAGE_MANIFEST, format!("cannot load mod manifest: {}", e.message))
    })?;
    manifest.check_publishable().map_err(|e| CoreError::new(E_PACKAGE_MANIFEST, e.message))?;
    let limits = &limits.allowing(Some(&manifest));
    // Each with whether it is an asset, which is a zstd frame in the package.
    let mut entries: BTreeMap<String, (Part, bool)> = BTreeMap::new();
    let add = |entries: &mut BTreeMap<String, (Part, bool)>, rel: String, from: Part, asset: bool| -> Result<()> {
        let limit = entry_limit(&rel, limits);
        if from.len() > limit {
            let what = if asset { "asset" } else { "entry" };
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("{what} {rel:?} exceeds entry size limit {limit}{}", track_note(&rel, limits)),
            ));
        }
        let name = if asset { format!("{rel}{ASSET_SUFFIX}") } else { rel };
        archive::validate_entry_name(&name, limits)?;
        if entries.contains_key(&name) {
            return Err(CoreError::new(
                E_PACKAGE_DUPLICATE,
                format!("duplicate package entry {name:?}"),
            ));
        }
        entries.insert(name, (from, asset));
        Ok(())
    };

    // mod.toml
    let path = mod_dir.join("mod.toml");
    let len = fs::metadata(&path).map_err(|e| archive::io_err(&path, e))?.len();
    let toml = Found { rel: "mod.toml".to_string(), path, len };
    add(&mut entries, "mod.toml".to_string(), Part::File(toml), false)?;

    // Scripts (all regular files under scripts/).
    let scripts_dir = mod_dir.join("scripts");
    if scripts_dir.is_dir() {
        for found in regular_files(&scripts_dir)? {
            add(&mut entries, format!("scripts/{}", found.rel), Part::File(found), false)?;
        }
    }
    for script in manifest
        .scripts
        .iter()
        .chain(manifest.data_entry.iter())
    {
        let pkg_name = if script.starts_with("scripts/") {
            script.clone()
        } else {
            format!("scripts/{script}")
        };
        if !entries.contains_key(&pkg_name) && !entries.contains_key(script) {
            return Err(CoreError::new(
                E_PACKAGE_LAYOUT,
                format!("declared script {script:?} is missing from the mod folder"),
            ));
        }
    }

    // Compiled adc: required to be built.
    let adc_dir = mod_dir.join("build").join("adc");
    if !adc_dir.is_dir() {
        return Err(CoreError::new(
            E_PACKAGE_LAYOUT,
            "build/adc is missing; run `gtmod build` before packing",
        ));
    }
    check_built(mod_dir, &manifest)?;
    for found in regular_files(&adc_dir)? {
        add(&mut entries, format!("adc/{}", found.rel), Part::File(found), false)?;
    }

    // Source patches and generated patches share the package `patches/` tree.
    for (dir, kind) in [
        (mod_dir.join("patches"), "source"),
        (mod_dir.join("build").join("patches"), "generated"),
    ] {
        if !dir.is_dir() {
            continue;
        }
        for found in regular_files(&dir)? {
            let name = format!("patches/{}", found.rel);
            if entries.contains_key(&name) {
                return Err(CoreError::new(
                    E_PACKAGE_DUPLICATE,
                    format!("patch name collision in package ({kind}): {name:?}"),
                ));
            }
            add(&mut entries, name, Part::File(found), false)?;
        }
    }

    // All remaining regular files are assets compressed as zstd frames.
    let out_abs = std::path::absolute(out_path).unwrap_or_else(|_| out_path.to_path_buf());
    let mut tracks = false;
    for found in other_files(mod_dir, &out_abs)? {
        tracks |= track::id(&found.rel).is_some();
        add(&mut entries, found.rel.clone(), Part::File(found), true)?;
    }
    for (name, (part, _)) in &entries {
        if let Part::File(found) = part {
            refuse_disc(name.strip_suffix(ASSET_SUFFIX).unwrap_or(name), &found.path)?;
        }
    }
    // What the mod changes, for whoever reads the package. It is worked out again where it matters.
    let areas = serde_json::json!({ "schema": "gt.areas.v1", "areas": crate::areas::of_dir(mod_dir) });
    add(&mut entries, AREAS_FILE.to_string(), Part::Text(format!("{areas}\n").into_bytes()), true)?;
    // What unpacks, which is what an installation is held to; the zip below only sees it compressed.
    let unpacked: u64 = entries.values().map(|(from, _)| from.len()).sum();
    if unpacked > limits.total(tracks) {
        return Err(limits.too_large(tracks));
    }

    let packed = &std::cell::Cell::new(0);
    let count = entries.len();
    let parts = entries.iter().map(|(name, (part, asset))| ZipPart {
        name: name.clone(),
        deflate: !asset,
        write: Box::new(move |to| {
            let failed = |why: String| CoreError::new(E_PACKAGE_IO, format!("packing {name:?}: {why}"));
            let inner = Box::new(part.reader()?.take(part.len() + 1));
            let mut bytes = Packing { inner, read: 0, before: packed.get(), whole: unpacked, job };
            let done = match asset {
                true => zstd::stream::copy_encode(&mut bytes, to, ZSTD_LEVEL),
                false => io::copy(&mut bytes, to).map(drop),
            };
            let read = bytes.read;
            // A stopped read looks like a broken file.
            job.check()?;
            done.map_err(|e| failed(e.to_string()))?;
            if read != part.len() {
                return Err(failed("it was changed at the same time".to_string()));
            }
            packed.set(packed.get() + read);
            Ok(())
        }),
    });
    archive::write_parts(out_path, parts.collect(), limits)?;
    let bytes = fs::metadata(out_path).map_err(|e| archive::io_err(out_path, e))?.len();
    let hash = package_hash(out_path)?;
    Ok(PackInfo {
        path: out_path.to_string_lossy().replace('\\', "/"),
        hash,
        entries: count,
        bytes,
    })
}

/// Why a track may not be larger than other files.
pub(crate) fn track_note(path: &str, limits: &Limits) -> String {
    let (major, minor) = track::SINCE;
    match track::id(path) {
        Some(_) if limits.max_track_size == 0 => {
            format!("; a track needs api = \"^{major}.{minor}\" in mod.toml")
        }
        _ => String::new(),
    }
}

/// The text of every script, helper and livery at the time of the last `gtmod build`: `{"scripts/main.ts": "<sha256>"}`.
/// It stays out of the package.
const BUILT_FROM: &str = "build/built-from.json";

fn script_texts(mod_dir: &Path, manifest: &Manifest) -> Result<BTreeMap<String, String>> {
    let mut texts = BTreeMap::new();
    let folder = mod_dir.join("scripts");
    if folder.is_dir() {
        for Found { rel, path, .. } in regular_files(&folder)?.into_iter().filter(|found| found.rel.ends_with(".ts")) {
            texts.insert(format!("scripts/{rel}"), sha256_file(&path).map_err(|e| archive::io_err(&path, e))?);
        }
    }
    let folder = mod_dir.join(crate::livery::FOLDER);
    if folder.is_dir() {
        for Found { rel, path, .. } in regular_files(&folder)?.into_iter().filter(|found| found.rel.ends_with(".toml")) {
            let sha = sha256_file(&path).map_err(|e| archive::io_err(&path, e))?;
            texts.insert(format!("{}{rel}", crate::livery::FOLDER), sha);
        }
    }
    if let Some(entry) = &manifest.data_entry {
        let path = mod_dir.join(entry);
        texts.insert(entry.clone(), sha256_file(&path).map_err(|e| archive::io_err(&path, e))?);
    }
    Ok(texts)
}

/// Note the present text of the scripts as what `build/adc` was built from, for [`pack_dir`].
pub fn note_built_from(mod_dir: &Path, manifest: &Manifest) -> Result<()> {
    let text = serde_json::to_string_pretty(&script_texts(mod_dir, manifest)?).expect("texts serialize");
    archive::atomic_write(&mod_dir.join(BUILT_FROM), text.as_bytes())
}

/// The file the game runs for the script `source`, in the mod folder.
pub fn built_path(source: &str) -> String {
    format!("build/adc/{}.adc", source.strip_suffix(".ts").unwrap_or(source))
}

/// Refuse a mod with a script that was not built, or with any script text changed since.
fn check_built(mod_dir: &Path, manifest: &Manifest) -> Result<()> {
    let refuse = |file: &str, why: &str| {
        Err(CoreError::new(E_PACKAGE_LAYOUT, format!("{file} {why}; run `gtmod build` before packing")))
    };
    for script in manifest.scripts.iter().chain(&manifest.data_entry) {
        if !mod_dir.join(built_path(script)).is_file() {
            return refuse(script, "is not built");
        }
    }
    match changed_since_build(mod_dir, manifest)? {
        Some(file) => refuse(&file, "was changed since the last build"),
        None => Ok(()),
    }
}

/// A script, helper or livery that is not as `gtmod build` found it; liveries come first.
pub fn changed_since_build(mod_dir: &Path, manifest: &Manifest) -> Result<Option<String>> {
    // A build of an older gtmod noted nothing, and neither did an unpacked package: then there is nothing to compare.
    let Ok(noted) = fs::read(mod_dir.join(BUILT_FROM)) else { return Ok(None) };
    let noted: BTreeMap<String, String> = serde_json::from_slice(&noted).unwrap_or_default();
    let now = script_texts(mod_dir, manifest)?;
    Ok(now.keys().chain(noted.keys()).filter(|file| now.get(*file) != noted.get(*file)).min().cloned())
}

/// Unpack a `.gtmod` into `dest` (which must not exist or be an empty dir).
/// Everything is validated before extraction; extraction goes into a staging
/// directory that is renamed into place only after `mod.toml` validates.
pub fn unpack_file(package: &Path, dest: &Path) -> Result<UnpackInfo> {
    unpack_file_with_limits(package, dest, &Limits::default())
}

pub fn unpack_file_with_limits(package: &Path, dest: &Path, limits: &Limits) -> Result<UnpackInfo> {
    unpack_file_with_job(package, dest, limits, &Job::default())
}

/// [`unpack_file_with_limits`], where `job` hears how much of the package is read and can stop it.
pub fn unpack_file_with_job(package: &Path, dest: &Path, limits: &Limits, job: &Job) -> Result<UnpackInfo> {
    if dest.exists() {
        let empty = dest.is_dir()
            && fs::read_dir(dest)
                .map(|mut rd| rd.next().is_none())
                .unwrap_or(false);
        if !empty {
            return Err(CoreError::new(
                E_PACKAGE_TARGET,
                format!("unpack target exists and is not empty: {}", dest.display()),
            ));
        }
    }
    let parent = dest.parent().filter(|p| !p.as_os_str().is_empty()).unwrap_or_else(|| Path::new("."));
    fs::create_dir_all(parent).map_err(|e| archive::io_err(parent, e))?;
    let staging = archive::temp_sibling(dest);
    let _ = fs::remove_dir_all(&staging);
    fs::create_dir_all(&staging).map_err(|e| archive::io_err(&staging, e))?;
    let mut dest_files: HashSet<String> = HashSet::new();
    let mut written: Vec<String> = Vec::new();
    let mut decompressed_total: u64 = 0;
    let result = (|| -> Result<usize> {
        let archive = Archive::open(package, limits)?;
        let (entries, limits, most) = (archive.names().len(), archive.limits, archive.total_limit());
        let too_large =
            || CoreError::new(E_PACKAGE_SIZE, format!("archive decompressed total exceeds {most} bytes"));
        archive.extract(job, |name, reader| {
            let remaining = most.saturating_sub(decompressed_total);
            if remaining == 0 {
                return Err(too_large());
            }
            decompressed_total += decode_entry(name, reader, &limits, remaining, |dest_rel, content| {
                archive::validate_entry_name(&dest_rel, &limits)?;
                if !dest_files.insert(dest_rel.to_lowercase()) {
                    return Err(CoreError::new(
                        E_PACKAGE_DUPLICATE,
                        format!("package entries collide at {dest_rel:?}"),
                    ));
                }
                let out_path = staging.join(&dest_rel);
                if let Some(p) = out_path.parent() {
                    fs::create_dir_all(p).map_err(|e| archive::io_err(p, e))?;
                }
                let mut f = File::options()
                    .write(true)
                    .create_new(true)
                    .open(&out_path)
                    .map_err(|e| archive::io_err(&out_path, e))?;
                let len = match content {
                    Content::Whole(bytes) => {
                        f.write_all(&bytes).map_err(|e| archive::io_err(&out_path, e))?;
                        bytes.len() as u64
                    }
                    Content::Track(track) => {
                        let seen = track::read(track, &mut |piece| f.write_all(piece))
                            .map_err(|e| archive::io_err(&out_path, e))?;
                        seen.checked.map_err(|why| {
                            CoreError::new(crate::scan::E_SCAN_TRACK, format!("{dest_rel}: track rejected: {why}"))
                        })?;
                        seen.bytes
                    }
                };
                f.sync_all().map_err(|e| archive::io_err(&out_path, e))?;
                written.push(dest_rel);
                Ok(len)
            })?;
            Ok(())
        })?;
        // Validate the resulting installed mod manifest before publishing.
        Manifest::load(&staging).map_err(|e| {
            CoreError::new(
                E_PACKAGE_MANIFEST,
                format!("unpacked mod.toml is invalid: {}", e.message),
            )
        })?;
        Ok(entries)
    })();
    let entries = match result {
        Ok(n) => n,
        Err(e) => {
            let _ = fs::remove_dir_all(&staging);
            return Err(e);
        }
    };
    if dest.exists() {
        let _ = fs::remove_dir(dest);
    }
    if let Err(e) = fs::rename(&staging, dest) {
        let _ = fs::remove_dir_all(&staging);
        return Err(CoreError::new(
            E_PACKAGE_TARGET,
            format!("cannot publish unpacked mod at {}: {e}", dest.display()),
        ));
    }
    written.sort();
    Ok(UnpackInfo {
        path: dest.to_string_lossy().replace('\\', "/"),
        entries,
        files: written,
    })
}

/// The bytes of one file of a package.
pub(crate) enum Content<'a> {
    Whole(Vec<u8>),
    /// A track file, which comes piece by piece.
    Track(&'a mut dyn Read),
}

/// Hands one archive entry on: the mod folder path it unpacks to, and its bytes. `remaining_total` is what the whole
/// package may still unpack to.
pub(crate) fn decode_entry<T>(
    name: &str,
    reader: &mut dyn Read,
    limits: &Limits,
    remaining_total: u64,
    take: impl FnOnce(String, Content<'_>) -> Result<T>,
) -> Result<T> {
    if let Some(base) = name.strip_suffix(ASSET_SUFFIX) {
        archive::validate_entry_name(base, limits)?;
        let base_lower = base.to_ascii_lowercase();
        if base_lower == "mod.toml"
            || base_lower.starts_with("scripts/")
            || base_lower.starts_with("adc/")
            || base_lower.starts_with("patches/")
            || base_lower.starts_with("build/")
        {
            return Err(CoreError::new(
                E_PACKAGE_LAYOUT,
                format!("asset path collides with reserved package path: {name:?}"),
            ));
        }
        // An asset stored as a zstd frame (Stored in outer ZIP). Reading to its end also finds what stands behind it.
        let cap = entry_limit(base, limits).min(remaining_total);
        let broken = |e: std::io::Error| CoreError::new(E_PACKAGE_ZSTD, format!("{name}: {e}"));
        let mut decoder = zstd::stream::read::Decoder::new(reader).map_err(broken)?;
        let mut asset = CountingReader { inner: &mut decoder, count: 0, max: cap };
        let done = if track::id(base).is_some() {
            take(base.to_string(), Content::Track(&mut asset))
        } else {
            let mut data = Vec::new();
            asset.read_to_end(&mut data).map_err(broken).and_then(|_| take(base.to_string(), Content::Whole(data)))
        };
        if asset.count > cap {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("entry {name} exceeds decompressed limit {cap} (entry/remaining total){}", track_note(base, limits)),
            ));
        }
        return done;
    }
    let (path, data) = decode_plain(name, reader, entry_limit(name, limits).min(remaining_total))?;
    take(path, Content::Whole(data))
}

/// An entry that is no asset: where it unpacks to, and its bytes.
fn decode_plain(name: &str, reader: &mut dyn Read, cap: u64) -> Result<(String, Vec<u8>)> {
    let data = archive::read_entry_stream(reader, cap, name)?;
    if name == "mod.toml" {
        return Ok((name.to_string(), data));
    }
    if let Some(rest) = name.strip_prefix("scripts/") {
        if rest.is_empty() {
            return Err(CoreError::new(E_PACKAGE_LAYOUT, "empty scripts entry"));
        }
        return Ok((format!("scripts/{rest}"), data));
    }
    if let Some(rest) = name.strip_prefix("adc/") {
        if rest.is_empty() {
            return Err(CoreError::new(E_PACKAGE_LAYOUT, "empty adc entry"));
        }
        return Ok((format!("build/adc/{rest}"), data));
    }
    if let Some(rest) = name.strip_prefix("patches/") {
        if rest.is_empty() {
            return Err(CoreError::new(E_PACKAGE_LAYOUT, "empty patches entry"));
        }
        if rest == "patches.json" || is_generated_patch(&data) {
            return Ok((format!("build/patches/{rest}"), data));
        }
        return Ok((format!("patches/{rest}"), data));
    }
    Err(CoreError::new(
        E_PACKAGE_LAYOUT,
        format!("unexpected plain package entry {name:?}"),
    ))
}

/// A regular file: its path below the folder looked through, where it is, and how long.
struct Found {
    rel: String,
    path: PathBuf,
    len: u64,
}

fn regular_files(root: &Path) -> Result<Vec<Found>> {
    let mut out = Vec::new();
    walk(root, root, None, &mut out)?;
    out.sort_by(|a, b| a.rel.cmp(&b.rel));
    Ok(out)
}

fn other_files(root: &Path, out_abs: &Path) -> Result<Vec<Found>> {
    let mut out = Vec::new();
    walk(root, root, Some(out_abs), &mut out)?;
    out.sort_by(|a, b| a.rel.cmp(&b.rel));
    // Beside `page.toml`, `page/` holds the pictures of the mod's page on the Workshop, which the Studio sends there
    // by itself; without it the folder is the mod's own. Windows does not tell upper from lower case.
    let page = out.iter().any(|found| found.rel.eq_ignore_ascii_case("page.toml"));
    out.retain(|Found { rel, .. }| {
        let top = rel.split('/').next().unwrap_or(rel);
        !matches!(top, "scripts" | "patches" | "build" | ".git" | "node_modules" | "target")
            && rel != "mod.toml"
            && !(page && (top.eq_ignore_ascii_case("page") || top.eq_ignore_ascii_case("page.toml")))
            // Written anew; an unpacked package has the old one.
            && !rel.eq_ignore_ascii_case(AREAS_FILE)
            // The editor's files, which `gtmod new` writes (gtmod/src/new.rs).
            && !matches!(rel.as_str(), "tsconfig.json" | "types/gtts-lib.d.ts" | "types/gtts.d.ts")
    });
    Ok(out)
}

fn walk(base: &Path, dir: &Path, skip_file: Option<&Path>, out: &mut Vec<Found>) -> Result<()> {
    for entry in fs::read_dir(dir).map_err(|e| archive::io_err(dir, e))? {
        let path = entry.map_err(|e| archive::io_err(dir, e))?.path();
        let meta = fs::symlink_metadata(&path).map_err(|e| archive::io_err(&path, e))?;
        if meta.file_type().is_symlink() {
            return Err(CoreError::new(
                E_PACKAGE_SYMLINK,
                format!("symlinks are not allowed in a mod folder: {}", path.display()),
            ));
        }
        if meta.is_dir() {
            walk(base, &path, skip_file, out)?;
        } else if meta.is_file() {
            let abs = std::path::absolute(&path).unwrap_or_else(|_| path.clone());
            if skip_file.map(|s| s == abs.as_path()).unwrap_or(false) {
                continue;
            }
            let rel = archive::rel_to_package(base, &path).ok_or_else(|| {
                CoreError::new(
                    E_PACKAGE_IO,
                    format!("cannot derive package path for {}", path.display()),
                )
            })?;
            out.push(Found { rel, path, len: meta.len() });
        } else {
            return Err(CoreError::new(
                E_PACKAGE_IO,
                format!("unsupported special file in mod folder: {}", path.display()),
            ));
        }
    }
    Ok(())
}

/// The file `path` of a package, which is not unpacked for it: an asset, unless it has more than `most` bytes.
pub fn read_asset(package: &Path, path: &str, most: u64) -> Result<Option<Vec<u8>>> {
    let archive = Archive::open(package, &Limits::default())?;
    let limits = Limits { max_entry_size: most, ..archive.limits };
    archive.asset(&format!("{path}{ASSET_SUFFIX}"), |name, reader| {
        let read = decode_entry(name, reader, &limits, most, |_, content| match content {
            Content::Whole(bytes) => Ok(Some(bytes)),
            Content::Track(_) => Ok(None),
        });
        read.or_else(|e| if e.code == E_PACKAGE_SIZE { Ok(None) } else { Err(e) })
    })
    .map(Option::flatten)
}

/// Validate a package path without extracting it.
pub fn verify_package(package: &Path) -> Result<usize> {
    let archive = Archive::open(package, &Limits::default())?;
    if !archive.names().any(|n| n == "mod.toml") {
        return Err(CoreError::new(
            E_PACKAGE_MANIFEST,
            "package is missing mod.toml",
        ));
    }
    Ok(archive.names().len())
}

/// Compute the deterministic package hash of an existing file.
pub fn package_hash(path: &Path) -> Result<String> {
    let hex = crate::sha256_file(path).map_err(|e| archive::io_err(path, e))?;
    Ok(format!("sha256:{hex}"))
}

/// Helper used by tests/CLI: return the package output path from a directory.
pub fn default_package_path(mod_dir: &Path, mod_id: &str) -> PathBuf {
    match mod_dir.parent() {
        Some(parent) if !parent.as_os_str().is_empty() => {
            parent.join(format!("{mod_id}.{PACKAGE_EXTENSION}"))
        }
        _ => PathBuf::from(format!("{mod_id}.{PACKAGE_EXTENSION}")),
    }
}
