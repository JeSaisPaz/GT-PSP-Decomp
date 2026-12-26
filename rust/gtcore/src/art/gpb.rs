//! `.gpb` containers (`3bpg`): the named images of one menu project. Big-endian.

use super::{bad, c_str};
use crate::Result;

/// `(name, bytes)` of every entry, in file order.
pub fn gpb_entries(bytes: &[u8]) -> Result<Vec<(&str, &[u8])>> {
    if !bytes.starts_with(b"3bpg") {
        return Err(bad("not a .gpb container"));
    }
    let be = |at: usize| -> Result<usize> {
        let word = bytes.get(at..at + 4).ok_or_else(|| bad(".gpb truncated"))?;
        Ok(u32::from_be_bytes(word.try_into().expect("four bytes")) as usize)
    };
    let count = be(0x0C)?;
    let table = be(0x10)?;
    if count > bytes.len() / 16 || table > bytes.len() - count * 16 {
        return Err(bad(".gpb entry table out of bounds"));
    }
    (0..count)
        .map(|i| {
            let entry = table + 16 * i;
            let (name, data, size) = (be(entry)?, be(entry + 4)?, be(entry + 8)?);
            let data = bytes.get(data..data + size).ok_or_else(|| bad(".gpb entry out of bounds"))?;
            Ok((c_str(bytes, name)?, data))
        })
        .collect()
}
