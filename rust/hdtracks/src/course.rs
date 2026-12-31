//! The textures of a course pack (`crs/<name>x`) and the courses of the game's list.
//!
//! A course pack is a PACL container: entry 0 holds a 3LDM model chunk with an embedded `3SXT`
//! texture set (offset in the 3LDM header at +0x48); entry 1, in most packs, is the block the
//! game uploads as VRAM and holds the first set's pixels and palettes. Pointers of the set are
//! either relative to the 3LDM chunk, or, when they are VRAM addresses above the set's `+0x20`
//! base, into entry 1. The formats are those of `runtime/ge/texture.cpp`.

use std::collections::{BTreeMap, HashSet};

use gtcore::art::vol::Vol;
use gtcore::converters::E_SOURCE_FORMAT;
use gtcore::{CoreError, Result};

use crate::key::texture_key;

const SPECDB: &str = "specdb/GT_PSP_JP2817/";
const COURSE_LIST: &str = "textdata/gt5m/courselist.xml";

fn bad(message: impl Into<String>) -> CoreError {
    CoreError::new(E_SOURCE_FORMAT, message)
}

fn le16(bytes: &[u8], at: usize) -> Result<u16> {
    let s = bytes.get(at..at + 2).ok_or_else(|| bad("truncated text"))?;
    Ok(u16::from_le_bytes([s[0], s[1]]))
}

fn le32(bytes: &[u8], at: usize) -> Result<u32> {
    let s = bytes.get(at..at + 4).ok_or_else(|| bad("truncated text"))?;
    Ok(u32::from_le_bytes([s[0], s[1], s[2], s[3]]))
}

/// A decoded picture of a course and the name the game knows it by.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Texture {
    pub key: String,
    pub width: u32,
    pub height: u32,
    /// R, G, B, A bytes, top row first.
    pub rgba: Vec<u8>,
}

/// A course of the game's list: its pack (`crs/<file>x`), its label in the course table, and
/// whether it is the reverse layout.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Course {
    pub file: String,
    pub label: String,
    pub reverse: bool,
}

/// Each picture of a course pack once. `pack` is a PACL course file, or a bare texture file
/// such as the game's `crs/race.txs`.
pub fn textures(pack: &[u8]) -> Result<Vec<Texture>> {
    let objects = pack_objects(pack)?;
    let mut seen = HashSet::new();
    let mut out = Vec::new();
    for object in &objects {
        decode_object(object, &mut seen, &mut out);
    }
    Ok(out)
}

/// The 3LDM and 3SXT objects of a PACL pack: the offset table at entry 0 names their starts,
/// and an object whose declared size is larger than its room continues in a later entry.
fn pack_objects(pack: &[u8]) -> Result<Vec<Vec<u8>>> {
    if pack.get(..4) != Some(b"PACL".as_slice()) {
        return Ok(vec![pack.to_vec()]);
    }
    let count = le32(pack, 0x3c)? as usize;
    if count == 0
        || 0x40usize
            .checked_add(count.checked_mul(0x10).ok_or_else(|| bad("bad entry table"))?)
            .is_none_or(|end| end > pack.len())
    {
        return Err(bad("bad PACL entry table"));
    }
    let mut sections = Vec::with_capacity(count);
    for i in 0..count {
        let at = 0x40 + i * 0x10;
        let off = le32(pack, at + 8)? as usize;
        let size = le32(pack, at + 12)? as usize;
        if off.checked_add(size).is_none_or(|end| end > pack.len()) {
            return Err(bad("PACL entry out of bounds"));
        }
        sections.push((off, size));
    }
    let (base, sized) = sections[0];
    let end = base + sized;
    let mut starts = Vec::new();
    let mut first = end;
    let mut at = base;
    while at + 4 <= first && at + 4 <= end {
        let entry = le32(pack, at)? as usize;
        if entry != 0 {
            let start = base.checked_add(entry).ok_or_else(|| bad("bad object offset"))?;
            if start >= end {
                return Err(bad("object offset out of bounds"));
            }
            first = first.min(start);
            starts.push(start);
        }
        at += 4;
    }
    starts.sort_unstable();
    starts.dedup();
    let mut next_section = 1usize;
    let mut objects = Vec::new();
    for (i, &start) in starts.iter().enumerate() {
        let next = starts.get(i + 1).copied().unwrap_or(end);
        let room = next - start;
        if room < 8 {
            continue;
        }
        let magic = pack.get(start..start + 4).unwrap_or_default();
        if magic != b"3LDM" && magic != b"3SXT" {
            continue;
        }
        let size = le32(pack, start + 4)? as usize;
        let mut object = pack[start..start + room].to_vec();
        if size > room {
            let tail = size - room;
            let mut found = None;
            while next_section < sections.len() {
                let section = sections[next_section];
                next_section += 1;
                if section.1 == tail {
                    found = Some(section);
                    break;
                }
            }
            let Some((off, len)) = found else { continue };
            object.extend_from_slice(pack.get(off..off + len).ok_or_else(|| bad("PACL tail out of bounds"))?);
        }
        objects.push(object);
    }
    if objects.is_empty() {
        return Ok(vec![pack.to_vec()]);
    }
    Ok(objects)
}

