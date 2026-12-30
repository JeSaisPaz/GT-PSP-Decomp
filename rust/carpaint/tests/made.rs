//! The cars of mods' liveries, with a painter that only counts, and with the player's own game where `GT_PSP_GAME`
//! names it.

use std::collections::BTreeMap;
use std::fs;
use std::io::Cursor;
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicBool, AtomicUsize, Ordering};
use std::sync::{Arc, Condvar, Mutex};
use std::time::{Duration, SystemTime};

use carread::{CarFiles, GameCar, Stance};
use gtcore::job::Job;
use gtcore::livery::Livery;
use gtcore::{CoreError, Manifest, ResolvedProfile, Result, resolve};
use carpaint::{Layouts, PaintedCar, Source};
use carpaint::made::{E_LIVERY_CAR, E_LIVERY_IO, E_LIVERY_OTHER_CAR, LiveryProblem, Painter, prepare, prepare_with};

fn root(name: &str) -> PathBuf {
    let dir = Path::new(env!("CARGO_TARGET_TMPDIR")).join("liveries").join(format!("{name} é 中"));
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(&dir).unwrap();
    dir
}

/// The game's only car, whose body is `body`.
fn car_files(id: &str, body: &[u8]) -> Result<Source> {
    if id != "fox" {
        return Err(CoreError::new("E_PSP_NO_CAR", format!("The game has no car \"{id}\".")));
    }
    let bytes = || vec![1, 2, 3];
    Ok(Source::Game(CarFiles {
        car: GameCar { id: id.into(), name: "Fox".into(), maker: "fox".into(), colours: Vec::new() },
        stance: Stance { wheelbase: 2.5, track: [1.5, 1.5], ride: 0.1 },
        body: body.to_vec(),
        wheel: bytes(),
        race_body: bytes(),
        race_wheel: bytes(),
        info: bytes(),
    }))
}

const BODY: &[u8] = b"the body";

fn livery(car: &str, base: &str) -> String {
    let sha = gtcore::sha256_hex(BODY);
    format!("schema = \"gt.livery.v1\"\nname = \"Name\"\ncar = \"{car}\"\nbase = \"{base}\"\ncar_sha256 = \"{sha}\"\n")
}

/// Installs mod `id` with these liveries.
fn install(root: &Path, id: &str, liveries: &[(&str, String)]) {
    let dir = root.join("mods").join(id);
    let _ = fs::remove_dir_all(&dir);
    fs::create_dir_all(dir.join("liveries")).unwrap();
    let toml = format!("id = \"{id}\"\nname = \"The {id}\"\nversion = \"1.0.0\"\nauthor = \"t\"\ngame = \"UCES01245@2.00\"\napi = \"^1.6\"\n");
    fs::write(dir.join("mod.toml"), toml).unwrap();
    for (name, text) in liveries {
        fs::write(dir.join("liveries").join(format!("{name}.toml")), text).unwrap();
    }
}

fn profile(root: &Path) -> ResolvedProfile {
    let mut folders: Vec<_> = fs::read_dir(root.join("mods")).unwrap().map(|e| e.unwrap().path()).collect();
    folders.sort();
    let mods: Vec<Manifest> = folders.iter().map(|dir| Manifest::load(dir).unwrap()).collect();
    resolve(&mods, &[], "data").unwrap()
}

/// A painter whose cars say what they are of, and how many it made.
struct Counting {
    made: AtomicUsize,
    body: Mutex<Vec<u8>>,
}

impl Counting {
    fn new() -> Self {
        Self { made: AtomicUsize::new(0), body: Mutex::new(BODY.to_vec()) }
    }

    fn prepare(&self, root: &Path, job: &Job) -> Vec<LiveryProblem> {
        let mut files = |id: &str| car_files(id, &self.body.lock().unwrap());
        let paint = |files: Source, livery: &Livery, _: &Path| {
            if livery.base == "#bad000" {
                return Err(CoreError::new(E_LIVERY_CAR, "no paint").into());
            }
            self.made.fetch_add(1, Ordering::Relaxed);
            Ok(painted(&files, livery))
        };
        prepare_with(&profile(root), &root.join("cache"), job, Painter { files: &mut files, paint: &paint, at_once: 1 })
    }

    fn made(&self) -> usize {
        self.made.load(Ordering::Relaxed)
    }
}

