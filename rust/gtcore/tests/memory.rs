//! What a small hostile package may cost in memory. One test, because the count is process-wide.

use std::alloc::{GlobalAlloc, Layout, System};
use std::fs;
use std::path::Path;
use std::sync::atomic::{AtomicUsize, Ordering::Relaxed};

use gtcore::archive::{Limits, ZipInput, write_zip_atomic};
use gtcore::package::unpack_file;
use gtcore::scan::{KnownHashes, scan_package};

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
    let ok = scan_package(&package, &KnownHashes::default()).unwrap().ok;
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
    let report = scan_package(&package, &KnownHashes::default()).unwrap();
    assert!(!report.ok);
    let answer = serde_json::json!({ "scan": report }).to_string();
    let stored = report.to_json();
    (PEAK.load(Relaxed) - before, answer.len().max(stored.len()))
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

    assert!(wrong.is_empty(), "{wrong:?}");
    fs::remove_dir_all(&dir).unwrap();
}
