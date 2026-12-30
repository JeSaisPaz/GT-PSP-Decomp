//! Mods with tracks: how large they and their files may be, and that no file of theirs is held whole.

use std::fs::{self, File};
use std::path::{Path, PathBuf};
use std::sync::Arc;
use std::sync::atomic::{AtomicBool, Ordering::Relaxed};

use gtcore::archive::{Limits, MAX_MOD_BYTES};
use gtcore::job::{E_CANCELLED, Job};
use gtcore::package::{
    pack_dir, pack_dir_with_job, pack_dir_with_limits, read_asset, scratch, unpack_file, unpack_file_with_job,
};
use gtcore::scan::{
    E_SCAN_LIMIT, E_SCAN_MANIFEST, E_SCAN_TRACK, ScanReport, scan_mod_dir, scan_package, scan_package_with_job,
    scan_package_with_limits,
};
use gtcore::{E_PACKAGE_SIZE, Manifest, sha256_file, track};

#[path = "../../gttrack/tests/common/mod.rs"]
mod sample;

const MIB: u64 = 1 << 20;

struct Temp(PathBuf);

impl Temp {
    fn new(name: &str) -> Self {
        let root = std::env::temp_dir().join(format!("gtcore-track-{name}-{}", std::process::id()));
        let _ = fs::remove_dir_all(&root);
        fs::create_dir_all(&root).unwrap();
        Self(root)
    }
}

impl Drop for Temp {
    fn drop(&mut self) {
        let _ = fs::remove_dir_all(&self.0);
    }
}

/// A mod whose files are as long as said and hold nothing but zeros; its tracks are tracks, a little longer than said.
fn make(root: &Path, api: &str, files: &[(&str, u64)]) -> PathBuf {
    let dir = root.join("mod");
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(dir.join("build/adc")).unwrap();
    let toml = format!(
        "id = \"m\"\nname = \"m\"\nversion = \"1.0.0\"\nauthor = \"a\"\ngame = \"UCES01245@2.00\"\napi = \"{api}\"\nsource = \"made by hand\"\n"
    );
    fs::write(dir.join("mod.toml"), toml).unwrap();
    for (name, len) in files {
        let path = dir.join(name);
        fs::create_dir_all(path.parent().unwrap()).unwrap();
        match track::id(name) {
            Some(_) if *len > 0 => sample::write_large(&path, *len, 0, 0),
            _ => File::create(path).unwrap().set_len(*len).unwrap(),
        }
    }
    dir
}

fn codes(report: &ScanReport) -> Vec<(&str, &str)> {
    report.violations.iter().map(|v| (v.code.as_str(), v.path.as_str())).collect()
}

#[test]
fn a_mod_without_a_track_is_refused_at_256_mib_and_one_byte() {
    let temp = Temp::new("small");
    let package = temp.0.join("m.gtmod");
    let blobs = |last: u64| [("a.bin", 64 * MIB), ("b.bin", 64 * MIB), ("c.bin", 64 * MIB), ("d.bin", last)];
    pack_dir(&make(&temp.0, "^1.8", &blobs(1)), &package).unwrap();
    // What the mod has besides, `mod.toml` and the list of its areas among it.
    let rest = scan_package(&package).unwrap().bytes_scanned - 1;
    pack_dir(&make(&temp.0, "^1.8", &blobs(MAX_MOD_BYTES - rest)), &package).unwrap();
    let full = scan_package(&package).unwrap();
    assert!(full.ok && full.bytes_scanned == MAX_MOD_BYTES, "{:?}", full.violations);

    let dir = make(&temp.0, "^1.8", &blobs(MAX_MOD_BYTES - rest + 1));
    let refused = pack_dir(&dir, &package).unwrap_err();
    assert!(refused.code == E_PACKAGE_SIZE && refused.message.contains("256 MiB"), "{refused}");
    // The scan holds to it for a package that was not made by `pack`.
    let wide = Limits { max_total_size: MAX_MOD_BYTES + MIB, ..Limits::default() };
    pack_dir_with_limits(&dir, &package, &wide).unwrap();
    assert_eq!(codes(&scan_package(&package).unwrap()), [(E_SCAN_LIMIT, "")]);
    assert_eq!(unpack_file(&package, &temp.0.join("out")).unwrap_err().code, E_PACKAGE_SIZE);
}

