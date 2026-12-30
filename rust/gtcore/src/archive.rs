//! Low-level deterministic ZIP writer and hostile-archive validator/extractor.
//!
//! Never calls `ZipArchive::extract`: entry names, types, sizes, compression
//! bounds and duplicates are validated up front; extraction writes only into a
//! caller-supplied staging directory with bounded reads.

use std::collections::HashSet;
use std::fs::{self, File};
use std::io::{self, Read, Seek, SeekFrom, Write};
use std::path::{Path, PathBuf};

use zip::read::OwnedZipFileEntry;
use zip::unstable::read::ZipIterable;

use crate::job::Job;
use crate::{
    CoreError, E_PACKAGE_DUPLICATE, E_PACKAGE_IO, E_PACKAGE_LIMIT, E_PACKAGE_PATH,
    E_PACKAGE_SIZE, E_PACKAGE_SYMLINK, E_PACKAGE_ZIP, Manifest, Result, track,
};

/// The most a mod without tracks may have, unpacked and as a package: the owner's 250 MB. The Workshop's server
/// holds to it too. One with tracks may have [`track::MAX_TRACK_MOD_BYTES`].
pub const MAX_MOD_BYTES: u64 = 256 * 1024 * 1024;
/// The most `mod.toml` may have.
pub(crate) const MAX_MANIFEST_BYTES: u64 = 64 * 1024;
/// The most an archive may say about its files: 4096 of them with the longest names take 2.4 MB.
const MAX_DIRECTORY_BYTES: u64 = 4 * 1024 * 1024;

/// Safety limits applied to every archive read.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Limits {
    pub max_entries: usize,
    pub max_entry_size: u64,
    pub max_total_size: u64,
    pub max_name_len: usize,
    /// Reject an entry when `uncompressed / compressed` exceeds this ratio
    /// (for entries larger than `ratio_min_size`).
    pub max_ratio: u64,
    pub ratio_min_size: u64,
    /// Of a track file (`track.rs`) and of a mod with one; 0 where tracks have no more room than other files.
    pub max_track_size: u64,
    pub max_track_total: u64,
}

impl Default for Limits {
    fn default() -> Self {
        Self {
            max_entries: 4096,
            max_entry_size: 64 * 1024 * 1024,
            max_total_size: MAX_MOD_BYTES,
            max_name_len: 512,
            max_ratio: 256,
            ratio_min_size: 4 * 1024 * 1024,
            max_track_size: track::MAX_TRACK_BYTES,
            max_track_total: track::MAX_TRACK_MOD_BYTES,
        }
    }
}

impl Limits {
    /// What the mod of `manifest` may have.
    pub fn for_mod(manifest: &Manifest) -> Self {
        Self::default().allowing(Some(manifest))
    }

    /// These, with room for tracks only when the mod asks for a library that knows them.
    pub(crate) fn allowing(self, manifest: Option<&Manifest>) -> Self {
        match manifest {
            Some(manifest) if manifest.asks_for(track::SINCE) => self,
            _ => Self { max_track_size: 0, max_track_total: 0, ..self },
        }
    }

    /// The most the file `path` of a mod may hold.
    pub fn entry(&self, path: &str) -> u64 {
        match track::id(path) {
            Some(_) => self.max_track_size.max(self.max_entry_size),
            None => self.max_entry_size,
        }
    }

    /// The most the entry `name` of a package may have: a compressed track that does not get smaller gets a little
    /// larger.
    fn packed(&self, name: &str) -> u64 {
        match name.strip_suffix(crate::package::ASSET_SUFFIX) {
            Some(path) if track::id(path).is_some() => self.entry(path) / 256 * 257,
            _ => self.max_entry_size,
        }
    }

    /// The most a mod may have in all, by whether a track is in it.
    pub fn total(&self, tracks: bool) -> u64 {
        if tracks { self.max_track_total.max(self.max_total_size) } else { self.max_total_size }
    }

    pub(crate) fn too_large(&self, tracks: bool) -> CoreError {
        let without = if tracks { "" } else { " without a track" };
        CoreError::new(
            E_PACKAGE_SIZE,
            format!("the mod is larger than the {} MiB a mod{without} may have", self.total(tracks) >> 20),
        )
    }
}

/// One entry to write into a ZIP archive.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ZipInput {
    /// Canonical package-relative path with `/` separators.
    pub name: String,
    pub data: Vec<u8>,
    /// Deflate plain entries; already-compressed entries (zstd frames) stay stored.
    pub deflate: bool,
}

