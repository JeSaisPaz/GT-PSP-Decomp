//! A small ISO9660 image and a PARAM.SFO made from nothing, so the disc check is tested without
//! any game data.

const SECTOR: usize = 2048;

/// `files`: path from the image root -> contents. Directories come from the paths.
pub fn image(files: &[(&str, &[u8])]) -> Vec<u8> {
    let mut dirs: Vec<String> = vec![String::new()];
    for (path, _) in files {
        let parts: Vec<&str> = path.split('/').collect();
        for depth in 1..parts.len() {
            let dir = parts[..depth].join("/");
            if !dirs.contains(&dir) {
                dirs.push(dir);
            }
        }
    }
    // Sector 16 is the volume descriptor; one sector per directory follows, then the file data.
    let dir_sector = |dir: &str| 17 + dirs.iter().position(|d| d == dir).unwrap();
    let mut next = 17 + dirs.len();
    let file_sectors: Vec<usize> = files
        .iter()
        .map(|(_, data)| {
            let at = next;
            next += data.len().div_ceil(SECTOR).max(1);
            at
        })
        .collect();

    let mut image = vec![0u8; next * SECTOR];
    let pvd = 16 * SECTOR;
    image[pvd] = 1;
    image[pvd + 1..pvd + 6].copy_from_slice(b"CD001");
    let root = record(b"\0", dir_sector(""), SECTOR, true);
    image[pvd + 156..pvd + 156 + root.len()].copy_from_slice(&root);

    for dir in &dirs {
        let parent = dir.rsplit_once('/').map_or("", |(parent, _)| parent);
        let mut records = record(b"\0", dir_sector(dir), SECTOR, true);
        records.extend(record(b"\x01", dir_sector(parent), SECTOR, true));
        let child = |path: &str| {
            let (head, name) = path.rsplit_once('/').unwrap_or(("", path));
            (head == dir && !name.is_empty()).then(|| name.to_string())
        };
        for sub in &dirs {
            if let Some(name) = child(sub) {
                records.extend(record(name.as_bytes(), dir_sector(sub), SECTOR, true));
            }
        }
        for (index, (path, data)) in files.iter().enumerate() {
            if let Some(name) = child(path) {
                records.extend(record(format!("{name};1").as_bytes(), file_sectors[index], data.len(), false));
            }
        }
        let at = dir_sector(dir) * SECTOR;
        image[at..at + records.len()].copy_from_slice(&records);
    }
    for (index, (_, data)) in files.iter().enumerate() {
        let at = file_sectors[index] * SECTOR;
        image[at..at + data.len()].copy_from_slice(data);
    }
    image
}

fn record(name: &[u8], extent: usize, length: usize, dir: bool) -> Vec<u8> {
    let len = (33 + name.len()).next_multiple_of(2);
    let mut out = vec![0u8; len];
    out[0] = len as u8;
    out[2..6].copy_from_slice(&(extent as u32).to_le_bytes());
    out[6..10].copy_from_slice(&(extent as u32).to_be_bytes());
    out[10..14].copy_from_slice(&(length as u32).to_le_bytes());
    out[14..18].copy_from_slice(&(length as u32).to_be_bytes());
    out[25] = if dir { 2 } else { 0 };
    out[32] = name.len() as u8;
    out[33..33 + name.len()].copy_from_slice(name);
    out
}

/// A PARAM.SFO holding UTF-8 string entries.
#[allow(dead_code)] // not every test that makes an image
pub fn param_sfo(entries: &[(&str, &str)]) -> Vec<u8> {
    let key_start = 20 + entries.len() * 16;
    let mut keys = Vec::new();
    let mut data = Vec::new();
    let mut index = Vec::new();
    for (key, value) in entries {
        index.extend((keys.len() as u16).to_le_bytes());
        index.extend(0x0204u16.to_le_bytes());
        index.extend((value.len() as u32 + 1).to_le_bytes());
        index.extend((value.len() as u32 + 1).to_le_bytes());
        index.extend((data.len() as u32).to_le_bytes());
        keys.extend(key.bytes().chain([0]));
        data.extend(value.bytes().chain([0]));
    }
    let data_start = key_start + keys.len();
    let mut out = b"\0PSF\x01\x01\0\0".to_vec();
    out.extend((key_start as u32).to_le_bytes());
    out.extend((data_start as u32).to_le_bytes());
    out.extend((entries.len() as u32).to_le_bytes());
    out.extend(index);
    out.extend(keys);
    out.extend(data);
    out
}
