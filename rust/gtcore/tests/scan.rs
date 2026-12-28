use std::fs;
use std::path::{Path, PathBuf};

use gtcore::archive::{Limits, ZipInput, write_zip_atomic};
use gtcore::scan::scan_package_with_limits;
use gtcore::package::pack_dir;
use gtcore::scan::{
    E_SCAN_ADHOC, E_SCAN_ASSET_FORMAT, E_SCAN_EXECUTABLE, E_SCAN_KNOWN_HASH, E_SCAN_LIMIT,
    E_SCAN_MANIFEST, E_SCAN_PICTURE, E_SCAN_RECIPE, E_SCAN_SOUND, KnownHashes, scan_mod_dir, scan_package,
    detect_asset_signature,
};
use gtcore::sha256_hex;

fn temp_dir(name: &str) -> PathBuf {
    let dir = std::env::temp_dir().join(format!("gtcore-scan-{}-{name}", std::process::id()));
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(&dir).unwrap();
    dir
}

fn repo_root() -> PathBuf {
    Path::new(env!("CARGO_MANIFEST_DIR")).join("../..")
}

const MANIFEST: &str = "id = \"scan-mod\"\nname = \"Scan Mod\"\nversion = \"0.1.0\"\nauthor = \"test\"\ngame = \"UCES01245@2.00\"\napi = \"^1\"\n";

fn write_mod(root: &Path, files: &[(&str, &[u8])]) -> PathBuf {
    let dir = root.join("mod");
    fs::create_dir_all(&dir).unwrap();
    fs::write(dir.join("mod.toml"), MANIFEST).unwrap();
    for (rel, bytes) in files {
        let p = dir.join(rel);
        fs::create_dir_all(p.parent().unwrap()).unwrap();
        fs::write(p, bytes).unwrap();
    }
    dir
}

fn empty_known() -> KnownHashes {
    KnownHashes::from_hashes(Vec::<String>::new()).unwrap()
}

#[test]
fn valid_content_and_script_mods_are_accepted_deterministically() {
    let known = KnownHashes::load(&repo_root().join("scan/known_hashes.json")).unwrap();
    assert!(known.len() >= 71);
    let sample = repo_root().join("mods/samples/car-price-spec");
    let a = scan_mod_dir(&sample, &known).unwrap();
    let b = scan_mod_dir(&sample, &known).unwrap();
    assert!(a.ok, "{:?}", a.violations);
    assert_eq!(a, b);
    assert_eq!(a.mod_id.as_deref(), Some("car-price-spec"));
    assert!(a.files_scanned >= 4);

    let root = temp_dir("valid-package");
    let pkg = root.join("mod.gtmod");
    pack_dir(&sample, &pkg).unwrap();
    let pa = scan_package(&pkg, &known).unwrap();
    let pb = scan_package(&pkg, &known).unwrap();
    assert!(pa.ok, "{:?}", pa.violations);
    assert_eq!(pa, pb);
    assert_eq!(pa.mod_id.as_deref(), Some("car-price-spec"));
    let _ = fs::remove_dir_all(root);
}