fn decode_object(object: &[u8], seen: &mut HashSet<String>, out: &mut Vec<Texture>) {
    let mut at = 0usize;
    while at + 0x40 <= object.len() {
        if object.get(at..at + 4) == Some(b"3SXT".as_slice()) {
            decode_set(object, at, seen, out);
        }
        at += 4;
    }
}

/// One 3SXT set inside an object. An inconsistent set is left out, as the texture map does:
/// pictures whose declared image range lies outside the object are not this game's.
fn decode_set(object: &[u8], at: usize, seen: &mut HashSet<String>, out: &mut Vec<Texture>) {
    let Ok(own) = le32(object, at + 8) else { return };
    let Some(origin) = at.checked_sub(own as usize) else { return };
    let (Ok(infos), Ok(images), Ok(palettes)) = (le16(object, at + 0x14), le16(object, at + 0x16), le16(object, at + 0x26)) else {
        return;
    };
    let (infos, images, palettes) = (infos as usize, images as usize, palettes as usize);
    if infos == 0 {
        return;
    }
    let table = |field: usize, count: usize, each: usize| -> Option<usize> {
        let start = origin.checked_add(le32(object, at + field).ok()? as usize)?;
        let end = start.checked_add(count.checked_mul(each)?)?;
        (end <= object.len()).then_some(start)
    };
    let (Some(info_at), Some(image_at), Some(pal_at)) =
        (table(0x18, infos, 0x98), table(0x1C, images, 0x20), table(0x2C, palettes, 0x0C))
    else {
        return;
    };
    let mut img = Vec::with_capacity(images);
    for i in 0..images {
        let p = image_at + i * 0x20;
        let Ok(ptr) = le32(object, p) else { return };
        let Ok(bytes) = le32(object, p + 4) else { return };
        let Some(pix) = origin.checked_add(ptr as usize) else { return };
        if object.get(pix..pix.saturating_add(bytes as usize)).is_none() {
            return;
        }
        img.push(pix);
    }
    let mut pal = Vec::with_capacity(palettes);
    for i in 0..palettes {
        let p = pal_at + i * 0x0C;
        let Ok(ptr) = le32(object, p + 4) else { return };
        let Ok(colors) = le16(object, p + 2) else { return };
        let Some(off) = origin.checked_add(ptr as usize) else { return };
        if off > object.len() {
            return;
        }
        pal.push((off, colors));
    }
    for i in 0..infos {
        let p = info_at + i * 0x98;
        let (mut c2, mut c3, mut c4, mut c5) = (0u32, 0u32, 0u32, 0u32);
        for w in 6..=16 {
            let Ok(command) = le32(object, p + 4 * w) else { return };
            let data = command & 0x00FF_FFFF;
            match command >> 24 {
                0xC2 => c2 = data,
                0xC3 => c3 = data,
                0xC4 => c4 = data,
                0xC5 => c5 = data,
                _ => {}
            }
        }
        let (Some(&lo), Some(&hi)) = (object.get(p + 0x8A), object.get(p + 0x8B)) else { return };
        let pal_index = i16::from_le_bytes([lo, hi]);
        let Ok(image_index) = le16(object, p + 0x8E) else { return };
        let image_index = image_index as usize;
        if image_index >= images {
            continue;
        }
        let format = c3 & 0xF;
        if format > 10 {
            continue;
        }
        if is_clut(format) && (pal_index < 0 || pal_index as usize >= palettes) {
            continue;
        }
        let Ok(level0) = le32(object, p + 4 * 19) else { return };
        let width = 1usize << ((level0 >> 16) & 0xF).min(9);
        let height = 1usize << ((level0 >> 24) & 0xF).min(9);
        let swizzled = c2 & 1 != 0;
        let buffer_width = effective_bufw(format, level0 & 0x7FF) as usize;
        let Ok(need) = level_bytes(format, buffer_width, height, swizzled) else { continue };
        let mut src = vec![0u8; need];
        let pix = img[image_index];
        if pix < object.len() {
            let n = need.min(object.len() - pix);
            src[..n].copy_from_slice(&object[pix..pix + n]);
        }
        let mut palette = Vec::new();
        if is_clut(format) {
            let (off, colors) = pal[pal_index as usize];
            let mut bytes = ((c4 & 0x3F) as usize * 32).min(1024);
            if bytes == 0 {
                bytes = (usize::from(colors) * if c5 & 3 != 0 { 2 } else { 4 } * 2).min(1024);
            }
            palette.resize(bytes, 0);
            if off < object.len() {
                let n = bytes.min(object.len() - off);
                palette[..n].copy_from_slice(&object[off..off + n]);
            }
        }
        let Ok(rgba) = decode(format, swizzled, &src, width, height, buffer_width, &palette, c5) else { continue };
        let w = width as u32;
        let h = height as u32;
        let key = texture_key(&rgba, w, h);
        if seen.insert(key.clone()) {
            out.push(Texture { key, width: w, height: h, rgba });
        }
    }
}