/// The one rule for the path of a file in a mod; `runtime/mod` has the same for what it reads. Rejects traversal,
/// absolute paths, control characters and what Windows allows in no name (`\ : < > " | ? *`), empty/`.` components,
/// `..` anywhere (even inside a name), trailing dots/spaces, and Windows reserved device names.
pub fn validate_entry_name(name: &str, limits: &Limits) -> Result<()> {
    if name.is_empty() || name.len() > limits.max_name_len {
        return Err(CoreError::new(
            E_PACKAGE_PATH,
            format!("invalid archive entry name length: {name:?}"),
        ));
    }
    if name.starts_with('/') || name.ends_with('/') {
        return Err(CoreError::new(
            E_PACKAGE_PATH,
            format!("archive entry must be a relative file path: {name:?}"),
        ));
    }
    for ch in name.chars() {
        if matches!(ch, '\\' | ':' | '<' | '>' | '"' | '|' | '?' | '*') || ch.is_control() {
            return Err(CoreError::new(
                E_PACKAGE_PATH,
                format!("{ch:?} cannot stand in a file name on every system: {name:?}"),
            ));
        }
    }
    for part in name.split('/') {
        if part.is_empty() || part == "." || part.contains("..") {
            return Err(CoreError::new(
                E_PACKAGE_PATH,
                format!("forbidden path component in archive entry: {name:?}"),
            ));
        }
        if part.ends_with('.') || part.ends_with(' ') {
            return Err(CoreError::new(
                E_PACKAGE_PATH,
                format!("trailing dot/space in archive entry: {name:?}"),
            ));
        }
        let stem = part.split('.').next().unwrap_or(part).trim_end_matches(' ');
        let upper = stem.to_ascii_uppercase();
        let reserved = matches!(
            upper.as_str(),
            "CON" | "PRN" | "AUX" | "NUL"
        ) || upper
            .strip_prefix("COM")
            .or_else(|| upper.strip_prefix("LPT"))
            .is_some_and(|port| matches!(port, "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9" | "¹" | "²" | "³"));
        if reserved {
            return Err(CoreError::new(
                E_PACKAGE_PATH,
                format!("Windows reserved device name in archive entry: {name:?}"),
            ));
        }
    }
    Ok(())
}

/// A package whose every entry is checked before anything is read out of it.
pub struct Archive {
    file: File,
    entries: Vec<(String, OwnedZipFileEntry)>,
    /// What this mod may have, by its own manifest.
    pub limits: Limits,
}

impl Archive {
    /// Opens the package at `path`. What its directory claims costs no memory until it is found true and small.
    pub fn open(path: &Path, limits: &Limits) -> Result<Self> {
        let mut file = File::open(path).map_err(|e| io_err(path, e))?;
        let broken = |e: zip::result::ZipError| {
            CoreError::new(E_PACKAGE_ZIP, format!("invalid ZIP archive {}: {e}", path.display()))
        };
        let mut directory = ZipIterable::try_new(&mut file, zip::read::Config::default()).map_err(broken)?;
        if directory.len() > limits.max_entries {
            return Err(CoreError::new(
                E_PACKAGE_LIMIT,
                format!("archive has {} entries (limit {})", directory.len(), limits.max_entries),
            ));
        }
        let mut found: Vec<OwnedZipFileEntry> = Vec::with_capacity(directory.len());
        for entry in directory.files().map_err(broken)? {
            let entry = OwnedZipFileEntry::from(entry.map_err(broken)?);
            let first = found.first().unwrap_or(&entry).central_header_start();
            if entry.central_header_start().saturating_sub(first) > MAX_DIRECTORY_BYTES {
                return Err(CoreError::new(E_PACKAGE_LIMIT, "the list of files in the archive is too long"));
            }
            found.push(entry);
        }
        let manifest = found.iter().find(|entry| entry.name_raw() == b"mod.toml").and_then(|entry| {
            let mut text = String::new();
            let reader = entry.as_ref().with_reader(&mut file, zip::ZipReadOptions::new()).ok()?;
            reader.take(MAX_MANIFEST_BYTES).read_to_string(&mut text).ok()?;
            Manifest::parse_str(&text).ok()
        });
        let limits = limits.allowing(manifest.as_ref());
        Ok(Self { file, entries: checked(found, &limits)?, limits })
    }

