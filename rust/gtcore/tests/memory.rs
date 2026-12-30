//! What a small hostile package may cost in memory. One test, because the count is process-wide.

use std::alloc::{GlobalAlloc, Layout, System};
use std::fs;
use std::path::Path;
use std::sync::atomic::{AtomicUsize, Ordering::Relaxed};

use gtcore::archive::{Limits, ZipInput, write_zip_atomic};
use gtcore::package::{pack_dir, unpack_file};
use gtcore::scan::{scan_mod_dir, scan_package};

#[path = "../../gttrack/tests/common/mod.rs"]
mod sample;

struct Counting;
static LIVE: AtomicUsize = AtomicUsize::new(0);
static PEAK: AtomicUsize = AtomicUsize::new(0);

unsafe impl GlobalAlloc for Counting {
    unsafe fn alloc(&self, layout: Layout) -> *mut u8 {
        PEAK.fetch_max(LIVE.fetch_add(layout.size(), Relaxed) + layout.size(), Relaxed);
        unsafe { System.alloc(layout) }
    }
    unsafe fn dealloc(&self, ptr: *mut u8, layout: Layout) {
        LIVE.fetch_sub(layout.size(), Relaxed);
        unsafe { System.dealloc(ptr, layout) }
    }
}

#[global_allocator]
static ALLOCATOR: Counting = Counting;

const MANIFEST: &str =
    "id = \"m\"\nname = \"m\"\nversion = \"1.0.0\"\nauthor = \"a\"\ngame = \"UCES01245@2.00\"\napi = \"^1\"\n";

/// The most that scanning and unpacking a package of these files allocates at once, and whether it
/// passed the scan.
fn cost(dir: &Path, files: Vec<(String, Vec<u8>)>) -> (usize, bool) {
    let package = dir.join("m.gtmod");
    let entries: Vec<_> = files.into_iter().map(|(name, data)| ZipInput { name, data, deflate: true }).collect();
    write_zip_atomic(&package, &entries, &Limits::default()).unwrap();
    drop(entries);
    let out = dir.join("out");
    let _ = fs::remove_dir_all(&out);
    let before = LIVE.load(Relaxed);
    PEAK.store(before, Relaxed);
    let ok = scan_package(&package).unwrap().ok;
    let unpacked = unpack_file(&package, &out).is_ok();
    assert!(unpacked || !ok, "what passes the scan unpacks");
    (PEAK.load(Relaxed) - before, ok)
}

/// The most that scanning a package allocates, its report and the answer made of it included, and
/// the length of that answer.
fn answer_cost(dir: &Path, files: Vec<(String, Vec<u8>)>) -> (usize, usize) {
    let package = dir.join("answer.gtmod");
    let entries: Vec<_> = files.into_iter().map(|(name, data)| ZipInput { name, data, deflate: true }).collect();
    write_zip_atomic(&package, &entries, &Limits::default()).unwrap();
    drop(entries);
    let before = LIVE.load(Relaxed);
    PEAK.store(before, Relaxed);
    let report = scan_package(&package).unwrap();
    assert!(!report.ok);
    let answer = serde_json::json!({ "scan": report }).to_string();
    let stored = report.to_json();
    (PEAK.load(Relaxed) - before, answer.len().max(stored.len()))
}

/// A ZIP archive that says it holds `count` empty files, without any.
fn flood(count: u64) -> Vec<u8> {
    let mut out = b"not a file".to_vec();
    let start = out.len() as u64;
    for n in 0..count {
        let name = format!("{n:07}");
        out.extend(0x0201_4b50u32.to_le_bytes());
        out.extend([20, 0, 20, 0]);
        out.extend([0; 20]);
        out.extend((name.len() as u16).to_le_bytes());
        out.extend([0; 16]);
        out.extend(name.as_bytes());
    }
    let (end, size) = (out.len() as u64, out.len() as u64 - start);
    out.extend(0x0606_4b50u32.to_le_bytes());
    out.extend(44u64.to_le_bytes());
    out.extend([45, 0, 45, 0]);
    out.extend([0; 8]);
    for field in [count, count, size, start] {
        out.extend(field.to_le_bytes());
    }
    out.extend(0x0706_4b50u32.to_le_bytes());
    out.extend([0; 4]);
    out.extend(end.to_le_bytes());
    out.extend(1u32.to_le_bytes());
    out.extend(0x0605_4b50u32.to_le_bytes());
    out.extend([0, 0, 0, 0, 0xff, 0xff, 0xff, 0xff]);
    out.extend([0xff; 8]);
    out.extend([0, 0]);
    out
}