fn is_clut(format: u32) -> bool {
    (4..=7).contains(&format)
}

fn is_dxt(format: u32) -> bool {
    (8..=10).contains(&format)
}

fn texel_bits(format: u32) -> u32 {
    match format {
        0 | 1 | 2 | 6 => 16,
        3 | 7 => 32,
        4 | 8 => 4,
        5 | 9 | 10 => 8,
        _ => 0,
    }
}

fn effective_bufw(format: u32, raw: u32) -> u32 {
    let raw = raw & 0x7FF;
    if is_dxt(format) || format > 10 {
        return raw;
    }
    let bits = texel_bits(format);
    let align = 128 / bits;
    let raw = raw & !(align - 1);
    if raw == 0 { align } else { raw }
}

/// Bytes the GE reads for one level: the same as `texture_level_bytes` of `runtime/ge/texture.cpp`.
fn level_bytes(format: u32, buffer_width: usize, height: usize, swizzled: bool) -> Result<usize> {
    if is_dxt(format) {
        let block_bytes = if format == 8 { 8 } else { 16 };
        let bpr = (buffer_width / 4).max(1);
        return bpr.checked_mul(height.div_ceil(4)).and_then(|v| v.checked_mul(block_bytes)).ok_or_else(|| bad("texture too large"));
    }
    let bits = texel_bits(format) as usize;
    if bits == 0 {
        // Formats 11..15 sample as transparent black; no data is read.
        return Ok(0);
    }
    let row_bytes = (buffer_width * bits + 7) / 8;
    let need = if swizzled {
        if height == 0 {
            0
        } else {
            let pitch = row_bytes.max(16);
            let blocks = pitch / 16;
            let band = (height - 1) / 8;
            ((band * blocks + blocks - 1) * 128).checked_add(((height - 1) % 8 + 1) * 16).ok_or_else(|| bad("texture too large"))?
        }
    } else {
        row_bytes.checked_mul(height).ok_or_else(|| bad("texture too large"))?
    };
    Ok(need)
}

fn rgba_word(r: u32, g: u32, b: u32, a: u32) -> u32 {
    r | (g << 8) | (b << 16) | (a << 24)
}

fn expand16(t: u32, format: u32) -> u32 {
    let x5 = |v: u32| (v << 3) | (v >> 2);
    let x6 = |v: u32| (v << 2) | (v >> 4);
    let x4 = |v: u32| (v << 4) | v;
    match format {
        0 => rgba_word(x5(t & 31), x6((t >> 5) & 63), x5((t >> 11) & 31), 255),
        1 => rgba_word(x5(t & 31), x5((t >> 5) & 31), x5((t >> 10) & 31), if t & 0x8000 != 0 { 255 } else { 0 }),
        _ => rgba_word(x4(t & 15), x4((t >> 4) & 15), x4((t >> 8) & 15), x4(t >> 12)),
    }
}

