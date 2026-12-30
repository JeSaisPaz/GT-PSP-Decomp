//! The few of the game's tables (`specdb/GT_PSP_JP2817/`) that say which files a car has and how large it is.

use crate::Error;
use crate::bytes::Bytes;

/// Rows of a `.dbt` table, each with its key; several may share one. They are packed: a row is a sample row of
/// the table with some bytes changed, written in codes of 1 to 32 bits.
pub fn rows(file: &[u8]) -> Result<Vec<(u32, Vec<u8>)>, Error> {
    let b = Bytes(file);
    let (count, size) = (b.at(8)?, b.at(12)?);
    if !file.starts_with(b"GTDB") || b.u16(4)? & 1 == 0 || size == 0 || size > 4096 || count > file.len() / 8 {
        return Err(Error::damaged("one of the game's tables cannot be read"));
    }
    let codes = 16 + count * 8;
    let samples = codes + b.at(codes)?;
    let (sample_count, first) = (b.at(samples + 4)?, samples + b.at(samples)?);
    let book = b.slice(codes + 0x208, b.at(codes + 4)?.min(256) * 8)?;

    let symbol = |bits: u32| -> Result<(u8, usize), Error> {
        let short = codes + 8 + 2 * (bits & 0xFF) as usize;
        let width = b.u8(short + 1)?;
        if width != 0 {
            return Ok((b.u8(short)?, usize::from(width)));
        }
        book.chunks_exact(8)
            .filter(|c| (9..=32).contains(&c[0]))
            .filter(|c| u32::from_le_bytes([c[4], c[5], c[6], c[7]]) == bits & u32::MAX >> (32 - c[0]))
            .min_by_key(|c| c[0])
            .map(|c| (c[1], usize::from(c[0])))
            .ok_or_else(|| Error::damaged("a table has an unknown code"))
    };

    let mut out = Vec::new();
    for i in 0..count {
        let start = first + b.at(16 + 8 * i + 4)?;
        let mut bit = (start + 1) * 8;
        let mut told = Vec::new();
        for _ in 0..b.u8(start)? {
            let tail = file.get(bit / 8..).unwrap_or_default();
            let window = tail.iter().take(5).enumerate().fold(0u64, |all, (i, &byte)| all | u64::from(byte) << (8 * i));
            let (value, width) = symbol((window >> (bit % 8)) as u32)?;
            told.push(value);
            bit += width;
        }
        let short = || Error::damaged("a row of a table is too short");
        let (&head, told) = told.split_first().ok_or_else(short)?;
        let row = if head >> 6 == 1 {
            told.get(..size).ok_or_else(short)?.to_vec()
        } else {
            let sample = usize::from(head & 0x3F);
            if sample >= sample_count {
                return Err(Error::damaged("a table misses a sample row"));
            }
            let mut row = b.slice(samples + 8 + sample * size, size)?.to_vec();
            if head >> 6 == 2 {
                let (mask, changed) = told.split_at_checked(size.div_ceil(8)).ok_or_else(short)?;
                let mut changed = changed.iter();
                for (i, byte) in row.iter_mut().enumerate() {
                    if mask[i / 8] >> (i % 8) & 1 != 0 {
                        *byte = *changed.next().ok_or_else(short)?;
                    }
                }
            }
            row
        };
        out.push((b.u32(16 + 8 * i)?, row));
    }
    Ok(out)
}

/// The names of an `.idi` index with the keys of their rows.
pub fn names(file: &[u8]) -> Result<Vec<(String, u32)>, Error> {
    let b = Bytes(file);
    let count = b.at(4)?;
    if !file.starts_with(b"GTID") || count > file.len() / 8 {
        return Err(Error::damaged("one of the game's lists of names cannot be read"));
    }
    (0..count).map(|i| Ok((text(b, 16 + count * 8 + b.at(16 + 8 * i)?)?, b.u32(16 + 8 * i + 4)?))).collect()
}

/// Text `index` of an `.sdb` file.
pub fn string(file: &[u8], index: usize) -> Result<String, Error> {
    let b = Bytes(file);
    let count = b.at(4)?;
    if !file.starts_with(b"GTST") || count > file.len() / 4 || index >= count {
        return Err(Error::damaged("one of the game's texts is missing"));
    }
    text(b, 16 + count * 4 + b.at(16 + 4 * index)?)
}

/// A text with its length, end mark included, in front.
fn text(b: Bytes, at: usize) -> Result<String, Error> {
    let bytes = b.slice(at + 2, usize::from(b.u16(at)?).saturating_sub(1))?;
    Ok(String::from_utf8_lossy(bytes).into_owned())
}
