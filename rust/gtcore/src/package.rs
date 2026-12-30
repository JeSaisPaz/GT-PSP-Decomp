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
use std::io::{Cursor, Read};
use std::path::{Path, PathBuf};

use crate::archive::{
    self, Limits, ZipInput,
};
use crate::{
    CoreError, E_PACKAGE_DUPLICATE, E_PACKAGE_IO, E_PACKAGE_LAYOUT, E_PACKAGE_MANIFEST,
    E_PACKAGE_SIZE, E_PACKAGE_SYMLINK, E_PACKAGE_TARGET, E_PACKAGE_ZSTD, Manifest, Result, sha256_file,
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
        "mod.toml" => 64 * 1024,
        _ if name.starts_with("patches/") => 4 * 1024 * 1024,
        _ if name.to_ascii_lowercase().starts_with("recipes/") => 64 * 1024,
        _ => u64::MAX,
    };
    limits.max_entry_size.min(own)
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
    pack_dir_with_limits(mod_dir, out_path, &Limits::default())
}

pub fn pack_dir_with_limits(mod_dir: &Path, out_path: &Path, limits: &Limits) -> Result<PackInfo> {
    let manifest = Manifest::load(mod_dir).map_err(|e| {
        CoreError::new(E_PACKAGE_MANIFEST, format!("cannot load mod manifest: {}", e.message))
    })?;
    manifest.check_publishable().map_err(|e| CoreError::new(E_PACKAGE_MANIFEST, e.message))?;
    let mut entries: BTreeMap<String, (Vec<u8>, bool)> = BTreeMap::new();
    let add = |entries: &mut BTreeMap<String, (Vec<u8>, bool)>,
               name: String,
               data: Vec<u8>,
               deflate: bool|
     -> Result<()> {
        archive::validate_entry_name(&name, limits)?;
        let limit = entry_limit(&name, limits);
        if data.len() as u64 > limit {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("entry {name:?} exceeds entry size limit {limit}"),
            ));
        }
        if entries.contains_key(&name) {
            return Err(CoreError::new(
                E_PACKAGE_DUPLICATE,
                format!("duplicate package entry {name:?}"),
            ));
        }
        entries.insert(name, (data, deflate));
        Ok(())
    };

    // mod.toml
    let toml_path = mod_dir.join("mod.toml");
    let toml_bytes = fs::read(&toml_path)
        .map_err(|e| archive::io_err(&toml_path, e))?;
    add(&mut entries, "mod.toml".to_string(), toml_bytes, true)?;

    // Scripts (all regular files under scripts/).
    let scripts_dir = mod_dir.join("scripts");
    if scripts_dir.is_dir() {
        for (rel, data) in walk_regular_files(&scripts_dir)? {
            add(&mut entries, format!("scripts/{rel}"), data, true)?;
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
    for (rel, data) in walk_regular_files(&adc_dir)? {
        add(&mut entries, format!("adc/{rel}"), data, true)?;
    }

    // Source patches and generated patches share the package `patches/` tree.
    for (dir, kind) in [
        (mod_dir.join("patches"), "source"),
        (mod_dir.join("build").join("patches"), "generated"),
    ] {
        if !dir.is_dir() {
            continue;
        }
        for (rel, data) in walk_regular_files(&dir)? {
            let name = format!("patches/{rel}");
            if entries.contains_key(&name) {
                return Err(CoreError::new(
                    E_PACKAGE_DUPLICATE,
                    format!("patch name collision in package ({kind}): {name:?}"),
                ));
            }
            add(&mut entries, name, data, true)?;
        }
    }

    // All remaining regular files are assets compressed as zstd frames.
    let out_abs = std::path::absolute(out_path).unwrap_or_else(|_| out_path.to_path_buf());
    let mut assets = walk_other_files(mod_dir, &out_abs)?;
    // What the mod changes, for whoever reads the package. It is worked out again where it matters.
    let areas = serde_json::json!({ "schema": "gt.areas.v1", "areas": crate::areas::of_dir(mod_dir) });
    assets.push((AREAS_FILE.to_string(), format!("{areas}\n").into_bytes()));
    // What unpacks, which is what an installation is held to; the zip below only sees it compressed.
    let mut unpacked: u64 = entries.values().map(|(data, _)| data.len() as u64).sum();
    for (rel, data) in assets {
        let limit = entry_limit(&rel, limits);
        if data.len() as u64 > limit {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("asset {rel:?} exceeds entry size limit {limit}"),
            ));
        }
        unpacked += data.len() as u64;
        let zst = zstd::stream::encode_all(Cursor::new(&data), ZSTD_LEVEL).map_err(|e| {
            CoreError::new(E_PACKAGE_ZSTD, format!("zstd encode {rel}: {e}"))
        })?;
        add(&mut entries, format!("{rel}{ASSET_SUFFIX}"), zst, false)?;
    }
    if unpacked > limits.max_total_size {
        return Err(CoreError::new(
            E_PACKAGE_SIZE,
            format!("the mod is larger than the {} MiB a mod may have", limits.max_total_size >> 20),
        ));
    }

    let zip_entries: Vec<ZipInput> = entries
        .into_iter()
        .map(|(name, (data, deflate))| ZipInput { name, data, deflate })
        .collect();
    archive::write_zip_atomic(out_path, &zip_entries, limits)?;
    let bytes = fs::metadata(out_path).map_err(|e| archive::io_err(out_path, e))?.len();
    let hash = package_hash(out_path)?;
    Ok(PackInfo {
        path: out_path.to_string_lossy().replace('\\', "/"),
        hash,
        entries: zip_entries.len(),
        bytes,
    })
}