fn painted(source: &Source, livery: &Livery) -> PaintedCar {
    let Source::Game(files) = source else { panic!("no car of the game") };
    PaintedCar {
        model: [&files.body[..], livery.base.as_bytes()].concat(),
        paints: vec![(".0.gtpaint".into(), vec![7; 1 << 20])],
        race_model: Some(vec![8; 1000]),
        race_paints: vec![(".0.gtpaint".into(), vec![9; 1000])],
        race_game: Some(vec![11; 1000]),
        picture: vec![10; 1000],
    }
}

/// The folder the game finds for a livery.
fn made(root: &Path, mod_id: &str, livery: &str) -> Option<PathBuf> {
    let cache = root.join("cache");
    let key = fs::read_to_string(cache.join(format!("{mod_id}.{livery}.txt"))).ok()?;
    Some(cache.join(key))
}

fn files(folder: &Path) -> BTreeMap<String, Vec<u8>> {
    fs::read_dir(folder).unwrap().map(|e| e.unwrap()).map(|e| (e.file_name().into_string().unwrap(), fs::read(e.path()).unwrap())).collect()
}

fn cars(root: &Path) -> usize {
    fs::read_dir(root.join("cache")).unwrap().filter(|e| e.as_ref().unwrap().path().is_dir()).count()
}

#[test]
fn made_once() {
    let root = root("once");
    install(&root, "a", &[("one", livery("fox", "#111111")), ("two", livery("fox", "#222222"))]);
    let painter = Counting::new();
    assert_eq!(painter.prepare(&root, &Job::default()), []);
    assert_eq!(painter.made(), 2);
    let one = made(&root, "a", "one").unwrap();
    assert_ne!(Some(&one), made(&root, "a", "two").as_ref());
    let whole = files(&one);
    let names: Vec<&str> = whole.keys().map(String::as_str).collect();
    assert_eq!(names, ["car.0.gtpaint", "car.gtcar", "car.png", "car.race.0.gtpaint", "car.race.gtcar", "car.race.psp", "files.json"]);
    assert_eq!(whole["car.gtcar"], b"the body#111111");

    // The second start reads only what was kept.
    assert_eq!(painter.prepare(&root, &Job::default()), []);
    assert_eq!((painter.made(), files(&one)), (2, whole));
    // Another livery under the same name is another car.
    install(&root, "a", &[("one", livery("fox", "#333333")), ("two", livery("fox", "#222222"))]);
    assert_eq!(painter.prepare(&root, &Job::default()), []);
    assert_eq!(painter.made(), 3);
    assert_eq!(fs::read(made(&root, "a", "one").unwrap().join("car.gtcar")).unwrap(), b"the body#333333");
}

#[test]
fn a_changed_picture_is_another_car() {
    let root = root("picture");
    let text = livery("fox", "#111111") + "[[layer]]\nkind = \"picture\"\nfile = \"liveries/x.png\"\nposition = [0, 1, 0]\ndirection = [0, 1, 0]\nsize = [1, 1]\n";
    install(&root, "a", &[("one", text)]);
    let png = |rgb: [u8; 3]| {
        let mut out = Cursor::new(Vec::new());
        image::RgbImage::from_pixel(1, 1, image::Rgb(rgb)).write_to(&mut out, image::ImageFormat::Png).unwrap();
        out.into_inner()
    };
    let painter = Counting::new();
    for (n, rgb) in [[1, 2, 3], [4, 5, 6]].into_iter().enumerate() {
        fs::write(root.join("mods/a/liveries/x.png"), png(rgb)).unwrap();
        assert_eq!(painter.prepare(&root, &Job::default()), []);
        assert_eq!(painter.made(), n + 1);
    }
}

#[test]
fn a_half_file_is_made_again() {
    let root = root("half");
    install(&root, "a", &[("one", livery("fox", "#111111"))]);
    let painter = Counting::new();
    painter.prepare(&root, &Job::default());
    let folder = made(&root, "a", "one").unwrap();
    let whole = files(&folder);
    let damage: [&dyn Fn(); 4] = [
        &|| fs::write(folder.join("car.0.gtpaint"), [7; 10]).unwrap(),
        &|| fs::remove_file(folder.join("car.race.gtcar")).unwrap(),
        &|| fs::remove_file(folder.join("files.json")).unwrap(),
        &|| fs::write(folder.join("files.json"), "{\"car.gtcar\":").unwrap(),
    ];
    for (n, damage) in damage.into_iter().enumerate() {
        damage();
        assert_eq!(painter.prepare(&root, &Job::default()), []);
        assert_eq!(painter.made(), n + 2);
        assert!(files(&folder) == whole, "{n}");
    }
    // Nor does the PC being switched off while a car is written leave more than a folder nobody reads.
    fs::rename(&folder, folder.with_extension("1-0.part")).unwrap();
    assert_eq!(painter.prepare(&root, &Job::default()), []);
    assert!(files(&folder) == whole);
}

