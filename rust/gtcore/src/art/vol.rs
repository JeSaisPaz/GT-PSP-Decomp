//! Reader for the disc's GT.VOL (EU v2.00, format `0x71D319F3`).

use std::collections::BTreeMap;
use std::fs;
use std::io::{Read, Seek, SeekFrom};
use std::path::Path;

use crate::converters::{E_SOURCE_FORMAT, E_SOURCE_IO};
use crate::job::Job;
use crate::recipe::valid_safe_relative_path;
use crate::{CoreError, Result};

/// The substitution/keystream table of the header, the table of contents and the file data
/// (the same bytes are in the game's executable).
#[rustfmt::skip]
pub const SBOX: [u8; 256] = [
    0x00, 0x06, 0x86, 0x57, 0x97, 0x69, 0x6C, 0xB5, 0xBD, 0xD6, 0xBE, 0x34, 0xC2, 0x35, 0xCE, 0xFA,
    0x0E, 0x7E, 0x2F, 0xD0, 0x9A, 0x8E, 0xB4, 0x82, 0x25, 0x58, 0x1F, 0x6D, 0x90, 0xF5, 0x8B, 0xA5,
    0xE5, 0x96, 0x56, 0xFF, 0x3B, 0x2B, 0x6B, 0xAE, 0x98, 0x32, 0x2D, 0x60, 0x45, 0xFE, 0x81, 0xA7,
    0xEC, 0x1B, 0xDA, 0xC9, 0xDC, 0x3C, 0x52, 0xF9, 0x7B, 0x04, 0x63, 0xC6, 0xDB, 0xCA, 0x1C, 0x3D,
    0xD1, 0x7A, 0xFD, 0x6F, 0xF1, 0xCD, 0x9C, 0x4D, 0x78, 0x74, 0x0D, 0x40, 0x51, 0x8D, 0x64, 0x5C,
    0xCB, 0x49, 0xF8, 0x39, 0x24, 0x30, 0x3A, 0xE2, 0x22, 0x61, 0xA4, 0x89, 0x09, 0x65, 0xAD, 0x1D,
    0xEF, 0x4E, 0xC8, 0xB8, 0x10, 0xA2, 0xDF, 0x0F, 0xFB, 0x66, 0x54, 0xA6, 0x1E, 0x11, 0x73, 0x62,
    0x13, 0x21, 0x46, 0xB9, 0x33, 0x9D, 0x88, 0xB2, 0xE3, 0x37, 0x0C, 0x4F, 0x84, 0x3E, 0xF0, 0x16,
    0x70, 0x36, 0xDE, 0x8A, 0x1A, 0xEE, 0x28, 0xBC, 0x9F, 0x05, 0x80, 0x67, 0x4A, 0x7C, 0xE0, 0x53,
    0x2E, 0xE7, 0xA3, 0x6A, 0xFC, 0x03, 0x41, 0x6E, 0xD8, 0x14, 0x38, 0xBB, 0xF6, 0xEB, 0x19, 0xAC,
    0x48, 0xD4, 0x27, 0x44, 0xC4, 0x08, 0x95, 0x07, 0x43, 0xD5, 0x18, 0x26, 0xF4, 0x20, 0x75, 0x77,
    0xC0, 0xA1, 0x99, 0x0B, 0xC3, 0x85, 0xE1, 0xBA, 0x4C, 0xB3, 0x9B, 0x47, 0x23, 0xAF, 0x8C, 0x72,
    0x68, 0xA8, 0xCC, 0xC7, 0xAB, 0x5F, 0x5D, 0x93, 0x3F, 0x5E, 0x87, 0x9E, 0xCF, 0xD7, 0xB0, 0x4B,
    0x76, 0xD9, 0x71, 0x31, 0xB6, 0x7D, 0x50, 0x0A, 0x5B, 0xE8, 0x83, 0x2A, 0xB7, 0x7F, 0xDD, 0x59,
    0xC5, 0x79, 0x5A, 0xF7, 0xA9, 0xE9, 0xD2, 0xED, 0xE6, 0xBF, 0xF3, 0xB1, 0x29, 0x01, 0x12, 0xAA,
    0x91, 0x92, 0xF2, 0x15, 0xE4, 0xD3, 0x17, 0x42, 0x02, 0xA0, 0x8F, 0xC1, 0x2C, 0x94, 0x55, 0xEA,
];

/// The most one compressed file may unpack to; the largest of the disc has 84 MiB.
pub const MAX_UNPACKED: u64 = 256 << 20;