/// The text of every script, helper and livery at the time of the last `gtmod build`: `{"scripts/main.ts": "<sha256>"}`.
/// It stays out of the package.
const BUILT_FROM: &str = "build/built-from.json";

fn script_texts(mod_dir: &Path, manifest: &Manifest) -> Result<BTreeMap<String, String>> {
    let mut texts = BTreeMap::new();
    let folder = mod_dir.join("scripts");
    if folder.is_dir() {
        for (rel, data) in walk_regular_files(&folder)? {
            if rel.ends_with(".ts") {
                texts.insert(format!("scripts/{rel}"), crate::sha256_hex(&data));
            }
        }
    }
    let folder = mod_dir.join(crate::livery::FOLDER);
    if folder.is_dir() {
        for (rel, data) in walk_regular_files(&folder)?.into_iter().filter(|(rel, _)| rel.ends_with(".toml")) {
            texts.insert(format!("{}{rel}", crate::livery::FOLDER), crate::sha256_hex(&data));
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
        let names = archive::extract_archive(package, limits, |name, reader| {
            let remaining = limits.max_total_size.saturating_sub(decompressed_total);
            if remaining == 0 {
                return Err(CoreError::new(
                    E_PACKAGE_SIZE,
                    format!("archive decompressed total exceeds {} bytes", limits.max_total_size),
                ));
            }
            let (dest_rel, bytes) = decode_entry(name, reader, limits, remaining)?;
            decompressed_total = decompressed_total.saturating_add(bytes.len() as u64);
            if decompressed_total > limits.max_total_size {
                return Err(CoreError::new(
                    E_PACKAGE_SIZE,
                    format!("archive decompressed total exceeds {} bytes", limits.max_total_size),
                ));
            }
            archive::validate_entry_name(&dest_rel, limits)?;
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
            use std::io::Write;
            f.write_all(&bytes).map_err(|e| archive::io_err(&out_path, e))?;
            f.sync_all().map_err(|e| archive::io_err(&out_path, e))?;
            written.push(dest_rel);
            Ok(())
        })?;
        // Validate the resulting installed mod manifest before publishing.
        Manifest::load(&staging).map_err(|e| {
            CoreError::new(
                E_PACKAGE_MANIFEST,
                format!("unpacked mod.toml is invalid: {}", e.message),
            )
        })?;
        Ok(names.len())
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

/// One archive entry as the mod folder path it unpacks to, and its bytes. `remaining_total` is what
/// the whole package may still unpack to.
pub(crate) fn decode_entry(
    name: &str,
    reader: &mut dyn Read,
    limits: &Limits,
    remaining_total: u64,
) -> Result<(String, Vec<u8>)> {
    let cap = limits.max_entry_size.min(remaining_total);
    if let Some(base) = name.strip_suffix(ASSET_SUFFIX) {
        // An asset stored as a zstd frame (Stored in outer ZIP).
        let cap = cap.min(entry_limit(base, limits));
        let compressed = archive::read_entry_stream(reader, limits.max_entry_size, name)?;
        let mut decoder = zstd::stream::read::Decoder::new(Cursor::new(&compressed))
            .map_err(|e| CoreError::new(E_PACKAGE_ZSTD, format!("{name}: {e}")))?;
        let mut data = Vec::new();
        {
            let mut limited = (&mut decoder).take(cap.saturating_add(1));
            limited.read_to_end(&mut data).map_err(|e| {
                CoreError::new(E_PACKAGE_ZSTD, format!("{name}: {e}"))
            })?;
        }
        if data.len() as u64 > cap {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("entry {name} exceeds decompressed limit {} (entry/remaining total)", cap),
            ));
        }
        // Ensure the zstd stream has no trailing frame/garbage.
        let mut tail = [0u8; 1];
        match decoder.read(&mut tail) {
            Ok(0) => {}
            Ok(_) => {
                return Err(CoreError::new(
                    E_PACKAGE_ZSTD,
                    format!("{name}: trailing data after zstd frame"),
                ));
            }
            Err(e) => {
                return Err(CoreError::new(E_PACKAGE_ZSTD, format!("{name}: {e}")));
            }
        }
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
        return Ok((base.to_string(), data));
    }
    let data = archive::read_entry_stream(reader, cap.min(entry_limit(name, limits)), name)?;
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

fn walk_regular_files(root: &Path) -> Result<Vec<(String, Vec<u8>)>> {
    let mut out = Vec::new();
    walk_inner(root, root, None, &mut |rel, data| {
        out.push((rel, data));
        Ok(())
    })?;
    out.sort_by(|a, b| a.0.cmp(&b.0));
    Ok(out)
}

fn walk_other_files(root: &Path, out_abs: &Path) -> Result<Vec<(String, Vec<u8>)>> {
    let mut out = Vec::new();
    walk_inner(root, root, Some(out_abs), &mut |rel, data| {
        out.push((rel, data));
        Ok(())
    })?;
    out.sort_by(|a, b| a.0.cmp(&b.0));
    // Beside `page.toml`, `page/` holds the pictures of the mod's page on the Workshop, which the Studio sends there
    // by itself; without it the folder is the mod's own. Windows does not tell upper from lower case.
    let page = out.iter().any(|(rel, _)| rel.eq_ignore_ascii_case("page.toml"));
    out.retain(|(rel, _)| {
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

fn walk_inner<F>(
    base: &Path,
    dir: &Path,
    skip_file: Option<&Path>,
    f: &mut F,
) -> Result<()>
where
    F: FnMut(String, Vec<u8>) -> Result<()>,
{
    let mut entries: Vec<_> = fs::read_dir(dir)
        .map_err(|e| archive::io_err(dir, e))?
        .collect::<std::result::Result<Vec<_>, _>>()
        .map_err(|e| archive::io_err(dir, e))?;
    entries.sort_by_key(|e| e.file_name());
    for entry in entries {
        let path = entry.path();
        let meta = fs::symlink_metadata(&path).map_err(|e| archive::io_err(&path, e))?;
        if meta.file_type().is_symlink() {
            return Err(CoreError::new(
                E_PACKAGE_SYMLINK,
                format!("symlinks are not allowed in a mod folder: {}", path.display()),
            ));
        }
        if meta.is_dir() {
            walk_inner(base, &path, skip_file, f)?;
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
            if meta.len() > Limits::default().max_entry_size {
                return Err(CoreError::new(
                    E_PACKAGE_SIZE,
                    format!("file {rel:?} exceeds entry size limit"),
                ));
            }
            let data = fs::read(&path).map_err(|e| archive::io_err(&path, e))?;
            f(rel, data)?;
        } else {
            return Err(CoreError::new(
                E_PACKAGE_IO,
                format!("unsupported special file in mod folder: {}", path.display()),
            ));
        }
    }
    Ok(())
}

/// Validate a package path without extracting it.
pub fn verify_package(package: &Path) -> Result<usize> {
    let names = archive::validate_archive(package, &Limits::default())?;
    if !names.iter().any(|n| n == "mod.toml") {
        return Err(CoreError::new(
            E_PACKAGE_MANIFEST,
            "package is missing mod.toml",
        ));
    }
    Ok(names.len())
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
