use std::collections::HashSet;
use std::path::{Path, PathBuf};

use gtcore::art::vol::Vol;
use hdtracks::course::{shown, textures};
use hdtracks::key::texture_key;

#[test]
fn keys_match_the_game() {
    let one = [1u8, 2, 3, 4];
    assert_eq!(texture_key(&one, 1, 1), "1x1-debd7b596673e3ce");
    let two: Vec<u8> = (0u8..16).collect();
    assert_eq!(texture_key(&two, 2, 2), "2x2-27e27d726ce4f521");
    let three = [255, 0, 0, 255, 0, 255, 0, 255, 0, 0, 255, 255, 255, 255, 0, 128, 10, 20, 30, 40, 50, 60, 70, 80];
    assert_eq!(texture_key(&three, 3, 2), "3x2-d0dc394c77a5c277");
}

// ---- a made-up course pack -------------------------------------------------------------------------

struct Made {
    format: u32,
    width: u32,
    height: u32,
    bufw: u32,
    swizzled: bool,
    clut_word: u32,
    clut_blocks: u32,
    data: Vec<u8>,
    palette: Option<Vec<u8>>,
    /// Data and palette lie in PACL entry 1 (VRAM) instead of the model chunk.
    vram: bool,
    rgba: Vec<u8>,
}

fn swizzled_len(row_bytes: usize, height: usize) -> usize {
    let pitch = row_bytes.max(16);
    let blocks = pitch / 16;
    ((height - 1) / 8 * blocks + blocks - 1) * 128 + ((height - 1) % 8 + 1) * 16
}