    pub fn names(&self) -> impl ExactSizeIterator<Item = &str> {
        self.entries.iter().map(|(name, _)| name.as_str())
    }

    /// The most this mod may have in all.
    pub fn total_limit(&self) -> u64 {
        self.limits.total(has_tracks(self.names()))
    }

    /// What `take` makes of the one entry `name`, if there is such.
    pub(crate) fn asset<T>(mut self, name: &str, take: impl FnOnce(&str, &mut dyn Read) -> Result<T>) -> Result<Option<T>> {
        let Some((_, entry)) = self.entries.iter().find(|(entry, _)| entry == name) else { return Ok(None) };
        let mut reader = entry
            .as_ref()
            .with_reader(&mut self.file, zip::ZipReadOptions::new())
            .map_err(|e| CoreError::new(E_PACKAGE_ZIP, format!("{name} is unreadable: {e}")))?;
        take(name, &mut reader).map(Some)
    }

    /// Streams each entry into `sink(name, reader)`. `job` hears how much of the package is read, and can stop it.
    pub fn extract(self, job: &Job, mut sink: impl FnMut(&str, &mut dyn Read) -> Result<()>) -> Result<()> {
        let most = self.total_limit();
        let Self { file, entries, limits } = self;
        let whole = file.metadata().map_or(0, |meta| meta.len());
        let mut file = Watched { file, read: 0, whole, job };
        let mut total: u64 = 0;
        for (name, entry) in &entries {
            let done = read_entry(&mut file, name, entry, &limits, &mut sink);
            // A stopped read looks like a broken archive.
            job.check()?;
            total = total.saturating_add(done?);
            if total > most {
                return Err(CoreError::new(E_PACKAGE_SIZE, format!("archive decompressed total exceeds {most} bytes")));
            }
        }
        Ok(())
    }
}

/// Whether one of the entries `names` of a package is a track.
fn has_tracks<'a>(mut names: impl Iterator<Item = &'a str>) -> bool {
    names.any(|name| name.strip_suffix(crate::package::ASSET_SUFFIX).is_some_and(|path| track::id(path).is_some()))
}

/// The entries with their names, once all of them are found good.
fn checked(found: Vec<OwnedZipFileEntry>, limits: &Limits) -> Result<Vec<(String, OwnedZipFileEntry)>> {
    let most = limits.total(has_tracks(found.iter().filter_map(|entry| std::str::from_utf8(entry.name_raw()).ok())));
    let mut seen: HashSet<String> = HashSet::new();
    let mut total: u64 = 0;
    let mut entries = Vec::with_capacity(found.len());
    for (i, entry) in found.into_iter().enumerate() {
        let name = entry
            .name()
            .map_err(|e| CoreError::new(E_PACKAGE_PATH, format!("entry {i} has invalid name: {e}")))?
            .into_owned();
        validate_entry_name(&name, limits)?;
        if entry.is_dir() {
            return Err(CoreError::new(
                E_PACKAGE_PATH,
                format!("unexpected directory entry {name:?}"),
            ));
        }
        if entry.is_symlink() {
            return Err(CoreError::new(
                E_PACKAGE_SYMLINK,
                format!("symlink entry forbidden: {name:?}"),
            ));
        }
        if entry.encrypted() {
            return Err(CoreError::new(
                E_PACKAGE_ZIP,
                format!("encrypted entry forbidden: {name:?}"),
            ));
        }
        match entry.compression() {
            zip::CompressionMethod::Stored | zip::CompressionMethod::Deflated => {}
            other => {
                return Err(CoreError::new(
                    E_PACKAGE_ZIP,
                    format!("unsupported compression method {other:?} for {name:?}"),
                ));
            }
        }
        if let Some(mode) = entry.unix_mode() {
            let kind = mode & 0o170000;
            if kind == 0o120000 {
                return Err(CoreError::new(
                    E_PACKAGE_SYMLINK,
                    format!("symlink mode forbidden: {name:?}"),
                ));
            }
            if kind != 0 && kind != 0o100000 {
                return Err(CoreError::new(
                    E_PACKAGE_PATH,
                    format!("non-regular file mode {mode:#o} forbidden: {name:?}"),
                ));
            }
        }
        let size = entry.size();
        let compressed = entry.compressed_size();
        if size > limits.packed(&name) {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("entry {name:?} declares {size} bytes (limit {})", limits.packed(&name)),
            ));
        }
        if size >= limits.ratio_min_size && compressed > 0 && size / compressed > limits.max_ratio {
            return Err(CoreError::new(
                E_PACKAGE_LIMIT,
                format!("entry {name:?} compression ratio exceeds {}", limits.max_ratio),
            ));
        }
        if size > 0 && compressed == 0 {
            return Err(CoreError::new(
                E_PACKAGE_LIMIT,
                format!("entry {name:?} declares data with zero compressed size"),
            ));
        }
        total = total.saturating_add(size);
        if total > most {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("archive uncompressed total exceeds {most} bytes"),
            ));
        }
        if !seen.insert(name.to_lowercase()) {
            return Err(CoreError::new(
                E_PACKAGE_DUPLICATE,
                format!("duplicate archive entry: {name:?}"),
            ));
        }
        entries.push((name, entry));
    }
    Ok(entries)
}