fn bad(message: impl Into<String>) -> CoreError {
    CoreError::new(E_SOURCE_FORMAT, message)
}

fn io(path: &Path, e: std::io::Error) -> CoreError {
    CoreError::new(E_SOURCE_IO, format!("{}: {e}", path.display()))
}

fn byte(buf: &[u8], p: usize) -> Result<u8> {
    buf.get(p).copied().ok_or_else(|| bad("GT.VOL table of contents truncated"))
}

fn read_varint(buf: &[u8], p: &mut usize) -> Result<usize> {
    let mut b = byte(buf, *p)?;
    *p += 1;
    let mut val = u64::from(b & 0x7F);
    while b & 0x80 != 0 {
        b = byte(buf, *p)?;
        *p += 1;
        val = ((val + 1) << 7) + u64::from(b & 0x7F);
        if val > u64::from(u32::MAX) {
            return Err(bad("GT.VOL number too large"));
        }
    }
    Ok(val as usize)
}

struct Entry {
    offset: u64,
    compressed: bool,
    stored_size: usize,
    size: usize,
}

struct Toc {
    bytes: Vec<u8>,
    boundaries: Vec<u16>,
    visited: Vec<bool>,
    entries: BTreeMap<String, Entry>,
}

impl Toc {
    fn walk(&mut self, page: usize, prefix: &str, depth: usize) -> Result<()> {
        if depth > 64 || page + 1 >= self.boundaries.len() || self.visited[page] {
            return Err(bad("invalid GT.VOL page graph"));
        }
        self.visited[page] = true;
        let start = self.boundaries[page] as usize * 0x40;
        let end = self.boundaries[page + 1] as usize * 0x40;
        if end > self.bytes.len() || start + 2 > end {
            return Err(bad("GT.VOL page out of bounds"));
        }
        let v = self.bytes[start] as usize | (((self.bytes[start + 1] & 0x0F) as usize) << 8);
        let (is_index, count) = (v & 1 != 0, v >> 1);
        let mut p = start + (12 * count).div_ceil(8);
        for _ in 0..count {
            if p >= end {
                return Err(bad("GT.VOL page entries overrun"));
            }
            let head = byte(&self.bytes, p)?;
            p += 1;
            if is_index {
                let length = read_varint(&self.bytes, &mut p)?;
                p += length;
                let low = byte(&self.bytes, p)?;
                p += 1;
                self.walk((head as usize) << 8 | low as usize, prefix, depth + 1)?;
                continue;
            }
            let length = read_varint(&self.bytes, &mut p)?;
            let name = self.bytes.get(p..p + length).ok_or_else(|| bad("GT.VOL name truncated"))?;
            let name = std::str::from_utf8(name).map_err(|_| bad("GT.VOL name not UTF-8"))?;
            let path = if prefix.is_empty() { name.to_string() } else { format!("{prefix}/{name}") };
            p += length;
            if head & 1 != 0 {
                let low = byte(&self.bytes, p)?;
                p += 1;
                self.walk((head >> 2) as usize * 256 + low as usize, &path, depth + 1)?;
                continue;
            }
            let offset = read_varint(&self.bytes, &mut p)? as u64 * 0x40;
            let compressed = head & 2 != 0;
            let first = read_varint(&self.bytes, &mut p)?;
            let size = if compressed { read_varint(&self.bytes, &mut p)? } else { first };
            self.entries.insert(path, Entry { offset, compressed, stored_size: first, size });
        }
        Ok(())
    }
}

/// An open volume with its table of contents.
pub struct Vol {
    file: fs::File,
    file_size: u64,
    data_offset: u64,
    entries: BTreeMap<String, Entry>,
}

