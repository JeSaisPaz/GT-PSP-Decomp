//! What is made, kept, left out and said, with a maker that counts.

mod common;

use std::collections::BTreeMap;
use std::fs::{self, File};
use std::io;
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicU32, Ordering};
use std::time::{Duration, SystemTime};

use common::{Temp, of, put, roads};
use gtcore::CoreError;
use gtcore::job::Job;
use gtcore::profile::ResolvedMod;
use gttrack::{Reader, Track};
use trackprep::{
    E_TRACK_FILE, E_TRACK_ROAD, E_TRACK_ROOM, E_TRACK_TIME, Lit, Made, Maker, Refused, Room,
    TrackProblem, prepare,
};

fn mods(root: &Path, ids: &[&str]) -> Vec<ResolvedMod> {
    ids.iter()
        .map(|id| ResolvedMod {
            id: id.to_string(),
            name: format!("The {id}"),
            path: root.join("mods").join(id).to_string_lossy().into(),
            ..serde_json::from_value(serde_json::json!({
                "id": "", "name": "", "version": "1.0.0", "path": "", "order": 0, "unsafe": false, "enhancement": false,
                "scripts": [], "patches": [], "script_patches": [], "raw_hooks": [], "recipes": [], "data_dir": ""
            }))
            .unwrap()
        })
        .collect()
}

struct Counting {
    made: AtomicU32,
    version: u32,
    free: u64,
    refuse: Option<&'static str>,
}

impl Counting {
    fn new() -> Self {
        Self {
            made: AtomicU32::new(0),
            version: 1,
            free: u64::MAX,
            refuse: None,
        }
    }

    /// How many were made, and what is said.
    fn prepare(&self, root: &Path, ids: &[&str], job: &Job) -> (u32, Vec<TrackProblem>) {
        let before = self.made.load(Ordering::Relaxed);
        let make = |track: &Reader, _: &Job| {
            self.made.fetch_add(1, Ordering::Relaxed);
            if let Some(code) = self.refuse {
                let error = CoreError::new(code, "the road ends here");
                return Err(Refused {
                    error,
                    always: true,
                });
            }
            let lit = Lit {
                pack: b"pack".to_vec(),
                ..Lit::default()
            };
            let one = Made {
                climb: 12.0,
                times: vec![lit; track.track().times.len()],
                ..Made::default()
            };
            Ok(vec![one; 1 + usize::from(track.track().facts.reverse)])
        };
        let maker = Maker {
            version: self.version,
            make: &make,
            free: &|_| Ok::<u64, io::Error>(self.free),
            at_once: 2,
        };
        let said = prepare(&mods(root, ids), &root.join("cache"), &maker, job);
        (self.made.load(Ordering::Relaxed) - before, said)
    }
}

fn made(root: &Path, of: &str, id: &str) -> Option<PathBuf> {
    let key = fs::read_to_string(root.join(format!("cache/{of}.{id}.txt"))).ok()?;
    Some(root.join("cache").join(key))
}

fn ring(root: &Path) -> Track {
    of(&roads::ring(), root)
}