/// Hands one entry to `sink`; how long it was.
fn read_entry(
    file: &mut Watched,
    name: &str,
    entry: &OwnedZipFileEntry,
    limits: &Limits,
    sink: &mut impl FnMut(&str, &mut dyn Read) -> Result<()>,
) -> Result<u64> {
    let max = limits.packed(name);
    let mut inner = entry
        .as_ref()
        .with_reader(file, zip::ZipReadOptions::new())
        .map_err(|e| CoreError::new(E_PACKAGE_ZIP, format!("{name} is unreadable: {e}")))?;
    let mut counted = CountingReader { inner: &mut inner, count: 0, max };
    sink(name, &mut counted)?;
    // What the sink left, so that the length and the checksum are of all of it.
    let rest = io::copy(&mut counted, &mut io::sink());
    if counted.count > max {
        return Err(CoreError::new(
            E_PACKAGE_SIZE,
            format!("entry {name:?} exceeds decompressed limit {max}"),
        ));
    }
    rest.map_err(|e| CoreError::new(E_PACKAGE_ZIP, format!("{name}: {e}")))?;
    if counted.count != entry.size() {
        return Err(CoreError::new(
            E_PACKAGE_ZIP,
            format!("entry {name:?} size mismatch: header {}, actual {}", entry.size(), counted.count),
        ));
    }
    Ok(counted.count)
}

/// The file of a package while it is read.
struct Watched<'a> {
    file: File,
    read: u64,
    whole: u64,
    job: &'a Job,
}

impl Read for Watched<'_> {
    fn read(&mut self, buf: &mut [u8]) -> io::Result<usize> {
        self.job.check().map_err(|e| io::Error::other(e.message))?;
        let read = self.file.read(buf)?;
        self.read = (self.read + read as u64).min(self.whole);
        self.job.report(self.read, self.whole);
        Ok(read)
    }
}

impl Seek for Watched<'_> {
    fn seek(&mut self, to: SeekFrom) -> io::Result<u64> {
        self.file.seek(to)
    }
}

/// Fails once more than `max` bytes came.
pub(crate) struct CountingReader<'a, R: Read + ?Sized> {
    pub(crate) inner: &'a mut R,
    pub(crate) count: u64,
    pub(crate) max: u64,
}

impl<R: Read + ?Sized> Read for CountingReader<'_, R> {
    fn read(&mut self, buf: &mut [u8]) -> io::Result<usize> {
        if self.count > self.max {
            return Err(io::Error::new(io::ErrorKind::InvalidData, "entry exceeds size limit"));
        }
        let n = self.inner.read(buf)?;
        self.count = self.count.saturating_add(n as u64);
        if self.count > self.max {
            return Err(io::Error::new(io::ErrorKind::InvalidData, "entry exceeds size limit"));
        }
        Ok(n)
    }
}

/// Read a ZIP entry to bytes with a hard cap (used by package-level checks).
pub fn read_entry_stream(reader: &mut dyn Read, max: u64, label: &str) -> Result<Vec<u8>> {
    let mut buf = Vec::new();
    let mut limited = reader.take(max.saturating_add(1));
    limited.read_to_end(&mut buf).map_err(|e| {
        CoreError::new(E_PACKAGE_ZIP, format!("cannot read {label}: {e}"))
    })?;
    if buf.len() as u64 > max {
        return Err(CoreError::new(
            E_PACKAGE_SIZE,
            format!("entry {label} exceeds decompressed limit {max}"),
        ));
    }
    Ok(buf)
}

