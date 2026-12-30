//! Never uploaded: what is of a game disc, or converted from one, is refused by the scan (which the Workshop's server
//! runs) as a file, inside a compressed entry of a package and built into a converter, and by packing.

use std::fs::{self, File};
use std::io::Write;
use std::path::PathBuf;

use gtcore::scan::{E_SCAN_DISC, ScanReport, scan_mod_dir, scan_package};
use gtcore::{disc_content, stamp};

fn scratch(name: &str) -> PathBuf {
    let dir = PathBuf::from(env!("CARGO_TARGET_TMPDIR")).join(format!("disc-content-{name}"));
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(&dir).unwrap();
    dir
}

const MANIFEST: &str =
    "id = \"disc-mod\"\nname = \"D\"\nversion = \"1.0.0\"\nauthor = \"a\"\ngame = \"UCES01245@2.00\"\napi = \"^1.8\"\n";

/// A file as it lies on a disc: its magic and the first fields of its header.
fn on_disc(magic: &[u8]) -> Vec<u8> {
    let mut d = vec![0u8; 0x100];
    d[..4].copy_from_slice(magic);
    let put_u16 = |d: &mut [u8], at: usize, v: u16| d[at..at + 2].copy_from_slice(&v.to_le_bytes());
    let put_u32 = |d: &mut [u8], at: usize, v: u32| d[at..at + 4].copy_from_slice(&v.to_le_bytes());
    match magic {
        b"GTM1" => {
            put_u16(&mut d, 0x10, 1);
            put_u16(&mut d, 0x12, 1);
            put_u32(&mut d, 0x20, 0x40);
        }
        b"MDLS" => {
            put_u32(&mut d, 0x10, 0x70);
            put_u16(&mut d, 0x16, 1);
            put_u32(&mut d, 0x38, 0x40);
        }
        b"Tex1" => {
            put_u32(&mut d, 0x0C, 0x40);
            put_u16(&mut d, 0x14, 1);
            put_u32(&mut d, 0x18, 0x28);
        }
        b"GTRW" => {
            put_u32(&mut d, 0x10, 9);
            put_u32(&mut d, 0x18, 100.0f32.to_bits());
            put_u32(&mut d, 0x30, 1);
        }
        b"GTRC" => {
            put_u32(&mut d, 0x18, 100.0f32.to_bits());
            put_u32(&mut d, 0x1C, 100.0f32.to_bits());
            put_u32(&mut d, 0x24, 1);
            put_u32(&mut d, 0x28, 0x40);
        }
        b"REP4" => {
            put_u32(&mut d, 0x0C, 0x80);
            put_u32(&mut d, 0x14, 100.0f32.to_bits());
            put_u32(&mut d, 0x18, 100.0f32.to_bits());
            put_u32(&mut d, 0x20, 1);
            put_u32(&mut d, 0x24, 0x40);
        }
        b"ENGN" => {
            put_u32(&mut d, 0x08, 0x60);
            put_u32(&mut d, 0x10, 0x100);
            put_u32(&mut d, 0x14, 0x60);
            put_u16(&mut d, 0x18, 3);
            put_u32(&mut d, 0x1C, 0x30);
        }
        _ => {}
    }
    d
}

/// A format's name in a table of a compiled module, followed by zeros, is no file of the disc.
#[test]
fn a_format_names_table_in_a_module_is_not_refused() {
    for table in [
        b"Tex1\0\0\0\0".as_slice(),
        b"(*b\"Tex1\", Kind::Model)\0\0\0\0".as_slice(),
        b"GTRW\0\0\0\0GTM1\0\0\0\0Tex1\0\0\0\0MDLS\0\0\0\0REP4\0\0\0\0GTRC\0\0\0\0ENGN\0\0\0\0".as_slice(),
    ] {
        let module = module(table);
        assert_eq!(
            disc_content::found("c.wasm", &module),
            None,
            "{:?}",
            String::from_utf8_lossy(table)
        );
        let dir = folder("names", &[("convert.wasm", &module)]);
        assert_eq!(disc_violations(&scan_mod_dir(&dir).unwrap()), 0);
    }
}