/// A PACL pack as the game has them: entry 0 starts with a 3LDM chunk whose +0x48 points at
/// the 3SXT set, entry 1 is the VRAM block. `extra` adds one more info entry for that image.
fn make_pack(items: &[Made], extra: Option<usize>) -> Vec<u8> {
    let infos = items.len() + usize::from(extra.is_some());
    let palettes: Vec<usize> = (0..items.len()).filter(|&i| items[i].palette.is_some()).collect();
    let info_at = 0x240usize;
    let image_at = info_at + infos * 0x98;
    let pal_at = image_at + items.len() * 0x20;
    let mut chunk = (pal_at + palettes.len() * 0x0C + 15) & !15;
    let mut vram = 0usize;
    let mut place = Vec::new();
    for item in items {
        if item.vram {
            let data = vram;
            vram += item.data.len();
            let palette = item.palette.as_ref().map(|p| {
                let at = vram;
                vram += p.len();
                at
            });
            place.push((true, data, palette));
        } else {
            let data = chunk;
            chunk += item.data.len();
            let palette = item.palette.as_ref().map(|p| {
                let at = chunk;
                chunk += p.len();
                at
            });
            place.push((false, data, palette));
        }
    }
    let object_len = chunk;
    let mut object = vec![0u8; object_len];
    let mut entry1 = vec![0u8; vram];

    let mut info_bytes = vec![0u8; infos * 0x98];
    let mut image_bytes = vec![0u8; items.len() * 0x20];
    let mut pal_bytes = vec![0u8; palettes.len() * 0x0C];

    for (i, item) in items.iter().enumerate() {
        let (is_vram, data_at, _) = place[i];
        let ptr_of = |rel: usize| if is_vram { (object_len + rel) as u32 } else { rel as u32 };
        let buffer: &mut Vec<u8> = if is_vram { &mut entry1 } else { &mut object };
        buffer[data_at..data_at + item.data.len()].copy_from_slice(&item.data);
        let img = &mut image_bytes[i * 0x20..(i + 1) * 0x20];
        img[0..4].copy_from_slice(&ptr_of(data_at).to_le_bytes());
        img[4..8].copy_from_slice(&(item.data.len() as u32).to_le_bytes());
        img[9] = item.format as u8;
        img[12..14].copy_from_slice(&(item.width as u16).to_le_bytes());
        img[14..16].copy_from_slice(&(item.height as u16).to_le_bytes());
        let pal_index = match &item.palette {
            Some(pal) => {
                let j = palettes.iter().position(|&k| k == i).unwrap();
                let (is_vram, _, pal_rel) = place[i];
                let pal_rel = pal_rel.unwrap();
                let buffer: &mut Vec<u8> = if is_vram { &mut entry1 } else { &mut object };
                buffer[pal_rel..pal_rel + pal.len()].copy_from_slice(pal);
                let desc = &mut pal_bytes[j * 0x0C..(j + 1) * 0x0C];
                desc[1] = (item.clut_word & 3) as u8;
                desc[2..4].copy_from_slice(&((pal.len() / 4) as u16).to_le_bytes());
                desc[4..8].copy_from_slice(&ptr_of(pal_rel).to_le_bytes());
                j as i16
            }
            None => -1,
        };
        let write_info = |info: &mut [u8], image: usize| {
            for (w, command) in [(6, 0xC2u32), (7, 0xC3), (8, 0xC4), (9, 0xC5)] {
                let value = match command {
                    0xC2 => item.swizzled as u32,
                    0xC3 => item.format,
                    0xC4 => item.clut_blocks,
                    _ => item.clut_word,
                };
                info[4 * w..4 * w + 4].copy_from_slice(&((command << 24) | value).to_le_bytes());
            }
            let level0 = (item.height.trailing_zeros() << 24) | (item.width.trailing_zeros() << 16) | item.bufw;
            info[0x4C..0x50].copy_from_slice(&level0.to_le_bytes());
            info[0x8A..0x8C].copy_from_slice(&pal_index.to_le_bytes());
            info[0x8E..0x90].copy_from_slice(&(image as u16).to_le_bytes());
        };
        write_info(&mut info_bytes[i * 0x98..(i + 1) * 0x98], i);
        if extra == Some(i) {
            let at = items.len() * 0x98;
            let mut copy = vec![0u8; 0x98];
            write_info(&mut copy, i);
            info_bytes[at..at + 0x98].copy_from_slice(&copy);
        }
    }

    object[info_at..info_at + info_bytes.len()].copy_from_slice(&info_bytes);
    object[image_at..image_at + image_bytes.len()].copy_from_slice(&image_bytes);
    object[pal_at..pal_at + pal_bytes.len()].copy_from_slice(&pal_bytes);

    // 3LDM chunk and its embedded 3SXT set; the object starts at offset 0x100 of entry 0.
    object[0..4].copy_from_slice(b"3LDM");
    object[4..8].copy_from_slice(&((object_len + vram) as u32).to_le_bytes()); // room + tail section
    object[0x48..0x4C].copy_from_slice(&0x200u32.to_le_bytes());
    let txs = 0x200usize;
    object[txs..txs + 4].copy_from_slice(b"3SXT");
    object[txs + 8..txs + 12].copy_from_slice(&0x200u32.to_le_bytes()); // origin = 3LDM start
    object[txs + 0x14..txs + 0x16].copy_from_slice(&(infos as u16).to_le_bytes());
    object[txs + 0x16..txs + 0x18].copy_from_slice(&(items.len() as u16).to_le_bytes());
    object[txs + 0x18..txs + 0x1C].copy_from_slice(&(info_at as u32).to_le_bytes());
    object[txs + 0x1C..txs + 0x20].copy_from_slice(&(image_at as u32).to_le_bytes());
    object[txs + 0x20..txs + 0x24].copy_from_slice(&0u32.to_le_bytes());
    object[txs + 0x26..txs + 0x28].copy_from_slice(&(palettes.len() as u16).to_le_bytes());
    object[txs + 0x2C..txs + 0x30].copy_from_slice(&(pal_at as u32).to_le_bytes());

    let mut entry0 = vec![0u8; 0x100 + object.len()];
    entry0[0..4].copy_from_slice(&0u32.to_le_bytes());
    entry0[4..8].copy_from_slice(&0x100u32.to_le_bytes()); // entry 0's offset table names the object
    entry0[0x100..].copy_from_slice(&object);

    let e0_off = 0x100usize;
    let e1_off = (e0_off + entry0.len() + 15) & !15;
    let mut pack = vec![0u8; e1_off + entry1.len()];
    pack[0..4].copy_from_slice(b"PACL");
    pack[0x3C..0x40].copy_from_slice(&2u32.to_le_bytes());
    pack[0x48..0x4C].copy_from_slice(&(e0_off as u32).to_le_bytes());
    pack[0x4C..0x50].copy_from_slice(&(entry0.len() as u32).to_le_bytes());
    pack[0x58..0x5C].copy_from_slice(&(e1_off as u32).to_le_bytes());
    pack[0x5C..0x60].copy_from_slice(&(entry1.len() as u32).to_le_bytes());
    pack[e0_off..e0_off + entry0.len()].copy_from_slice(&entry0);
    pack[e1_off..e1_off + entry1.len()].copy_from_slice(&entry1);
    pack
}

