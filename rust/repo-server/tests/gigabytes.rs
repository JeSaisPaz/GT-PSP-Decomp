//! A mod of 3 GiB on its whole way, from its author's folder to a player, with the connection broken off at 40 % each
//! way: `cargo test --release -p repo-server --test gigabytes -- --ignored --nocapture`. It needs 5 times that on the
//! disk of `TMPDIR`. `GT_TEST_MIB` sets another size. Client and server are one process here, and what it allocates
//! is counted.

mod common;
#[path = "../../gttrack/tests/common/mod.rs"]
mod sample;

use std::alloc::{GlobalAlloc, Layout, System};
use std::fs::{self, File};
use std::io::Write;
use std::path::Path;
use std::sync::Mutex;
use std::sync::atomic::{AtomicUsize, Ordering};
use std::time::{Duration, Instant};

use common::*;
use gtcore::approval::Keys;
use gtcore::job::Job;
use gtcore::sha256_file;
use gtmod::admin::{Client, keygen, signing_key};
use serde_json::json;
use workshop_client::publish::{Sent, Session, Step, send_in_steps};
use workshop_client::source::{E_SOURCE_OFFLINE, HttpSource, ModSource};

struct Counting;
static LIVE: AtomicUsize = AtomicUsize::new(0);
static PEAK: AtomicUsize = AtomicUsize::new(0);

unsafe impl GlobalAlloc for Counting {
    unsafe fn alloc(&self, layout: Layout) -> *mut u8 {
        PEAK.fetch_max(LIVE.fetch_add(layout.size(), Ordering::Relaxed) + layout.size(), Ordering::Relaxed);
        unsafe { System.alloc(layout) }
    }
    unsafe fn dealloc(&self, ptr: *mut u8, layout: Layout) {
        LIVE.fetch_sub(layout.size(), Ordering::Relaxed);
        unsafe { System.dealloc(ptr, layout) }
    }
}

#[global_allocator]
static ALLOCATOR: Counting = Counting;

/// Prints what `work` took, of time and of memory, and holds the memory to its limit.
fn measured<T>(what: &str, work: impl FnOnce() -> T) -> T {
    PEAK.store(LIVE.load(Ordering::Relaxed), Ordering::Relaxed);
    let started = Instant::now();
    let done = work();
    let peak = PEAK.load(Ordering::Relaxed) >> 20;
    eprintln!("{what}: {:.1} s, {peak} MiB", started.elapsed().as_secs_f64());
    assert!(peak < 200, "{what} takes {peak} MiB");
    done
}

fn write_noise(path: &Path, mib: usize, seed: u64) {
    fs::create_dir_all(path.parent().unwrap()).unwrap();
    let mut file = File::create(path).unwrap();
    for n in 0..mib as u64 {
        file.write_all(&noise(1 << 20, (seed << 32) + n + 1)).unwrap();
    }
}

