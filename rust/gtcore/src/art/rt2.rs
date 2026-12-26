//! `RT03` text tables (`.rt2`): labelled UTF-8 strings in categories.

use std::collections::BTreeMap;

use super::{bad, c_str, le32};
use crate::Result;

/// `label -> text` over all categories of a table.
pub fn rt2_strings(bytes: &[u8]) -> Result<BTreeMap<&str, &str>> {
    strings(bytes, |_| true)
}

/// `label -> text` of the category `name`.
pub fn rt2_category<'a>(bytes: &'a [u8], name: &str) -> Result<BTreeMap<&'a str, &'a str>> {
    strings(bytes, |category| category == name)
}

fn strings(bytes: &[u8], wanted: impl Fn(&str) -> bool) -> Result<BTreeMap<&str, &str>> {
    if !bytes.starts_with(b"RT03") {
        return Err(bad("not an RT03 table"));
    }
    let word = |at: usize| le32(bytes, at).map(|v| v as usize);
    let mut strings = BTreeMap::new();
    let categories = word(0x0C)?;
    if categories > bytes.len() / 16 {
        return Err(bad("RT03 category count out of bounds"));
    }
    for category in 0..categories {
        // Records from 0x10: {name offset, entry count, entry offset, padding}.
        let record = 0x10 + 16 * category;
        if !wanted(c_str(bytes, word(record)?)?) {
            continue;
        }
        let (count, entries) = (word(record + 4)?, word(record + 8)?);
        if count > bytes.len() / 8 {
            return Err(bad("RT03 entry count out of bounds"));
        }
        for i in 0..count {
            let label = c_str(bytes, word(entries + 8 * i)?)?;
            let text = c_str(bytes, word(entries + 8 * i + 4)?)?;
            strings.insert(label, text);
        }
    }
    Ok(strings)
}