impl Vol {
    pub fn open(path: &Path) -> Result<Self> {
        let mut file = fs::File::open(path).map_err(|e| io(path, e))?;
        let file_size = file.metadata().map_err(|e| io(path, e))?.len();
        let mut header = [0u8; 0x800];
        file.read_exact(&mut header).map_err(|e| io(path, e))?;
        if header[..4] != 0x71D319F3u32.to_le_bytes() {
            return Err(bad("not a GT.VOL (bad magic)"));
        }
        let field = |at: usize| u32::from_le_bytes([0, 1, 2, 3].map(|i| SBOX[header[at + i] as usize]));
        let toc_block = u64::from(field(0x10));
        let data_block = u64::from(field(0x14));
        let folder_count = field(0x18) as usize;
        let toc_length = field(0x1C) as usize;
        if folder_count < 2 || toc_length == 0 || toc_length > 64 * 1024 * 1024 || folder_count * 2 > toc_length {
            return Err(bad("bad GT.VOL header fields"));
        }
        let mut bytes = vec![0u8; toc_length];
        file.seek(SeekFrom::Start((1 + toc_block) * 0x800)).map_err(|e| io(path, e))?;
        file.read_exact(&mut bytes).map_err(|e| io(path, e))?;
        for b in &mut bytes {
            *b = SBOX[*b as usize];
        }
        let boundaries: Vec<u16> = bytes[..folder_count * 2].chunks_exact(2).map(|c| u16::from_le_bytes([c[0], c[1]])).collect();
        if boundaries[folder_count - 1] as usize * 0x40 != bytes.len() {
            return Err(bad("GT.VOL boundary table misaligned"));
        }
        let mut toc = Toc { bytes, boundaries, visited: vec![false; folder_count], entries: BTreeMap::new() };
        toc.walk(0, "", 0)?;
        Ok(Self { file, file_size, data_offset: (1 + toc_block + data_block) * 0x800, entries: toc.entries })
    }

    /// The paths that start with `prefix`, in order.
    pub fn paths<'a>(&'a self, prefix: &'a str) -> impl Iterator<Item = &'a str> {
        self.entries.range(prefix.to_string()..).map(|(path, _)| path.as_str()).take_while(move |path| path.starts_with(prefix))
    }

    /// The bytes of one file, inflated when the volume stores it compressed.
    pub fn read(&mut self, entry: &str) -> Result<Vec<u8>> {
        let Some(e) = self.entries.get(entry) else {
            return Err(bad(format!("GT.VOL path not found: {entry}")));
        };
        let at = self.data_offset + e.offset;
        if at + e.stored_size as u64 > self.file_size {
            return Err(bad(format!("GT.VOL entry '{entry}' is past the end of the file")));
        }
        if e.compressed && e.size as u64 > MAX_UNPACKED {
            return Err(bad(format!("GT.VOL entry '{entry}' is too large")));
        }
        let io = |err: std::io::Error| CoreError::new(E_SOURCE_IO, format!("GT.VOL entry '{entry}': {err}"));
        let mut raw = vec![0u8; e.stored_size];
        self.file.seek(SeekFrom::Start(at)).map_err(io)?;
        self.file.read_exact(&mut raw).map_err(io)?;
        for (i, b) in raw.iter_mut().enumerate() {
            *b ^= SBOX[(at as usize + i) & 0xFF];
        }
        if e.compressed {
            // Magic, two's complement of the size, raw DEFLATE.
            let size = (e.size as u32).wrapping_neg().to_le_bytes();
            if raw.len() < 8 || raw[..4] != 0xFFF7EEC5u32.to_le_bytes() || raw[4..8] != size {
                return Err(bad(format!("GT.VOL entry '{entry}': bad compression header")));
            }
            let mut out = Vec::new();
            flate2::read::DeflateDecoder::new(&raw[8..]).take(e.size as u64 + 1).read_to_end(&mut out).map_err(io)?;
            raw = out;
        }
        if raw.len() != e.size {
            return Err(bad(format!("GT.VOL entry '{entry}': size mismatch")));
        }
        Ok(raw)
    }

    /// Writes every file under the given prefixes (`specdb/`) below `dest`. A file that is
    /// already there with the right size is kept, so an interrupted run continues.
    pub fn unpack(&mut self, prefixes: &[&str], dest: &Path, job: &Job) -> Result<()> {
        let wanted: Vec<(String, u64)> = self
            .entries
            .iter()
            .filter(|(path, _)| prefixes.iter().any(|p| path.starts_with(p)))
            .map(|(path, e)| (path.clone(), e.size as u64))
            .collect();
        for (done, (path, size)) in wanted.iter().enumerate() {
            job.check()?;
            if !valid_safe_relative_path(path) {
                return Err(bad(format!("unsafe GT.VOL path '{path}'")));
            }
            let target = dest.join(path);
            if fs::metadata(&target).is_ok_and(|m| m.len() == *size) {
                continue;
            }
            let bytes = self.read(path)?;
            super::write_atomic(&target, &bytes)?;
            job.report(done as u64 + 1, wanted.len() as u64);
        }
        Ok(())
    }
}

/// One file of a volume, stored or DEFLATE-compressed.
pub fn read_vol(vol: &Path, entry: &str) -> Result<Vec<u8>> {
    Vol::open(vol)?.read(entry)
}
