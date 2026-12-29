//! Built-in declarative converters and read-only source readers (C17).
//!
//! Sources: Gran Turismo PSP ISO (ISO9660), GT.VOL (EU v2.00 format), and an
//! extracted-directory fixture. Only named built-in byte converters are
//! available to recipes; custom converters can be registered in the registry
//! for future PS2/PS3 importers.

use std::collections::BTreeMap;
use std::fs;
use std::path::Path;

use crate::art::vol::{MAX_UNPACKED, read_vol};
use crate::recipe::{SourceFormat, StepOp, valid_safe_relative_path};
use crate::{CoreError, Result, sha256_file};

pub const E_SOURCE_IO: &str = "E_SOURCE_IO";
pub const E_SOURCE_DENIED: &str = "E_SOURCE_DENIED";
pub const E_SOURCE_CHECKSUM: &str = "E_SOURCE_CHECKSUM";
pub const E_SOURCE_FORMAT: &str = "E_SOURCE_FORMAT";
pub const E_CONVERTER_UNSUPPORTED: &str = "E_CONVERTER_UNSUPPORTED";
pub const E_CONVERTER_FAILED: &str = "E_CONVERTER_FAILED";

pub const CONVERT_IDENTITY: &str = "identity";
pub const CONVERT_LATIN1_TO_UTF8: &str = "latin1-to-utf8";
pub const CONVERT_STRIP_UTF8_BOM: &str = "strip-utf8-bom";
pub const REENCODE_ZSTD_COMPRESS: &str = "zstd-compress";
pub const REENCODE_ZSTD_DECOMPRESS: &str = "zstd-decompress";

pub type Transform = Box<dyn Fn(&[u8]) -> Result<Vec<u8>> + Send + Sync>;

pub struct ConverterRegistry {
    transforms: BTreeMap<(StepOpKey, String), Transform>,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord)]
pub enum StepOpKey {
    Convert,
    Reencode,
}

impl StepOpKey {
    fn from_op(op: StepOp) -> Option<StepOpKey> {
        match op {
            StepOp::Convert => Some(StepOpKey::Convert),
            StepOp::Reencode => Some(StepOpKey::Reencode),
            StepOp::Extract => None,
        }
    }
}

impl Default for ConverterRegistry {
    fn default() -> Self {
        Self::builtin()
    }
}

impl ConverterRegistry {
    pub fn new() -> Self {
        Self {
            transforms: BTreeMap::new(),
        }
    }

    pub fn builtin() -> Self {
        let mut registry = Self::new();
        registry.register(StepOp::Convert, CONVERT_IDENTITY, Box::new(|input: &[u8]| Ok(input.to_vec())));
        registry.register(StepOp::Convert, CONVERT_LATIN1_TO_UTF8, Box::new(latin1_to_utf8));
        registry.register(StepOp::Convert, CONVERT_STRIP_UTF8_BOM, Box::new(|input: &[u8]| {
            Ok(if input.starts_with(&[0xEF, 0xBB, 0xBF]) { input[3..].to_vec() } else { input.to_vec() })
        }));
        registry.register(StepOp::Reencode, REENCODE_ZSTD_COMPRESS, Box::new(|input: &[u8]| {
            zstd::stream::encode_all(input, 3).map_err(|e| CoreError::new(E_CONVERTER_FAILED, format!("zstd compress: {e}")))
        }));
        registry.register(StepOp::Reencode, REENCODE_ZSTD_DECOMPRESS, Box::new(|input: &[u8]| {
            use std::io::Read;
            let mut out = Vec::new();
            zstd::stream::read::Decoder::new(input)
                .and_then(|decoder| decoder.take(MAX_UNPACKED + 1).read_to_end(&mut out))
                .map_err(|e| CoreError::new(E_CONVERTER_FAILED, format!("zstd decompress: {e}")))?;
            if out.len() as u64 > MAX_UNPACKED {
                return Err(CoreError::new(E_CONVERTER_FAILED, "zstd decompress: too large"));
            }
            Ok(out)
        }));
        registry
    }

    pub fn register(&mut self, op: StepOp, name: &str, transform: Transform) {
        if let Some(key) = StepOpKey::from_op(op) {
            self.transforms.insert((key, name.to_string()), transform);
        }
    }

    pub fn has(&self, op: StepOp, name: &str) -> bool {
        StepOpKey::from_op(op)
            .map(|key| self.transforms.contains_key(&(key, name.to_string())))
            .unwrap_or(false)
    }

