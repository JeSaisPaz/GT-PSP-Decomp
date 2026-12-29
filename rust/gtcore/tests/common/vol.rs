//! A GT.VOL made from nothing, for tests that read one.

use std::collections::BTreeMap;
use std::io::Write;

use gtcore::art::vol::SBOX;

fn varint(value: usize) -> Vec<u8> {
    let mut value = value as u64;
    let mut out = vec![(value & 0x7F) as u8];
    while value >= 0x80 {
        value = (value >> 7) - 1;
        out.insert(0, 0x80 | (value & 0x7F) as u8);
    }
    out
}

/// A volume of one table-of-contents page (plus one per folder). `files`: `(path, bytes,
/// compressed)`, at most one folder deep.
pub fn volume(files: &[(&str, &[u8], bool)]) -> Vec<u8> {
    volume_claiming(files, |len| len)
}

/// The same, saying of a compressed file that `claimed(its length)` bytes come out of it.
pub fn volume_claiming(files: &[(&str, &[u8], bool)], claimed: impl Fn(usize) -> usize) -> Vec<u8> {
    let mut inverse = [0u8; 256];
    for (i, &b) in SBOX.iter().enumerate() {
        inverse[b as usize] = i as u8;
    }
    let mut data = Vec::new();
    let mut folders: BTreeMap<&str, Vec<Vec<u8>>> = BTreeMap::from([("", Vec::new())]);
    for &(path, bytes, compressed) in files {
        let (folder, name) = path.rsplit_once('/').unwrap_or(("", path));
        data.resize(data.len().next_multiple_of(0x40), 0);
        let offset = data.len();
        let stored = if compressed {
            let mut deflate = flate2::write::DeflateEncoder::new(Vec::new(), flate2::Compression::default());
            deflate.write_all(bytes).unwrap();
            let mut out = 0xFFF7EEC5u32.to_le_bytes().to_vec();
            out.extend((claimed(bytes.len()) as u32).wrapping_neg().to_le_bytes());
            out.extend(deflate.finish().unwrap());
            out
        } else {
            bytes.to_vec()
        };
        data.extend(&stored);
        let mut entry = vec![if compressed { 2 } else { 0 }];
        entry.extend(varint(name.len()));
        entry.extend(name.as_bytes());
        entry.extend(varint(offset / 0x40));
        entry.extend(varint(stored.len()));
        if compressed {
            entry.extend(varint(claimed(bytes.len())));
        }
        folders.entry(folder).or_default().push(entry);
    }
    let names: Vec<&str> = folders.keys().copied().collect();
    for (page, name) in names.iter().enumerate().skip(1) {
        let mut entry = vec![1];
        entry.extend(varint(name.len()));
        entry.extend(name.as_bytes());
        entry.push(page as u8);
        folders.get_mut("").unwrap().push(entry);
    }

    let pages: Vec<Vec<u8>> = names
        .iter()
        .map(|name| {
            let entries = &folders[name];
            let mut page = vec![0u8; (12 * entries.len()).div_ceil(8).max(2)];
            page[..2].copy_from_slice(&((entries.len() as u16) << 1).to_le_bytes());
            page.extend(entries.concat());
            page.resize(page.len().next_multiple_of(0x40), 0);
            page
        })
        .collect();
    let folder_count = pages.len() + 1;
    let mut boundary = (folder_count * 2).div_ceil(0x40);
    let mut toc = vec![0u8; boundary * 0x40];
    for i in 0..folder_count {
        toc[2 * i..2 * i + 2].copy_from_slice(&(boundary as u16).to_le_bytes());
        boundary += pages.get(i).map_or(0, |p| p.len() / 0x40);
    }
    toc.extend(pages.concat());
    let toc_length = toc.len();
    toc.resize(toc_length.next_multiple_of(0x800), 0);

    let mut header = vec![0u8; 0x800];
    header[..4].copy_from_slice(&0x71D319F3u32.to_le_bytes());
    let data_block = (toc.len() / 0x800) as u32;
    for (at, value) in [(0x10, 0), (0x14, data_block), (0x18, folder_count as u32), (0x1C, toc_length as u32)] {
        for (i, b) in value.to_le_bytes().into_iter().enumerate() {
            header[at + i] = inverse[b as usize];
        }
    }
    for b in &mut toc {
        *b = inverse[*b as usize];
    }
    let data_offset = header.len() + toc.len();
    for (i, b) in data.iter_mut().enumerate() {
        *b ^= SBOX[(data_offset + i) & 0xFF];
    }
    [header, toc, data].concat()
}