fn made_items() -> Vec<Made> {
    let mut pal4 = Vec::new();
    for i in 0..16u8 {
        pal4.extend_from_slice(&[i * 10 + 1, i * 10 + 2, i * 10 + 3, 255]);
    }
    let mut pal8 = Vec::new();
    for i in 0..=255u8 {
        pal8.extend_from_slice(&[i.wrapping_mul(3), i.wrapping_mul(5), i.wrapping_mul(7), 255]);
    }
    pal8[2 * 4..2 * 4 + 4].copy_from_slice(&[21, 22, 23, 255]);

    let clut4 = Made {
        format: 4,
        width: 4,
        height: 2,
        bufw: 32,
        swizzled: true,
        clut_word: 0x00FF03,
        clut_blocks: 2,
        data: vec![0x11; swizzled_len(16, 2)],
        palette: Some(pal4),
        vram: true,
        rgba: [11, 12, 13, 255].iter().copied().cycle().take(4 * 2 * 4).collect(),
    };
    let clut8 = Made {
        format: 5,
        width: 4,
        height: 2,
        bufw: 16,
        swizzled: true,
        clut_word: 0x00FF03,
        clut_blocks: 0x20,
        data: vec![0x02; swizzled_len(16, 2)],
        palette: Some(pal8),
        vram: true,
        rgba: [21, 22, 23, 255].iter().copied().cycle().take(4 * 2 * 4).collect(),
    };
    let rgba8888 = Made {
        format: 3,
        width: 2,
        height: 2,
        bufw: 4,
        swizzled: true,
        clut_word: 0,
        clut_blocks: 0,
        data: [1u8, 2, 3, 4].iter().copied().cycle().take(swizzled_len(16, 2)).collect(),
        palette: None,
        vram: false,
        rgba: [1, 2, 3, 4].iter().copied().cycle().take(2 * 2 * 4).collect(),
    };
    let dxt1 = Made {
        format: 8,
        width: 4,
        height: 4,
        bufw: 4,
        swizzled: false,
        clut_word: 0,
        clut_blocks: 0,
        data: vec![0, 0, 0, 0, 0xFF, 0xFF, 0x00, 0x00],
        palette: None,
        vram: false,
        rgba: [248, 252, 248, 255].iter().copied().cycle().take(4 * 4 * 4).collect(),
    };
    let dxt5 = Made {
        format: 10,
        width: 4,
        height: 4,
        bufw: 4,
        swizzled: false,
        clut_word: 0,
        clut_blocks: 0,
        data: vec![0, 0, 0, 0, 0xFF, 0xFF, 0x00, 0x00, 0, 0, 0, 0, 0, 0, 200, 100],
        palette: None,
        vram: false,
        rgba: [248, 252, 248, 200].iter().copied().cycle().take(4 * 4 * 4).collect(),
    };
    vec![clut4, clut8, rgba8888, dxt1, dxt5]
}

