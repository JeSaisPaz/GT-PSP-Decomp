use std::fs;
use std::path::{Path, PathBuf};

use gtcore::archive::{Limits, ZipInput, write_zip_atomic};
use gtcore::scan::scan_package_with_limits;
use gtcore::package::pack_dir;
use gtcore::scan::{
    E_SCAN_ADHOC, E_SCAN_CAR, E_SCAN_EXECUTABLE, E_SCAN_LIMIT, E_SCAN_MANIFEST, E_SCAN_PICTURE, E_SCAN_RECIPE,
    E_SCAN_SOUND, game_file, scan_mod_dir, scan_package,
};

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

#[test]
fn valid_content_and_script_mods_are_accepted_deterministically() {
    let sample = repo_root().join("mods/samples/car-price-spec");
    let a = scan_mod_dir(&sample).unwrap();
    let b = scan_mod_dir(&sample).unwrap();
    assert!(a.ok, "{:?}", a.violations);
    assert_eq!(a, b);
    assert_eq!(a.mod_id.as_deref(), Some("car-price-spec"));
    assert!(a.files_scanned >= 4);

    let root = temp_dir("valid-package");
    let pkg = root.join("mod.gtmod");
    pack_dir(&sample, &pkg).unwrap();
    let pa = scan_package(&pkg).unwrap();
    let pb = scan_package(&pkg).unwrap();
    assert!(pa.ok, "{:?}", pa.violations);
    assert_eq!(pa, pb);
    assert_eq!(pa.mod_id.as_deref(), Some("car-price-spec"));
    let _ = fs::remove_dir_all(root);
}

