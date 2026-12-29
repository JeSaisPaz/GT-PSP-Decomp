use std::fs;
use std::io::{Cursor, Write};
use std::path::{Path, PathBuf};

use gtcore::archive::Limits;
use gtcore::package::{
    ASSET_SUFFIX, pack_dir, pack_dir_with_limits, unpack_file, unpack_file_with_limits,
    verify_package,
};
use gtcore::CoreError;
use zip::write::SimpleFileOptions;
use zip::{CompressionMethod, ZipWriter};

fn temp_dir(tag: &str) -> PathBuf {
    let n = std::time::SystemTime::now()
        .duration_since(std::time::UNIX_EPOCH)
        .unwrap()
        .as_nanos();
    let dir = std::env::temp_dir().join(format!("gtcore-package-{tag}-{}-{n}", std::process::id()));
    fs::create_dir_all(&dir).unwrap();
    dir
}

fn write_file(path: &Path, data: &[u8]) {
    if let Some(parent) = path.parent() {
        fs::create_dir_all(parent).unwrap();
    }
    fs::write(path, data).unwrap();
}

fn make_mod(root: &Path) {
    write_file(
        &root.join("mod.toml"),
        br#"id = "pkg-test"
name = "Package Test"
version = "1.0.0"
author = "tests"
game = "UCES01245@2.00"
api = "^1"
"#,
    );
    write_file(&root.join("scripts/main.ts"), b"export function main(): void {}\n");
    write_file(&root.join("build/adc/scripts/main.adc"), b"synthetic-adc-bytes");
    write_file(
        &root.join("build/patches/patches.json"),
        br#"{"format":"gt.patches.v1","mod":"pkg-test","patches":[]}"#,
    );
    write_file(&root.join("patches/source.json"), br#"{"format":"gt.patch.v1"}"#);
    let asset: Vec<u8> = (0..4096u32).map(|i| (i % 251) as u8).collect();
    write_file(&root.join("assets/tex.bin"), &asset);
    write_file(&root.join("README.txt"), b"asset text that should be zstd compressed");
}

fn collect_tree(root: &Path) -> Vec<(String, Vec<u8>)> {
    fn rec(base: &Path, dir: &Path, out: &mut Vec<(String, Vec<u8>)>) {
        let mut entries: Vec<_> = fs::read_dir(dir).unwrap().map(|e| e.unwrap()).collect();
        entries.sort_by_key(|e| e.file_name());
        for e in entries {
            let p = e.path();
            if p.is_dir() {
                rec(base, &p, out);
            } else {
                let rel = p.strip_prefix(base).unwrap().to_string_lossy().replace('\\', "/");
                out.push((rel, fs::read(&p).unwrap()));
            }
        }
    }
    let mut out = Vec::new();
    rec(root, root, &mut out);
    out.sort();
    out
}

fn make_zip(path: &Path, entries: &[(&str, &[u8], Option<u32>)]) {
    let mut w = ZipWriter::new(Cursor::new(Vec::new()));
    for (name, data, mode) in entries {
        let mut opts = SimpleFileOptions::default()
            .compression_method(CompressionMethod::Stored)
            .last_modified_time(zip::DateTime::from_date_and_time(1980, 1, 1, 0, 0, 0).unwrap());
        if let Some(mode) = mode {
            opts = opts
                .system(zip::System::Unix)
                .external_attributes(mode << 16);
        }
        w.start_file(*name, opts).unwrap();
        w.write_all(data).unwrap();
    }
    let bytes = w.finish().unwrap().into_inner();
    fs::write(path, bytes).unwrap();
}

fn assert_err_code<T: std::fmt::Debug>(res: Result<T, CoreError>, code: &str) {
    let err = res.expect_err("expected error");
    assert_eq!(err.code, code, "error: {err}");
}

#[test]
fn the_pictures_of_a_workshop_page_stay_out_of_the_package() {
    // A folder `page` is the mod's own unless `page.toml` stands beside it.
    for (folder, page_file, kept) in [("page", None, true), ("page", Some("page.toml"), false), ("Page", Some("Page.toml"), false)] {
        let base = temp_dir(&format!("page-{folder}-{}", page_file.is_some()));
        let src = base.join("dev");
        make_mod(&src);
        write_file(&src.join(folder).join("logo.png"), b"picture");
        if let Some(name) = page_file {
            write_file(&src.join(name), b"bio = \"hello\"\n");
        }
        let package = base.join("out.gtmod");
        pack_dir(&src, &package).unwrap();
        let installed = base.join("installed");
        unpack_file(&package, &installed).unwrap();
        assert_eq!(installed.join(folder).join("logo.png").is_file(), kept, "{folder} beside {page_file:?}");
        assert!(!installed.join(page_file.unwrap_or("page.toml")).exists());
    }
}

#[test]
fn pack_unpack_roundtrip_and_deterministic_hash() {
    let base = temp_dir("roundtrip");
    let src = base.join("dev");
    make_mod(&src);
    let pkg1 = base.join("out1.gtmod");
    let pkg2 = base.join("out2.gtmod");
    let info1 = pack_dir(&src, &pkg1).unwrap();
    let info2 = pack_dir(&src, &pkg2).unwrap();
    assert_eq!(info1.hash, info2.hash, "same input must produce identical package hash");
    assert_eq!(fs::read(&pkg1).unwrap(), fs::read(&pkg2).unwrap());
    assert_eq!(info1.entries, info2.entries);
    assert_eq!(verify_package(&pkg1).unwrap(), info1.entries);

    let installed = base.join("installed");
    let unpack = unpack_file(&pkg1, &installed).unwrap();
    assert_eq!(unpack.entries, info1.entries);
    let tree = collect_tree(&installed);
    let names: Vec<&str> = tree.iter().map(|(n, _)| n.as_str()).collect();
    assert!(names.contains(&"mod.toml"));
    assert!(names.contains(&"scripts/main.ts"));
    assert!(names.contains(&"build/adc/scripts/main.adc"));
    assert!(names.contains(&"build/patches/patches.json"));
    assert!(names.contains(&"patches/source.json"));
    assert!(names.contains(&"assets/tex.bin"));
    assert!(names.contains(&"README.txt"));
    assert!(!names.iter().any(|n| n.ends_with(ASSET_SUFFIX)));
    // Packing adds the one file: the list of what the mod changes, from the files and not the manifest.
    let mut expected = collect_tree(&src);
    expected.push(("areas.json".to_string(), b"{\"areas\":[\"tables\"],\"schema\":\"gt.areas.v1\"}\n".to_vec()));
    expected.sort();
    assert_eq!(expected, tree, "installed folder must equal dev folder");

    // Repacking the installed folder yields the same deterministic bytes/hash.
    let pkg3 = base.join("out3.gtmod");
    let info3 = pack_dir(&installed, &pkg3).unwrap();
    assert_eq!(info1.hash, info3.hash);
    assert_eq!(fs::read(&pkg1).unwrap(), fs::read(&pkg3).unwrap());
    let _ = fs::remove_dir_all(&base);
}

#[test]
fn unpack_rejects_existing_target_and_bad_layout() {
    let base = temp_dir("layout");
    let src = base.join("dev");
    make_mod(&src);
    let pkg = base.join("m.gtmod");
    pack_dir(&src, &pkg).unwrap();
    let target = base.join("target");
    fs::create_dir_all(&target).unwrap();
    write_file(&target.join("keep"), b"x");
    assert_err_code(unpack_file(&pkg, &target), gtcore::E_PACKAGE_TARGET);

    // Missing mod.toml inside a valid ZIP.
    let bad = base.join("bad.gtmod");
    make_zip(&bad, &[("scripts/main.ts", b"x", None)]);
    let dest = base.join("dest");
    assert_err_code(unpack_file(&bad, &dest), gtcore::E_PACKAGE_MANIFEST);
    assert!(!dest.exists());
    let _ = fs::remove_dir_all(&base);
}

#[test]
fn malicious_zip_names_are_rejected_before_extraction() {
    let base = temp_dir("names");
    let cases: &[(&str, &[u8], &str, &str)] = &[
        ("../evil.txt", b"x", "traversal", gtcore::E_PACKAGE_PATH),
        ("a/../../evil.txt", b"x", "deep traversal", gtcore::E_PACKAGE_PATH),
        ("/abs.txt", b"x", "absolute", gtcore::E_PACKAGE_PATH),
        ("C:/win.txt", b"x", "drive letter", gtcore::E_PACKAGE_PATH),
        ("dir\\file.txt", b"x", "backslash", gtcore::E_PACKAGE_PATH),
        ("CON", b"x", "windows CON", gtcore::E_PACKAGE_PATH),
        ("aux.txt", b"x", "windows AUX", gtcore::E_PACKAGE_PATH),
        ("dir/NUL.txt", b"x", "windows NUL", gtcore::E_PACKAGE_PATH),
        ("com1.txt", b"x", "windows COM1", gtcore::E_PACKAGE_PATH),
        ("lpt9", b"x", "windows LPT9", gtcore::E_PACKAGE_PATH),
        ("trailing.", b"x", "trailing dot", gtcore::E_PACKAGE_PATH),
    ];
    for (name, data, label, code) in cases {
        let pkg = base.join(format!("bad-{label}.gtmod"));
        make_zip(&pkg, &[(name, data, None)]);
        let dest = base.join(format!("out-{label}"));
        assert_err_code(unpack_file(&pkg, &dest), code);
        assert!(!dest.exists(), "malicious archive {label} must not create destination");
    }
    let _ = fs::remove_dir_all(&base);
}

#[test]
fn malicious_symlink_and_duplicates_are_rejected() {
    let base = temp_dir("symlink");
    let symlink_pkg = base.join("symlink.gtmod");
    make_zip(
        &symlink_pkg,
        &[
            ("mod.toml", b"x", None),
            ("scripts/link.ts", b"target", Some(0o120777)),
        ],
    );
    let dest = base.join("symlink-out");
    assert_err_code(unpack_file(&symlink_pkg, &dest), gtcore::E_PACKAGE_SYMLINK);
    assert!(!dest.exists());

    // Case-insensitive duplicate names are rejected even though ZIP itself allows them.
    let dup_pkg = base.join("dup.gtmod");
    make_zip(&dup_pkg, &[("mod.toml", b"x", None), ("Assets/A.bin.zst", b"x", None), ("assets/a.bin.zst", b"y", None)]);
    let dest2 = base.join("dup-out");
    assert_err_code(unpack_file(&dup_pkg, &dest2), gtcore::E_PACKAGE_DUPLICATE);
    assert!(!dest2.exists());

    // Exact duplicate central-directory names: craft by concatenating a stored
    // entry then patching a second copy's name? Simpler: two identical raw entries
    // are built from an archive with one entry duplicated in the central directory.
    let exact_pkg = base.join("exact-dup.gtmod");
    let bytes = build_exact_duplicate_zip();
    fs::write(&exact_pkg, bytes).unwrap();
    let dest3 = base.join("exact-dup-out");
    assert_err_code(unpack_file(&exact_pkg, &dest3), gtcore::E_PACKAGE_DUPLICATE);
    assert!(!dest3.exists());
    let _ = fs::remove_dir_all(&base);
}

/// Build a minimal stored ZIP with two entries having the same name "mod.toml".
fn build_exact_duplicate_zip() -> Vec<u8> {
    fn crc32(data: &[u8]) -> u32 {
        let mut crc = 0xffff_ffffu32;
        for &b in data {
            crc ^= b as u32;
            for _ in 0..8 {
                crc = if crc & 1 != 0 { (crc >> 1) ^ 0xedb8_8320 } else { crc >> 1 };
            }
        }
        !crc
    }
    let data = b"x";
    let name = b"mod.toml";
    let crc = crc32(data);
    let mut out = Vec::new();
    let mut offsets = Vec::new();
    for _ in 0..2 {
        offsets.push(out.len() as u32);
        out.extend_from_slice(&0x04034b50u32.to_le_bytes());
        out.extend_from_slice(&20u16.to_le_bytes()); // version needed
        out.extend_from_slice(&0u16.to_le_bytes()); // flags
        out.extend_from_slice(&0u16.to_le_bytes()); // stored
        out.extend_from_slice(&0u16.to_le_bytes()); // time
        out.extend_from_slice(&0u16.to_le_bytes()); // date
        out.extend_from_slice(&crc.to_le_bytes());
        out.extend_from_slice(&(data.len() as u32).to_le_bytes());
        out.extend_from_slice(&(data.len() as u32).to_le_bytes());
        out.extend_from_slice(&(name.len() as u16).to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(name);
        out.extend_from_slice(data);
    }
    let cd_start = out.len() as u32;
    for off in offsets {
        out.extend_from_slice(&0x02014b50u32.to_le_bytes());
        out.extend_from_slice(&20u16.to_le_bytes()); // version made by
        out.extend_from_slice(&20u16.to_le_bytes()); // version needed
        out.extend_from_slice(&0u16.to_le_bytes()); // flags
        out.extend_from_slice(&0u16.to_le_bytes()); // stored
        out.extend_from_slice(&0u16.to_le_bytes()); // time
        out.extend_from_slice(&0u16.to_le_bytes()); // date
        out.extend_from_slice(&crc.to_le_bytes());
        out.extend_from_slice(&(data.len() as u32).to_le_bytes());
        out.extend_from_slice(&(data.len() as u32).to_le_bytes());
        out.extend_from_slice(&(name.len() as u16).to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes()); // extra
        out.extend_from_slice(&0u16.to_le_bytes()); // comment
        out.extend_from_slice(&0u16.to_le_bytes()); // disk
        out.extend_from_slice(&0u16.to_le_bytes()); // internal attrs
        out.extend_from_slice(&0u32.to_le_bytes()); // external attrs
        out.extend_from_slice(&off.to_le_bytes());
        out.extend_from_slice(name);
    }
    let cd_size = out.len() as u32 - cd_start;
    out.extend_from_slice(&0x06054b50u32.to_le_bytes());
    out.extend_from_slice(&0u16.to_le_bytes()); // disk
    out.extend_from_slice(&0u16.to_le_bytes()); // cd disk
    out.extend_from_slice(&2u16.to_le_bytes());
    out.extend_from_slice(&2u16.to_le_bytes());
    out.extend_from_slice(&cd_size.to_le_bytes());
    out.extend_from_slice(&cd_start.to_le_bytes());
    out.extend_from_slice(&0u16.to_le_bytes());
    out
}

#[test]
fn zip_bomb_size_ratio_and_entry_limits_are_rejected() {
    let base = temp_dir("limits");
    // Highly compressible 5 MiB entry triggers the ratio/bomb check.
    let bomb = base.join("bomb.gtmod");
    let mut w = ZipWriter::new(Cursor::new(Vec::new()));
    let opts = SimpleFileOptions::default()
        .compression_method(CompressionMethod::Deflated)
        .compression_level(Some(9));
    w.start_file("mod.toml", opts).unwrap();
    let zeros = vec![0u8; 5 * 1024 * 1024];
    w.write_all(&zeros).unwrap();
    let bytes = w.finish().unwrap().into_inner();
    fs::write(&bomb, bytes).unwrap();
    let dest = base.join("bomb-out");
    assert_err_code(unpack_file(&bomb, &dest), gtcore::E_PACKAGE_LIMIT);
    assert!(!dest.exists());

    // Custom small entry limit rejects an oversized plain entry.
    let big = base.join("big.gtmod");
    make_zip(&big, &[("mod.toml", &vec![b'a'; 256], None)]);
    let mut lim = Limits::default();
    lim.max_entry_size = 128;
    let dest2 = base.join("big-out");
    assert_err_code(unpack_file_with_limits(&big, &dest2, &lim), gtcore::E_PACKAGE_SIZE);

    // Entry count limit.
    let many = base.join("many.gtmod");
    make_zip(&many, &[("mod.toml", b"x", None), ("scripts/a.ts", b"x", None), ("scripts/b.ts", b"x", None)]);
    let mut lim2 = Limits::default();
    lim2.max_entries = 2;
    let dest3 = base.join("many-out");
    assert_err_code(unpack_file_with_limits(&many, &dest3, &lim2), gtcore::E_PACKAGE_LIMIT);

    // zstd bomb: compressed frame is tiny, decompressed output exceeds limit.
    let zstd_bomb = base.join("zstd-bomb.gtmod");
    let compressed = zstd::stream::encode_all(Cursor::new(vec![0u8; 1024 * 1024]), 3).unwrap();
    assert!(compressed.len() < 1024);
    make_zip(&zstd_bomb, &[("assets/big.bin.zst", &compressed, None)]);
    let mut lim3 = Limits::default();
    lim3.max_entry_size = 4096;
    let dest4 = base.join("zstd-bomb-out");
    assert_err_code(unpack_file_with_limits(&zstd_bomb, &dest4, &lim3), gtcore::E_PACKAGE_SIZE);

    // Malformed zstd asset frame is rejected cleanly.
    let bad_zstd = base.join("bad-zstd.gtmod");
    make_zip(&bad_zstd, &[("mod.toml", b"x", None), ("assets/bad.bin.zst", b"not a zstd frame", None)]);
    let dest_z = base.join("bad-zstd-out");
    assert_err_code(unpack_file(&bad_zstd, &dest_z), gtcore::E_PACKAGE_ZSTD);
    assert!(!dest_z.exists());

    // Corrupt/truncated archive.
    let trunc = base.join("trunc.gtmod");
    let good = base.join("good.gtmod");
    let src = base.join("dev");
    make_mod(&src);
    pack_dir(&src, &good).unwrap();
    let mut good_bytes = fs::read(&good).unwrap();
    good_bytes.truncate(good_bytes.len() / 2);
    fs::write(&trunc, good_bytes).unwrap();
    let dest5 = base.join("trunc-out");
    assert_err_code(unpack_file(&trunc, &dest5), gtcore::E_PACKAGE_ZIP);
    let _ = fs::remove_dir_all(&base);
}

#[test]
fn names_that_are_one_file_on_windows_are_duplicates_whatever_the_letter() {
    let base = temp_dir("unicode-case");
    let pkg = base.join("m.gtmod");
    make_zip(&pkg, &[("mod.toml", b"x", None), ("assets/\u{c9}.bin.zst", b"x", None), ("assets/\u{e9}.bin.zst", b"y", None)]);
    assert_err_code(unpack_file(&pkg, &base.join("out")), gtcore::E_PACKAGE_DUPLICATE);
    let _ = fs::remove_dir_all(&base);
}

#[test]
fn a_mod_is_packed_only_with_every_script_built_from_its_present_text() {
    let base = temp_dir("built");
    let src = base.join("dev");
    make_mod(&src);
    let pkg = base.join("m.gtmod");
    write_file(&src.join("scripts/second.ts"), b"export function main(): void {}\n");
    let error = pack_dir(&src, &pkg).unwrap_err();
    assert!(error.code == gtcore::E_PACKAGE_LAYOUT && error.message.contains("scripts/second.ts"), "{error}");
    write_file(&src.join("build/adc/scripts/second.adc"), b"synthetic-adc-bytes");
    // An older gtmod noted nothing: there is nothing to compare with.
    pack_dir(&src, &pkg).unwrap();
    gtcore::package::note_built_from(&src, &gtcore::Manifest::load(&src).unwrap()).unwrap();
    pack_dir(&src, &pkg).unwrap();
    write_file(&src.join("scripts/second.ts"), b"export function main(): void { return; }\n");
    let error = pack_dir(&src, &pkg).unwrap_err();
    assert!(error.message.contains("scripts/second.ts") && error.message.contains("gtmod build"), "{error}");
    let _ = fs::remove_dir_all(&base);
}

#[test]
fn a_version_no_launcher_takes_and_a_name_with_hidden_letters_are_not_packed() {
    let base = temp_dir("publishable");
    let src = base.join("dev");
    make_mod(&src);
    let toml = fs::read_to_string(src.join("mod.toml")).unwrap();
    for (from, to) in [
        ("1.0.0", "1.1.0-RC1"),
        ("1.0.0", "1.0.0-a.sha256"),
        ("Package Test", "Package\u{200b} Test"),
        ("\"tests\"", "\"te\u{ad}sts\""),
    ] {
        fs::write(src.join("mod.toml"), toml.replacen(from, to, 1)).unwrap();
        assert_err_code(pack_dir(&src, &base.join("m.gtmod")), gtcore::E_PACKAGE_MANIFEST);
        // One that is installed already still loads.
        gtcore::Manifest::load(&src).unwrap();
    }
    let _ = fs::remove_dir_all(&base);
}

#[test]
fn pack_rejects_symlinks_in_source_and_missing_build() {
    let base = temp_dir("packsafe");
    let src = base.join("dev");
    make_mod(&src);
    let out = base.join("out.gtmod");
    #[cfg(unix)]
    {
        std::os::unix::fs::symlink(src.join("README.txt"), src.join("assets/link.bin")).unwrap();
        assert_err_code(pack_dir(&src, &out), gtcore::E_PACKAGE_SYMLINK);
        fs::remove_file(src.join("assets/link.bin")).unwrap();
    }
    fs::remove_dir_all(src.join("build/adc")).unwrap();
    assert_err_code(pack_dir(&src, &out), gtcore::E_PACKAGE_LAYOUT);

    // Pack-time entry size limit.
    let src2 = base.join("dev2");
    make_mod(&src2);
    let mut lim = Limits::default();
    lim.max_entry_size = 1024;
    let out2 = base.join("out2.gtmod");
    assert_err_code(pack_dir_with_limits(&src2, &out2, &lim), gtcore::E_PACKAGE_SIZE);
    let _ = fs::remove_dir_all(&base);
}

#[test]
fn a_script_is_what_declares_main() {
    use gtcore::manifest::exports_main;
    for script in [
        "export function main(): void {}",
        "function main() {}",
        "export default function main() {}",
        "export function /* the start */ main // of it\n (): void {}",
        "const a = `x${ { b: `}` }.b }`; // '\nexport function main(): void {}",
        "const a = \"it's\";\nexport function main(): void {}",
        // What cannot be read to its end counts as one.
        "const a = /'/;\n",
        "/* never closed",
        "}",
    ] {
        assert!(exports_main(script), "{script}");
    }
    for part in [
        "",
        "export const WIDTH = 5;",
        "// export function main(): void {}\n/* function main() {} */",
        "export const text = 'function main() {}';\nconst more = `function main() {} ${`function main()`}`;",
        "export function mainly(): void {}\nexport function domain(): void {}",
        "export function start(): void { function main() {} main(); }",
        "export const main = (): void => {};",
        "declare function main(): void;\nconst größe = 1;",
    ] {
        assert!(!exports_main(part), "{part}");
    }
}

#[test]
fn a_file_without_main_is_a_part_of_the_mod_and_no_script() {
    let root = temp_dir("parts");
    let dir = root.join("mod");
    make_mod(&dir);
    write_file(&dir.join("scripts/main.ts"), b"import { a } from \"./lib/a\";\nexport function main(): void { a(); }\n");
    write_file(&dir.join("scripts/lib/a.ts"), b"export function a(): void {}\n");
    write_file(&dir.join("scripts/lib/odd.ts"), b"\xff\xfe no text");
    write_file(&dir.join("build/adc/scripts/lib/odd.adc"), b"synthetic-adc-bytes");
    let scripts = |dir: &Path| gtcore::Manifest::load(dir).unwrap().scripts;
    assert_eq!(scripts(&dir), ["scripts/lib/odd.ts", "scripts/main.ts"]);
    // The package keeps its source, and what comes out of it reads the same.
    let package = root.join("mod.gtmod");
    pack_dir(&dir, &package).unwrap();
    unpack_file(&package, &root.join("out")).unwrap();
    assert!(root.join("out/scripts/lib/a.ts").is_file());
    assert_eq!(scripts(&root.join("out")), scripts(&dir));
    let toml = fs::read_to_string(dir.join("mod.toml")).unwrap();
    let hook = "[[raw_hooks]]\nfunction = \"f\"\nmode = \"before\"\nscript = \"scripts/lib/a.ts\"\nexport = \"a\"\n";
    write_file(&dir.join("mod.toml"), format!("{toml}{hook}").as_bytes());
    assert!(scripts(&dir).contains(&"scripts/lib/a.ts".to_string()));
    write_file(&dir.join("mod.toml"), toml.as_bytes());
    // Without any main() all are listed, for the author to read what is missing.
    fs::remove_file(dir.join("scripts/lib/odd.ts")).unwrap();
    write_file(&dir.join("scripts/main.ts"), b"import { a } from \"./lib/a\";\n");
    assert_eq!(scripts(&dir), ["scripts/lib/a.ts", "scripts/main.ts"]);
    fs::remove_dir_all(&root).unwrap();
}

/// A film or a disc image left in the folder is refused by its size, before it is read into memory.
#[cfg(unix)] // where a file may be longer than the disk
#[test]
fn a_huge_file_in_the_folder_is_refused_unread() {
    let base = temp_dir("huge");
    let src = base.join("dev");
    make_mod(&src);
    fs::File::create(src.join("film.mkv")).unwrap().set_len(1 << 40).unwrap();
    assert_err_code(pack_dir(&src, &base.join("out.gtmod")), gtcore::E_PACKAGE_SIZE);
    let _ = fs::remove_dir_all(base);
}