#[test]
fn a_small_package_cannot_ask_for_much_memory() {
    let dir = std::env::temp_dir().join(format!("gtcore-memory-{}", std::process::id()));
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(&dir).unwrap();
    let manifest = || ("mod.toml".to_string(), MANIFEST.as_bytes().to_vec());
    const MIB: usize = 1 << 20;

    let mut wrong = Vec::new();
    let mut check = |what: &str, accepted: bool, most: usize, files| {
        let (peak, ok) = cost(&dir, files);
        if ok != accepted || peak > most {
            wrong.push(format!("{what}: {} MiB, accepted: {ok}", peak / MIB));
        }
    };

    // 3.5 MiB of `{"":0}`: as a JSON tree about a hundred times that.
    let objects = format!("[{}{{}}]", "{\"\":0},".repeat(MIB / 2)).into_bytes();
    check("patch", false, 32 * MIB, vec![manifest(), ("patches/a.json".to_string(), objects)]);
    // As many rows as are read at all.
    let rows = format!(r#"{{"format":"gt.specdb.row.v1","table":"T","ops":[{}{{}}]}}"#, "{},".repeat(49_000)).into_bytes();
    check("rows", false, 32 * MIB, vec![manifest(), ("patches/a.json".to_string(), rows)]);
    // A manifest is a page of text, not a megabyte of ids.
    let list = format!("{MANIFEST}depends = [{}]\n", "\"a\",".repeat(MIB / 2)).into_bytes();
    check("manifest", false, 32 * MIB, vec![("mod.toml".to_string(), list)]);

    // An error that quotes the author's text: each of these bytes becomes six.
    let quoted = |field: &str, len: usize| format!("{{\"{field}\":\"{}\"}}", "\u{7f}".repeat(len)).into_bytes();
    let patches = (0..15).map(|i| (format!("patches/{i}.json"), quoted("ops", (4 << 20) - 20))).chain([manifest()]);
    let recipes = (0..1000).map(|i| {
        let zst = zstd::stream::encode_all(quoted("steps", (64 << 10) - 20).as_slice(), 3).unwrap();
        (format!("recipes/{i}.json.zst"), zst)
    });
    for (what, files) in [("patches", patches.collect::<Vec<_>>()), ("recipes", recipes.chain([manifest()]).collect())] {
        let (peak, answer) = answer_cost(&dir, files);
        if peak > 128 * MIB || answer > 100_000 {
            wrong.push(format!("answer about {what}: {} MiB, {answer} bytes", peak / MIB));
        }
    }

    // A list of a million files, which alone would take a gigabyte.
    let package = dir.join("flood.gtmod");
    fs::write(&package, flood(1_000_000)).unwrap();
    let before = LIVE.load(Relaxed);
    PEAK.store(before, Relaxed);
    let refused = !scan_package(&package).unwrap().ok && unpack_file(&package, &dir.join("flood")).is_err();
    let peak = PEAK.load(Relaxed) - before;
    if !refused || peak > 8 * MIB {
        wrong.push(format!("a million files: {} MiB, refused: {refused}", peak / MIB));
    }

    // A track is read piece by piece.
    let source = dir.join("track");
    fs::create_dir_all(source.join("build/adc")).unwrap();
    fs::create_dir_all(source.join("tracks")).unwrap();
    fs::write(source.join("mod.toml"), format!("{}source = \"mine\"\n", MANIFEST.replace("^1", "^1.8"))).unwrap();
    // Part of it does not get smaller in the package.
    sample::write_large(&source.join("tracks/harbour.gttrack"), 300 << 20, 40 << 20, 1);
    let before = LIVE.load(Relaxed);
    PEAK.store(before, Relaxed);
    let package = dir.join("track.gtmod");
    pack_dir(&source, &package).unwrap();
    let ok = scan_package(&package).unwrap().ok && scan_mod_dir(&source).unwrap().ok;
    unpack_file(&package, &dir.join("track-out")).unwrap();
    let peak = PEAK.load(Relaxed) - before;
    if !ok || peak > 16 * MIB {
        wrong.push(format!("a track of 300 MiB: {} MiB, accepted: {ok}", peak / MIB));
    }

    assert!(wrong.is_empty(), "{wrong:?}");
    fs::remove_dir_all(&dir).unwrap();
}