#[test]
fn the_pictures_a_new_car_names_must_be_in_the_mod_and_good() {
    let root = temp_dir("car-pictures");
    let png = fs::read(repo_root().join("mods/samples/trophy-room/pictures/trophy.png")).unwrap();
    let patch = br##"{"format":"gt.patches.v1","mod":"scan-mod","patches":[{"format":"gt.content.v1","table":"car","ops":[
        {"op":"upsert","row":"c","fields":{"like":"d","name":"C","colourName0":"a","colourRgb0":"#000000","colourPicture0":"cars/c.0.png",
         "colourName1":"b","colourRgb1":"#000000","colourPicture1":"cars/c.1.png"}}]}]}"##;
    let dir = write_mod(&root, &[("build/patches/patches.json", patch), ("cars/c.0.png", &png), ("cars/c.1.png", &png)]);
    let report = scan_mod_dir(&dir).unwrap();
    assert!(report.ok, "{:?}", report.violations);
    fs::write(dir.join("cars/c.0.png"), &png[..png.len() / 2]).unwrap();
    fs::remove_file(dir.join("cars/c.1.png")).unwrap();
    let report = scan_mod_dir(&dir).unwrap();
    let refused: Vec<&str> = report.violations.iter().filter(|v| v.code == E_SCAN_PICTURE).map(|v| v.path.as_str()).collect();
    assert_eq!(refused, ["cars/c.0.png", "cars/c.1.png"]);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn the_model_a_car_names_must_be_in_the_mod() {
    let root = temp_dir("car-model");
    let data = repo_root().join("runtime/mod/tests/data");
    let (car, design) = (fs::read(data.join("box.gtcar")).unwrap(), fs::read(data.join("box.1.gtpaint")).unwrap());
    let patch = br#"{"format":"gt.content.v1","table":"model","ops":[{"op":"upsert","row":"s2000_99","fields":{"model":"cars/box.gtcar"}}]}"#;
    let dir = write_mod(&root, &[("build/patches/patches.json", patch), ("cars/box.gtcar", &car), ("cars/box.1.gtpaint", &design)]);
    fs::write(dir.join("mod.toml"), format!("{MANIFEST}source = \"our own test car\"\n")).unwrap();
    let report = scan_mod_dir(&dir).unwrap();
    assert!(report.ok, "{:?}", report.violations);
    fs::rename(dir.join("cars/box.gtcar"), dir.join("cars/other.gtcar")).unwrap();
    fs::rename(dir.join("cars/box.1.gtpaint"), dir.join("cars/other.1.gtpaint")).unwrap();
    let report = scan_mod_dir(&dir).unwrap();
    assert!(!report.ok && report.violations.iter().any(|v| v.code == E_SCAN_CAR && v.path == "cars/box.gtcar"), "{:?}", report.violations);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn pictures_are_decoded_as_the_game_will() {
    let sample = scan_mod_dir(&repo_root().join("mods/samples/trophy-room")).unwrap();
    assert!(sample.ok, "{:?}", sample.violations);

    let root = temp_dir("pictures");
    let png = fs::read(repo_root().join("mods/samples/trophy-room/pictures/trophy.png")).unwrap();
    let cut = &png[..png.len() / 2];
    let dir = write_mod(&root, &[("pictures/good.png", &png), ("pictures/cut.png", cut), ("pictures/Bad Name.png", &png)]);
    let report = scan_mod_dir(&dir).unwrap();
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
    let report = scan_mod_dir(&dir).unwrap();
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
    let report2 = scan_mod_dir(&dir2).unwrap();
    assert!(report2.ok, "{:?}", report2.violations);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn files_of_the_game_are_named_and_accepted_but_discs_and_programs_are_refused() {
    let mut iso = vec![0u8; 0x8006];
    iso[0x8001..0x8006].copy_from_slice(b"CD001");
    let game: &[(&str, &[u8])] = &[
        ("disc.bin", &[0xF3, 0x19, 0xD3, 0x71, 0, 0, 0, 0]),
        ("x.bin", b"3SXT\x00\x00\x00\x00"),
        ("x.bin", b"3LDM\x00\x00\x00\x00"),
        ("x.bin", b"GTDB\x01\x00\x08\x00"),
        ("x.bin", b"PSMF0015\x00\x00\x08\x00"),
        ("x.bin", b"Project{ a screen of the game"),
        ("x.dbt", b"not a marker"),
        ("disc.bin", &iso),
    ];
    for (name, bytes) in game {
        let path = format!("assets/{name}");
        assert!(game_file(&path, bytes).is_some(), "{path}");
        let root = temp_dir("game-file");
        let report = scan_mod_dir(&write_mod(&root, &[(&path, bytes)])).unwrap();
        // Whole discs and volumes never; a single file of the game is for the owner to judge.
        if *name == "disc.bin" {
            assert!(report.violations.iter().any(|v| v.code == gtcore::scan::E_SCAN_DISC), "{path}");
        } else {
            assert!(report.ok, "{path}: {:?}", report.violations);
        }
        let _ = fs::remove_dir_all(root);
    }
    let programs: &[&[u8]] = &[b"\x7fELF\x01\x01\x01\x00", b"~SCE@\x00\x00\x00\x00", b"~PSP\x00\x00\x00\x00"];
    for bytes in programs {
        assert!(game_file("assets/x.bin", bytes).is_none());
        let root = temp_dir("psp-program");
        let report = scan_mod_dir(&write_mod(&root, &[("assets/x.bin", bytes)])).unwrap();
        assert!(report.violations.iter().any(|v| v.code == E_SCAN_EXECUTABLE), "{:?}", report.violations);
        let _ = fs::remove_dir_all(root);
    }
    assert!(game_file("src/main.ts", b"export function main(): void {}\n").is_none());
}

#[test]
fn a_car_or_a_replaced_picture_needs_to_say_where_it_is_from() {
    let png = fs::read(repo_root().join("mods/samples/trophy-room/pictures/trophy.png")).unwrap();
    for file in [("cars/a.gtcar", &b"GTCAR\0\0"[..]), ("Cars/A.GTCAR", b"x"), ("pictures/replace/k.png", &png)] {
        let root = temp_dir("source");
        let dir = write_mod(&root, &[file]);
        let refused = |report: &gtcore::scan::ScanReport| {
            report.violations.iter().any(|v| v.code == E_SCAN_MANIFEST && v.message.contains("source = "))
        };
        assert!(refused(&scan_mod_dir(&dir).unwrap()), "{}", file.0);
        let manifest = fs::read_to_string(dir.join("mod.toml")).unwrap();
        fs::write(dir.join("mod.toml"), format!("{manifest}source = \"  \"\n")).unwrap();
        assert!(refused(&scan_mod_dir(&dir).unwrap()), "{}", file.0);
        fs::write(dir.join("mod.toml"), format!("{manifest}source = \"my own model\"\n")).unwrap();
        let report = scan_mod_dir(&dir).unwrap();
        assert!(!refused(&report));
        assert_eq!(report.source.as_deref(), Some("my own model"));
        let _ = fs::remove_dir_all(root);
    }
}

#[test]
fn mod_authored_adc_needs_its_header() {
    let root = temp_dir("adc");
    let dir = write_mod(&root, &[("build/adc/scripts/main.adc", b"ADCH012\0mod authored bytecode")]);
    let accepted = scan_mod_dir(&dir).unwrap();
    assert!(accepted.ok, "{:?}", accepted.violations);
    // Invalid Adhoc header is rejected.
    let bad_adc = write_mod(&temp_dir("badadc"), &[("build/adc/scripts/main.adc", b"NOTADHOC")]);
    let bad = scan_mod_dir(&bad_adc).unwrap();
    assert!(!bad.ok);
    assert!(bad.violations.iter().any(|v| v.code == E_SCAN_ADHOC));
    let _ = fs::remove_dir_all(root);
}

#[test]
fn malformed_manifest_and_archive_bomb_are_rejected() {
    let root = temp_dir("bomb");
    let manifest = "id = \"bad\"\nname = \"Bad\"\n";
    let dir = root.join("mod");
    fs::create_dir_all(&dir).unwrap();
    fs::write(dir.join("mod.toml"), manifest).unwrap();
    let report = scan_mod_dir(&dir).unwrap();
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
    let scan = scan_package(&pkg).unwrap();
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
    let report = scan_package_with_limits(&pkg, &limits).unwrap();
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
    let report = scan_mod_dir(&dir).unwrap();
    assert!(!report.ok);
    assert!(report.violations.iter().any(|v| v.code == E_SCAN_ADHOC), "{:?}", report.violations);
    assert!(report.violations.iter().any(|v| v.code == E_SCAN_RECIPE), "{:?}", report.violations);
    let pkg = root.join("case.gtmod");
    pack_dir(&dir, &pkg).unwrap();
    let pkg_report = scan_package(&pkg).unwrap();
    assert!(!pkg_report.ok);
    assert!(pkg_report.violations.iter().any(|v| v.code == E_SCAN_ADHOC), "{:?}", pkg_report.violations);
    assert!(pkg_report.violations.iter().any(|v| v.code == E_SCAN_RECIPE), "{:?}", pkg_report.violations);
    let _ = fs::remove_dir_all(root);
}

/// The game on Windows finds this folder as `patches`. No package can hold it.
#[test]
fn a_patch_in_a_folder_of_another_case_is_checked() {
    let root = temp_dir("patch-case");
    let report = scan_mod_dir(&write_mod(&root, &[("Patches/a.JSON", b"not JSON")])).unwrap();
    assert!(report.violations.iter().any(|v| v.code == "E_SCAN_PATCH"), "{:?}", report.violations);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn a_mod_that_depends_on_another_is_accepted() {
    let root = temp_dir("depends");
    let dir = write_mod(&root, &[("scripts/main.ts", b"export function main(): void {}\n")]);
    fs::write(dir.join("mod.toml"), format!("{MANIFEST}depends = [\"library\"]\n")).unwrap();
    let report = scan_mod_dir(&dir).unwrap();
    assert!(report.ok, "{:?}", report.violations);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn a_car_like_one_of_another_mod_needs_that_mod() {
    let root = temp_dir("like");
    let patch = |like: &str| {
        format!(r#"{{"format":"gt.content.v1","table":"car","ops":[{{"op":"upsert","row":"kit","fields":{{"like":"{like}","name":"Kit"}}}}]}}"#)
    };
    let dir = write_mod(&root, &[("patches/cars.json", patch("fox-pack:fox").as_bytes())]);
    let found = |api: &str, depends: &str| {
        fs::write(dir.join("mod.toml"), format!("{}{depends}", MANIFEST.replace("^1", api))).unwrap();
        scan_mod_dir(&dir).unwrap().violations.into_iter().map(|v| format!("{} {} {}", v.code, v.path, v.message)).collect::<Vec<_>>()
    };
    let depends = "depends = [\"fox-pack\"]\n";
    for (api, depends, word) in [("^1.7", "", "depends"), ("^1.6", depends, "^1.7")] {
        let said = found(api, depends);
        assert!(said.len() == 1 && said[0].starts_with("E_SCAN_CAR mod.toml") && said[0].contains(word) && said[0].contains("fox-pack"), "{said:?}");
    }
    assert_eq!(found("^1.7", depends), Vec::<String>::new());
    let cars = gtcore::mod_cars::cars_of(&gtcore::Manifest::load(&dir).unwrap());
    assert_eq!(cars, [gtcore::mod_cars::ModCar { id: "kit".into(), name: "Kit".into(), body: gtcore::mod_cars::Body::Like("fox-pack:fox".into()) }]);
    fs::write(dir.join("patches/cars.json"), patch("s2000_99")).unwrap();
    assert_eq!(found("^1", ""), Vec::<String>::new());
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
        assert!(scan_mod_dir(&dir).unwrap().unsafe_flag, "{mark:x?}");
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
        let report = scan_mod_dir(&write_mod(&root, &[(path, bytes)])).unwrap();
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
        (false, r#"{"format":"gt.xmllist.v1","table":"..\\..\\x","ops":[{"op":"delete","key":"a"}]}"#.to_string()),
        (true, r#"{"format":"gt.xmllist.v1","table":"buy_car/carsetlist","ops":[{"op":"delete","key":"a"}]}"#.to_string()),
        (false, twice),
        (false, foreign),
        (false, row(&many.join(","))),
    ] {
        let root = temp_dir("patch");
        let report = scan_mod_dir(&write_mod(&root, &[("patches/a.json", text.as_bytes())])).unwrap();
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
    assert!(!scan_package(&pkg).unwrap().ok);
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
    let report = scan_package(&pkg).unwrap();
    assert!(report.violations.iter().any(|v| v.code == E_SCAN_LIMIT), "{:?}", report.violations);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn a_plain_wav_in_sounds_is_no_game_file_and_a_bad_sound_is_refused() {
    let mut wav = b"RIFF\x28\0\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x44\xac\0\0\x88\x58\x01\0\x02\0\x10\0data\x04\0\0\0".to_vec();
    wav.extend([0; 4]);
    let root = temp_dir("sounds");
    let dir = write_mod(&root, &[("sounds/beep.wav", &wav), ("sounds/bad.ogg", b"OggS nothing"), ("copied.wav", &wav)]);
    assert!(game_file("copied.wav", &wav).is_some() && game_file("sounds/beep.wav", &wav).is_none());
    let report = scan_mod_dir(&dir).unwrap();
    let found: Vec<_> = report.violations.iter().map(|v| (v.code.as_str(), v.path.as_str())).collect();
    assert_eq!(found, [(E_SCAN_SOUND, "sounds/bad.ogg")]);
    let _ = fs::remove_dir_all(root);
}

/// The test car with holes in its paint, which GT Beyond before 1.6 of the library refuses.
fn newer_car(data: &Path) -> Vec<u8> {
    let mut car = gtcar::read(&fs::read(data.join("box.gtcar")).unwrap()).unwrap();
    car.materials.iter_mut().find(|m| m.kind == gtcar::MaterialKind::Paint).unwrap().cut_out = true;
    gtcar::write(&car).unwrap()
}

#[test]
fn a_car_an_older_game_refuses_needs_the_api_that_says_so() {
    let data = repo_root().join("runtime/mod/tests/data");
    let (newer, plain, paint) = (newer_car(&data), fs::read(data.join("box.gtcar")).unwrap(), fs::read(data.join("box.1.gtpaint")).unwrap());
    let root = temp_dir("newer-cars");
    let dir = write_mod(&root, &[("cars/box.gtcar", &plain), ("cars/box.1.gtpaint", &paint), ("cars/box.race.gtcar", &plain), ("cars/box.race.1.gtpaint", &paint)]);
    let found = |api: &str| {
        fs::write(dir.join("mod.toml"), format!("{}source = \"our own test car\"\n", MANIFEST.replace("^1", api))).unwrap();
        scan_mod_dir(&dir).unwrap().violations.into_iter().map(|v| (v.code, v.path)).collect::<Vec<_>>()
    };
    assert_eq!(found("^1"), []);
    fs::write(dir.join("cars/box.race.gtcar"), newer).unwrap();
    for api in ["^1", "^1.4", ">=1.3, <2"] {
        assert_eq!(found(api), [(E_SCAN_CAR.to_string(), "cars/box.race.gtcar".to_string())], "{api}");
    }
    for api in ["^1.6", "~1.8", ">=1.6, <3"] {
        assert_eq!(found(api), [], "{api}");
    }
    // This library is no 1.9: that is refused for itself.
    assert!(found("^1.9").iter().all(|(code, _)| code != E_SCAN_CAR));
    let _ = fs::remove_dir_all(root);
}

#[test]
fn a_car_model_is_accepted_and_a_damaged_one_refused() {
    let data = repo_root().join("runtime/mod/tests/data");
    let car = fs::read(data.join("box.gtcar")).unwrap();
    let paint = fs::read(data.join("box.1.gtpaint")).unwrap();
    let mut changed = car.clone();
    changed[40_000] ^= 1;
    let root = temp_dir("cars");
    let dir = write_mod(&root, &[("cars/box.gtcar", &car), ("cars/box.1.gtpaint", &paint)]);
    fs::write(dir.join("mod.toml"), format!("{MANIFEST}source = \"our own test car\"\n")).unwrap();
    let report = scan_mod_dir(&dir).unwrap();
    assert!(report.ok && report.warnings.is_empty() && report.areas == Some(vec!["cars".to_string()]), "{report:?}");
    assert!(report.needs_approval.iter().any(|f| f.ends_with("cars/box.gtcar")), "{:?}", report.needs_approval);
    // Colour 1 has a design: under another name it is missed there, and used by nobody here.
    fs::rename(dir.join("cars/box.1.gtpaint"), dir.join("cars/box.0.gtpaint")).unwrap();
    let report = scan_mod_dir(&dir).unwrap();
    let [missing] = &report.violations[..] else { panic!("{report:?}") };
    assert!(missing.path == "cars/box.gtcar" && missing.message.contains("cars/box.1.gtpaint is missing"), "{missing:?}");
    let [unused] = &report.warnings[..] else { panic!("{report:?}") };
    assert!(!report.ok && unused.path == "cars/box.0.gtpaint", "{unused:?}");
    fs::rename(dir.join("cars/box.0.gtpaint"), dir.join("cars/box.1.gtpaint")).unwrap();
    fs::write(dir.join("cars/changed.GTCAR"), &changed).unwrap();
    fs::write(dir.join("cars/cut.gtpaint"), &paint[..paint.len() - 1]).unwrap();
    fs::write(dir.join("cars/other.gtcar"), &paint).unwrap();
    let report = scan_mod_dir(&dir).unwrap();
    let found: Vec<_> = report.violations.iter().map(|v| (v.code.as_str(), v.path.as_str())).collect();
    assert_eq!(found, [(E_SCAN_CAR, "cars/changed.GTCAR"), (E_SCAN_CAR, "cars/cut.gtpaint"), (E_SCAN_CAR, "cars/other.gtcar")]);
    assert!(report.violations[0].message.contains("damaged"), "{}", report.violations[0].message);
    let _ = fs::remove_dir_all(root);
}

fn scan_entries(root: &Path, entries: &[(&str, &[u8])]) -> gtcore::scan::ScanReport {
    let pkg = root.join("entries.gtmod");
    let entries: Vec<ZipInput> =
        entries.iter().map(|(name, data)| ZipInput { name: name.to_string(), data: data.to_vec(), deflate: true }).collect();
    write_zip_atomic(&pkg, &entries, &Limits::default()).unwrap();
    scan_package(&pkg).unwrap()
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