/// `clut_lookup` of `runtime/ge/texture.cpp` (parsed from `CLUTFORMAT`, 0xC5).
fn clut_lookup(palette: &[u8], word: u32, index: u32) -> u32 {
    let format = word & 3;
    let shift = (word >> 2) & 0x1F;
    let mask = (word >> 8) & 0xFF;
    let start = (word >> 16) & 0x1F;
    let mut i = (((index >> shift) & mask) | (start << 4)) as usize;
    if format == 3 {
        i &= 0xFF;
        palette.get(i * 4..i * 4 + 4).map_or(0, |s| u32::from_le_bytes([s[0], s[1], s[2], s[3]]))
    } else {
        i &= 0x1FF;
        palette.get(i * 2..i * 2 + 2).map_or(0, |s| expand16(u32::from(s[0]) | u32::from(s[1]) << 8, format))
    }
}

/// Decodes one level into R, G, B, A bytes — `decode_texture_level` of `runtime/ge/texture.cpp`.
fn decode(format: u32, swizzled: bool, src: &[u8], width: usize, height: usize, buffer_width: usize, palette: &[u8], clut_word: u32) -> Result<Vec<u8>> {
    if format > 10 {
        return Ok(vec![0u8; width * height * 4]);
    }
    let mut words = vec![0u32; width * height];
    if is_dxt(format) {
        let block_bytes = if format == 8 { 8 } else { 16 };
        let blocks_per_row = (buffer_width / 4).max(1);
        let columns = width.div_ceil(4).min(blocks_per_row);
        let rows = height.div_ceil(4);
        for by in 0..rows {
            for bx in 0..columns {
                let at = (by * blocks_per_row + bx) * block_bytes;
                let block = src.get(at..at + block_bytes).ok_or_else(|| bad("texture data truncated"))?;
                let c1 = u32::from(block[4]) | u32::from(block[5]) << 8;
                let c2 = u32::from(block[6]) | u32::from(block[7]) << 8;
                let (r1, g1, b1) = ((c1 >> 8) & 0xF8, (c1 >> 3) & 0xFC, (c1 << 3) & 0xF8);
                let (r2, g2, b2) = ((c2 >> 8) & 0xF8, (c2 >> 3) & 0xFC, (c2 << 3) & 0xF8);
                let colors = [
                    rgba_word(r1, g1, b1, 255),
                    rgba_word(r2, g2, b2, 255),
                    if c1 > c2 {
                        rgba_word((2 * r1 + r2) / 3, (2 * g1 + g2) / 3, (2 * b1 + b2) / 3, 255)
                    } else {
                        rgba_word((r1 + r2) / 2, (g1 + g2) / 2, (b1 + b2) / 2, 255)
                    },
                    if c1 > c2 {
                        rgba_word((2 * r2 + r1) / 3, (2 * g2 + g1) / 3, (2 * b2 + b1) / 3, 255)
                    } else {
                        0
                    },
                ];
                let alpha = if format == 9 {
                    let mut a = [0u8; 16];
                    for y in 0..4 {
                        let line = u32::from(block[8 + 2 * y]) | u32::from(block[9 + 2 * y]) << 8;
                        for x in 0..4 {
                            a[y * 4 + x] = (((line >> (4 * x)) & 15) << 4) as u8;
                        }
                    }
                    Some(a)
                } else if format == 10 {
                    let bits = u64::from(block[8]) | u64::from(block[9]) << 8 | u64::from(block[10]) << 16 | u64::from(block[11]) << 24 | u64::from(block[12]) << 32 | u64::from(block[13]) << 40;
                    let (a0, a1) = (u32::from(block[14]), u32::from(block[15]));
                    let mut alphas = [0u32; 8];
                    alphas[0] = a0;
                    alphas[1] = a1;
                    if a0 > a1 {
                        for n in 1u32..7 {
                            alphas[(n + 1) as usize] = (a0 * (7 - n) * 256 / 7 + a1 * n * 256 / 7 + 31) >> 8;
                        }
                    } else {
                        for n in 1u32..5 {
                            alphas[(n + 1) as usize] = (a0 * (5 - n) * 256 / 5 + a1 * n * 256 / 5 + 31) >> 8;
                        }
                        alphas[6] = 0;
                        alphas[7] = 255;
                    }
                    let mut a = [0u8; 16];
                    for (i, alpha) in a.iter_mut().enumerate() {
                        *alpha = alphas[((bits >> (3 * i)) & 7) as usize] as u8;
                    }
                    Some(a)
                } else {
                    None
                };
                for y in 0..4 {
                    if by * 4 + y >= height {
                        continue;
                    }
                    for x in 0..4 {
                        if bx * 4 + x >= width {
                            continue;
                        }
                        let colour = colors[((block[y] >> (2 * x)) & 3) as usize];
                        words[(by * 4 + y) * width + bx * 4 + x] = match alpha {
                            Some(a) => (colour & 0x00FF_FFFF) | (u32::from(a[y * 4 + x]) << 24),
                            None => colour,
                        };
                    }
                }
            }
        }
    } else {
        let bits = texel_bits(format) as usize;
        let row_bytes = (buffer_width * bits + 7) / 8;
        let pitch = if swizzled { row_bytes.max(16) } else { row_bytes };
        let linear;
        let data: &[u8] = if swizzled {
            let blocks = pitch / 16;
            let mut buf = vec![0u8; pitch * height];
            for y in 0..height {
                for bx in 0..blocks {
                    let from = ((y / 8) * blocks + bx) * 128 + (y % 8) * 16;
                    let to = y * pitch + bx * 16;
                    let chunk = src.get(from..from + 16).ok_or_else(|| bad("texture data truncated"))?;
                    buf[to..to + 16].copy_from_slice(chunk);
                }
            }
            linear = buf;
            &linear
        } else {
            src
        };
        for y in 0..height {
            let row = data.get(y * pitch..y * pitch + row_bytes).ok_or_else(|| bad("texture data truncated"))?;
            for x in 0..width {
                let value = match format {
                    0 | 1 | 2 => {
                        let at = 2 * x;
                        expand16(u32::from(row[at]) | u32::from(row[at + 1]) << 8, format)
                    }
                    3 => {
                        let at = 4 * x;
                        u32::from_le_bytes([row[at], row[at + 1], row[at + 2], row[at + 3]])
                    }
                    4 => clut_lookup(palette, clut_word, u32::from((row[x / 2] >> ((x & 1) * 4)) & 15)),
                    5 => clut_lookup(palette, clut_word, u32::from(row[x])),
                    6 => {
                        let at = 2 * x;
                        clut_lookup(palette, clut_word, u32::from(row[at]) | u32::from(row[at + 1]) << 8)
                    }
                    7 => {
                        let at = 4 * x;
                        clut_lookup(palette, clut_word, u32::from_le_bytes([row[at], row[at + 1], row[at + 2], row[at + 3]]))
                    }
                    _ => 0,
                };
                words[y * width + x] = value;
            }
        }
    }
    let mut rgba = Vec::with_capacity(width * height * 4);
    for word in words {
        rgba.extend_from_slice(&word.to_le_bytes());
    }
    Ok(rgba)
}