    pub fn apply(&self, op: StepOp, name: &str, input: &[u8]) -> Result<Vec<u8>> {
        let Some(key) = StepOpKey::from_op(op) else {
            return Err(CoreError::new(
                E_CONVERTER_UNSUPPORTED,
                format!("{} is not a byte converter", op.as_str()),
            ));
        };
        let Some(transform) = self.transforms.get(&(key, name.to_string())) else {
            return Err(CoreError::new(
                E_CONVERTER_UNSUPPORTED,
                format!("converter '{name}' is not registered for {}", op.as_str()),
            ));
        };
        transform(input)
    }
}

pub fn builtin_has(op: StepOp, name: &str) -> bool {
    match op {
        StepOp::Convert => matches!(name, CONVERT_IDENTITY | CONVERT_LATIN1_TO_UTF8 | CONVERT_STRIP_UTF8_BOM),
        StepOp::Reencode => matches!(name, REENCODE_ZSTD_COMPRESS | REENCODE_ZSTD_DECOMPRESS),
        StepOp::Extract => false,
    }
}

fn latin1_to_utf8(input: &[u8]) -> Result<Vec<u8>> {
    let mut out = Vec::with_capacity(input.len() + input.len() / 8);
    for &b in input {
        if b < 0x80 {
            out.push(b);
        } else {
            out.push(0xC0 | (b >> 6));
            out.push(0x80 | (b & 0x3F));
        }
    }
    Ok(out)
}

// ---------------------------------------------------------------------------
// Source integrity and extraction

/// Compute the deterministic source digest: raw file SHA-256 for ISO/GT.VOL,
/// or a sorted `relpath\0size\0bytes` SHA-256 for extracted directories.
pub fn source_digest(path: &Path, format: SourceFormat) -> Result<String> {
    match format {
        SourceFormat::GtPspIso | SourceFormat::GtPspVol => {
            sha256_file(path).map_err(|e| CoreError::new(E_SOURCE_IO, format!("{}: {e}", path.display())))
        }
        SourceFormat::ExtractedDir => directory_digest(path),
    }
}

pub fn verify_source(path: &Path, format: SourceFormat, expected_sha256: &str) -> Result<()> {
    let actual = source_digest(path, format)?;
    if actual != expected_sha256 {
        return Err(CoreError::new(
            E_SOURCE_CHECKSUM,
            format!(
                "source checksum mismatch for {}: expected {expected_sha256}, got {actual}",
                path.display()
            ),
        ));
    }
    Ok(())
}

fn directory_digest(root: &Path) -> Result<String> {
    if !root.is_dir() {
        return Err(CoreError::new(
            E_SOURCE_IO,
            format!("{}: not a directory", root.display()),
        ));
    }
    let mut files = Vec::new();
    collect_files(root, root, &mut files)?;
    files.sort();
    let mut hasher = sha2::Sha256::new();
    use sha2::Digest;
    for (rel, path) in files {
        let bytes = fs::read(&path)
            .map_err(|e| CoreError::new(E_SOURCE_IO, format!("{}: {e}", path.display())))?;
        hasher.update(rel.as_bytes());
        hasher.update([0]);
        hasher.update((bytes.len() as u64).to_le_bytes());
        hasher.update([0]);
        hasher.update(&bytes);
    }
    let digest = hasher.finalize();
    Ok(digest.iter().map(|b| format!("{b:02x}")).collect())
}

fn collect_files(root: &Path, dir: &Path, out: &mut Vec<(String, std::path::PathBuf)>) -> Result<()> {
    for entry in fs::read_dir(dir)
        .map_err(|e| CoreError::new(E_SOURCE_IO, format!("{}: {e}", dir.display())))?
    {
        let entry = entry.map_err(|e| CoreError::new(E_SOURCE_IO, e.to_string()))?;
        let path = entry.path();
        let meta = fs::symlink_metadata(&path)
            .map_err(|e| CoreError::new(E_SOURCE_IO, format!("{}: {e}", path.display())))?;
        if meta.file_type().is_symlink() {
            return Err(CoreError::new(
                E_SOURCE_DENIED,
                format!("symlink not allowed in source directory: {}", path.display()),
            ));
        }
        if meta.is_dir() {
            collect_files(root, &path, out)?;
        } else if meta.is_file() {
            let rel = path
                .strip_prefix(root)
                .map_err(|_| CoreError::new(E_SOURCE_DENIED, "path escaped source root"))?
                .to_string_lossy()
                .replace('\\', "/");
            out.push((rel, path));
        }
    }
    Ok(())
}