/// Write a deterministic ZIP archive atomically (temp in the same directory +
/// fsync + rename). Entries must be sorted by caller (we sort defensively);
/// timestamps and permissions are fixed so repeated packs are byte-identical.
pub fn write_zip_atomic(path: &Path, entries: &[ZipInput], limits: &Limits) -> Result<()> {
    let parts = entries.iter().map(|entry| ZipPart {
        name: entry.name.clone(),
        deflate: entry.deflate,
        write: Box::new(|to| to.write_all(&entry.data).map_err(|e| CoreError::new(E_PACKAGE_ZIP, e.to_string()))),
    });
    write_parts(path, parts.collect(), limits)
}

type WritePart<'a> = Box<dyn FnOnce(&mut dyn Write) -> Result<()> + 'a>;

/// One entry to write into a ZIP archive, its bytes made only when it is its turn.
pub(crate) struct ZipPart<'a> {
    pub name: String,
    pub deflate: bool,
    pub write: WritePart<'a>,
}

/// [`write_zip_atomic`], of entries that need not be in memory.
pub(crate) fn write_parts(path: &Path, mut parts: Vec<ZipPart>, limits: &Limits) -> Result<()> {
    if parts.len() > limits.max_entries {
        return Err(CoreError::new(
            E_PACKAGE_LIMIT,
            format!("too many entries: {} (limit {})", parts.len(), limits.max_entries),
        ));
    }
    parts.sort_by(|a, b| a.name.cmp(&b.name));
    let mut seen = HashSet::new();
    for part in &parts {
        validate_entry_name(&part.name, limits)?;
        if !seen.insert(part.name.to_lowercase()) {
            return Err(CoreError::new(
                E_PACKAGE_DUPLICATE,
                format!("duplicate archive entry: {:?}", part.name),
            ));
        }
    }
    if let Some(parent) = path.parent() {
        fs::create_dir_all(parent).map_err(|e| {
            CoreError::new(E_PACKAGE_IO, format!("{}: {e}", parent.display()))
        })?;
    }
    let tmp = temp_sibling(path);
    let result = (|| -> Result<()> {
        let file = File::create(&tmp).map_err(|e| {
            CoreError::new(E_PACKAGE_IO, format!("{}: {e}", tmp.display()))
        })?;
        let mut writer = zip::ZipWriter::new(file);
        let fixed_time = zip::DateTime::from_date_and_time(1980, 1, 1, 0, 0, 0)
            .map_err(|e| CoreError::new(E_PACKAGE_ZIP, format!("timestamp: {e}")))?;
        for ZipPart { name, deflate, write } in parts {
            let method = if deflate {
                zip::CompressionMethod::Deflated
            } else {
                zip::CompressionMethod::Stored
            };
            let options = zip::write::SimpleFileOptions::default()
                .compression_method(method)
                .last_modified_time(fixed_time)
                .unix_permissions(0o644);
            writer
                .start_file(name.clone(), options)
                .map_err(|e| CoreError::new(E_PACKAGE_ZIP, format!("start {name}: {e}")))?;
            // What deflate makes of a file depends on the pieces it gets, so it gets it whole: the same mod is to be
            // the same package whichever version of this packed it. The large files are assets, which are only stored.
            let mut whole = Vec::new();
            let inner: &mut dyn Write = if deflate { &mut whole } else { &mut writer };
            let mut counted = CountingWriter { inner, left: limits.packed(&name), over: false };
            let written = write(&mut counted);
            if counted.over {
                return Err(CoreError::new(E_PACKAGE_SIZE, format!("entry {name:?} exceeds entry size limit")));
            }
            written?;
            writer
                .write_all(&whole)
                .map_err(|e| CoreError::new(E_PACKAGE_ZIP, format!("write {name}: {e}")))?;
        }
        let file = writer
            .finish()
            .map_err(|e| CoreError::new(E_PACKAGE_ZIP, format!("finish archive: {e}")))?;
        file.sync_all().map_err(|e| {
            CoreError::new(E_PACKAGE_IO, format!("{}: {e}", tmp.display()))
        })?;
        fs::rename(&tmp, path).map_err(|e| {
            let _ = fs::remove_file(&tmp);
            CoreError::new(E_PACKAGE_IO, format!("{}: {e}", path.display()))
        })?;
        Ok(())
    })();
    if result.is_err() {
        let _ = fs::remove_file(&tmp);
    }
    result
}

/// Takes no more than `left` bytes.
struct CountingWriter<'a> {
    inner: &'a mut dyn Write,
    left: u64,
    over: bool,
}