#[test]
fn made_once_and_again_by_a_new_maker_or_from_a_new_file() {
    let temp = Temp::new("once");
    let root = &temp.0;
    let mut track = ring(root);
    track.facts.reverse = true;
    put(&track, &root.join("mods"), "a.b", "ring");
    put(&track, &root.join("mods"), "a.b", "copy");
    let mut maker = Counting::new();
    assert_eq!(maker.prepare(root, &["a.b"], &Job::default()), (2, vec![]));
    assert_eq!(maker.prepare(root, &["a.b"], &Job::default()), (0, vec![]));

    let first = made(root, "a.b", "ring").unwrap();
    let mut files: Vec<String> = Vec::new();
    for entry in fs::read_dir(&first).unwrap().flatten() {
        let name = entry.file_name().into_string().unwrap();
        match entry.path().is_dir() {
            true => files.extend(
                fs::read_dir(entry.path())
                    .unwrap()
                    .flatten()
                    .map(|e| format!("{name}/{}", e.file_name().into_string().unwrap())),
            ),
            false => files.push(name),
        }
    }
    files.sort();
    let layout = [
        "course.ad",
        "course.cam",
        "course.cinf",
        "map.bin",
        "map.img",
        "t0.envptr",
        "t0.light",
        "t0.pack",
        "t1.envptr",
        "t1.light",
        "t1.pack",
    ];
    let mut wanted: Vec<String> = ["forward", "reverse"]
        .iter()
        .flat_map(|dir| layout.map(|file| format!("{dir}/{file}")))
        .chain(["files.json", "map.png", "track.json"].map(String::from))
        .collect();
    wanted.sort();
    assert_eq!(files, wanted);
    let told: serde_json::Value =
        serde_json::from_slice(&fs::read(first.join("track.json")).unwrap()).unwrap();
    assert_eq!(told["id"], "a.b:ring");
    assert_eq!(told["name"], serde_json::json!({ "en": "Test ring" }));
    assert_eq!(
        (&told["kind"], &told["surface"], &told["reverse"]),
        (&"circuit".into(), &"tarmac".into(), &true.into())
    );
    assert_eq!(
        told["times"][1],
        serde_json::json!({ "id": "t1", "name": { "en": "Night" }, "lamps": true })
    );
    assert_eq!(told["road_key"].as_str().unwrap().len(), 64);
    assert!(
        (3100.0..3200.0).contains(&told["length"].as_f64().unwrap()),
        "{told}"
    );

    maker.version = 2;
    assert_eq!(maker.prepare(root, &["a.b"], &Job::default()).0, 2);
    assert_ne!(made(root, "a.b", "ring").unwrap(), first);
    // Only the names: the times driven on it stay, and yet the game must hear of it.
    track.facts.names.insert("fr".into(), "Anneau".into());
    put(&track, &root.join("mods"), "a.b", "ring");
    assert_eq!(maker.prepare(root, &["a.b"], &Job::default()).0, 1);
    let again: serde_json::Value = serde_json::from_slice(
        &fs::read(made(root, "a.b", "ring").unwrap().join("track.json")).unwrap(),
    )
    .unwrap();
    assert_eq!(
        (&again["name"]["fr"], &again["road_key"]),
        (&"Anneau".into(), &told["road_key"])
    );
}

#[test]
fn a_broken_one_is_named_and_leaves_the_others_on() {
    let temp = Temp::new("broken");
    let root = &temp.0;
    let track = ring(root);
    for (of, id) in [("a", "one"), ("a", "two"), ("a", "zoo"), ("b", "one")] {
        put(&track, &root.join("mods"), of, id);
    }
    let maker = Counting::new();
    assert_eq!(
        maker.prepare(root, &["a", "b"], &Job::default()),
        (4, vec![])
    );

    // One is cut short. Another has a changed byte at its end: only its hash tells.
    let folder = root.join("mods/a/tracks");
    let bytes = fs::read(folder.join("one.gttrack")).unwrap();
    fs::write(folder.join("one.gttrack"), &bytes[..bytes.len() - 7]).unwrap();
    let mut bad = track.clone();
    bad.facts.country = "FR".into();
    let path = put(&bad, &root.join("mods"), "a", "two");
    let mut bytes = fs::read(&path).unwrap();
    *bytes.last_mut().unwrap() ^= 1;
    fs::write(&path, bytes).unwrap();
    // No name of a track: not looked at.
    fs::write(folder.join("notes.txt"), "x").unwrap();
    fs::write(folder.join("X.gttrack"), "x").unwrap();
    for _ in 0..2 {
        let (count, said) = maker.prepare(root, &["a", "b"], &Job::default());
        assert_eq!(count, 0);
        let said: Vec<_> = said
            .iter()
            .map(|p| {
                (
                    p.mod_id.as_str(),
                    p.name.as_str(),
                    p.id.as_str(),
                    p.track.is_some(),
                    p.code.as_str(),
                )
            })
            .collect();
        assert_eq!(
            said,
            [
                ("a", "The a", "one", false, E_TRACK_FILE),
                ("a", "The a", "two", true, E_TRACK_FILE)
            ]
        );
        assert!(made(root, "a", "one").is_none() && made(root, "a", "two").is_none());
        assert!(made(root, "a", "zoo").is_some() && made(root, "b", "one").is_some());
    }
}

