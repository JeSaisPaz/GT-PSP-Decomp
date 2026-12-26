//! The disc art converters, on hand-made files (no game bytes).

use std::fs;
use std::path::{Path, PathBuf};

use gtcore::art::{ArtLoop, Lang, Vol, Wave, at3_loop, extract_art, gpb_entries, read_vol, sgd_waves, specdb, txs3_to_rgba};
use gtcore::job::{E_CANCELLED, Job};

mod common {
    pub mod vol;
}

use common::vol::volume;

/// An empty folder of this test.
fn scratch(name: &str) -> PathBuf {
    let dir = Path::new(env!("CARGO_TARGET_TMPDIR")).join("art").join(name);
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(&dir).unwrap();
    dir
}

fn put_le32(buf: &mut [u8], at: usize, value: u32) {
    buf[at..at + 4].copy_from_slice(&value.to_le_bytes());
}

// ---------------------------------------------------------------------------
// GT.VOL

#[test]
fn vol_gives_stored_and_deflated_entries() {
    let dir = scratch("vol");
    let long: Vec<u8> = b"compress me ".repeat(100);
    let path = dir.join("GT.VOL");
    fs::write(&path, volume(&[("plain.bin", b"as it is", false), ("specdb/packed.bin", &long, true)])).unwrap();

    assert_eq!(read_vol(&path, "plain.bin").unwrap(), b"as it is");
    assert_eq!(read_vol(&path, "specdb/packed.bin").unwrap(), long);
    assert_eq!(read_vol(&path, "specdb/none.bin").unwrap_err().code, "E_SOURCE_FORMAT");

    // Setup's unpacking takes the named folders only.
    Vol::open(&path).unwrap().unpack(&["specdb/"], &dir.join("out"), &Job::default()).unwrap();
    assert_eq!(fs::read(dir.join("out/specdb/packed.bin")).unwrap(), long);
    assert!(!dir.join("out/plain.bin").exists());
}

// ---------------------------------------------------------------------------
// .gpb

/// A container of `entries`, its table right after the header.
fn gpb(entries: &[(&str, &[u8])]) -> Vec<u8> {
    let mut out = vec![0u8; 0x20 + 16 * entries.len()];
    out[..4].copy_from_slice(b"3bpg");
    out[0x0C..0x10].copy_from_slice(&(entries.len() as u32).to_be_bytes());
    out[0x10..0x14].copy_from_slice(&0x20u32.to_be_bytes());
    for (i, (name, data)) in entries.iter().enumerate() {
        let words = [out.len(), out.len() + name.len() + 1, data.len(), 0];
        for (k, word) in words.into_iter().enumerate() {
            out[0x20 + 16 * i + 4 * k..][..4].copy_from_slice(&(word as u32).to_be_bytes());
        }
        out.extend(name.as_bytes());
        out.push(0);
        out.extend(*data);
    }
    out
}

#[test]
fn gpb_lists_its_entries_and_refuses_a_table_past_the_end() {
    let entries: [(&str, &[u8]); 2] = [("image/a.png", b"first"), ("image/b.png", b"second")];
    let mut bytes = gpb(&entries);
    assert_eq!(gpb_entries(&bytes).unwrap(), entries);

    let past = bytes.len() as u32;
    bytes[0x10..0x14].copy_from_slice(&past.to_be_bytes());
    assert_eq!(gpb_entries(&bytes).unwrap_err().code, "E_ART_FORMAT");
}

// ---------------------------------------------------------------------------
// Textures

fn color(index: u8) -> [u8; 4] {
    [index, 255 - index, 7, 200]
}

fn ge(command: u32, argument: u32) -> [u8; 4] {
    (command << 24 | argument).to_le_bytes()
}

/// Swizzles a 32-byte-wide, 16-row image of which pixel (x, y) is colour `x + 16 * y`.
fn swizzled_indices() -> [u8; 512] {
    let mut out = [0u8; 512];
    let mut at = 0;
    for block_row in 0..2 {
        for block in 0..2 {
            for y in 0..8 {
                for x in 0..16 {
                    let (px, py) = (block * 16 + x, block_row * 8 + y);
                    out[at] = if px < 16 { (px + 16 * py) as u8 } else { 0 };
                    at += 1;
                }
            }
        }
    }
    out
}

