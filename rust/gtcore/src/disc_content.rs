//! What of a game disc, or made from one, is never packed or published: disc images, the games' volumes, the binary
//! formats of Gran Turismo 3 and 4, and files the launcher marked as converted. Single files in formats of the PSP game
//! are not refused: mods for it are made in them, and the owner looks at every mod before it is published. A mark can be stripped and converted geometry has no magic:
//! reports and moderation carry the rest.

use std::io::Read;

use crate::scan::{AssetSignatures, detect_asset_signature, plain_text};
use crate::stamp;

/// The most of a file that [`found`] looks at, unless it is a WebAssembly module, which it reads whole.
pub const HEAD: usize = 0x8006;
const IMAGE: &str = "a disc image";
const VOLUME: &str = "a volume of a game disc";
const GAME: &str = "a file of a Gran Turismo game";

/// Magics of binary files of Gran Turismo 3 and 4.
const FORMATS: [&[u8; 4]; 8] = [b"GTM1", b"MDLS", b"Tex1", b"GTRW", b"GTRC", b"REP4", b"SShd", b"ENGN"];
const PSP_VOLUMES: [[u8; 4]; 2] = [[0xF3, 0x19, 0xD3, 0x71], [0xD3, 0x11, 0x51, 0x51]];
/// `0xACB990AD` of a volume of Gran Turismo 3 or 4.
const VOLUME_MAGIC: [u8; 4] = [0xAD, 0x90, 0xB9, 0xAC];

/// Whether `bytes`, the file `logical` of a mod (all of it, or at least its first [`HEAD`] bytes), must not be in it;
/// what it is, for the sentence "it is ...".
pub fn found(logical: &str, bytes: &[u8]) -> Option<&'static str> {
    if let Some(found) = at_start(logical, bytes) {
        return Some(found);
    }
    // A course file lies gzipped on its disc.
    if bytes.starts_with(&[0x1f, 0x8b]) {
        let mut head = Vec::new();
        // What cannot be unpacked is no file of the disc.
        let _ = flate2::read::GzDecoder::new(bytes)
            .take(HEAD as u64)
            .read_to_end(&mut head);
        return at_start(logical, &head);
    }
    if bytes.starts_with(b"\0asm") {
        return inside(bytes);
    }
    None
}

fn at_start(logical: &str, bytes: &[u8]) -> Option<&'static str> {
    if stamp::marked(bytes) {
        return Some("converted from a player's disc image");
    }
    // A raw sector of a CD, and the compressed images of emulators.
    if bytes.starts_with(&[0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0])
        || [b"CISO", b"ZISO"].iter().any(|magic| bytes.starts_with(*magic))
        || bytes.starts_with(b"MComprHD")
    {
        return Some(IMAGE);
    }
    if bytes.starts_with(&VOLUME_MAGIC) || PSP_VOLUMES.iter().any(|magic| bytes.starts_with(magic)) {
        return Some(VOLUME);
    }
    // Text is the author's own, whatever it begins with.
    let binary = plain_text(bytes).is_none();
    if binary && FORMATS.iter().any(|magic| bytes.starts_with(*magic)) {
        return Some(GAME);
    }
    match detect_asset_signature(logical, bytes)? {
        AssetSignatures::Iso9660 => Some(IMAGE),
        AssetSignatures::GtVol => Some(VOLUME),
        _ => None,
    }
}

/// A file of a disc built into a module: a magic with enough of the header that follows it in such a file, so
/// that a format's name in an ordinary table is not taken for one.
fn inside(module: &[u8]) -> Option<&'static str> {
    (0..module.len()).find_map(|at| {
        let here = &module[at..];
        let followed = |magic: &[u8], by: &[u8]| here.starts_with(magic) && here[magic.len()..].starts_with(by);
        let zeros = |at: usize, n: usize| here.get(at..at + n).is_some_and(|bytes| bytes.iter().all(|&b| b == 0));
        let u16_at = |at: usize| here.get(at..at + 2).map(|b| u16::from_le_bytes([b[0], b[1]]));
        let u32_at = |at: usize| here.get(at..at + 4).map(|b| u32::from_le_bytes([b[0], b[1], b[2], b[3]]));
        match here[0] {
            0x01 => followed(b"\x01CD001", b"\x01").then_some(IMAGE),
            b'M' => {
                if here.starts_with(b"MComprHD") {
                    return Some(IMAGE);
                }
                // MDLS: block size at 0x10, model and shape counts at 0x16 and 0x18.
                (here.starts_with(b"MDLS")
                    && zeros(4, 12)
                    && u32_at(0x10).is_some_and(|size| size >= 0x6C)
                    && (u16_at(0x16).is_some_and(|n| n > 0) || u16_at(0x18).is_some_and(|n| n > 0)))
                    .then_some(GAME)
            }
            b'C' => followed(b"CISO", &[0x18, 0, 0, 0]).then_some(IMAGE),
            0xAD => (here.starts_with(&VOLUME_MAGIC) && here.get(5) == Some(&0) && here.get(7) == Some(&0))
                .then_some(VOLUME),
            0xF3 | 0xD3 => PSP_VOLUMES
                .iter()
                .any(|magic| here.starts_with(magic))
                .then_some(VOLUME),
            // SShd: header size 0x18 and a known codec.
            b'S' => (followed(b"SShd", &[0x18, 0, 0, 0])
                && matches!(here.get(8..12), Some([0x10, 0, 0, 0]) | Some([0x01, 0, 0, 0])))
                .then_some(GAME),
            // GTM1: header starts with zeros up to the node and chunk counts.
            b'G' if here.starts_with(b"GTM1") => (zeros(4, 12)
                && (u16_at(0x10).is_some_and(|n| n > 0) || u16_at(0x12).is_some_and(|n| n > 0)))
                .then_some(GAME),
            // GTRW: header zeros up to a non-zero length and a segment count.
            b'G' if here.starts_with(b"GTRW") => (zeros(4, 12)
                && u32_at(0x18).is_some_and(|n| n != 0)
                && u32_at(0x30).is_some_and(|n| n > 0))
                .then_some(GAME),
            // GTRC: a script length, a record count and a record table behind the header.
            b'G' if here.starts_with(b"GTRC") => (u32_at(0x18).is_some_and(|n| n != 0)
                && u32_at(0x24).is_some_and(|n| n > 0)
                && u32_at(0x28).is_some_and(|at| at >= 0x40))
                .then_some(GAME),
            // Tex1: zeros up to the file size, a size of at least a header and a texture count.
            b'T' if here.starts_with(b"Tex1") => (zeros(4, 8)
                && u32_at(0x0C).is_some_and(|size| size >= 0x28)
                && u16_at(0x14).is_some_and(|n| n > 0))
                .then_some(GAME),
            // REP4: zeros at the reserved fields, a block size, and records behind the header.
            b'R' if here.starts_with(b"REP4") => (zeros(4, 8)
                && zeros(0x10, 4)
                && u32_at(0x0C).is_some_and(|size| size >= 0x40)
                && u32_at(0x20).is_some_and(|n| n > 0)
                && u32_at(0x24).is_some_and(|at| at >= 0x40))
                .then_some(GAME),
            // ENGN: relocation base 0, a layer header and a layer count of 3 to 9.
            b'E' if here.starts_with(b"ENGN") => (u32_at(4) == Some(0)
                && u32_at(0x08).is_some_and(|n| n >= 0x30 && (n - 0x30) % 16 == 0)
                && u16_at(0x18).is_some_and(|n| (3..=9).contains(&n))
                && u32_at(0x1C) == Some(0x30))
                .then_some(GAME),
            _ => None,
        }
    })
}
