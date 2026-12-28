use std::collections::BTreeMap;
use std::fs;
use std::path::{Path, PathBuf};

use gtcore::launch::{
    E_PROFILE_LOCKED, ModPin, PROFILE_SCHEMA, ProfileConfig, ProfileStore, load_library,
    mods_active, save_dir_for, select,
};
use gtcore::resolver::{Clash, ClashKind, find_clashes};
use gtcore::saves::{BACKUPS_KEPT, E_SAVE_SYMLINK, backup_save, find_psp_saves, import_saves};
use gtcore::{GAME_ID, Manifest};

fn temp_dir(name: &str) -> PathBuf {
    let dir = std::env::temp_dir().join(format!("gtcore-presets-{}-{name}", std::process::id()));
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(&dir).unwrap();
    dir
}

fn write(path: &Path, bytes: &str) {
    fs::create_dir_all(path.parent().unwrap()).unwrap();
    fs::write(path, bytes).unwrap();
}

fn write_mod(dir: &Path, id: &str, version: &str, extra: &str) {
    write(
        &dir.join("mod.toml"),
        &format!(
            "id = \"{id}\"\nname = \"{id}\"\nversion = \"{version}\"\nauthor = \"test\"\ngame = \"{GAME_ID}\"\napi = \"^1\"\n{extra}"
        ),
    );
}

/// Every file under `dir`, by relative path.
fn tree(dir: &Path) -> BTreeMap<String, String> {
    let mut out = BTreeMap::new();
    let mut stack = vec![dir.to_path_buf()];
    while let Some(d) = stack.pop() {
        for entry in fs::read_dir(&d).into_iter().flatten() {
            let path = entry.unwrap().path();
            if path.is_dir() {
                stack.push(path);
            } else {
                let rel = path.strip_prefix(dir).unwrap().to_string_lossy().replace('\\', "/");
                out.insert(rel, fs::read_to_string(&path).unwrap());
            }
        }
    }
    out
}

fn save(memstick: &Path, folder: &str, data: &str) {
    let dir = memstick.join("PSP/SAVEDATA").join(folder);
    write(&dir.join("PARAM.SFO"), "sfo");
    write(&dir.join("GAME.DAT"), data);
}

#[test]
fn v1_profile_loads_and_round_trips_as_v2() {
    let root = temp_dir("v1");
    write(
        &root.join("old/profile.json"),
        r#"{"schema":"gt.profile.v1","id":"old","name":"Old","enabled":["a"],"order":["a"]}"#,
    );
    let store = ProfileStore::new(&root);
    let mut profile = store.load("old").unwrap();
    assert_eq!(profile.schema, "gt.profile.v2");
    assert_eq!(PROFILE_SCHEMA, "gt.profile.v2");
    assert!(profile.pins.is_empty());
    assert_eq!(profile.enabled, ["a"]);
    profile.pins.insert("a".into(), ModPin { version: "1.2.0".into(), sha256: None });
    store.save(&profile).unwrap();
    assert!(fs::read_to_string(store.profile_path("old")).unwrap().contains("gt.profile.v2"));
    assert_eq!(store.load("old").unwrap(), profile);
    profile.disable("a");
    assert!(profile.pins.is_empty(), "a disabled mod keeps no pin");
    let _ = fs::remove_dir_all(root);
}