/// Every format that must not travel, with a name it may have.
fn forbidden() -> Vec<(&'static str, Vec<u8>)> {
    let mut iso = vec![0; 0x8800];
    iso[0x8000..0x8007].copy_from_slice(b"\x01CD001\x01");
    let mut track = [0u8; 64];
    track[..8].copy_from_slice(b"gttrack\0");
    track[24] = 1;
    let mut gzip = flate2::write::GzEncoder::new(Vec::new(), flate2::Compression::default());
    gzip.write_all(&on_disc(b"GTRW")).unwrap();
    let png =
        fs::read(PathBuf::from(env!("CARGO_MANIFEST_DIR")).join("../../mods/samples/trophy-room/pictures/trophy.png"))
            .unwrap();
    let sound =
        b"RIFF\x24\0\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x40\x1f\0\0\x40\x1f\0\0\x01\0\x08\0data\0\0\0\0".to_vec();
    let sound = stamp::wav(&sound).unwrap();
    let mut files = vec![
        ("image.bin", iso),
        ("image.cso", [b"CISO\x18\0\0\0".as_slice(), &[0; 24]].concat()),
        ("image.chd", b"MComprHD\0\0\0\x7c\0\0\0\x05".to_vec()),
        ("raw.bin", [[0u8].as_slice(), &[255; 10], &[0, 0, 2, 0, 2]].concat()),
        ("gt.vol.bin", b"\xAD\x90\xB9\xAC\x02\0\x02\0\xbf\xaa\x01\0".to_vec()),
        ("psp.vol", b"\xF3\x19\xD3\x71\0\0\0\0".to_vec()),
        ("course.gz", gzip.finish().unwrap()),
        ("skin.png", stamp::png(&png).unwrap()),
        ("horn.wav", sound),
        ("converted.bin", track.to_vec()),
    ];
    for (name, magic) in [
        ("a.gtm", b"GTM1"),
        ("a.mdl", b"MDLS"),
        ("a.tex", b"Tex1"),
        ("a.gtrw", b"GTRW"),
        ("a.gtrc", b"GTRC"),
        ("a.rep", b"REP4"),
        ("a.ads", b"SShd"),
        ("a.eng", b"ENGN"),
    ] {
        let bytes = if magic == b"SShd" {
            b"SShd\x18\0\0\0\x10\0\0\0".to_vec()
        } else {
            on_disc(magic)
        };
        files.push((name, bytes));
    }
    files
}

fn disc_violations(report: &ScanReport) -> usize {
    report.violations.iter().filter(|v| v.code == E_SCAN_DISC).count()
}

fn folder(name: &str, files: &[(&str, &[u8])]) -> PathBuf {
    let dir = scratch(name);
    fs::write(dir.join("mod.toml"), MANIFEST).unwrap();
    for (rel, bytes) in files {
        let path = dir.join(rel);
        fs::create_dir_all(path.parent().unwrap()).unwrap();
        fs::write(path, bytes).unwrap();
    }
    dir
}

/// A package with one asset, a zstd frame as `pack` writes them, made by hand since `pack` refuses these.
fn package(name: &str, rel: &str, bytes: &[u8]) -> PathBuf {
    let path = scratch(name).join("p.gtmod");
    let mut zip = zip::ZipWriter::new(File::create(&path).unwrap());
    let stored = zip::write::SimpleFileOptions::default().compression_method(zip::CompressionMethod::Stored);
    zip.start_file("mod.toml", stored).unwrap();
    zip.write_all(MANIFEST.as_bytes()).unwrap();
    zip.start_file(format!("{rel}.zst"), stored).unwrap();
    zip.write_all(&zstd::encode_all(bytes, 3).unwrap()).unwrap();
    zip.finish().unwrap();
    path
}

/// A converter's module with `data` among its constants.
fn module(data: &[u8]) -> Vec<u8> {
    [
        b"\0asm\x01\0\0\0\x0b\x7f some code, some constants".as_slice(),
        data,
        b" and the rest",
    ]
    .concat()
}

#[test]
fn every_format_of_a_disc_is_refused_as_a_file_in_a_package_and_in_a_converter() {
    for (name, bytes) in forbidden() {
        let rel = format!("assets/{name}");
        let report = scan_mod_dir(&folder("file", &[(&rel, &bytes)])).unwrap();
        assert_eq!(disc_violations(&report), 1, "{name}: {:?}", report.violations);
        let report = scan_package(&package("entry", &rel, &bytes)).unwrap();
        assert_eq!(disc_violations(&report), 1, "{name} packed: {:?}", report.violations);
    }
    // Built into a converter; a gzipped or marked file there is beyond what a search finds.
    for (name, bytes) in forbidden() {
        if ["raw.bin", "course.gz", "skin.png", "horn.wav", "converted.bin"].contains(&name) {
            continue;
        }
        let bytes = if name == "image.bin" {
            bytes[0x8000..0x8010].to_vec()
        } else {
            bytes
        };
        let report = scan_mod_dir(&folder("wasm", &[("convert.wasm", &module(&bytes))])).unwrap();
        assert_eq!(
            disc_violations(&report),
            1,
            "{name} in a module: {:?}",
            report.violations
        );
    }
}

