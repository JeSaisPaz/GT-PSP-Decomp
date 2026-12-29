//! The disc art converters, on hand-made files (no game bytes).

use std::fs;
use std::path::{Path, PathBuf};

use gtcore::art::{
    ArtLoop, Lang, Vol, Wave, at3_loop, car_list, car_picture, extract_art, gpb_entries, picture_png, read_vol, sgd_waves,
    specdb, txs3_to_rgba, update_art,
};
use gtcore::job::{E_CANCELLED, Job};

mod common {
    pub mod vol;
}

use common::vol::{volume, volume_claiming};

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

/// A recipe may name any volume, so what a table of contents says is not believed.
#[test]
fn a_hostile_volume_is_refused_and_never_panics() {
    let dir = scratch("hostile");
    let path = dir.join("GT.VOL");
    let long: Vec<u8> = b"compress me ".repeat(100);
    let files: [(&str, &[u8], bool); 2] = [("plain.bin", b"as it is", false), ("specdb/packed.bin", &long, true)];
    fs::write(&path, volume_claiming(&files, |_| (256 << 20) + 1)).unwrap();
    let error = read_vol(&path, "specdb/packed.bin").unwrap_err();
    assert!(error.message.contains("too large"), "{error}");

    let good = volume(&files);
    // The header's fields, and the table of contents with its pages.
    for at in (0x10..0x20).chain(0x800..0x8C0) {
        for with in [0x00, 0xFF, good[at] ^ 1] {
            let mut bad = good.clone();
            bad[at] = with;
            fs::write(&path, &bad).unwrap();
            if let Ok(mut vol) = Vol::open(&path) {
                let paths: Vec<String> = vol.paths("").map(str::to_string).collect();
                paths.iter().for_each(|file| drop(vol.read(file)));
            }
        }
    }
    for len in (0..good.len()).step_by(61) {
        fs::write(&path, &good[..len]).unwrap();
        assert!(read_vol(&path, "specdb/packed.bin").is_err(), "cut to {len}");
    }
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
fn txs3_unswizzles_32_bit_colours() {
    // 6x9 shown of 8x16: a row is two blocks of 16 bytes, the ninth row is in the next blocks.
    let pixel = |x: usize, y: usize| [x as u8, y as u8, 7, 100 + x as u8];
    let mut bytes = vec![0u8; 0x100];
    bytes[..4].copy_from_slice(b"3SXT");
    put_le32(&mut bytes, 0x1C, 0x20);
    put_le32(&mut bytes, 0x20, 0x100);
    put_le32(&mut bytes, 0x40, 0x50);
    let shown = |part: f32| part.to_bits() >> 8;
    let list = [
        ge(0xA8, 8),
        ge(0xB8, 0x0403),
        ge(0x48, shown(6.0 / 8.0)),
        ge(0x49, shown(9.0 / 16.0)),
        ge(0xC2, 1),
        ge(0xC3, 0x103),
        ge(0x0B, 0),
    ];
    bytes[0x50..0x50 + 4 * list.len()].copy_from_slice(&list.concat());
    for (rows, left) in [(0..8, 0), (0..8, 4), (8..16, 0), (8..16, 4)] {
        bytes.extend(rows.flat_map(|y| (left..left + 4).flat_map(move |x| pixel(x, y))));
    }
    let image = txs3_to_rgba(&bytes).unwrap();
    assert_eq!((image.w, image.h), (6, 9));
    assert_eq!(image.rgba, (0..9).flat_map(|y| (0..6).flat_map(move |x| pixel(x, y))).collect::<Vec<_>>());
    assert!(txs3_to_rgba(&bytes[..0x200]).is_err(), "data cut short");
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

/// A tone of a bank: the key it answers, its root key and fine tuning (1/128 semitone), its volume
/// (4096 is full).
struct Tone(u8, u8, i8, u16);

/// A bank of one-block PS-ADPCM waves, filter 1 and shift 12, every nibble 7. Wave i belongs to
/// `tones[i]`; one sequence `name` holds `commands`.
fn bank(tones: &[Tone], name: &str, commands: &[u8]) -> Vec<u8> {
    let mut out = vec![0u8; 0x10];
    out[..4].copy_from_slice(b"SGXD");
    // One program: the tone count and where they start, then the tones.
    out.extend(b"RGND");
    out.resize(0x28 + 0x38 * tones.len(), 0);
    put_le32(&mut out, 0x14, 0x10 + 0x38 * tones.len() as u32);
    put_le32(&mut out, 0x1C, 1);
    put_le32(&mut out, 0x20, tones.len() as u32);
    put_le32(&mut out, 0x24, 0x28);
    for (i, &Tone(key, root, fine, volume)) in tones.iter().enumerate() {
        let record = 0x28 + 0x38 * i;
        put_le32(&mut out, record, 9);
        put_le32(&mut out, record + 8, 0x38);
        out[record + 0x18..record + 0x20].copy_from_slice(&[key, key, 0, 0, root, fine as u8, 0, 0x10]);
        out[record + 0x20..record + 0x22].copy_from_slice(&volume.to_le_bytes());
        put_le32(&mut out, record + 0x34, i as u32);
    }

    let chunk = out.len();
    let (record, body) = (chunk + 20, chunk + 32);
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

    let waves = out.len();
    out.extend(b"WAVE");
    out.resize(waves + 16 + 56 * tones.len(), 0);
    put_le32(&mut out, waves + 4, 8 + 56 * tones.len() as u32);
    put_le32(&mut out, waves + 12, tones.len() as u32);
    for i in 0..tones.len() {
        let entry = waves + 16 + 56 * i;
        out[entry + 8..entry + 10].copy_from_slice(&[3, 1]);
        put_le32(&mut out, entry + 12, 44100);
        put_le32(&mut out, entry + 32, 4); // samples
        put_le32(&mut out, entry + 44, 16);
        put_le32(&mut out, entry + 48, 16 * i as u32);
    }
    let data = out.len() as u32;
    put_le32(&mut out, 8, data);
    for _ in tones {
        out.extend([0x1C, 0]);
        out.extend([0x77; 14]);
    }
    out
}

/// Starts voice `id` of program 0 at `key`, both under 100 and written in decimal digits, at full velocity.
fn start(id: u8, key: u8) -> Vec<u8> {
    vec![0xD0, 0x01, id, 0x00, 0x01, key / 10 << 4 | key % 10, 0x02, 0x40, 0x96]
}

#[test]
fn a_sound_has_the_pitch_of_its_tone() {
    let rate = |key, root, fine| sgd_waves(&bank(&[Tone(key, root, fine, 4096)], "x", &start(1, key))).unwrap()[0].rate;
    assert_eq!(rate(60, 60, 0), 44100);
    assert_eq!(rate(34, 46, 0), 22050, "an octave under the root key");
    assert_eq!(rate(32, 38, 58), 32010, "44100 * 2^((32 - 38 + 58/128) / 12)");
    assert_eq!(rate(60, 60, -128), 41625, "a semitone down");
}

#[test]
fn a_sequence_sets_volume_and_pan_of_its_voices() {
    let commands = [
        start(1, 10),
        vec![0xC0, 0x01, 0x01, 0x00, 0x02, 0x20, 0x48], // voice 1, volume 2048
        vec![0xC0, 0x01, 0x01, 0x01, 0x01, 0x12, 0x10, 0x24], // voice 1, pan -1024: hard left
        start(2, 11),
        vec![0xC0, 0x01, 0x02, 0x01, 0x01, 0x02, 0x10, 0x24, 0xFF], // voice 2, pan 1024: hard right
    ]
    .concat();
    let sounds = sgd_waves(&bank(&[Tone(10, 10, 0, 4096), Tone(11, 11, 0, 4096)], "ok", &commands)).unwrap();
    assert_eq!(sounds, [Wave { name: "ok".into(), rate: 44100, pcm: vec![[4, 7], [7, 14], [10, 20], [13, 26]] }]);

    // In the middle a voice gives 0.7071 to each side; its tone is at half volume.
    let middle = sgd_waves(&bank(&[Tone(10, 10, 0, 2048)], "ok", &start(1, 10))).unwrap();
    assert_eq!(middle[0].pcm, [[2, 2], [5, 5], [7, 7], [9, 9]]);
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

/// `.rt2` with an empty category and one, `category`, holding one string.
fn rt2(category: &str, label: &str, text: &str) -> Vec<u8> {
    let mut out = b"RT03".to_vec();
    out.resize(0x38, 0);
    put_le32(&mut out, 0x0C, 2);
    put_le32(&mut out, 0x20, 0x3A + (label.len() + text.len()) as u32); // name of the second category
    put_le32(&mut out, 0x24, 1); // and its entries
    put_le32(&mut out, 0x28, 0x30);
    put_le32(&mut out, 0x30, 0x38);
    put_le32(&mut out, 0x34, 0x39 + label.len() as u32);
    out.extend([label.as_bytes(), b"\0", text.as_bytes(), b"\0", category.as_bytes(), b"\0"].concat());
    out
}

/// A volume in a disc folder under `dir`.
fn disc(dir: &Path, files: &[(&str, &[u8], bool)]) -> PathBuf {
    let disc = dir.join("disc");
    fs::create_dir_all(disc.join("PSP_GAME/USRDIR")).unwrap();
    fs::write(disc.join("PSP_GAME/USRDIR/GT.VOL"), volume(files)).unwrap();
    disc
}

#[test]
fn every_car_of_the_disc_is_listed_by_maker_and_name() {
    let (dbt, idi, sdb) = name_tables();
    let words = |values: &[u32]| values.iter().flat_map(|v| v.to_le_bytes()).collect::<Vec<u8>>();
    // GENERIC_CAR: both rows are the one template, 21 bytes with tuner 7 in the last.
    let mut cars = b"GTDB\x01\x00\x08\x00".to_vec();
    cars.extend(words(&[2, 21, 1, 0, 2, 0, 0x208, 0]));
    cars.extend((0..=255u8).flat_map(|b| [b, 8]));
    cars.extend(words(&[8 + 21, 1]));
    cars.extend([[0; 20].as_slice(), &[7, 1, 0, 0, 0, 0, 0, 0, 0]].concat());
    let mut tuners = b"GTID".to_vec();
    tuners.extend(words(&[1, 0, 0, 0, 7]));
    tuners.extend(b"\x05\x00hous\0");
    let picture = txs3();
    let dir = scratch("cars");
    let disc = disc(&dir, &[
        ("car/thumbnail_L/zz_99.00", &picture, false),
        ("car/thumbnail_L/bb_02.00", &picture, false),
        ("car/thumbnail_L/bb_02.01", &picture, false),
        ("car/thumbnail_L/aa_01.00", &picture, false),
        ("projects/gt5m/arcade/GB/rtext.rt2", &rt2("TunerName", "hous", "The House "), true),
        ("specdb/GT_PSP_JP2817/CAR_NAME_british.dbt", &dbt, false),
        ("specdb/GT_PSP_JP2817/CAR_NAME_british.idi", &idi, false),
        ("specdb/GT_PSP_JP2817/GENERIC_CAR.dbt", &cars, false),
        ("specdb/GT_PSP_JP2817/GENERIC_CAR.idi", &idi, false),
        ("specdb/GT_PSP_JP2817/TUNER.idi", &tuners, false),
        ("specdb/GT_PSP_JP2817/british_StrDB.sdb", &sdb, false),
    ]);
    let mut vol = Vol::open(&disc.join("PSP_GAME/USRDIR/GT.VOL")).unwrap();
    let listed: Vec<_> = car_list(&mut vol, Lang::Zh).unwrap().into_iter().map(|c| (c.code, c.name, c.maker)).collect();
    let car = |code: &str, name: &str, maker: &str| (code.to_string(), name.to_string(), maker.to_string());
    // A car the tables do not know goes by its code.
    assert_eq!(listed, [car("zz_99", "zz_99", ""), car("aa_01", "First car", "The House"), car("bb_02", "Second car", "The House")]);
    assert!(picture_png(&vol.read(&car_picture("bb_02")).unwrap()).unwrap().starts_with(b"\x89PNG"));
}

#[test]
fn art_of_an_older_release_gets_the_sounds_of_this_one() {
    let dir = scratch("update");
    let clicks = bank(&[Tone(34, 46, 0, 4096)], "ok", &start(1, 34));
    let disc = disc(&dir, &[("sound_gt/se/gtpspsys.sgd", &clicks, false)]);
    let art = dir.join("art");
    assert!(!update_art(&disc, &art).unwrap(), "no art yet");
    fs::create_dir_all(&art).unwrap();
    // As 0.1.0 left it, without a version.
    let old = r#"{"schema":"gt.art.v1","files":{"car.portrait":"car.portrait.png","click.ok":"click.ok.wav","music.home":"music.home.wav"},
        "cars":[{"code":"a","name":"A","fact":null}],"music_loop":{"start":1,"end":2}}"#;
    fs::write(art.join("art.json"), old).unwrap();
    fs::write(art.join("click.ok.wav"), "old").unwrap();

    assert!(update_art(&disc, &art).unwrap());
    let wav = fs::read(art.join("click.ok.wav")).unwrap();
    assert_eq!(wav[24..28], 22050u32.to_le_bytes());
    let now: gtcore::art::ArtManifest = serde_json::from_slice(&fs::read(art.join("art.json")).unwrap()).unwrap();
    assert_eq!((now.files.len(), now.cars.len(), now.music_loop), (3, 1, Some(ArtLoop { start: 1, end: 2 })));
    assert!(!update_art(&disc, &art).unwrap(), "once");
}

#[test]
fn extract_art_leaves_out_what_the_disc_lacks() {
    let dir = scratch("extract");
    let (dbt, idi, sdb) = name_tables();
    let picture = txs3();
    // The show's own car pictures are placeholders; the thumbnails are used.
    let show = gpb(&[("image/gt5m/car/bb_02.png", b"-"), ("image/gt5m/car/zz_99.png", b"-"), ("image/gt5m/car/cc_03.png", b"-")]);
    let menu = gpb(&[("image/gt5m/bg/top_b.png", &picture)]);
    let facts = rt2("CarDescription", "bb_02", "A fact.");
    let clicks = bank(&[Tone(10, 10, 0, 4096)], "cursor", &start(1, 10));
    let disc = disc(&dir, &[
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