#[test]
fn what_the_maker_refuses_is_not_tried_at_each_start() {
    let temp = Temp::new("refused");
    let root = &temp.0;
    put(&ring(root), &root.join("mods"), "a", "ring");
    let mut maker = Counting::new();
    for (version, code) in [(1, E_TRACK_ROAD), (2, E_TRACK_TIME)] {
        maker.version = version;
        maker.refuse = Some(code);
        let (count, first) = maker.prepare(root, &["a"], &Job::default());
        assert_eq!(
            (count, first[0].code.as_str(), first[0].message.as_str()),
            (1, code, "the road ends here")
        );
        assert_eq!(first[0].track.as_ref().unwrap()["en"], "Test ring");
        assert_eq!(maker.prepare(root, &["a"], &Job::default()), (0, first));
    }
    // A mended maker has another number.
    maker.version = 3;
    maker.refuse = None;
    assert_eq!(maker.prepare(root, &["a"], &Job::default()), (1, vec![]));
}

#[test]
fn stopped_it_leaves_nothing_half_made_and_goes_on_later() {
    let temp = Temp::new("stopped");
    let root = &temp.0;
    let track = ring(root);
    for id in ["one", "two", "zoo"] {
        put(&track, &root.join("mods"), "a", id);
    }
    let maker = Counting::new();
    let cancel = std::sync::Arc::<std::sync::atomic::AtomicBool>::default();
    let stop = cancel.clone();
    let job = Job::with_cancel(cancel, move |done, _| {
        stop.store(done > 0, Ordering::Relaxed)
    });
    let (count, said) = maker.prepare(root, &["a"], &job);
    assert!(
        (1..3).contains(&count) && said.is_empty(),
        "{count} {said:?}"
    );
    for entry in fs::read_dir(root.join("cache")).unwrap().flatten() {
        let name = entry.file_name().into_string().unwrap();
        assert!(
            !name.ends_with(".part") && !name.ends_with(".log"),
            "{name}"
        );
        let list = entry.path().join("files.json");
        if entry.path().is_dir() {
            let list: BTreeMap<String, u64> =
                serde_json::from_slice(&fs::read(list).unwrap()).unwrap();
            assert!(
                list.iter().all(
                    |(file, len)| fs::metadata(entry.path().join(file)).unwrap().len() == *len
                )
            );
        }
    }
    let kept = ["one", "two", "zoo"]
        .iter()
        .filter(|id| made(root, "a", id).is_some())
        .count() as u32;
    assert_eq!(
        maker.prepare(root, &["a"], &Job::default()),
        (3 - kept, vec![])
    );
}

#[test]
fn a_full_disk_is_said_with_both_numbers_and_tried_again() {
    let temp = Temp::new("full");
    let root = &temp.0;
    put(&ring(root), &root.join("mods"), "a", "ring");
    let mut maker = Counting::new();
    maker.free = 100;
    let (_, said) = maker.prepare(root, &["a"], &Job::default());
    let room = said[0].room.unwrap();
    assert_eq!(said[0].code, E_TRACK_ROOM);
    assert!(
        said[0].message.contains(&room.need.to_string()) && room.free == 100 && room.need > 500,
        "{room:?}"
    );
    let left = fs::read_dir(root.join("cache")).unwrap().count();
    assert_eq!(left, 0, "nothing of it stays");
    maker.free = room.need;
    assert_eq!(maker.prepare(root, &["a"], &Job::default()), (1, vec![]));
    let _: Room = room;
}