// ---- the game's list of courses ---------------------------------------------------------------------

/// The 45 courses of `courselist.xml` and the 27 reverse layouts: their pack file names, labels
/// and direction. `file` names `crs/<file>x` in the volume.
pub fn shown(vol: &mut Vol) -> Result<Vec<Course>> {
    let xml = vol.read(COURSE_LIST)?;
    let xml = std::str::from_utf8(&xml).map_err(|_| bad("courselist.xml is not UTF-8"))?;
    let idi = vol.read(&format!("{SPECDB}COURSE.idi"))?;
    let dbt = vol.read(&format!("{SPECDB}COURSE.dbt"))?;
    let sdb = vol.read(&format!("{SPECDB}UnistrDB.sdb"))?;
    let labels = idi_labels(&idi)?;
    let table = Table::new(&dbt)?;
    let strings = Strings::new(&sdb)?;
    let mut out = Vec::new();
    for tag in course_tags(xml) {
        let code = attr(tag, "code").ok_or_else(|| bad("a course of the list has no code"))?;
        let reverse = attr(tag, "has_reverse") == Some("true");
        let mut wanted = vec![(code.to_string(), false)];
        if reverse {
            wanted.push((format!("r_{code}"), true));
        }
        for (label, reverse) in wanted {
            let key = *labels.get(&label).ok_or_else(|| bad(format!("the COURSE table has no {label}")))?;
            let row = table.row(key)?.ok_or_else(|| bad(format!("the COURSE table has no row for {label}")))?;
            let file = strings.get(le32(&row, 0)? as usize)?;
            out.push(Course { file, label, reverse });
        }
    }
    Ok(out)
}