pub fn extract_source_bytes(
    source_path: &Path,
    format: SourceFormat,
    input: &str,
) -> Result<Vec<u8>> {
    if !valid_safe_relative_path(input) {
        return Err(CoreError::new(E_SOURCE_DENIED, format!("unsafe source path '{input}'")));
    }
    match format {
        SourceFormat::ExtractedDir => {
            let path = source_path.join(input);
            let meta = fs::symlink_metadata(&path)
                .map_err(|e| CoreError::new(E_SOURCE_IO, format!("{}: {e}", path.display())))?;
            if meta.file_type().is_symlink() || !meta.is_file() {
                return Err(CoreError::new(
                    E_SOURCE_DENIED,
                    format!("source path is not a regular file: {}", path.display()),
                ));
            }
            fs::read(&path).map_err(|e| CoreError::new(E_SOURCE_IO, format!("{}: {e}", path.display())))
        }
        SourceFormat::GtPspIso => extract_iso_file(source_path, input),
        SourceFormat::GtPspVol => read_vol(source_path, input),
    }
}

fn read_exact_at(file: &mut fs::File, offset: u64, len: usize) -> Result<Vec<u8>> {
    use std::io::{Read, Seek, SeekFrom};
    // Both come from the image itself: nothing is set aside for what it cannot hold.
    let size = file.metadata().map_err(|e| CoreError::new(E_SOURCE_IO, e.to_string()))?.len();
    if offset + len as u64 > size {
        return Err(CoreError::new(E_SOURCE_FORMAT, "the image is cut short or damaged"));
    }
    file.seek(SeekFrom::Start(offset))
        .map_err(|e| CoreError::new(E_SOURCE_IO, e.to_string()))?;
    let mut buf = vec![0u8; len];
    file.read_exact(&mut buf)
        .map_err(|e| CoreError::new(E_SOURCE_IO, format!("short read at {offset}: {e}")))?;
    Ok(buf)
}

fn u32_le(b: &[u8], off: usize) -> u32 {
    u32::from_le_bytes([b[off], b[off + 1], b[off + 2], b[off + 3]])
}

/// Sector and byte length of `target` in an ISO9660 image.
pub fn iso_lookup(root_file: &mut fs::File, target: &str) -> Result<(u64, usize)> {
    const SECTOR: u64 = 2048;
    let pvd = read_exact_at(root_file, 16 * SECTOR, SECTOR as usize)?;
    if &pvd[1..6] != b"CD001" {
        return Err(CoreError::new(E_SOURCE_FORMAT, "not an ISO9660 image"));
    }
    let root = &pvd[156..156 + 34];
    let mut extent = u32_le(root, 2) as u64;
    let mut length = u32_le(root, 10) as usize;
    let parts: Vec<&str> = target.split('/').filter(|p| !p.is_empty()).collect();
    if parts.is_empty() {
        return Err(CoreError::new(E_SOURCE_DENIED, "empty ISO path"));
    }
    for (idx, part) in parts.iter().enumerate() {
        // The length comes from the image: a PSP disc's directories are a few sectors.
        if length > 4 << 20 {
            return Err(CoreError::new(E_SOURCE_FORMAT, "ISO directory too large"));
        }
        let data = read_exact_at(root_file, extent * SECTOR, length)?;
        let mut pos = 0usize;
        let mut found: Option<(u64, usize)> = None;
        while pos < data.len() {
            let reclen = data[pos] as usize;
            if reclen == 0 {
                pos = (pos / SECTOR as usize + 1) * SECTOR as usize;
                continue;
            }
            if pos + reclen > data.len() || reclen < 34 {
                return Err(CoreError::new(E_SOURCE_FORMAT, "truncated ISO directory record"));
            }
            let rec = &data[pos..pos + reclen];
            let name_len = rec[32] as usize;
            if 33 + name_len <= rec.len() {
                let raw_name = &rec[33..33 + name_len];
                let name = String::from_utf8_lossy(raw_name);
                let name = name.split(';').next().unwrap_or("");
                let upper = name.eq_ignore_ascii_case(part);
                let _ = idx;
                if upper {
                    found = Some((u32_le(rec, 2) as u64, u32_le(rec, 10) as usize));
                    break;
                }
            }
            pos += reclen;
        }
        let Some((next_extent, next_length)) = found else {
            return Err(CoreError::new(
                E_SOURCE_FORMAT,
                format!("ISO path not found: {target}"),
            ));
        };
        extent = next_extent;
        length = next_length;
    }
    Ok((extent, length))
}

fn extract_iso_file(source: &Path, input: &str) -> Result<Vec<u8>> {
    let mut file = fs::File::open(source)
        .map_err(|e| CoreError::new(E_SOURCE_IO, format!("{}: {e}", source.display())))?;
    let (extent, length) = iso_lookup(&mut file, input)?;
    read_exact_at(&mut file, extent * 2048, length)
}