/// A 16x16 CLUT8 `3SXT` cut out of a swizzled 32x16 texture.
fn txs3() -> Vec<u8> {
    let mut out = vec![0u8; 0x100];
    out[..4].copy_from_slice(b"3SXT");
    put_le32(&mut out, 0x1C, 0x20); // image info: data offset
    put_le32(&mut out, 0x2C, 0x30); // palette info: offset in its second word
    put_le32(&mut out, 0x40, 0x50); // GE list
    put_le32(&mut out, 0x20, 0x100);
    put_le32(&mut out, 0x34, 0x300);
    let list = [
        ge(0xA8, 32),
        ge(0xB8, 0x0405),                   // 32 x 16
        ge(0x48, 0.5f32.to_bits() >> 8),    // half of it is shown
        ge(0x49, 1.0f32.to_bits() >> 8),
        ge(0xC2, 1),
        ge(0xC3, 0x105),
        ge(0xC5, 0xFF03),
        ge(0x0B, 0),
    ];
    out[0x50..0x50 + 4 * list.len()].copy_from_slice(&list.concat());
    out.extend(swizzled_indices());
    out.extend((0..=255u8).flat_map(color));
    out
}

#[test]
fn txs3_unswizzles_through_the_palette() {
    let image = txs3_to_rgba(&txs3()).unwrap();
    assert_eq!((image.w, image.h), (16, 16));
    assert_eq!(image.rgba, (0..=255u8).flat_map(color).collect::<Vec<_>>());
    assert!(txs3_to_rgba(&txs3()[..0x300]).is_err(), "data cut short");
}

#[test]
fn txs3_car_thumbnail_decodes_psp_dxt5() {
    // One 4x4 block: red and blue endpoints, texel i takes colour i % 4 and alpha index i % 8.
    let mut bytes = vec![0u8; 0x100];
    bytes[..4].copy_from_slice(b"3SXT");
    put_le32(&mut bytes, 0x1C, 0x20);
    put_le32(&mut bytes, 0x20, 0x100);
    put_le32(&mut bytes, 0x40, 0x50);
    let list = [ge(0xA8, 4), ge(0xB8, 0x0202), ge(0xC3, 0x10A), ge(0x0B, 0)];
    bytes[0x50..0x50 + 4 * list.len()].copy_from_slice(&list.concat());
    bytes.extend([0xE4; 4]);
    bytes.extend(0xF800u16.to_le_bytes());
    bytes.extend(0x001Fu16.to_le_bytes());
    let indices = (0..16u64).fold(0, |all, i| all | (i % 8) << (3 * i));
    bytes.extend(&indices.to_le_bytes()[..6]);
    bytes.extend([255, 3]);

    let image = txs3_to_rgba(&bytes).unwrap();
    assert_eq!((image.w, image.h), (4, 4));
    let colors = [[248, 0, 0], [0, 0, 248], [165, 0, 82], [82, 0, 165]];
    let alphas = [255, 3, 219, 183, 147, 111, 75, 39];
    let expected: Vec<u8> = (0..16).flat_map(|i| [colors[i % 4][0], colors[i % 4][1], colors[i % 4][2], alphas[i % 8]]).collect();
    assert_eq!(image.rgba, expected);
}

// ---------------------------------------------------------------------------
// Sound

/// A bank of one-block PS-ADPCM waves, filter 1 and shift 12, every nibble `nibbles[i]`,
/// with one sequence that plays all of them when `sequence` names it.
fn bank(nibbles: &[u8], sequence: Option<&str>) -> Vec<u8> {
    let mut out = vec![0u8; 0x10];
    out[..4].copy_from_slice(b"SGXD");
    let waves = out.len();
    out.extend(b"WAVE");
    out.resize(waves + 16 + 56 * nibbles.len(), 0);
    put_le32(&mut out, waves + 4, 8 + 56 * nibbles.len() as u32);
    put_le32(&mut out, waves + 12, nibbles.len() as u32);
    for i in 0..nibbles.len() {
        let entry = waves + 16 + 56 * i;
        out[entry + 8..entry + 10].copy_from_slice(&[3, 1]);
        put_le32(&mut out, entry + 12, 44100);
        put_le32(&mut out, entry + 32, 4); // samples
        put_le32(&mut out, entry + 44, 16);
        put_le32(&mut out, entry + 48, 16 * i as u32);
    }
    if let Some(name) = sequence {
        let chunk = out.len();
        let (record, body) = (chunk + 20, chunk + 32);
        let commands: Vec<u8> = (0..nibbles.len() as u8).flat_map(|i| [0, 0xD0, 1, 0x40 + i]).collect();
        let text = body + 20 + commands.len();
        out.extend(b"SEQD");
        out.resize(body + 20, 0);
        put_le32(&mut out, chunk + 12, 1);
        put_le32(&mut out, chunk + 16, record as u32);
        put_le32(&mut out, record + 8, body as u32);
        put_le32(&mut out, body + 4, text as u32);
        put_le32(&mut out, body + 16, commands.len() as u32);
        out.extend(commands);
        out.extend(name.as_bytes());
        out.push(0);
        let size = (out.len() - chunk - 8) as u32;
        put_le32(&mut out, chunk + 4, size);
    }
    let data = out.len() as u32;
    put_le32(&mut out, 8, data);
    for &nibble in nibbles {
        out.extend([0x1C, 0]);
        out.extend([nibble * 0x11; 14]);
    }
    out
}