/// A track file is read in pieces, apart from other files.
#[test]
fn a_track_converted_from_a_disc_is_refused_where_tracks_lie() {
    let track =
        fs::read(PathBuf::from(env!("CARGO_MANIFEST_DIR")).join("../../runtime/mod/tests/data/ring.gttrack")).unwrap();
    let mut marked = track.clone();
    marked[24] = 1;
    for (bytes, refused) in [(&track, 0), (&marked, 1)] {
        let report = scan_mod_dir(&folder("track", &[("tracks/ring.gttrack", bytes)])).unwrap();
        assert_eq!(disc_violations(&report), refused, "{:?}", report.violations);
        let report = scan_package(&package("track-entry", "tracks/ring.gttrack", bytes)).unwrap();
        assert_eq!(disc_violations(&report), refused, "{:?}", report.violations);
    }
    let dir = folder(
        "track-pack",
        &[("tracks/ring.gttrack", &marked), ("build/adc/keep.txt", b"")],
    );
    assert_eq!(
        gtcore::package::pack_dir(&dir, &dir.join("../t.gtmod"))
            .unwrap_err()
            .code,
        E_SCAN_DISC
    );
}

#[test]
fn what_an_author_makes_is_not_taken_for_a_disc() {
    // A converter names the formats it looks for; a sound and a text of the author's own.
    let converter = module(b"GTRW GTM1 Tex1 RNW4 ENGN SShd CISO MComprH CD001 no course here");
    let sound = b"RIFF\x24\0\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x40\x1f\0\0\x40\x1f\0\0\x01\0\x08\0data\0\0\0\0";
    let dir = folder(
        "good",
        &[
            ("convert.wasm", &converter),
            ("sounds/horn.wav", sound),
            ("notes.txt", b"ENGN and Tex1 are formats"),
        ],
    );
    let report = scan_mod_dir(&dir).unwrap();
    assert_eq!(disc_violations(&report), 0, "{:?}", report.violations);
    assert_eq!(disc_content::found("a.bin", &[0x1f, 0x8b, 8, 0, 1, 2]), None);
}

#[test]
fn packing_refuses_what_is_converted_from_a_disc() {
    for (name, bytes) in forbidden() {
        let dir = folder(
            "pack",
            &[(&format!("assets/{name}"), &bytes), ("build/adc/keep.txt", b"")],
        );
        let refused = gtcore::package::pack_dir(&dir, &dir.join("../p.gtmod")).unwrap_err();
        assert_eq!(refused.code, E_SCAN_DISC, "{name}: {refused}");
    }
}

/// Packing looks only at a file's start: the mark of a long sound must be there.
#[test]
fn packing_refuses_a_long_converted_sound() {
    let mut sound = b"RIFF\0\0\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x40\x1f\0\0\x40\x1f\0\0\x01\0\x08\0data".to_vec();
    let samples = 80_000u32;
    sound.extend(samples.to_le_bytes());
    sound.resize(sound.len() + samples as usize, 0x80);
    let size = sound.len() as u32 - 8;
    sound[4..8].copy_from_slice(&size.to_le_bytes());
    let dir = folder("long", &[("sounds/horn.wav", &stamp::wav(&sound).unwrap()), ("build/adc/keep.txt", b"")]);
    assert_eq!(gtcore::package::pack_dir(&dir, &dir.join("../l.gtmod")).unwrap_err().code, E_SCAN_DISC);
}

#[test]
fn a_mod_with_a_disc_carries_its_converter() {
    let disc = format!(
        "{MANIFEST}[disc]\ngame = \"gtx\"\nname = \"GTX\"\nconverter = \"convert.wasm\"\nmakes = [\"tracks\"]\nspace = 1\n\
         [[disc.versions]]\nlabel = \"EU\"\nboot = \"SCES_502.94\"\npart = \"{}\"\n",
        "0".repeat(64)
    );
    let dir = folder("converter", &[]);
    fs::write(dir.join("mod.toml"), disc).unwrap();
    let said = |report: ScanReport| {
        report
            .violations
            .iter()
            .map(|v| v.message.clone())
            .collect::<Vec<_>>()
            .join("\n")
    };
    assert!(said(scan_mod_dir(&dir).unwrap()).contains("no converter convert.wasm"));
    fs::write(dir.join("convert.wasm"), module(b"x")).unwrap();
    let report = scan_mod_dir(&dir).unwrap();
    assert!(report.ok, "{:?}", report.violations);
    File::options()
        .write(true)
        .open(dir.join("convert.wasm"))
        .unwrap()
        .set_len((16 << 20) + 1)
        .unwrap();
    assert!(said(scan_mod_dir(&dir).unwrap()).contains("16 MiB"));
}