#[tokio::test(flavor = "multi_thread")]
#[ignore = "15 GB on the disk and some minutes; run it in release"]
async fn a_mod_of_gigabytes_goes_from_its_author_to_a_player() {
    let mib: usize = std::env::var("GT_TEST_MIB").map_or(3 << 10, |text| text.parse().unwrap());
    let key_file = temp_root("gigabytes-key").join("signing-key");
    let keys = Keys::parse(keygen(&key_file).unwrap()["public_key"].as_str().unwrap()).unwrap();
    let h = start_harness_with("gigabytes", |config| config.owner_keys = keys).await;
    let alice = h.login("g-alice", "100", "alice").await;
    let owner = h.login("g-owner", "42", "admin").await;
    let first = make_package(&h.root, "first", "first-mod", "1.0.0", "", &[]);
    assert_eq!(http(&h.base, "POST", "/mods", Some(&alice), Some(first), None).await.status, 201);
    h.approve("first-mod", "1.0.0");

    let dir = make_mod_dir(&h.root, "harbour", "harbour", "1.0.0", "source = \"made by hand\"\n", &[("icon.png", b"a picture")]);
    let toml = fs::read_to_string(dir.join("mod.toml")).unwrap();
    fs::write(dir.join("mod.toml"), toml.replace("\"^1\"", "\"^1.8\"")).unwrap();
    // Each track file at most 2 GiB, and one large file of another kind beside them.
    let files = [("tracks/harbour.gttrack", mib * 2 / 5), ("tracks/seaside.gttrack", mib * 2 / 5), ("tracks/village.gttrack", mib / 5 - 60), ("horizon.bin", 60)];
    for (seed, (name, mib)) in files.iter().enumerate() {
        let path = dir.join(name);
        match name.ends_with(".gttrack") {
            true => sample::write_large(&path, (*mib as u64) << 20, u64::MAX, seed as u64),
            false => write_noise(&path, *mib, seed as u64),
        }
    }
    let whole = files.iter().map(|(_, mib)| (*mib as u64) << 20).sum::<u64>();
    let Proxy { base, sent, got } = proxy(&h.base, Some(whole * 2 / 5), Some(whole * 2 / 5));
    let (direct, root, state) = (h.base.clone(), h.root.clone(), h.state.clone());

    tokio::task::spawn_blocking(move || {
        let session: Session = serde_json::from_value(json!({"token": alice, "login": "alice"})).unwrap();
        let steps = Mutex::new(Vec::new());
        let told = |step: Step| steps.lock().unwrap().push((step, Instant::now()));
        let outcome = measured("packed, sent and checked", || send_in_steps(&base, &session, &dir, &Job::default(), &told).unwrap());
        assert!(matches!(&outcome, Sent::Taken(taken) if taken.review_state == "pending"), "{outcome:?}");
        let steps = steps.into_inner().unwrap();
        let (packing, sending, checking) = (steps[0].1, steps[1].1, steps[2].1);
        eprintln!(
            "packing {:.1} s, sending {:.1} s, checking {:.1} s",
            (sending - packing).as_secs_f64(),
            (checking - sending).as_secs_f64(),
            checking.elapsed().as_secs_f64()
        );
        let sent = sent.load(Ordering::Relaxed);
        eprintln!("{} MiB went out for {mib} MiB, broken off once", sent >> 20);
        assert!(sent < whole + (8 << 20));
        fs::remove_dir_all(&dir).unwrap();

        let v = state.db.find_version("harbour", "1.0.0").unwrap().unwrap();
        assert!(v.size as u64 >= whole);
        let key = signing_key(&key_file).unwrap();
        let client = Client::new(&direct, &owner).unwrap();
        let shown = measured("shown to the owner", || client.show("harbour", "1.0.0").unwrap());
        assert!(shown["untrusted_mod_data"]["files"].to_string().contains("a race track"), "{shown}");
        measured("scanned and approved by the owner", || {
            let done = client.approve(&key, "harbour", "1.0.0", "looks right").unwrap();
            // The three tracks, the other large file, the script and `mod.toml`.
            assert_eq!(done["signed"]["approved_files"], 6, "{done}");
        });

        let source = HttpSource::new(&base, Job::default()).unwrap();
        let latest = source.latest("harbour").unwrap().unwrap();
        assert!(latest.unpacked.unwrap() >= whole && latest.areas == ["tracks"], "{latest:?}");
        assert!(latest.signature.is_some());
        let package = root.join("harbour.gtmod");
        got.store(0, Ordering::Relaxed);
        measured("downloaded", || {
            assert_eq!(source.fetch(&latest, &package).unwrap_err().code, E_SOURCE_OFFLINE);
            source.fetch(&latest, &package).unwrap();
        });
        let got = got.load(Ordering::Relaxed);
        eprintln!("{} MiB came for {mib} MiB, broken off once", got >> 20);
        assert!(got < latest.size + (8 << 20));
        assert_eq!(sha256_file(&package).unwrap(), latest.sha256);
        measured("unpacked", || gtcore::package::unpack_file(&package, &root.join("installed")).unwrap());
        let longest = *LONGEST_REQUEST.lock().unwrap();
        eprintln!("the longest request took {:.1} s", longest.as_secs_f64());
        assert!(longest < Duration::from_secs(60));
        fs::remove_dir_all(&root).unwrap();
    })
    .await
    .unwrap();
}
