//! Low-level deterministic ZIP writer and hostile-archive validator/extractor.
//!
//! Never calls `ZipArchive::extract`: entry names, types, sizes, compression
//! bounds and duplicates are validated up front; extraction writes only into a
//! caller-supplied staging directory with bounded reads.

use std::collections::HashSet;
use std::fs::{self, File};
use std::io::{self, Read, Write};
use std::path::{Path, PathBuf};

use crate::{
    CoreError, E_PACKAGE_DUPLICATE, E_PACKAGE_IO, E_PACKAGE_LIMIT, E_PACKAGE_PATH,
    E_PACKAGE_SIZE, E_PACKAGE_SYMLINK, E_PACKAGE_ZIP, Result,
};

/// The most a mod may have, unpacked and as a package: the owner's 250 MB. The Workshop's server and the
/// launcher's download hold to it too.
pub const MAX_MOD_BYTES: u64 = 256 * 1024 * 1024;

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
        }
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

/// Validate all entries before extracting anything; returns the validated names.
pub fn validate_archive(path: &Path, limits: &Limits) -> Result<Vec<String>> {
    let file = File::open(path).map_err(|e| {
        CoreError::new(E_PACKAGE_IO, format!("{}: {e}", path.display()))
    })?;
    let mut archive = zip::ZipArchive::new(file).map_err(|e| {
        CoreError::new(E_PACKAGE_ZIP, format!("invalid ZIP archive {}: {e}", path.display()))
    })?;
    if archive.has_duplicate_names() {
        return Err(CoreError::new(
            E_PACKAGE_DUPLICATE,
            "duplicate archive entry names are forbidden",
        ));
    }
    if archive.len() > limits.max_entries {
        return Err(CoreError::new(
            E_PACKAGE_LIMIT,
            format!("archive has {} entries (limit {})", archive.len(), limits.max_entries),
        ));
    }
    let mut seen: HashSet<String> = HashSet::new();
    let mut total: u64 = 0;
    let mut names = Vec::with_capacity(archive.len());
    for i in 0..archive.len() {
        let entry = archive.by_index(i).map_err(|e| {
            CoreError::new(E_PACKAGE_ZIP, format!("entry {i} is unreadable: {e}"))
        })?;
        let raw = entry.name().map_err(|e| {
            CoreError::new(E_PACKAGE_PATH, format!("entry {i} has invalid name: {e}"))
        })?;
        let name = raw.into_owned();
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
        if size > limits.max_entry_size {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("entry {name:?} declares {size} bytes (limit {})", limits.max_entry_size),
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
        if total > limits.max_total_size {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("archive uncompressed total exceeds {} bytes", limits.max_total_size),
            ));
        }
        if !seen.insert(name.to_lowercase()) {
            return Err(CoreError::new(
                E_PACKAGE_DUPLICATE,
                format!("duplicate archive entry: {name:?}"),
            ));
        }
        names.push(name);
    }
    Ok(names)
}

/// Validate the archive, then stream each entry into `sink(name, reader)`.
/// All names/types/sizes are validated before the first sink call.
pub fn extract_archive<F>(path: &Path, limits: &Limits, mut sink: F) -> Result<Vec<String>>
where
    F: FnMut(&str, &mut dyn Read) -> Result<()>,
{
    let names = validate_archive(path, limits)?;
    let file = File::open(path).map_err(|e| {
        CoreError::new(E_PACKAGE_IO, format!("{}: {e}", path.display()))
    })?;
    let mut archive = zip::ZipArchive::new(file).map_err(|e| {
        CoreError::new(E_PACKAGE_ZIP, format!("invalid ZIP archive {}: {e}", path.display()))
    })?;
    let mut total: u64 = 0;
    for (i, expected) in names.iter().enumerate() {
        let mut entry = archive.by_index(i).map_err(|e| {
            CoreError::new(E_PACKAGE_ZIP, format!("entry {i} is unreadable: {e}"))
        })?;
        let declared = entry.size();
        let mut counted = CountingReader {
            inner: &mut entry,
            count: 0,
            max: limits.max_entry_size,
        };
        sink(expected, &mut counted)?;
        let mut scratch = [0u8; 4096];
        while counted.read(&mut scratch).map_err(|e| {
            CoreError::new(E_PACKAGE_ZIP, format!("{expected}: {e}"))
        })? != 0
        {}
        if counted.count > limits.max_entry_size {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("entry {expected:?} exceeds decompressed limit {}", limits.max_entry_size),
            ));
        }
        if counted.count != declared {
            return Err(CoreError::new(
                E_PACKAGE_ZIP,
                format!("entry {expected:?} size mismatch: header {declared}, actual {}", counted.count),
            ));
        }
        total = total.saturating_add(counted.count);
        if total > limits.max_total_size {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("archive decompressed total exceeds {} bytes", limits.max_total_size),
            ));
        }
    }
    Ok(names)
}

struct CountingReader<'a, R: Read> {
    inner: &'a mut R,
    count: u64,
    max: u64,
}

impl<R: Read> Read for CountingReader<'_, R> {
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
    if entries.len() > limits.max_entries {
        return Err(CoreError::new(
            E_PACKAGE_LIMIT,
            format!("too many entries: {} (limit {})", entries.len(), limits.max_entries),
        ));
    }
    let mut sorted: Vec<&ZipInput> = entries.iter().collect();
    sorted.sort_by(|a, b| a.name.cmp(&b.name));
    let mut seen = HashSet::new();
    for e in &sorted {
        validate_entry_name(&e.name, limits)?;
        if !seen.insert(e.name.to_lowercase()) {
            return Err(CoreError::new(
                E_PACKAGE_DUPLICATE,
                format!("duplicate archive entry: {:?}", e.name),
            ));
        }
        if e.data.len() as u64 > limits.max_entry_size {
            return Err(CoreError::new(
                E_PACKAGE_SIZE,
                format!("entry {:?} exceeds entry size limit", e.name),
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
        for entry in sorted {
            let method = if entry.deflate {
                zip::CompressionMethod::Deflated
            } else {
                zip::CompressionMethod::Stored
            };
            let options = zip::write::SimpleFileOptions::default()
                .compression_method(method)
                .last_modified_time(fixed_time)
                .unix_permissions(0o644);
            writer
                .start_file(entry.name.clone(), options)
                .map_err(|e| CoreError::new(E_PACKAGE_ZIP, format!("start {}: {e}", entry.name)))?;
            writer
                .write_all(&entry.data)
                .map_err(|e| CoreError::new(E_PACKAGE_ZIP, format!("write {}: {e}", entry.name)))?;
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

/// Convenience: read a ZIP archive's entries into memory with limits (tests).
pub fn read_zip_entries(path: &Path, limits: &Limits) -> Result<Vec<(String, Vec<u8>)>> {
    let mut out = Vec::new();
    extract_archive(path, limits, |name, reader| {
        let data = read_entry_stream(reader, limits.max_entry_size, name)?;
        out.push((name.to_string(), data));
        Ok(())
    })?;
    Ok(out)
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