#[test]
fn a_mod_has_at_most_256_tracks() {
    let temp = Temp::new("many");
    let dir = make(&temp.0, "^1.8", &[]);
    let tracks = dir.join("tracks");
    fs::create_dir_all(&tracks).unwrap();
    let first = tracks.join("t000.gttrack");
    sample::write_large(&first, 10_000, 0, 0);
    for n in 1..256 {
        fs::copy(&first, tracks.join(format!("t{n:03}.gttrack"))).unwrap();
    }
    let report = scan_mod_dir(&dir).unwrap();
    assert!(report.ok, "{:?}", report.violations);
    let extra = tracks.join("t256.gttrack");
    fs::copy(&first, &extra).unwrap();
    let report = scan_mod_dir(&dir).unwrap();
    assert!(!report.ok);
    assert_eq!(codes(&report), [(E_SCAN_LIMIT, "tracks/t256.gttrack")]);
}

#[test]
fn a_track_has_its_own_room_only_with_the_library_that_knows_it() {
    let temp = Temp::new("room");
    let package = temp.0.join("m.gtmod");
    let files = [("tracks/harbour.gttrack", 70 * MIB), ("a.bin", 10)];
    let dir = make(&temp.0, "^1.8", &files);
    for report in [scan_mod_dir(&dir).unwrap(), {
        pack_dir(&dir, &package).unwrap();
        scan_package(&package).unwrap()
    }] {
        assert!(report.ok, "{:?}", report.violations);
        assert_eq!(report.areas.unwrap(), ["tracks"]);
        let sha = sha256_file(&dir.join(files[0].0)).unwrap();
        assert!(report.needs_approval.contains(&format!("{sha}  {}", files[0].0)));
    }
    unpack_file(&package, &temp.0.join("out")).unwrap();
    assert_eq!(sha256_file(&temp.0.join("out").join(files[0].0)).unwrap(), sha256_file(&dir.join(files[0].0)).unwrap());

    let toml = fs::read_to_string(dir.join("mod.toml")).unwrap();
    fs::write(dir.join("mod.toml"), toml.replace("source = \"made by hand\"\n", "")).unwrap();
    assert_eq!(codes(&scan_mod_dir(&dir).unwrap()), [(E_SCAN_MANIFEST, "mod.toml")]);

    // An older GT Beyond would not know what to do with it, and has no such room.
    let dir = make(&temp.0, "^1", &files);
    let refused = pack_dir(&dir, &package).unwrap_err();
    assert!(refused.code == E_PACKAGE_SIZE && refused.message.contains("^1.8"), "{refused}");
    assert_eq!(codes(&scan_mod_dir(&dir).unwrap()), [(E_SCAN_LIMIT, files[0].0)]);
    let dir = make(&temp.0, "^1", &[("tracks/harbour.gttrack", 10)]);
    assert_eq!(codes(&scan_mod_dir(&dir).unwrap()), [(E_SCAN_TRACK, files[0].0)]);
}

#[test]
fn a_track_that_is_empty_or_elsewhere_is_refused() {
    let temp = Temp::new("elsewhere");
    for (path, len) in [("tracks/harbour.gttrack", 0), ("harbour.gttrack", 9), ("tracks/Harbour.gttrack", 9), ("Tracks/harbour.gttrack", 9)] {
        let dir = make(&temp.0, "^1.8", &[(path, len)]);
        assert_eq!(codes(&scan_mod_dir(&dir).unwrap()), [(E_SCAN_TRACK, path)]);
        let package = temp.0.join("m.gtmod");
        pack_dir(&dir, &package).unwrap();
        assert_eq!(codes(&scan_package(&package).unwrap()), [(E_SCAN_TRACK, path)]);
        // An installation asks the same, where it is a track at all.
        let out = temp.0.join("out");
        let _ = fs::remove_dir_all(&out);
        assert_eq!(unpack_file(&package, &out).err().map(|e| e.code), (len == 0).then(|| E_SCAN_TRACK.to_string()));
        assert_eq!(out.exists(), len != 0);
    }
}