impl Write for CountingWriter<'_> {
    fn write(&mut self, buf: &[u8]) -> io::Result<usize> {
        if buf.len() as u64 > self.left {
            self.over = true;
            return Err(io::Error::new(io::ErrorKind::InvalidData, "entry exceeds size limit"));
        }
        let written = self.inner.write(buf)?;
        self.left -= written as u64;
        Ok(written)
    }

    fn flush(&mut self) -> io::Result<()> {
        self.inner.flush()
    }
}

/// Write bytes atomically to `path` (temp sibling + fsync + rename).
pub fn atomic_write(path: &Path, bytes: &[u8]) -> Result<()> {
    if let Some(parent) = path.parent() {
        fs::create_dir_all(parent).map_err(|e| {
            CoreError::new(E_PACKAGE_IO, format!("{}: {e}", parent.display()))
        })?;
    }
    let tmp = temp_sibling(path);
    let result = (|| -> Result<()> {
        let mut f = File::create(&tmp).map_err(|e| {
            CoreError::new(E_PACKAGE_IO, format!("{}: {e}", tmp.display()))
        })?;
        f.write_all(bytes).map_err(|e| {
            CoreError::new(E_PACKAGE_IO, format!("{}: {e}", tmp.display()))
        })?;
        f.sync_all().map_err(|e| {
            CoreError::new(E_PACKAGE_IO, format!("{}: {e}", tmp.display()))
        })?;
        fs::rename(&tmp, path).map_err(|e| {
            CoreError::new(E_PACKAGE_IO, format!("{}: {e}", path.display()))
        })?;
        Ok(())
    })();
    if result.is_err() {
        let _ = fs::remove_file(&tmp);
    }
    result
}

pub fn temp_sibling(path: &Path) -> PathBuf {
    use std::sync::atomic::{AtomicU64, Ordering};
    static COUNTER: AtomicU64 = AtomicU64::new(1);
    let nonce = COUNTER.fetch_add(1, Ordering::Relaxed);
    let pid = std::process::id();
    let name = path
        .file_name()
        .map(|n| n.to_string_lossy().into_owned())
        .unwrap_or_else(|| "pkg".into());
    let tmp_name = format!(".{name}.tmp-{pid}-{nonce}");
    match path.parent() {
        Some(parent) if !parent.as_os_str().is_empty() => parent.join(tmp_name),
        _ => PathBuf::from(tmp_name),
    }
}

/// Normalize a Windows-free package date for callers.
pub fn io_err(path: &Path, e: io::Error) -> CoreError {
    CoreError::new(E_PACKAGE_IO, format!("{}: {e}", path.display()))
}

/// Convert a relative path into a canonical `/` package path (no validation).
pub fn rel_to_package(root: &Path, path: &Path) -> Option<String> {
    let rel = path.strip_prefix(root).ok()?;
    let mut parts = Vec::new();
    for c in rel.components() {
        match c {
            std::path::Component::Normal(s) => parts.push(s.to_string_lossy().into_owned()),
            _ => return None,
        }
    }
    if parts.is_empty() {
        None
    } else {
        Some(parts.join("/"))
    }
}

/// Check a `PathBuf` produced by `ZipFile::enclosed_name` has no traversal.
pub fn check_enclosed(path: &Path, expected: &str, limits: &Limits) -> Result<()> {
    validate_entry_name(expected, limits)?;
    if path.is_absolute() || path.components().any(|c| matches!(c, std::path::Component::ParentDir)) {
        return Err(CoreError::new(
            E_PACKAGE_PATH,
            format!("unsafe enclosed path for {expected:?}"),
        ));
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn names_reject_traversal_and_windows_devices() {
        let lim = Limits::default();
        for bad in ["../a", "a/../../b", "/abs", "C:/x", "a\\b", "CON", "aux.txt", "dir/NUL.txt", "com1", "lpt9", "a.", "a /b", "what?.txt", "a*b", "<a>", "a|b", "say \"a\".txt", "COM¹.txt", "nul .txt"] {
            assert!(validate_entry_name(bad, &lim).is_err(), "should reject {bad}");
        }
        for good in ["mod.toml", "scripts/main.ts", "adc/scripts/main.adc", "assets/tex.bin.zst", "patches/a.json"] {
            assert!(validate_entry_name(good, &lim).is_ok(), "should accept {good}");
        }
    }
}