#[test]
fn a_made_up_pack_reads_back() {
    let items = made_items();
    let pack = make_pack(&items, Some(2));
    let got = textures(&pack).unwrap();
    assert_eq!(got.len(), items.len(), "each picture once");
    let got_keys: HashSet<String> = got.iter().map(|t| t.key.clone()).collect();
    for item in &items {
        let key = texture_key(&item.rgba, item.width, item.height);
        assert!(got_keys.contains(&key), "missing {key}");
        let t = got.iter().find(|t| t.key == key).unwrap();
        assert_eq!((t.width, t.height), (item.width, item.height));
        assert_eq!(t.rgba, item.rgba, "pixels of {key}");
    }
}

#[test]
fn cut_short_is_an_error_not_a_panic() {
    let items = made_items();
    let pack = make_pack(&items, None);
    assert!(textures(&pack).is_ok());
    for n in 0..pack.len() {
        let _ = textures(&pack[..n]);
    }
    assert!(textures(b"not a pack").is_ok_and(|v| v.is_empty()));
    assert!(textures(&[]).is_ok_and(|v| v.is_empty()));
}

// ---- with the disc ---------------------------------------------------------------------------------

fn repo_root() -> PathBuf {
    Path::new(env!("CARGO_MANIFEST_DIR")).join("../..")
}

fn disc_volume() -> Option<PathBuf> {
    for rel in ["work/vol/GT.VOL", "extracted/iso/PSP_GAME/USRDIR/GT.VOL"] {
        let path = repo_root().join(rel);
        if path.exists() {
            return Some(path);
        }
    }
    None
}

#[test]
fn grand_valley_has_every_dumped_key() {
    let Some(path) = disc_volume() else {
        eprintln!("skipped: no disc (work/vol/GT.VOL or extracted/iso/PSP_GAME/USRDIR/GT.VOL)");
        return;
    };
    let want: HashSet<String> = std::fs::read_to_string(repo_root().join("work/hdtracks/gv/keys_pack.txt"))
        .unwrap()
        .split_whitespace()
        .map(str::to_string)
        .collect();
    let mut vol = Vol::open(&path).unwrap();
    let mut got = HashSet::new();
    for file in ["c007", "c093"] {
        let pack = vol.read(&format!("crs/{file}x")).unwrap();
        for t in textures(&pack).unwrap() {
            got.insert(t.key);
        }
    }
    for key in &want {
        assert!(got.contains(key), "the dump has {key}, the pack not");
    }
    // The packs also hold embedded objects whose pictures the race never draws.
    assert!(got.len() >= want.len());
}

#[test]
fn the_list_has_45_courses_and_27_reverses() {
    let Some(path) = disc_volume() else {
        eprintln!("skipped: no disc (work/vol/GT.VOL or extracted/iso/PSP_GAME/USRDIR/GT.VOL)");
        return;
    };
    let mut vol = Vol::open(&path).unwrap();
    let courses = shown(&mut vol).unwrap();
    assert_eq!(courses.len(), 72);
    assert_eq!(courses.iter().filter(|c| c.reverse).count(), 27);
    assert_eq!(courses.iter().filter(|c| !c.reverse).count(), 45);
    let gv = courses.iter().find(|c| c.label == "grandvalley_ps2").unwrap();
    assert_eq!((gv.file.as_str(), gv.reverse), ("c007", false));
    let reverse = courses.iter().find(|c| c.label == "r_grandvalley_ps2").unwrap();
    assert_eq!((reverse.file.as_str(), reverse.reverse), ("c093", true));
    let paths: HashSet<&str> = vol.paths("crs/").collect();
    for course in &courses {
        let entry = format!("crs/{}x", course.file);
        assert!(paths.contains(entry.as_str()), "the volume has no {entry}");
    }
}