fn course_tags(xml: &str) -> Vec<&str> {
    let mut tags = Vec::new();
    let mut at = 0;
    while let Some(start) = xml[at..].find("<course ") {
        let start = at + start + "<course ".len();
        let Some(end) = xml[start..].find('>') else { break };
        tags.push(&xml[start..start + end]);
        at = start + end;
    }
    tags
}

fn attr<'a>(tag: &'a str, name: &str) -> Option<&'a str> {
    let pattern = format!("{name}=\"");
    let at = tag.find(&pattern)? + pattern.len();
    let end = tag[at..].find('"')?;
    Some(&tag[at..at + end])
}

fn c_str(bytes: &[u8], at: usize) -> Result<&str> {
    let rest = bytes.get(at..).ok_or_else(|| bad("string out of bounds"))?;
    let end = rest.iter().position(|&b| b == 0).ok_or_else(|| bad("unterminated string"))?;
    std::str::from_utf8(&rest[..end]).map_err(|_| bad("string is not UTF-8"))
}

fn idi_labels(bytes: &[u8]) -> Result<BTreeMap<String, u32>> {
    if !bytes.starts_with(b"GTID") {
        return Err(bad("not a GTID index"));
    }
    let count = le32(bytes, 4)? as usize;
    if count > bytes.len() / 8 {
        return Err(bad("GTID count out of bounds"));
    }
    let base = 16usize.checked_add(count * 8).ok_or_else(|| bad("GTID too large"))?;
    let mut out = BTreeMap::new();
    for i in 0..count {
        let offset = le32(bytes, 16 + 8 * i)? as usize;
        let key = le32(bytes, 16 + 8 * i + 4)?;
        let at = base.checked_add(offset).and_then(|v| v.checked_add(2)).ok_or_else(|| bad("GTID label out of bounds"))?;
        out.insert(c_str(bytes, at)?.to_string(), key);
    }
    Ok(out)
}

struct Strings<'a> {
    bytes: &'a [u8],
    texts: usize,
    table: usize,
}

impl<'a> Strings<'a> {
    fn new(bytes: &'a [u8]) -> Result<Self> {
        if !bytes.starts_with(b"GTST") {
            return Err(bad("not a GTST string table"));
        }
        let texts = le32(bytes, 4)? as usize;
        if texts > bytes.len() / 4 {
            return Err(bad("GTST string count out of bounds"));
        }
        let table = 16usize.checked_add(texts * 4).ok_or_else(|| bad("GTST too large"))?;
        if table > bytes.len() {
            return Err(bad("GTST table out of bounds"));
        }
        Ok(Self { bytes, texts, table })
    }

    fn get(&self, index: usize) -> Result<String> {
        if index >= self.texts {
            return Err(bad("string index out of bounds"));
        }
        let offset = le32(self.bytes, 16 + 4 * index)? as usize;
        let at = self.table.checked_add(offset).and_then(|v| v.checked_add(2)).ok_or_else(|| bad("string out of bounds"))?;
        Ok(c_str(self.bytes, at)?.to_string())
    }
}

/// A GTDB table of compressed rows, as `gtcore::art::specdb` reads it.
struct Table<'a> {
    bytes: &'a [u8],
    count: usize,
    row_size: usize,
    codes: usize,
    templates: usize,
    template_count: usize,
    rows: usize,
}