#[test]
fn tracks_converted_from_a_disc_count_as_the_mods() {
    let temp = Temp::new("converted");
    let root = &temp.0;
    let mut own = ring(root);
    own.facts.names.insert("fr".into(), "Anneau".into());
    put(&own, &root.join("mods"), "a", "ring");
    put(&ring(root), &root.join("converted"), "a", "ring");
    put(&ring(root), &root.join("converted"), "a", "suzuka");
    let mut mods = mods(root, &["a"]);
    mods[0].converted = Some(root.join("converted/a").to_string_lossy().into());
    let seen = std::sync::Mutex::new(Vec::new());
    let maker = Maker {
        version: 1,
        make: &|track, _| {
            seen.lock().unwrap().push(track.track().facts.names.len());
            Ok(vec![Made::default()])
        },
        free: &|_| Ok(u64::MAX),
        at_once: 1,
    };
    assert_eq!(
        prepare(&mods, &root.join("cache"), &maker, &Job::default()),
        vec![]
    );
    // The mod's own ring, with its two names, and the converted one that it does not have.
    assert_eq!(*seen.lock().unwrap(), [2, 1]);
    assert!(made(root, "a", "ring").is_some() && made(root, "a", "suzuka").is_some());
}

#[test]
fn a_mod_has_at_most_256_tracks() {
    let temp = Temp::new("many");
    let root = &temp.0;
    let first = put(&ring(root), &root.join("mods"), "a", "t000");
    let bytes = fs::read(&first).unwrap();
    for n in 1..257 {
        fs::write(root.join(format!("mods/a/tracks/t{n:03}.gttrack")), &bytes).unwrap();
    }
    let maker = Counting::new();
    assert_eq!(maker.prepare(root, &["a"], &Job::default()), (256, vec![]));
    assert!(made(root, "a", "t255").is_some());
    assert!(made(root, "a", "t256").is_none());
}

fn fake_track(cache: &Path, key: &str, bytes: u64, used: SystemTime) {
    let dir = cache.join(key);
    fs::create_dir_all(&dir).unwrap();
    let big = dir.join("big.bin");
    File::create(&big).unwrap().set_len(bytes).unwrap();
    let list = dir.join("files.json");
    fs::write(&list, "{}").unwrap();
    File::options().write(true).open(&list).unwrap().set_modified(used).unwrap();
}

#[test]
fn the_track_cache_drops_the_oldest_unused_tracks_and_refuses_over_four_gib() {
    let cap: u64 = 4 << 30;
    let temp = Temp::new("cache");
    let root = &temp.0;
    let cache = root.join("cache");
    fs::create_dir_all(&cache).unwrap();
    let now = SystemTime::now();
    let pointed = "a".repeat(64);
    let old = "b".repeat(64);
    let newer = "c".repeat(64);
    let keep = "m.t.txt";
    fake_track(&cache, &pointed, 1 << 30, now);
    fs::write(cache.join(keep), &pointed).unwrap();
    // Three tracks fill four GiB; the old one goes, the pointed and the newer stay.
    fake_track(&cache, &old, 3 << 29, now - Duration::from_secs(10 * 24 * 3600));
    fake_track(&cache, &newer, 3 << 29, now);
    put(&ring(root), &root.join("mods"), "a", "ring");
    let maker = Counting::new();
    assert_eq!(maker.prepare(root, &["a"], &Job::default()), (1, vec![]));
    assert!(!cache.join(&old).exists());
    assert!(cache.join(&pointed).exists() && cache.join(&newer).exists());
    assert!(made(root, "a", "ring").is_some());

    // The cache alone fills four GiB and is pointed to: a new track does not fit.
    let temp = Temp::new("cache-full");
    let root = &temp.0;
    let cache = root.join("cache");
    fs::create_dir_all(&cache).unwrap();
    let pointed = "d".repeat(64);
    fake_track(&cache, &pointed, cap - 100, now);
    fs::write(cache.join("m.t.txt"), &pointed).unwrap();
    put(&ring(root), &root.join("mods"), "a", "ring");
    let maker = Counting::new();
    let (_, said) = maker.prepare(root, &["a"], &Job::default());
    assert_eq!(said.len(), 1);
    assert_eq!(said[0].code, E_TRACK_ROOM);
    let room = said[0].room.unwrap();
    assert!(room.need > room.free, "{room:?}");
    assert!(cache.join(&pointed).exists());
    assert!(made(root, "a", "ring").is_none());
}