#[test]
fn a_damaged_track_is_refused_by_the_scan_and_at_installation() {
    let temp = Temp::new("damaged");
    let package = temp.0.join("m.gtmod");
    let name = "tracks/harbour.gttrack";
    let dir = make(&temp.0, "^1.8", &[(name, 100_000)]);
    let good = fs::read(dir.join(name)).unwrap();
    let mut late = good.clone();
    *late.last_mut().unwrap() ^= 1;
    for (bytes, why) in [(late, "damaged"), (good[..good.len() - 1].to_vec(), "cut short"), (b"glTF of an author".to_vec(), "no track file")] {
        fs::write(dir.join(name), bytes).unwrap();
        let report = scan_mod_dir(&dir).unwrap();
        assert_eq!(codes(&report), [(E_SCAN_TRACK, name)]);
        assert!(report.violations[0].message.contains(why), "{}", report.violations[0].message);
        pack_dir(&dir, &package).unwrap();
        assert_eq!(codes(&scan_package(&package).unwrap()), [(E_SCAN_TRACK, name)]);
        let out = temp.0.join("out");
        assert_eq!(unpack_file(&package, &out).unwrap_err().code, E_SCAN_TRACK);
        assert!(!out.exists());
    }
}

#[test]
fn the_limits_of_tracks_are_the_owners_and_hold_for_each_and_for_all() {
    let of = |api: &str| {
        let dir = make(&Temp::new("limits").0, api, &[]);
        fs::create_dir_all(&dir).unwrap();
        let toml = format!("id = \"m\"\nname = \"m\"\nversion = \"1.0.0\"\nauthor = \"a\"\ngame = \"UCES01245@2.00\"\napi = \"{api}\"\n");
        Limits::for_mod(&Manifest::parse_str(&toml).unwrap())
    };
    let (track, other) = ("tracks/harbour.gttrack", "tracks/harbour.bin");
    for api in ["^1.8", ">=1.8, <2"] {
        assert_eq!((of(api).entry(track), of(api).entry(other)), (2 << 30, 64 * MIB), "{api}");
        assert_eq!((of(api).total(true), of(api).total(false)), (5 << 30, 256 * MIB), "{api}");
    }
    assert_eq!((of("^1").entry(track), of("^1").total(true)), (64 * MIB, 256 * MIB));

    let temp = Temp::new("each");
    let package = temp.0.join("m.gtmod");
    // The mod with a track of `ab`, one of `cd` and another file, where a track and all together may have so many bytes more
    // than they do.
    let refused = |cd: bool, other: u64, track_more: i64, all_more: i64| {
        let mut files = vec![("tracks/ab.gttrack", 90_000)];
        files.extend(cd.then_some(("tracks/cd.gttrack", 60_000)));
        files.extend((other > 0).then_some(("a.bin", other)));
        let dir = make(&temp.0, "^1.8", &files);
        let long = |name: &str| fs::metadata(dir.join(name)).unwrap().len();
        let rest = {
            pack_dir(&dir, &package).unwrap();
            scan_package(&package).unwrap().bytes_scanned
        };
        let small = Limits {
            max_entry_size: 1000,
            max_total_size: 2000,
            max_track_size: long("tracks/ab.gttrack").strict_add_signed(track_more),
            max_track_total: rest.strict_add_signed(all_more),
            ..Limits::default()
        };
        let packed = pack_dir_with_limits(&dir, &package, &small).err().map(|e| e.code);
        pack_dir(&dir, &package).unwrap();
        let scanned = !scan_package_with_limits(&package, &small).unwrap().ok;
        assert_eq!(packed.is_some(), scanned, "{files:?}: {packed:?}");
        scanned
    };
    assert!(!refused(false, 0, 0, 0));
    assert!(refused(false, 0, -1, 0));
    assert!(!refused(true, 0, 0, 0));
    assert!(refused(true, 0, 0, -1));
    // The other files of a mod with a track are held to what files are.
    assert!(!refused(false, 1000, 0, 0));
    assert!(refused(false, 1001, 0, 0));
}