#[test]
fn two_launchers_at_once() {
    let root = root("two");
    let names: Vec<String> = (0..8).map(|n| format!("l{n}")).collect();
    let liveries: Vec<_> = names.iter().enumerate().map(|(n, name)| (name.as_str(), livery("fox", &format!("#00000{n}")))).collect();
    install(&root, "a", &liveries);
    std::thread::scope(|threads| {
        for _ in 0..4 {
            threads.spawn(|| assert_eq!(Counting::new().prepare(&root, &Job::default()), []));
        }
    });
    for (n, name) in names.iter().enumerate() {
        let folder = made(&root, "a", name).unwrap();
        let expected = painted(&car_files("fox", BODY).unwrap(), &Livery::parse("liveries/x.toml", livery("fox", &format!("#00000{n}")).as_bytes()).unwrap());
        let found = files(&folder);
        assert!(found["car.gtcar"] == expected.model && found["car.0.gtpaint"] == expected.paints[0].1, "{name}");
    }
    assert_eq!(cars(&root), 8, "no unfinished folder stays");
}

#[test]
fn one_bad_livery_leaves_the_others_on() {
    let root = root("bad");
    install(&root, "a", &[("good", livery("fox", "#111111")), ("bad", livery("fox", "#bad000")), ("gone", livery("wolf", "#111111"))]);
    install(&root, "b", &[("good", livery("fox", "#222222"))]);
    install(&root, "c", &[("broken", "schema = 1".into())]);
    install(&root, "d", &[]);
    let painter = Counting::new();
    let mut found = painter.prepare(&root, &Job::default());
    found.sort_by(|a, b| (&a.mod_id, &a.code).cmp(&(&b.mod_id, &b.code)));
    let short: Vec<_> = found.iter().map(|p| (p.name.as_str(), p.livery.as_deref(), p.code.as_str())).collect();
    assert_eq!(short, [("The a", Some("Name"), E_LIVERY_CAR), ("The a", Some("Name"), "E_PSP_NO_CAR"), ("The c", None, "E_LIVERY")]);
    assert!(found[1].message.contains("wolf"), "{found:?}");
    assert!(made(&root, "a", "good").is_some() && made(&root, "b", "good").is_some());
    assert!(made(&root, "a", "bad").is_none() && made(&root, "a", "gone").is_none());
}

#[test]
fn a_fault_of_the_painter_names_its_livery() {
    let root = root("fault");
    install(&root, "a", &[("bad", livery("fox", "#bad000")), ("good", livery("fox", "#111111"))]);
    let paint = |files: Source, livery: &Livery, _: &Path| {
        assert_ne!(livery.base, "#bad000", "a mesh without an end");
        Ok(painted(&files, livery))
    };
    let mut files = |id: &str| car_files(id, BODY);
    let found = prepare_with(&profile(&root), &root.join("cache"), &Job::default(), Painter { files: &mut files, paint: &paint, at_once: 2 });
    let short: Vec<_> = found.iter().map(|p| (p.id.as_deref(), p.code.as_str())).collect();
    assert_eq!(short, [(Some("bad"), E_LIVERY_CAR)]);
    assert!(found[0].message.contains("a mesh without an end"), "{found:?}");
    assert!(made(&root, "a", "good").is_some() && made(&root, "a", "bad").is_none());
}

#[test]
fn another_car_than_it_was_made_on_is_said() {
    let root = root("other");
    install(&root, "a", &[("one", livery("fox", "#111111"))]);
    let painter = Counting::new();
    assert_eq!(painter.prepare(&root, &Job::default()), []);
    *painter.body.lock().unwrap() = b"of another disc".to_vec();
    let found = painter.prepare(&root, &Job::default());
    assert_eq!(found.iter().map(|p| p.code.as_str()).collect::<Vec<_>>(), [E_LIVERY_OTHER_CAR]);
    // The game must not show the car of before.
    assert!(made(&root, "a", "one").is_none());
}