#[test]
fn adpcm_block_decodes_with_its_filter() {
    let waves = sgd_waves(&bank(&[7], None)).unwrap();
    assert_eq!(waves, [Wave { name: "0".into(), rate: 44100, pcm: vec![7, 14, 20, 26] }]);
}

#[test]
fn a_sequence_names_its_waves_and_mixes_them() {
    let waves = sgd_waves(&bank(&[7, 0], Some("ok"))).unwrap();
    assert_eq!(waves, [Wave { name: "ok".into(), rate: 44100, pcm: vec![3, 7, 10, 13] }]);
}

#[test]
fn music_loop_points_are_counted_from_the_first_played_sample() {
    let chunk = |name: &[u8], words: &[u32]| {
        let mut out = name.to_vec();
        out.extend((4 * words.len() as u32).to_le_bytes());
        out.extend(words.iter().flat_map(|w| w.to_le_bytes()));
        out
    };
    // fact: 900 samples, the first of which is sample 100 of the file; one loop, samples 300..=999.
    let riff = [
        b"RIFF\0\0\0\0WAVE".to_vec(),
        chunk(b"fact", &[900, 100]),
        chunk(b"smpl", &[0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 300, 999, 0, 0]),
        vec![0; 4], // the disc's files end like this
    ]
    .concat();
    assert_eq!(at3_loop(&riff), Some(ArtLoop { start: 200, end: 900 }));
    assert_eq!(at3_loop(&riff[..32]), None, "no smpl chunk");
}

// ---------------------------------------------------------------------------
// Car names

/// A car name table of two cars: row 1 is template 0, row 2 changes its first byte.
fn name_tables() -> (Vec<u8>, Vec<u8>, Vec<u8>) {
    let words = |values: &[u32]| values.iter().flat_map(|v| v.to_le_bytes()).collect::<Vec<u8>>();
    let mut dbt = b"GTDB\x03\x00\x08\x00".to_vec();
    dbt.extend(words(&[2, 4, 1, 0, 2, 2])); // 2 rows of 4 bytes; (key, row offset)
    dbt.extend(words(&[0x208, 0]));
    dbt.extend((0..=255u8).flat_map(|b| [b, 8])); // every code is one byte, itself
    dbt.extend(words(&[12, 1, 0])); // one template: string 0
    dbt.extend([1, 0x00]); // row 1
    dbt.extend([3, 0x80, 0b0001, 1]); // row 2: byte 0 becomes 1

    let text = |s: &str| {
        let mut out = (s.len() as u16 + 1).to_le_bytes().to_vec();
        out.extend(s.as_bytes());
        out.resize((out.len() + 2) & !1, 0);
        out
    };
    let mut idi = b"GTID".to_vec();
    idi.extend(words(&[2, 0, 0, 0, 1, text("aa_01").len() as u32, 2]));
    idi.extend([text("aa_01"), text("bb_02")].concat());

    let mut sdb = b"GTST".to_vec();
    sdb.extend(words(&[2, 1, 0, 0, text("First car").len() as u32]));
    sdb.extend([text("First car"), text("Second car")].concat());
    (dbt, idi, sdb)
}

#[test]
fn car_names_come_by_code_and_an_unknown_code_has_none() {
    let (dbt, idi, sdb) = name_tables();
    let names = specdb::car_names(&dbt, &idi, &sdb).unwrap();
    assert_eq!(names.get("aa_01").map(String::as_str), Some("First car"));
    assert_eq!(names.get("bb_02").map(String::as_str), Some("Second car"));
    assert_eq!(names.get("zz_99"), None);
}

// ---------------------------------------------------------------------------
// The whole conversion