impl<'a> Table<'a> {
    fn new(bytes: &'a [u8]) -> Result<Self> {
        if !bytes.starts_with(b"GTDB") {
            return Err(bad("not a GTDB table"));
        }
        let count = le32(bytes, 8)? as usize;
        let row_size = le32(bytes, 12)? as usize;
        if le16(bytes, 4)? & 1 == 0 || count > bytes.len() / 8 || row_size == 0 || row_size > 4096 {
            return Err(bad("unsupported GTDB table"));
        }
        let codes = 16 + count * 8;
        let second = codes.checked_add(le32(bytes, codes)? as usize).ok_or_else(|| bad("GTDB table out of bounds"))?;
        let templates = second.checked_add(8).ok_or_else(|| bad("GTDB table out of bounds"))?;
        let template_count = le32(bytes, second + 4)? as usize;
        let rows = second.checked_add(le32(bytes, second)? as usize).ok_or_else(|| bad("GTDB table out of bounds"))?;
        if rows > bytes.len() {
            return Err(bad("GTDB rows out of bounds"));
        }
        Ok(Self { bytes, count, row_size, codes, templates, template_count, rows })
    }

    fn row(&self, key: u32) -> Result<Option<Vec<u8>>> {
        let mut offset = None;
        for i in 0..self.count {
            if le32(self.bytes, 16 + 8 * i)? == key {
                offset = Some(le32(self.bytes, 16 + 8 * i + 4)? as usize);
                break;
            }
        }
        let Some(offset) = offset else { return Ok(None) };
        let start = self.rows.checked_add(offset).ok_or_else(|| bad("GTDB row out of bounds"))?;
        let &length = self.bytes.get(start).ok_or_else(|| bad("GTDB row out of bounds"))?;

        let mut bit = (start + 1) * 8;
        let mut descriptor = Vec::with_capacity(usize::from(length));
        for _ in 0..length {
            let mut window = [0u8; 8];
            let tail = self.bytes.get(bit / 8..).unwrap_or_default();
            let n = tail.len().min(8);
            window[..n].copy_from_slice(&tail[..n]);
            let window = (u64::from_le_bytes(window) >> (bit % 8)) as u32;
            let (symbol, width) = self.symbol(window)?;
            descriptor.push(symbol);
            bit += usize::from(width);
        }

        let &head = descriptor.first().ok_or_else(|| bad("empty GTDB row"))?;
        let (mode, template) = (head >> 6, usize::from(head & 0x3F));
        if mode == 1 {
            let literal = descriptor.get(1..1 + self.row_size).ok_or_else(|| bad("GTDB literal row too short"))?;
            return Ok(Some(literal.to_vec()));
        }
        if template >= self.template_count {
            return Err(bad("GTDB template out of range"));
        }
        let from = self.templates + template * self.row_size;
        let mut row = self.bytes.get(from..from + self.row_size).ok_or_else(|| bad("GTDB template out of bounds"))?.to_vec();
        if mode == 2 {
            let mask = descriptor.get(1..1 + self.row_size.div_ceil(8)).ok_or_else(|| bad("GTDB mask too short"))?;
            let mut changed = descriptor[1 + mask.len()..].iter();
            for (i, byte) in row.iter_mut().enumerate() {
                if mask[i / 8] >> (i % 8) & 1 != 0 {
                    *byte = *changed.next().ok_or_else(|| bad("GTDB row too short"))?;
                }
            }
        }
        Ok(Some(row))
    }

    fn symbol(&self, window: u32) -> Result<(u8, u8)> {
        let direct = self.codes + 8 + 2 * (window & 0xFF) as usize;
        let pair = self.bytes.get(direct..direct + 2).ok_or_else(|| bad("GTDB code table truncated"))?;
        if pair[1] != 0 {
            return Ok((pair[0], pair[1]));
        }
        let count = le32(self.bytes, self.codes + 4)? as usize;
        let mut best: Option<(u8, u8)> = None;
        for i in 0..count {
            let at = self.codes + 0x208 + 8 * i;
            let entry = self.bytes.get(at..at + 2).ok_or_else(|| bad("GTDB codebook truncated"))?;
            let (width, symbol) = (entry[0], entry[1]);
            if (9..=32).contains(&width)
                && best.is_none_or(|(_, w)| width < w)
                && le32(self.bytes, at + 4)? == window & (u32::MAX >> (32 - width))
            {
                best = Some((symbol, width));
            }
        }
        best.ok_or_else(|| bad("GTDB code not found"))
    }
}