#[test]
fn it_can_be_stopped_and_goes_on_where_it_was() {
    let root = root("stop");
    install(&root, "a", &[("one", livery("fox", "#111111")), ("two", livery("fox", "#222222")), ("three", livery("fox", "#333333"))]);
    let painter = Counting::new();
    let cancel = Arc::new(AtomicBool::new(false));
    let job = {
        let cancel = cancel.clone();
        Job::with_cancel(cancel.clone(), move |done, total| {
            assert_eq!(total, 3);
            cancel.store(done == 1, Ordering::Relaxed);
        })
    };
    assert_eq!(painter.prepare(&root, &job), []);
    assert_eq!(painter.made(), 1);
    // Also in the middle of a car.
    let job = Job::default();
    let paint = |_: Source, _: &Livery, _: &Path| {
        job.cancel.store(true, Ordering::Relaxed);
        Err(CoreError::new(E_LIVERY_CAR, "cancelled").into())
    };
    let mut files = |id: &str| car_files(id, BODY);
    assert_eq!(prepare_with(&profile(&root), &root.join("cache"), &job, Painter { files: &mut files, paint: &paint, at_once: 2 }), []);
    assert_eq!(painter.prepare(&root, &Job::default()), []);
    assert_eq!(painter.made(), 3);
}

#[test]
fn the_cache_forgets_what_no_preset_uses() {
    let root = root("forget");
    let both = [("one", livery("fox", "#111111")), ("two", livery("fox", "#222222"))];
    install(&root, "a", &both);
    let painter = Counting::new();
    painter.prepare(&root, &Job::default());
    let (one, two) = (made(&root, "a", "one").unwrap(), made(&root, "a", "two").unwrap());
    let days = |folder: &Path, days: u64| {
        let list = fs::File::options().write(true).open(folder.join("files.json")).unwrap();
        list.set_modified(SystemTime::now() - Duration::from_secs(days * 24 * 3600)).unwrap();
    };
    install(&root, "a", &both[..1]);
    days(&one, 100);
    days(&two, 29);
    painter.prepare(&root, &Job::default());
    assert!(one.is_dir() && two.is_dir());
    days(&two, 31);
    painter.prepare(&root, &Job::default());
    assert!(one.is_dir() && !two.is_dir() && made(&root, "a", "two").is_none());
    assert_eq!(painter.made(), 2);
}

#[test]
fn a_full_disk_does_not_have_every_car_painted_in_vain() {
    let root = root("full");
    install(&root, "a", &[("one", livery("fox", "#111111")), ("two", livery("fox", "#222222")), ("three", livery("fox", "#333333"))]);
    // Nothing can be written there.
    fs::write(root.join("cache"), "").unwrap();
    let painter = Counting::new();
    let found = painter.prepare(&root, &Job::default());
    assert_eq!(found.iter().map(|p| p.code.as_str()).collect::<Vec<_>>(), [E_LIVERY_IO; 3]);
    assert_eq!(painter.made(), 1);
}

#[test]
fn a_mod_whose_liveries_cannot_be_read_has_no_cars_of_before() {
    let root = root("typo");
    for id in ["a", "a.b"] {
        install(&root, id, &[("one", livery("fox", "#111111")), ("two", livery("fox", "#222222"))]);
    }
    let painter = Counting::new();
    assert_eq!(painter.prepare(&root, &Job::default()), []);
    install(&root, "a", &[("one", livery("fox", "#111111")), ("two", "nane = 1".into())]);
    assert_eq!(painter.prepare(&root, &Job::default()).len(), 1);
    assert!(made(&root, "a", "one").is_none() && made(&root, "a", "two").is_none());
    assert!(made(&root, "a.b", "one").is_some() && made(&root, "a.b", "two").is_some());
}