/// `.rt2` with an empty category and one holding one string.
fn rt2(label: &str, text: &str) -> Vec<u8> {
    let mut out = b"RT03".to_vec();
    out.resize(0x38, 0);
    put_le32(&mut out, 0x0C, 2);
    put_le32(&mut out, 0x24, 1); // entries of the second category
    put_le32(&mut out, 0x28, 0x30);
    put_le32(&mut out, 0x30, 0x38);
    put_le32(&mut out, 0x34, 0x39 + label.len() as u32);
    out.extend([label.as_bytes(), b"\0", text.as_bytes(), b"\0"].concat());
    out
}

#[test]
fn extract_art_leaves_out_what_the_disc_lacks() {
    let dir = scratch("extract");
    let (dbt, idi, sdb) = name_tables();
    let picture = txs3();
    // The show's own car pictures are placeholders; the thumbnails are used.
    let show = gpb(&[("image/gt5m/car/bb_02.png", b"-"), ("image/gt5m/car/zz_99.png", b"-"), ("image/gt5m/car/cc_03.png", b"-")]);
    let menu = gpb(&[("image/gt5m/bg/top_b.png", &picture)]);
    let facts = rt2("bb_02", "A fact.");
    let clicks = bank(&[7], Some("cursor"));
    let vol = volume(&[
        ("projects/gt5m/boot/GB/PresenRoot.gpb", &show, true),
        ("projects/gt5m/arcade/GB/GTTopRoot.gpb", &menu, true),
        ("description/gt5m/GB.rt2", &facts, true),
        ("specdb/GT_PSP_JP2817/CAR_NAME_british.dbt", &dbt, false),
        ("specdb/GT_PSP_JP2817/CAR_NAME_british.idi", &idi, false),
        ("specdb/GT_PSP_JP2817/british_StrDB.sdb", &sdb, false),
        ("sound_gt/se/gtpspsys.sgd", &clicks, false),
        ("car/thumbnail_L/bb_02.00", &picture, false),
        ("car/thumbnail_L/zz_99.00", &picture, false),
    ]);
    let disc = dir.join("disc");
    fs::create_dir_all(disc.join("PSP_GAME/USRDIR")).unwrap();
    fs::write(disc.join("PSP_GAME/USRDIR/GT.VOL"), vol).unwrap();
    let out = dir.join("art");

    let manifest = extract_art(&disc, &out, Lang::En, &Job::default()).unwrap();

    // No music, one car without a picture: the rest is there.
    assert_eq!(
        manifest.files.keys().map(String::as_str).collect::<Vec<_>>(),
        ["bg.top", "car.bb_02", "car.zz_99", "click.cursor"]
    );
    assert!(manifest.files.values().all(|file| out.join(file).is_file()));
    let car = |i: usize| (manifest.cars[i].code.as_str(), manifest.cars[i].name.as_deref(), manifest.cars[i].fact.as_deref());
    assert_eq!(car(0), ("bb_02", Some("Second car"), Some("A fact.")));
    assert_eq!(car(1), ("zz_99", None, None));
    let written: gtcore::art::ArtManifest = serde_json::from_slice(&fs::read(out.join("art.json")).unwrap()).unwrap();
    assert_eq!(written, manifest);

    let cancelled = Job::default();
    cancelled.cancel.store(true, std::sync::atomic::Ordering::Relaxed);
    let other = dir.join("cancelled");
    assert_eq!(extract_art(&disc, &other, Lang::En, &cancelled).unwrap_err().code, E_CANCELLED);
    assert!(!other.exists());
}

// ---------------------------------------------------------------------------
// The real disc, where one is extracted

#[test]
fn the_extracted_home_menu_has_its_icons() {
    let root = std::env::var_os("GT_EXTRACTED_VOL")
        .map(PathBuf::from)
        .unwrap_or_else(|| Path::new(env!("CARGO_MANIFEST_DIR")).join("../../extracted/vol"));
    let Ok(bytes) = fs::read(root.join("projects/gt5m/arcade/GB/GTTopRoot.gpb")) else {
        eprintln!("skipped: no extracted disc");
        return;
    };
    let entries = gpb_entries(&bytes).unwrap();
    assert_eq!(entries.len(), 24);
    let (_, icon) = entries.iter().find(|(name, _)| *name == "image/gt5m/icon/top_single.png").unwrap();
    let image = txs3_to_rgba(icon).unwrap();
    assert_eq!((image.w, image.h), (80, 68));
}