#[test]
fn pictures_are_decoded_as_the_game_will() {
    let sample = scan_mod_dir(&repo_root().join("mods/samples/trophy-room"), &empty_known()).unwrap();
    assert!(sample.ok, "{:?}", sample.violations);

    let root = temp_dir("pictures");
    let png = fs::read(repo_root().join("mods/samples/trophy-room/pictures/trophy.png")).unwrap();
    let cut = &png[..png.len() / 2];
    let dir = write_mod(&root, &[("pictures/good.png", &png), ("pictures/cut.png", cut), ("pictures/Bad Name.png", &png)]);
    let report = scan_mod_dir(&dir, &empty_known()).unwrap();
    let found: Vec<_> = report.violations.iter().map(|v| (v.code.as_str(), v.path.as_str())).collect();
    assert_eq!(found, [(E_SCAN_PICTURE, "pictures/Bad Name.png"), (E_SCAN_PICTURE, "pictures/cut.png")]);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn executable_recipe_fields_are_rejected() {
    let root = temp_dir("recipe");
    let recipe = serde_json::json!({
        "schema": "gt.recipe.v1",
        "id": "evil",
        "source": {"format": "extracted-dir", "sha256": "a".repeat(64)},
        "steps": [{"op": "exec", "input": "x", "output": "y"}],
        "outputs": [{"artifact": "y", "path": "out.bin"}]
    });
    let manifest = format!("{MANIFEST}recipes = [\"evil\"]\n");
    let dir = root.join("mod");
    fs::create_dir_all(dir.join("recipes")).unwrap();
    fs::write(dir.join("mod.toml"), manifest).unwrap();
    fs::write(dir.join("recipes/evil.json"), recipe.to_string()).unwrap();
    let report = scan_mod_dir(&dir, &empty_known()).unwrap();
    assert!(!report.ok);
    assert!(report.violations.iter().any(|v| v.code == E_SCAN_RECIPE), "{:?}", report.violations);

    // A valid declarative recipe is accepted when declared.
    let valid = serde_json::json!({
        "schema": "gt.recipe.v1",
        "id": "good",
        "source": {"format": "extracted-dir", "sha256": "a".repeat(64)},
        "steps": [{"op": "extract", "input": "sample.txt", "output": "raw"}],
        "outputs": [{"artifact": "raw", "path": "out.txt"}]
    });
    let dir2 = root.join("goodmod");
    fs::create_dir_all(dir2.join("recipes")).unwrap();
    fs::write(dir2.join("mod.toml"), MANIFEST.replace("scan-mod", "scan-good") + "recipes = [\"good\"]\n").unwrap();
    fs::write(dir2.join("recipes/good.json"), valid.to_string()).unwrap();
    let report2 = scan_mod_dir(&dir2, &empty_known()).unwrap();
    assert!(report2.ok, "{:?}", report2.violations);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn game_asset_containers_and_executables_are_rejected_structurally() {
    let cases: &[(&str, Vec<u8>, &str)] = &[
        ("GT.VOL", vec![0xF3, 0x19, 0xD3, 0x71, 0, 0, 0, 0], E_SCAN_ASSET_FORMAT),
        ("TXS3", b"3SXT\x00\x00\x00\x00".to_vec(), E_SCAN_ASSET_FORMAT),
        ("3LDM", b"3LDM\x00\x00\x00\x00".to_vec(), E_SCAN_ASSET_FORMAT),
        ("SpecDB", b"GTDB\x01\x00\x08\x00".to_vec(), E_SCAN_ASSET_FORMAT),
        ("GTID", b"GTID\x00\x00\x00\x00".to_vec(), E_SCAN_ASSET_FORMAT),
        ("GTST", b"GTST\x00\x00\x00\x00".to_vec(), E_SCAN_ASSET_FORMAT),
        ("PSMF", b"PSMF0015\x00\x00\x08\x00".to_vec(), E_SCAN_ASSET_FORMAT),
        ("PGF", [&[0u8, 0, 0x88, 0x01][..], b"PGF0", &[0u8; 8][..]].concat(), E_SCAN_ASSET_FORMAT),
        ("ELF", b"\x7fELF\x01\x01\x01\x00".to_vec(), E_SCAN_EXECUTABLE),
        ("PRX", b"~SCE@\x00\x00\x00\x00".to_vec(), E_SCAN_EXECUTABLE),
        ("PSP", b"~PSP\x00\x00\x00\x00".to_vec(), E_SCAN_EXECUTABLE),
        ("audio", b"RIFF\x24\x00\x00\x00WAVEfmt ".to_vec(), E_SCAN_ASSET_FORMAT),
    ];
    for (label, bytes, code) in cases {
        assert!(detect_asset_signature("x.bin", bytes).is_some(), "{label}");
        let root = temp_dir(&format!("sig-{label}"));
        let dir = write_mod(&root, &[("assets/x.bin", bytes)]);
        let report = scan_mod_dir(&dir, &empty_known()).unwrap();
        assert!(!report.ok, "{label}");
        assert!(
            report.violations.iter().any(|v| v.code == *code),
            "{label}: {:?}",
            report.violations
        );
        let _ = fs::remove_dir_all(root);
    }
    // ISO9660 signature at sector 16+1.
    let mut iso = vec![0u8; 0x8006];
    iso[0x8001..0x8006].copy_from_slice(b"CD001");
    assert!(detect_asset_signature("disc.bin", &iso).is_some());
    // SpecDB extension check even without a marker header.
    assert!(detect_asset_signature("a/b.dbt", b"not a marker").is_some());
    assert!(detect_asset_signature("src/main.ts", b"export function main(): void {}\n").is_none());
}

#[test]
fn known_hashes_and_mod_authored_adc_rules() {
    let root = temp_dir("hash");
    let asset = b"owner extracted asset bytes for hash test";
    let asset_hash = sha256_hex(asset);
    let known = KnownHashes::from_hashes([asset_hash.clone()]).unwrap();
    let dir = write_mod(&root, &[("assets/copied.bin", asset)]);
    let report = scan_mod_dir(&dir, &known).unwrap();
    assert!(!report.ok);
    assert!(report.violations.iter().any(|v| v.code == E_SCAN_KNOWN_HASH && v.path == "assets/copied.bin"));
    let _ = fs::remove_dir_all(root);

    let root2 = temp_dir("adc");
    let adc = b"ADCH012\0mod authored bytecode";
    let dir2 = write_mod(&root2, &[("build/adc/scripts/main.adc", adc)]);
    let accepted = scan_mod_dir(&dir2, &empty_known()).unwrap();
    assert!(accepted.ok, "{:?}", accepted.violations);
    let blocked = scan_mod_dir(&dir2, &KnownHashes::from_hashes([sha256_hex(adc)]).unwrap()).unwrap();
    assert!(!blocked.ok);
    assert!(blocked.violations.iter().any(|v| v.code == E_SCAN_KNOWN_HASH));
    // Invalid Adhoc header is rejected.
    let bad_adc = write_mod(&temp_dir("badadc"), &[("build/adc/scripts/main.adc", b"NOTADHOC")]);
    let bad = scan_mod_dir(&bad_adc, &empty_known()).unwrap();
    assert!(!bad.ok);
    assert!(bad.violations.iter().any(|v| v.code == E_SCAN_ADHOC));
    let _ = fs::remove_dir_all(root2);
}

#[test]
fn malformed_manifest_and_archive_bomb_are_rejected() {
    let root = temp_dir("bomb");
    let manifest = "id = \"bad\"\nname = \"Bad\"\n";
    let dir = root.join("mod");
    fs::create_dir_all(&dir).unwrap();
    fs::write(dir.join("mod.toml"), manifest).unwrap();
    let report = scan_mod_dir(&dir, &empty_known()).unwrap();
    assert!(!report.ok);
    assert!(report.violations.iter().any(|v| v.code == E_SCAN_MANIFEST), "{:?}", report.violations);

    // A deflated ZIP bomb is rejected by archive limits before storage.
    let pkg = root.join("bomb.gtmod");
    let bomb = vec![b'A'; 5 * 1024 * 1024];
    let entries = vec![
        ZipInput { name: "mod.toml".to_string(), data: MANIFEST.as_bytes().to_vec(), deflate: true },
        ZipInput { name: "scripts/bomb.ts.zst".to_string(), data: bomb, deflate: true },
    ];
    write_zip_atomic(&pkg, &entries, &Limits::default()).unwrap();
    let scan = scan_package(&pkg, &empty_known()).unwrap();
    assert!(!scan.ok);
    assert!(scan.violations.iter().any(|v| v.code == E_SCAN_LIMIT), "{:?}", scan.violations);
    let _ = fs::remove_dir_all(root);
}


#[test]
fn cumulative_zstd_expansion_aborts_fast_at_total_limit() {
    let root = temp_dir("zstd-total");
    let dir = write_mod(&root, &[("build/adc/scripts/main.adc", b"ADCH012\0mod")]);
    let chunk = vec![b'0'; 3 * 1024 * 1024];
    for name in ["assets/a.bin", "assets/b.bin", "assets/c.bin"] {
        let p = dir.join(name);
        fs::create_dir_all(p.parent().unwrap()).unwrap();
        fs::write(p, &chunk).unwrap();
    }
    let pkg = root.join("zstd-total.gtmod");
    pack_dir(&dir, &pkg).unwrap();
    let limits = Limits {
        max_entry_size: 3 * 1024 * 1024,
        max_total_size: 8 * 1024 * 1024,
        ..Limits::default()
    };
    let report = scan_package_with_limits(&pkg, &empty_known(), &limits).unwrap();
    assert!(!report.ok);
    assert!(report.violations.iter().any(|v| v.code == E_SCAN_LIMIT), "{:?}", report.violations);
    // The script, the areas list and at most two assets were scanned; the third aborted before full decompression.
    assert!(report.files_scanned <= 4, "files_scanned={}", report.files_scanned);
    assert!(report.bytes_scanned <= limits.max_total_size, "bytes_scanned={}", report.bytes_scanned);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn case_aliases_do_not_bypass_adc_or_recipe_checks() {
    let root = temp_dir("case");
    let dir = write_mod(
        &root,
        &[
            ("build/adc/EVIL.ADC", b"NOTADHOC"),
            ("Recipes/EVIL.EXE", b"not really exe"),
        ],
    );
    let report = scan_mod_dir(&dir, &empty_known()).unwrap();
    assert!(!report.ok);
    assert!(report.violations.iter().any(|v| v.code == E_SCAN_ADHOC), "{:?}", report.violations);
    assert!(report.violations.iter().any(|v| v.code == E_SCAN_RECIPE), "{:?}", report.violations);
    let pkg = root.join("case.gtmod");
    pack_dir(&dir, &pkg).unwrap();
    let pkg_report = scan_package(&pkg, &empty_known()).unwrap();
    assert!(!pkg_report.ok);
    assert!(pkg_report.violations.iter().any(|v| v.code == E_SCAN_ADHOC), "{:?}", pkg_report.violations);
    assert!(pkg_report.violations.iter().any(|v| v.code == E_SCAN_RECIPE), "{:?}", pkg_report.violations);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn a_mod_that_depends_on_another_is_accepted() {
    let root = temp_dir("depends");
    let dir = write_mod(&root, &[("scripts/main.ts", b"export function main(): void {}\n")]);
    fs::write(dir.join("mod.toml"), format!("{MANIFEST}depends = [\"library\"]\n")).unwrap();
    let report = scan_mod_dir(&dir, &empty_known()).unwrap();
    assert!(report.ok, "{:?}", report.violations);
    let _ = fs::remove_dir_all(root);
}

/// The game unpacks a file that starts with either of its two compression marks, whatever the
/// volume's directory says about it, so a script can sit inside under any name.
#[test]
fn a_compressed_file_in_the_volume_counts_as_a_game_script() {
    for (index, mark) in [[0xC5, 0xEE, 0xF7, 0xFF], [0x45, 0xDB, 0xFD, 0xFE]].iter().enumerate() {
        let root = temp_dir(&format!("wrapped-{index}"));
        let wrapped = [&mark[..], &(-8i32).to_le_bytes(), b"deflated"].concat();
        let dir = write_mod(&root, &[("gt.vol/piece/x.img", &wrapped)]);
        assert!(scan_mod_dir(&dir, &empty_known()).unwrap().unsafe_flag, "{mark:x?}");
        assert!(gtcore::Manifest::load(&dir).unwrap().effective_unsafe(), "{mark:x?}");
        let _ = fs::remove_dir_all(root);
    }
}

#[test]
fn programs_for_a_computer_are_rejected_wherever_they_are() {
    let mut exe = vec![0u8; 0x48];
    exe[..2].copy_from_slice(b"MZ");
    exe[0x3c] = 0x40;
    exe[0x40..0x44].copy_from_slice(b"PE\0\0");
    let cases: &[(&str, &[u8])] = &[
        ("assets/texture.bin", &exe),
        ("assets/texture.bin", &[0xCF, 0xFA, 0xED, 0xFE, 7, 0, 0, 1]),
        ("Setup.BAT", b"@echo off"),
        ("tools/run.ps1", b"Get-Item ."),
    ];
    for (path, bytes) in cases {
        let root = temp_dir("programs");
        let report = scan_mod_dir(&write_mod(&root, &[(path, bytes)]), &empty_known()).unwrap();
        assert!(report.violations.iter().any(|v| v.code == E_SCAN_EXECUTABLE), "{path}: {:?}", report.violations);
        let _ = fs::remove_dir_all(root);
    }
}

#[test]
fn a_table_patch_the_game_would_refuse_is_rejected() {
    let row = |row: &str| format!(r#"{{"format":"gt.specdb.row.v1","table":"GENERIC_CAR","ops":[{row}]}}"#);
    let good = r#"{"op":"upsert","row":1,"fields":{"price":3}}"#;
    let twice = row(&format!("{good},{good}"));
    let foreign = format!(r#"{{"format":"gt.patches.v1","mod":"other","patches":[{}]}}"#, row(good));
    let many: Vec<String> = (0..10_001).map(|i| format!(r#"{{"op":"delete","row":{i}}}"#)).collect();
    for (accepted, text) in [
        (true, row(good)),
        (true, format!(r#"{{"format":"gt.patches.v1","mod":"scan-mod","patches":[{}]}}"#, row(good))),
        (true, r#"{"format":"gt.strdb.v1","table":"Mine","ops":[{"op":"upsert","key":"a.b","value":""}]}"#.to_string()),
        (false, "not JSON".to_string()),
        (false, "[]".to_string()),
        (false, r#"["gt.specdb.row.v1","scan-mod","T",null,[]]"#.to_string()),
        (false, r#"{"format":"gt.patches.v1","mod":"scan-mod","patches":[["gt.strdb.v1",null,"T",null,[]]]}"#.to_string()),
        (false, row(r#"["delete",1,null,null,null,null]"#)),
        (false, row(r#"{"op":"upsert","row":1,"fields":{"price":[1]}}"#)),
        (false, r#"{"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"upsert","key":"a","element":{"b":{}}}]}"#.to_string()),
        (true, r#"{"format":"gt.xmllist.v1","table":"carlist","ops":[{"op":"upsert","key":"a","element":{"b":-1,"c":true}}]}"#.to_string()),
        (false, row(&format!(r#"{{"op":"delete","row":"{}"}}"#, "n".repeat(129)))),
        (false, r#"{"format":"gt.patches.v1","mod":"scan-mod","patches":[]}"#.to_string()),
        (false, r#"{"format":"gt.other.v1","table":"T","ops":[]}"#.to_string()),
        (false, r#"{"format":"gt.specdb.row.v1","table":"T"}"#.to_string()),
        (false, row(r#"{"op":"upsert","row":1,"fields":{}}"#)),
        (false, row(r#"{"op":"replace","row":1,"fields":{"a":1}}"#)),
        (false, row(r#"{"op":"delete","row":4294967296}"#)),
        (false, twice),
        (false, foreign),
        (false, row(&many.join(","))),
    ] {
        let root = temp_dir("patch");
        let report = scan_mod_dir(&write_mod(&root, &[("patches/a.json", text.as_bytes())]), &empty_known()).unwrap();
        assert_eq!(report.ok, accepted, "{:.200}: {:?}", text, report.violations);
        let _ = fs::remove_dir_all(root);
    }
}

#[test]
fn a_file_name_the_game_refuses_is_rejected() {
    let root = temp_dir("dots");
    let pkg = root.join("m.gtmod");
    let patch = br#"{"format":"gt.strdb.v1","table":"T","ops":[]}"#;
    let entries = [("mod.toml", MANIFEST.as_bytes()), ("patches/a..b.json", patch.as_slice())]
        .map(|(name, data)| ZipInput { name: name.to_string(), data: data.to_vec(), deflate: true });
    // Written as `a--b` and renamed in the file: our own writer refuses the name too.
    let mut entries = entries.to_vec();
    entries[1].name = "patches/a--b.json".to_string();
    write_zip_atomic(&pkg, &entries, &Limits::default()).unwrap();
    let mut bytes = fs::read(&pkg).unwrap();
    for at in 0..bytes.len() - 4 {
        if &bytes[at..at + 4] == b"a--b" {
            bytes[at + 1..at + 3].copy_from_slice(b"..");
        }
    }
    fs::write(&pkg, bytes).unwrap();
    assert!(!scan_package(&pkg, &empty_known()).unwrap().ok);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn a_recipe_is_a_short_text() {
    let root = temp_dir("long-recipe");
    let recipe = format!(
        r#"{{"schema":"gt.recipe.v1","id":"r","source":{{"format":"extracted-dir","sha256":"{}"}},"steps":[{{"op":"extract","input":"a","output":"b"}}],"outputs":[{{"artifact":"b","path":"c"}}]}}{}"#,
        "a".repeat(64),
        " ".repeat(64 * 1024)
    );
    let zst = zstd::stream::encode_all(recipe.as_bytes(), 3).unwrap();
    let toml = format!("{MANIFEST}recipes = [\"r\"]\n");
    let pkg = root.join("m.gtmod");
    let entries = [("mod.toml", toml.into_bytes()), ("recipes/r.json.zst", zst)]
        .map(|(name, data)| ZipInput { name: name.to_string(), data, deflate: false });
    write_zip_atomic(&pkg, &entries, &Limits::default()).unwrap();
    let report = scan_package(&pkg, &empty_known()).unwrap();
    assert!(report.violations.iter().any(|v| v.code == E_SCAN_LIMIT), "{:?}", report.violations);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn a_plain_wav_in_sounds_is_no_game_asset_and_a_bad_sound_is_refused() {
    let mut wav = b"RIFF\x28\0\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x44\xac\0\0\x88\x58\x01\0\x02\0\x10\0data\x04\0\0\0".to_vec();
    wav.extend([0; 4]);
    let root = temp_dir("sounds");
    let dir = write_mod(&root, &[("sounds/beep.wav", &wav), ("sounds/bad.ogg", b"OggS nothing"), ("copied.wav", &wav)]);
    let report = scan_mod_dir(&dir, &empty_known()).unwrap();
    let found: Vec<_> = report.violations.iter().map(|v| (v.code.as_str(), v.path.as_str())).collect();
    assert_eq!(found, [(E_SCAN_ASSET_FORMAT, "copied.wav"), (E_SCAN_SOUND, "sounds/bad.ogg")]);
    let _ = fs::remove_dir_all(root);
}

fn scan_entries(root: &Path, entries: &[(&str, &[u8])]) -> gtcore::scan::ScanReport {
    let pkg = root.join("entries.gtmod");
    let entries: Vec<ZipInput> =
        entries.iter().map(|(name, data)| ZipInput { name: name.to_string(), data: data.to_vec(), deflate: true }).collect();
    write_zip_atomic(&pkg, &entries, &Limits::default()).unwrap();
    scan_package(&pkg, &empty_known()).unwrap()
}

#[test]
fn a_script_without_its_built_file_is_rejected() {
    let root = temp_dir("unbuilt");
    let source: (&str, &[u8]) = ("scripts/main.ts", b"export function main(): void {}\n");
    let toml = ("mod.toml", MANIFEST.as_bytes());
    let report = scan_entries(&root, &[toml, source]);
    let found: Vec<_> = report.violations.iter().map(|v| (v.code.as_str(), v.path.as_str())).collect();
    assert_eq!(found, [(gtcore::scan::E_SCAN_UNBUILT, "scripts/main.ts")]);
    // A file without main() is a part of the scripts that import it.
    let part: (&str, &[u8]) = ("scripts/part.ts", b"export function help(): void {}\n");
    let report = scan_entries(&root, &[toml, source, part, ("adc/scripts/main.adc", b"ADCH012\0mod")]);
    assert!(report.ok, "{:?}", report.violations);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn a_version_or_name_that_cannot_be_published_is_rejected() {
    let root = temp_dir("unpublishable");
    for toml in [MANIFEST.replace("0.1.0", "1.1.0-RC1"), MANIFEST.replace("Scan Mod", "Scan\u{2060} Mod")] {
        let report = scan_entries(&root, &[("mod.toml", toml.as_bytes())]);
        assert!(report.violations.iter().any(|v| v.code == E_SCAN_MANIFEST), "{:?}", report.violations);
    }
    let _ = fs::remove_dir_all(root);
}

/// What an update may not change without a look: everything of `mod.toml` but the version, and the mod's texts.
#[test]
fn the_manifest_and_the_texts_need_approval_and_the_version_does_not() {
    let root = temp_dir("approval");
    let of = |toml: &str, text: &str| {
        let json = zstd::stream::encode_all(text.as_bytes(), 3).unwrap();
        let mut report = scan_entries(&root, &[("mod.toml", toml.as_bytes()), ("texts/en.json.zst", &json)]);
        report.needs_approval.sort();
        report.needs_approval
    };
    let first = of(MANIFEST, r#"{"a":"b"}"#);
    assert_eq!(first.iter().map(|f| f.split_once("  ").unwrap().1).collect::<std::collections::BTreeSet<_>>(), ["mod.toml", "texts/en.json"].into());
    assert_eq!(first, of(&MANIFEST.replace("0.1.0", "0.2.0"), r#"{"a":"b"}"#));
    for changed in [
        of(&MANIFEST.replace("Scan Mod", "Official Patch"), r#"{"a":"b"}"#),
        of(&MANIFEST.replace("\"test\"", "\"somebody else\""), r#"{"a":"b"}"#),
        of(&format!("{MANIFEST}description = \"new\"\n"), r#"{"a":"b"}"#),
        of(&format!("{MANIFEST}depends = [\"other\"]\n"), r#"{"a":"b"}"#),
        of(MANIFEST, r#"{"a":"c"}"#),
    ] {
        assert_ne!(first, changed);
    }
    let _ = fs::remove_dir_all(root);
}