#[test]
fn pinned_version_wins_over_the_newest() {
    let root = temp_dir("pins");
    write_mod(&root.join("a/1.0.0"), "a", "1.0.0", "");
    write_mod(&root.join("a/1.10.0"), "a", "1.10.0", "");
    write_mod(&root.join("a/1.9.0"), "a", "1.9.0", "");
    write_mod(&root.join("legacy-folder"), "b", "0.3.0", "");
    let library = load_library(&root);
    assert!(library.errors.is_empty(), "{:?}", library.errors);

    let mut profile = ProfileConfig::new("p", "P");
    profile.enable("a");
    profile.enable("b");
    let versions = |p: &ProfileConfig| -> Vec<String> {
        select(p, &library).unwrap().into_iter().map(|m| m.version).collect()
    };
    assert_eq!(versions(&profile), ["1.10.0", "0.3.0"]);
    profile.pins.insert("a".into(), ModPin { version: "1.0.0".into(), sha256: None });
    assert_eq!(versions(&profile), ["1.0.0", "0.3.0"]);
    // A pinned version that is gone is never replaced by another one.
    profile.pins.insert("a".into(), ModPin { version: "2.0.0".into(), sha256: None });
    let error = select(&profile, &library).unwrap_err();
    assert_eq!(error.code, "E_PROFILE_MOD_MISSING");
    assert!(error.message.contains("2.0.0"), "{}", error.message);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn a_broken_mod_is_listed_and_the_others_load() {
    let root = temp_dir("broken");
    write_mod(&root.join("good"), "good", "1.0.0", "");
    write(&root.join("broken/mod.toml"), "not toml [");
    write_mod(&root.join("good/2.0.0"), "good", "2.0.1", ""); // folder and version disagree
    write_mod(&root.join(".install-half"), "good", "3.0.0", ""); // left by a killed install
    let library = load_library(&root);
    assert_eq!(library.mods.keys().collect::<Vec<_>>(), ["good"]);
    assert_eq!(library.mods["good"].len(), 1);
    let listed: Vec<&Path> = library.errors.iter().map(|(p, _)| p.as_path()).collect();
    assert_eq!(listed, [root.join("broken"), root.join("good/2.0.0")]);
    let _ = fs::remove_dir_all(root);
}

fn load(root: &Path, id: &str) -> Manifest {
    Manifest::load(root.join(id)).unwrap()
}

fn clash(first: &str, second: &str, what: ClashKind) -> Clash {
    Clash { first: first.into(), second: second.into(), what }
}

#[test]
fn mods_that_replace_the_same_are_named_and_the_later_one_wins() {
    use gtcore::resolver::Replaced;
    let root = temp_dir("overlaps");
    for (id, files) in [
        ("a", &["pictures/replace/8x8-00.png", "pictures/replace/8x8-01.png", "sounds/replace/ok.wav"][..]),
        ("b", &["pictures/replace/8X8-00.PNG", "sounds/replace/menu-0.ogg"][..]),
        ("c", &["pictures/replace/8x8-00.png", "sounds/replace/ok.ogg", "pictures/own.png"][..]),
    ] {
        write_mod(&root.join(id), id, "1.0.0", "");
        for file in files {
            write(&root.join(id).join(file), "x");
        }
    }
    let mods = [load(&root, "c"), load(&root, "a"), load(&root, "b")];
    let over = |first: &str, second: &str, what: Replaced, name: &str| gtcore::resolver::Overlap {
        first: first.into(),
        second: second.into(),
        what,
        names: vec![name.into()],
    };
    let order = ["a", "b", "c"].map(String::from);
    assert_eq!(
        gtcore::resolver::find_overlaps(&mods, &order),
        [over("a", "c", Replaced::Picture, "8x8-00"), over("a", "c", Replaced::Sound, "ok"), over("b", "c", Replaced::Picture, "8x8-00")]
    );
    // The other way round, the first wins.
    let order = ["c", "b", "a"].map(String::from);
    assert_eq!(
        gtcore::resolver::find_overlaps(&mods, &order),
        [over("c", "a", Replaced::Picture, "8x8-00"), over("c", "a", Replaced::Sound, "ok"), over("b", "a", Replaced::Picture, "8x8-00")]
    );
    assert!(gtcore::resolve(&mods, &order, "data").is_ok(), "they play together");
}

/// Two mods may give one car a model and an engine; two models of it are an overlap.
#[test]
fn two_models_of_one_car_overlap_a_model_and_an_engine_do_not() {
    let root = temp_dir("overlap-cars");
    for (id, fields) in [("a", r#""model":"cars/a.gtcar""#), ("b", r#""engine":"{}""#), ("c", r#""model":"cars/c.gtcar""#)] {
        write_mod(&root.join(id), id, "1.0.0", "");
        let patch = format!(r#"{{"format":"gt.content.v1","table":"model","ops":[{{"op":"upsert","row":"s2000_99","fields":{{{fields}}}}}]}}"#);
        write(&root.join(id).join("build/patches/patches.json"), &patch);
    }
    let mods = [load(&root, "a"), load(&root, "b"), load(&root, "c")];
    let order = ["c", "b", "a"].map(String::from);
    let found = gtcore::resolver::find_overlaps(&mods, &order);
    let [one] = &found[..] else { panic!("{found:?}") };
    assert_eq!((one.first.as_str(), one.second.as_str(), one.what), ("c", "a", gtcore::resolver::Replaced::CarModel));
    assert_eq!(one.names, ["s2000_99"]);
}

/// A palette's name without a size meets another mod's file of one size.
#[test]
fn a_name_without_a_size_overlaps_every_size() {
    let root = temp_dir("overlap-sizes");
    for (id, file) in [("a", "p-0123456789abcdef-00ff03-64x16"), ("b", "p-0123456789abcdef-00ff03")] {
        write_mod(&root.join(id), id, "1.0.0", "");
        write(&root.join(id).join(format!("pictures/replace/{file}.png")), "x");
    }
    let mods = [load(&root, "a"), load(&root, "b")];
    for (first, second) in [("a", "b"), ("b", "a")] {
        let found = gtcore::resolver::find_overlaps(&mods, &[first, second].map(String::from));
        assert_eq!(found.len(), 1, "{found:?}");
        assert_eq!((found[0].first.as_str(), found[0].second.as_str()), (first, second));
        assert_eq!(found[0].names, ["p-0123456789abcdef-00ff03-64x16"]);
    }
}

#[test]
fn every_clash_kind_names_both_mods() {
    let root = temp_dir("clashes");
    let pair = |name: &str, extra_a: &str, extra_b: &str| {
        let dir = root.join(name);
        write_mod(&dir.join("a"), "a", "1.0.0", extra_a);
        write_mod(&dir.join("b"), "b", "1.0.0", extra_b);
        dir
    };
    let found = |dir: &Path| find_clashes(&[load(dir, "b"), load(dir, "a")]).unwrap();
    let row = r#"{"format":"gt.specdb.row.v1","table":"CAR","ops":[{"row":"7"}]}"#;

    let dir = pair("declared", "conflicts = [\"b\"]\n", "");
    assert_eq!(found(&dir), [clash("a", "b", ClashKind::Declared)]);

    let script = "[[script_patches]]\ntarget = \"menu\"\nlevel = \"module\"\nscript = \"scripts/m.ts\"\nexport = \"run\"\n";
    let dir = pair("script", script, script);
    assert_eq!(found(&dir), [clash("a", "b", ClashKind::Script { target: "menu".into() })]);

    let dir = pair("row", "", "");
    write(&dir.join("a/patches/p.json"), row);
    write(&dir.join("b/patches/p.json"), row);
    assert_eq!(
        found(&dir),
        [clash("a", "b", ClashKind::Row { table: "CAR".into(), record: "7".into() })]
    );

    let dir = pair("file-over-row", "", "");
    write(&dir.join("a/patches/p.json"), row);
    write(&dir.join("b/GT.VOL/specdb/GT_PSP_JP2817/CAR.dbt"), "x");
    let path = "specdb/GT_PSP_JP2817/CAR.dbt".to_string();
    assert_eq!(found(&dir), [clash("b", "a", ClashKind::File { path })]);

    let dir = pair("file", "", "");
    write(&dir.join("a/GT.VOL/bg/top.png"), "a");
    write(&dir.join("b/GT.VOL/bg/top.png"), "b");
    assert_eq!(found(&dir), [clash("a", "b", ClashKind::File { path: "bg/top.png".into() })]);
    // resolve() refuses what find_clashes reports.
    let error = gtcore::resolve(&[load(&dir, "a"), load(&dir, "b")], &[], "data").unwrap_err();
    assert_eq!(error.code, gtcore::E_PATCH_CONFLICT);
    assert!(error.message.contains("'a'") && error.message.contains("'b'"), "{}", error.message);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn vanilla_cannot_be_edited_or_deleted() {
    let root = temp_dir("vanilla");
    let store = ProfileStore::new(&root);
    let mut vanilla = store.load("vanilla").unwrap();
    assert_eq!((vanilla.name.as_str(), vanilla.enabled.len()), ("Vanilla", 0));
    vanilla.enable("a");
    assert_eq!(store.save(&vanilla).unwrap_err().code, E_PROFILE_LOCKED);
    assert_eq!(store.create("vanilla", "Mine").unwrap_err().code, E_PROFILE_LOCKED);
    assert_eq!(store.delete("vanilla").unwrap_err().code, E_PROFILE_LOCKED);
    // A file left on disk by an older launcher does not change it either.
    write(
        &root.join("vanilla/profile.json"),
        r#"{"schema":"gt.profile.v1","id":"vanilla","name":"Mine","enabled":["a"],"order":[]}"#,
    );
    assert!(store.load("vanilla").unwrap().enabled.is_empty());
    let _ = fs::remove_dir_all(root);
}

#[test]
fn a_built_in_mod_alone_keeps_the_vanilla_save_dir() {
    let data = Path::new("data");
    let standard = Path::new("memstick");
    let dir = |ids: &[&str]| {
        let active = mods_active(ids.iter().copied(), &["pc-options"]);
        save_dir_for("vanilla", data, standard, active).unwrap()
    };
    assert_eq!(dir(&["pc-options"]), standard);
    assert_ne!(dir(&["pc-options", "other"]), standard);
}

#[test]
fn the_sixth_backup_removes_the_oldest() {
    let root = temp_dir("backups");
    let (memstick, backups) = (root.join("memstick"), root.join("backups"));
    assert_eq!(backup_save(&memstick, &backups, BACKUPS_KEPT).unwrap(), None);
    assert_eq!(BACKUPS_KEPT, 5);
    let mut made = Vec::new();
    for n in 1..=6 {
        save(&memstick, "UCES01245-GAMEDAT", &format!("save {n}"));
        made.push(backup_save(&memstick, &backups, BACKUPS_KEPT).unwrap().unwrap());
    }
    assert!(!made[0].exists());
    for (n, backup) in made.iter().enumerate().skip(1) {
        let data = backup.join("PSP/SAVEDATA/UCES01245-GAMEDAT/GAME.DAT");
        assert_eq!(fs::read_to_string(data).unwrap(), format!("save {}", n + 1));
    }
    assert_eq!(fs::read_dir(&backups).unwrap().count(), 5);
    let _ = fs::remove_dir_all(root);
}

#[test]
fn import_backs_up_first_and_leaves_the_source_alone() {
    let root = temp_dir("import");
    let (psp, memstick, backups) = (root.join("psp"), root.join("memstick"), root.join("backups"));
    save(&psp, "UCES01245-GAMEDAT", "from the psp");
    save(&memstick, "UCES01245-GAMEDAT", "mine");
    write(&memstick.join("PSP/SAVEDATA/UCES01245-GAMEDAT/EXTRA"), "mine only");
    write(&memstick.join("PSP/SAVEDATA/gt_extended_save.json"), "{}");
    let source = tree(&psp);
    let before = tree(&memstick);

    // The memory stick root, PSP/SAVEDATA and the folder itself all work.
    let found = find_psp_saves(&psp).unwrap();
    assert_eq!(found, [psp.join("PSP/SAVEDATA/UCES01245-GAMEDAT")]);
    assert_eq!(find_psp_saves(&psp.join("PSP/SAVEDATA")).unwrap(), found);
    assert_eq!(find_psp_saves(&found[0]).unwrap(), found);

    assert_eq!(import_saves(&found, &memstick, &backups).unwrap(), 1);
    assert_eq!(tree(&psp), source);
    assert_eq!(tree(&backups.join("000001")), before);
    let after = tree(&memstick);
    assert_eq!(after["PSP/SAVEDATA/UCES01245-GAMEDAT/GAME.DAT"], "from the psp");
    assert!(!after.contains_key("PSP/SAVEDATA/UCES01245-GAMEDAT/EXTRA"), "replaced, not merged");
    assert_eq!(after["PSP/SAVEDATA/gt_extended_save.json"], "{}");
    assert_eq!(after.len(), 3, "no staging left behind: {after:?}");
    let _ = fs::remove_dir_all(root);
}

#[test]
fn saves_of_another_region_are_not_listed() {
    let root = temp_dir("region");
    save(&root, "UCUS98632-GAMEDAT", "us");
    save(&root, "UCES01245-GAMEDAT", "eu");
    fs::create_dir_all(root.join("PSP/SAVEDATA/UCES01245-HALF")).unwrap(); // no PARAM.SFO
    assert_eq!(find_psp_saves(&root).unwrap(), [root.join("PSP/SAVEDATA/UCES01245-GAMEDAT")]);
    assert!(find_psp_saves(&root.join("PSP/SAVEDATA/UCUS98632-GAMEDAT")).unwrap().is_empty());
    let _ = fs::remove_dir_all(root);
}

#[cfg(unix)]
#[test]
fn a_symlink_in_a_save_is_refused_and_nothing_changes() {
    let root = temp_dir("symlink");
    let (psp, memstick, backups) = (root.join("psp"), root.join("memstick"), root.join("backups"));
    save(&psp, "UCES01245-A", "first");
    save(&psp, "UCES01245-B", "second");
    save(&memstick, "UCES01245-A", "mine");
    let found = find_psp_saves(&psp).unwrap();
    let link = psp.join("PSP/SAVEDATA/UCES01245-B/LINK");
    std::os::unix::fs::symlink("/etc/hostname", &link).unwrap();
    let before = tree(&memstick);
    let error = import_saves(&found, &memstick, &backups).unwrap_err();
    assert_eq!(error.code, E_SAVE_SYMLINK);
    assert_eq!(tree(&memstick.join("PSP/SAVEDATA")), tree_under(&before, "PSP/SAVEDATA/"));
    assert!(!backups.exists(), "a refused import must not rotate the backups");

    std::os::unix::fs::symlink("/etc/hostname", memstick.join("PSP/SAVEDATA/LINK")).unwrap();
    assert_eq!(backup_save(&memstick, &backups, 5).unwrap_err().code, E_SAVE_SYMLINK);
    let _ = fs::remove_dir_all(root);
}

#[cfg(unix)]
fn tree_under(tree: &BTreeMap<String, String>, prefix: &str) -> BTreeMap<String, String> {
    tree.iter()
        .filter_map(|(k, v)| k.strip_prefix(prefix).map(|k| (k.to_string(), v.clone())))
        .collect()
}
