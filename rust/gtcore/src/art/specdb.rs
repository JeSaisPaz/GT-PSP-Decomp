//! Car names and makers from the SpecDB: `CAR_NAME_<language>.dbt/.idi` with `<language>_StrDB.sdb`,
//! and `GENERIC_CAR.dbt/.idi` with `TUNER.idi` (the game's codec is `runtime/mod/tables/specdb.cpp`).

use std::collections::BTreeMap;

use super::{bad, c_str, le16, le32};
use crate::Result;

/// `car code -> name`, from the three files of one language. A code that is not in the table has
/// no entry.
pub fn car_names(dbt: &[u8], idi: &[u8], strings: &[u8]) -> Result<BTreeMap<String, String>> {
    if !strings.starts_with(b"GTST") {
        return Err(bad("not a string table"));
    }
    let rows = Table::new(dbt)?;
    let texts = le32(strings, 4)? as usize;
    if texts > strings.len() / 4 {
        return Err(bad("string count out of bounds"));
    }
    let mut names = BTreeMap::new();
    for (label, key) in labels(idi)? {
        let Some(row) = rows.row(key)? else { continue };
        // The first column is the string index of the full name.
        let text = le32(&row, 0)? as usize;
        if text >= texts {
            continue;
        }
        let at = 16 + texts * 4 + le32(strings, 16 + 4 * text)? as usize + 2;
        names.insert(label.to_string(), c_str(strings, at)?.to_string());
    }
    Ok(names)
}

/// `car code -> maker label`, from `GENERIC_CAR` and the labels of `TUNER`: the makers of the game's
/// own garage, tuning houses among them.
pub fn car_makers(dbt: &[u8], idi: &[u8], tuners: &[u8]) -> Result<BTreeMap<String, String>> {
    let rows = Table::new(dbt)?;
    let tuners: BTreeMap<u32, &str> = labels(tuners)?.into_iter().map(|(label, key)| (key, label)).collect();
    let mut makers = BTreeMap::new();
    for (label, key) in labels(idi)? {
        let Some(row) = rows.row(key)? else { continue };
        let tuner = *row.get(20).ok_or_else(|| bad("GENERIC_CAR row too short"))?;
        if let Some(tuner) = tuners.get(&u32::from(tuner)) {
            makers.insert(label.to_string(), tuner.to_string());
        }
    }
    Ok(makers)
}

/// The labels of a GTID index, each with the key of its row.
fn labels(idi: &[u8]) -> Result<Vec<(&str, u32)>> {
    if !idi.starts_with(b"GTID") {
        return Err(bad("not a GTID index"));
    }
    let count = le32(idi, 4)? as usize;
    if count > idi.len() / 8 {
        return Err(bad("GTID count out of bounds"));
    }
    // Label records are {length with NUL, text}.
    (0..count)
        .map(|i| {
            let offset = le32(idi, 16 + 8 * i)? as usize;
            Ok((c_str(idi, 16 + count * 8 + offset + 2)?, le32(idi, 16 + 8 * i + 4)?))
        })
        .collect()
}

/// A GTDB table with compressed rows: Huffman-coded descriptors over template rows.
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
        let word = |at: usize| le32(bytes, at).map(|v| v as usize);
        let count = word(8)?;
        let row_size = word(12)?;
        if le16(bytes, 4)? & 1 == 0 || count > bytes.len() / 8 || row_size == 0 || row_size > 4096 {
            return Err(bad("unsupported GTDB table"));
        }
        let codes = 16 + count * 8;
        let second = codes + word(codes)?;
        Ok(Self {
            bytes,
            count,
            row_size,
            codes,
            templates: second + 8,
            template_count: word(second + 4)?,
            rows: second + word(second)?,
        })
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
        let start = self.rows + offset;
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
            // A bit mask of the bytes that differ, then those bytes.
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

    /// `(symbol, bit width)` at the start of `window`: a table for codes up to 8 bits, then a codebook.
    fn symbol(&self, window: u32) -> Result<(u8, u8)> {
        let direct = self.codes + 8 + 2 * (window & 0xFF) as usize;
        let pair = self.bytes.get(direct..direct + 2).ok_or_else(|| bad("GTDB code table truncated"))?;
        if pair[1] != 0 {
            return Ok((pair[0], pair[1]));
        }
        let count = le32(self.bytes, self.codes + 4)? as usize;
        let mut best: Option<(u8, u8)> = None;
        for i in 0..count {
            // {u8 width, u8 symbol, u16 0, u32 code}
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