#[test]
fn several_are_painted_at_once_and_counted_right() {
    let root = root("many");
    let names: Vec<String> = (0..9).map(|n| format!("l{n}")).collect();
    let liveries: Vec<_> = names.iter().enumerate().map(|(n, name)| (name.as_str(), livery("fox", &format!("#00000{n}")))).collect();
    install(&root, "a", &liveries);
    // The first three wait for each other: one after the other they would never end.
    let (inside, changed) = (Mutex::new((0, 0)), Condvar::new());
    let paint = |files: Source, livery: &Livery, _: &Path| {
        let mut now = inside.lock().unwrap();
        now.0 += 1;
        now.1 = now.0.max(now.1);
        changed.notify_all();
        let (mut now, late) = changed.wait_timeout_while(now, Duration::from_secs(20), |now| now.1 < 3).unwrap();
        assert!(!late.timed_out(), "only {} at once", now.1);
        now.0 -= 1;
        Ok(painted(&files, livery))
    };
    let told = Arc::new(Mutex::new(Vec::new()));
    let job = Job::new({
        let told = told.clone();
        move |done, total| told.lock().unwrap().push((done, total))
    });
    let mut files = |id: &str| car_files(id, BODY);
    assert_eq!(prepare_with(&profile(&root), &root.join("cache"), &job, Painter { files: &mut files, paint: &paint, at_once: 3 }), []);
    assert_eq!(inside.lock().unwrap().1, 3, "and no more");
    assert_eq!(*told.lock().unwrap(), (0..=9).map(|done| (done, 9)).collect::<Vec<_>>());
    assert!(names.iter().all(|name| made(&root, "a", name).is_some()));
}

/// The Studio shows them all: the same ones in the same order each time.
#[test]
fn what_is_wrong_is_told_in_the_order_of_the_liveries() {
    let root = root("order");
    install(&root, "a", &[("l0", livery("fox", "#000000")), ("l1", livery("wolf", "#000001")), ("l2", livery("fox", "#000002"))]);
    install(&root, "b", &[("l0", livery("fox", "#000003"))]);
    // The one that was begun last is done first.
    let paint = |_: Source, livery: &Livery, _: &Path| {
        let last: u64 = livery.base[1..].parse().unwrap();
        std::thread::sleep(Duration::from_millis(100 * (3 - last)));
        Err(CoreError::new(E_LIVERY_CAR, livery.base.clone()).into())
    };
    let mut files = |id: &str| car_files(id, BODY);
    let found = prepare_with(&profile(&root), &root.join("cache"), &Job::default(), Painter { files: &mut files, paint: &paint, at_once: 3 });
    let short: Vec<_> = found.iter().map(|p| (p.mod_id.as_str(), p.id.as_deref().unwrap(), p.code.as_str())).collect();
    assert_eq!(short, [("a", "l0", E_LIVERY_CAR), ("a", "l1", "E_PSP_NO_CAR"), ("a", "l2", E_LIVERY_CAR), ("b", "l0", E_LIVERY_CAR)]);
}

/// The whole way, with the player's game.
#[test]
fn a_car_of_the_real_game_is_painted() {
    let Some(game) = std::env::var_os("GT_PSP_GAME").map(PathBuf::from) else { return eprintln!("GT_PSP_GAME is not set") };
    let root = root("real");
    let sha = carread::car_files(&game, "integra_r_98").unwrap().sha256();
    let text = livery("integra_r_98", "#1c4fa0").replace(&gtcore::sha256_hex(BODY), &sha);
    install(&root, "a", &[("one", text + "[[layer]]\nkind = \"text\"\ntext = \"GT\"\ncolour = \"#e06010\"\nposition = [0.85, 0.62, 0]\ndirection = [1, 0, 0]\nsize = [1.3, 0.26]\n")]);
    // Stopped while it is painted: no problem, and no car.
    let cancel = Arc::new(AtomicBool::new(false));
    let job = Job::with_cancel(cancel.clone(), {
        let cancel = cancel.clone();
        move |_, _| cancel.store(true, Ordering::Relaxed)
    });
    assert_eq!(prepare(&profile(&root), &game, &root.join("cache"), &Layouts::here(), &job), []);
    assert!(made(&root, "a", "one").is_none());
    let started = std::time::Instant::now();
    assert_eq!(prepare(&profile(&root), &game, &root.join("cache"), &Layouts::here(), &Job::default()), []);
    let first = started.elapsed();
    let car = made(&root, "a", "one").unwrap();
    gtcar::check(&fs::read(car.join("car.gtcar")).unwrap()).unwrap();
    gtcar::check(&fs::read(car.join("car.race.gtcar")).unwrap()).unwrap();
    let started = std::time::Instant::now();
    assert_eq!(prepare(&profile(&root), &game, &root.join("cache"), &Layouts::here(), &Job::default()), []);
    println!("painted in {first:?}, the second start took {:?}", started.elapsed());
}