/// A job that is stopped once it has told of `at` bytes.
fn stopped_at(at: u64) -> Job {
    let cancel = Arc::new(AtomicBool::new(false));
    let stop = cancel.clone();
    Job::with_cancel(cancel, move |done, _| stop.store(done >= at, Relaxed))
}

#[test]
fn packing_scanning_and_unpacking_tell_how_far_they_are_and_leave_nothing_when_stopped() {
    let temp = Temp::new("stopped");
    let dir = make(&temp.0, "^1.8", &[]);
    // Bytes that do not compress, so that the package is as long.
    sample::write_large(&dir.join("tracks/harbour.gttrack"), 5 * MIB, 5 * MIB, 1);
    let package = temp.0.join("m.gtmod");
    let left = || fs::read_dir(&temp.0).unwrap().count();
    assert_eq!(pack_dir_with_job(&dir, &package, &stopped_at(2 * MIB)).unwrap_err().code, E_CANCELLED);
    assert_eq!(left(), 1);
    pack_dir(&dir, &package).unwrap();
    assert_eq!(left(), 2);
    let out = temp.0.join("out");
    assert_eq!(unpack_file_with_job(&package, &out, &Limits::default(), &stopped_at(2 * MIB)).unwrap_err().code, E_CANCELLED);
    assert_eq!(left(), 2);
    // Not a word about a package that was not read to its end.
    assert_eq!(scan_package_with_job(&package, &Limits::default(), &stopped_at(2 * MIB)).unwrap_err().code, E_CANCELLED);

    let told = Arc::new(std::sync::Mutex::new((0, 0)));
    let hears = told.clone();
    let job = Job::new(move |done, whole| {
        let mut told = hears.lock().unwrap();
        assert!(done >= told.0 && done <= whole);
        *told = (done, whole);
    });
    assert!(scan_package_with_job(&package, &Limits::default(), &job).unwrap().ok);
    let (done, whole) = *told.lock().unwrap();
    assert_eq!(whole, fs::metadata(&package).unwrap().len());
    assert!(done > 4 * MIB, "{done}");
}

#[test]
fn one_file_of_a_package_is_read_without_the_others() {
    let temp = Temp::new("one");
    let dir = make(&temp.0, "^1.8", &[("tracks/harbour.gttrack", 70 * MIB)]);
    fs::write(dir.join("icon.png"), b"a picture").unwrap();
    let package = temp.0.join("m.gtmod");
    pack_dir(&dir, &package).unwrap();
    assert_eq!(read_asset(&package, "icon.png", 9).unwrap().as_deref(), Some(&b"a picture"[..]));
    assert_eq!(read_asset(&package, "icon.png", 8).unwrap(), None);
    assert_eq!(read_asset(&package, "other.png", 9).unwrap(), None);

    // A large package does not go where files may be kept in memory, and never becomes part of the next one.
    let waits = scratch(&dir, "waiting.gtmod");
    assert_eq!(waits, dir.join("build/waiting.gtmod"));
    let first = pack_dir(&dir, &waits).unwrap();
    assert_eq!(pack_dir(&dir, &package).unwrap().hash, first.hash);
    fs::remove_file(dir.join("tracks/harbour.gttrack")).unwrap();
    assert_eq!(scratch(&dir, "waiting.gtmod"), std::env::temp_dir().join("waiting.gtmod"));
    assert_eq!(track::id("tracks/harbour.gttrack"), Some("harbour"));
}