#[test]
fn pictures_of_a_converted_track_carry_the_mark() {
    let temp = Temp::new("mark");
    let root = &temp.0;
    let mut track = ring(root);
    track.menu = vec![track.map.clone(), track.map.clone()];
    let path = put(&track, &root.join("mods"), "a", "ring");
    let mut bytes = fs::read(&path).unwrap();
    bytes[24] |= 1;
    fs::write(&path, bytes).unwrap();
    assert!(Reader::open(&path).unwrap().from_disc());
    let maker = Counting::new();
    assert_eq!(maker.prepare(root, &["a"], &Job::default()), (1, vec![]));
    let folder = made(root, "a", "ring").unwrap();
    for name in ["map.png", "image.png", "logo.png"] {
        let bytes = fs::read(folder.join(name)).unwrap();
        assert!(gtcore::stamp::marked(&bytes), "{name}");
    }

    // The mod's own track keeps its pictures unmarked.
    let temp = Temp::new("unmarked");
    let root = &temp.0;
    let mut track = ring(root);
    track.menu = vec![track.map.clone()];
    put(&track, &root.join("mods"), "a", "ring");
    let maker = Counting::new();
    assert_eq!(maker.prepare(root, &["a"], &Job::default()), (1, vec![]));
    let folder = made(root, "a", "ring").unwrap();
    for name in ["map.png", "image.png"] {
        let bytes = fs::read(folder.join(name)).unwrap();
        assert!(!gtcore::stamp::marked(&bytes), "{name}");
    }
}

#[test]
fn a_timeout_is_tried_again_the_next_day_and_a_broken_track_stays_refused() {
    let temp = Temp::new("timeout");
    let root = &temp.0;
    put(&ring(root), &root.join("mods"), "a", "slow");
    let bad = put(&ring(root), &root.join("mods"), "b", "broken");
    let mut bytes = fs::read(&bad).unwrap();
    *bytes.last_mut().unwrap() ^= 1;
    fs::write(&bad, bytes).unwrap();
    let made = AtomicU32::new(0);
    let make = |_: &Reader, _: &Job| {
        made.fetch_add(1, Ordering::Relaxed);
        Err(Refused {
            error: CoreError::new(E_TRACK_TIME, "the helper took too long"),
            always: false,
        })
    };
    let maker = Maker {
        version: 1,
        make: &make,
        free: &|_| Ok(u64::MAX),
        at_once: 1,
    };
    let run = || prepare(&mods(root, &["a", "b"]), &root.join("cache"), &maker, &Job::default());
    let first = run();
    assert_eq!(made.load(Ordering::Relaxed), 1);
    assert_eq!(
        first.iter().map(|p| p.code.as_str()).collect::<Vec<_>>(),
        [E_TRACK_TIME, E_TRACK_FILE]
    );
    // The next start remembers both without running the maker again.
    let second = run();
    assert_eq!(made.load(Ordering::Relaxed), 1);
    assert_eq!(
        second.iter().map(|p| p.code.as_str()).collect::<Vec<_>>(),
        [E_TRACK_TIME, E_TRACK_FILE]
    );
    // A day later the timeout is tried again; the broken file is still refused.
    let day_ago = SystemTime::now() - Duration::from_secs(25 * 3600);
    for entry in fs::read_dir(root.join("cache")).unwrap().flatten() {
        if entry.file_name().to_string_lossy().ends_with(".failed.log") {
            File::options().write(true).open(entry.path()).unwrap().set_modified(day_ago).unwrap();
        }
    }
    let third = run();
    assert_eq!(made.load(Ordering::Relaxed), 2);
    assert!(third.iter().any(|p| p.id == "broken" && p.code == E_TRACK_FILE), "{third:?}");
}
