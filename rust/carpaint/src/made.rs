//! The cars of mods' liveries. A mod holds only the livery (`gtcore::livery`); before the game starts, each is painted on
//! the car from the player's own game and kept for the next start.
//!
//! In the cache folder a car lies under the hash of all it is made from, `<sha256>/car.gtcar` and so on, and
//! `<mod id>.<livery id>.txt` names that folder to the game (`made_car_folder` in `runtime/mod/mod_host.cpp`). Several launchers may be at it.

use std::collections::BTreeMap;
use std::fs::{self, File};
use std::io::{self, Write};
use std::path::{Path, PathBuf};
use std::sync::Mutex;
use std::sync::atomic::{AtomicU32, Ordering};
use std::thread;
use std::time::{Duration, SystemTime};

use carread::{CarFiles, Game};
use gtcore::job::Job;
use gtcore::launch::LaunchPlan;
use gtcore::livery::{self, E_LIVERY, Livery};
use gtcore::settings::write_atomic;
use gtcore::{CoreError, ResolvedProfile, Result};
use serde::Serialize;
use sha2::{Digest, Sha256};

use crate::{PAINTER, PaintedCar, paint_livery};

pub const E_LIVERY_CAR: &str = "E_LIVERY_CAR";
/// Its car is a mod's, or another one than it was made for.
pub const E_LIVERY_OTHER_CAR: &str = "E_LIVERY_OTHER_CAR";
/// The painted car could not be written: the disk may be full.
pub const E_LIVERY_IO: &str = "E_LIVERY_IO";

/// The names and lengths of the other files: written last.
const LIST: &str = "files.json";
/// What no start has used for so long goes.
const KEPT: Duration = Duration::from_secs(30 * 24 * 3600);
/// A folder of a launcher that did not finish.
const UNFINISHED: Duration = Duration::from_secs(24 * 3600);

/// A livery whose car is not in the game this time.
#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
pub struct LiveryProblem {
    pub mod_id: String,
    /// The mod's name.
    pub name: String,
    /// The livery's name; none when the mod's liveries cannot be read.
    pub livery: Option<String>,
    /// The livery's id, the name of its file.
    pub id: Option<String>,
    pub code: String,
    pub message: String,
}

/// How a livery's car is read and painted.
pub struct Painter<'a> {
    pub files: &'a mut (dyn FnMut(&str) -> Result<CarFiles> + Send),
    pub paint: &'a (dyn Fn(CarFiles, &Livery, &Path) -> Result<PaintedCar> + Sync),
    /// So many cars are painted at once.
    pub at_once: usize,
}

/// Paints what `plan`'s game needs and has not. `Err` only when the player stopped it.
pub fn prepare_launch(plan: &LaunchPlan, data: &Path, job: &Job) -> Result<Vec<LiveryProblem>> {
    let Some(cache) = &plan.made_dir else {
        // The mods with liveries may be off for good.
        forget(&data.join("liveries"), SystemTime::now());
        return Ok(Vec::new());
    };
    let path = Path::new(&plan.profile_resolved_path);
    let failed = |e: String| CoreError::new(E_LIVERY_IO, format!("{}: {e}", path.display()));
    let text = fs::read(path).map_err(|e| failed(e.to_string()))?;
    let profile: ResolvedProfile = serde_json::from_slice(&text).map_err(|e| failed(e.to_string()))?;
    let problems = prepare(&profile, &data.join("disc"), Path::new(cache), job);
    job.check()?;
    Ok(problems)
}

/// Paints the liveries of `plan`'s mods on the cars of `game` into `cache`, but for those that are there. One that cannot
/// be painted is named and leaves the others on, in the order of the mods and their liveries. Stops when `job` is cancelled.
pub fn prepare(plan: &ResolvedProfile, game: &Path, cache: &Path, job: &Job) -> Vec<LiveryProblem> {
    let said = |e: carread::Error| CoreError::new(&e.code, e.message);
    let mut opened: Option<std::result::Result<Game, CoreError>> = None;
    let mut files = |car: &str| {
        let game = opened.get_or_insert_with(|| Game::open(game).map_err(said));
        game.as_mut().map_err(|e| e.clone())?.car_files(car).map_err(said)
    };
    let paint = |files: CarFiles, livery: &Livery, folder: &Path| {
        paint_livery(files, livery, folder, job).map_err(|problems| {
            let why: Vec<String> = problems.into_iter().map(|p| p.message).collect();
            CoreError::new(E_LIVERY_CAR, why.join(" "))
        })
    };
    prepare_with(plan, cache, job, Painter { files: &mut files, paint: &paint, at_once: at_once() })
}

/// Half the cores: the player goes on using his PC. Four cars at once take up to 1 GB, one up to 360 MB.
fn at_once() -> usize {
    (thread::available_parallelism().map_or(1, usize::from) / 2).clamp(1, 4)
}

pub fn prepare_with(plan: &ResolvedProfile, cache: &Path, job: &Job, painter: Painter<'_>) -> Vec<LiveryProblem> {
    let mut problems = Vec::new();
    let mut missing = Vec::new();
    let mut places = 0usize..;
    for m in &plan.mods {
        let folder = Path::new(&m.path);
        let problem = |livery: Option<&Livery>, e: CoreError| LiveryProblem {
            mod_id: m.id.clone(),
            name: m.name.clone(),
            livery: livery.map(|livery| livery.name.clone()),
            id: livery.map(|livery| livery.id.clone()),
            code: e.code,
            message: e.message,
        };
        let liveries = match livery::read(folder) {
            Ok(liveries) => liveries,
            Err(e) => {
                unpoint(cache, &m.id);
                problems.push((places.next(), problem(None, e)));
                continue;
            }
        };
        for livery in liveries {
            if job.check().is_err() {
                return problems.into_iter().map(|(_, problem)| problem).collect();
            }
            let place = places.next();
            let pointer = cache.join(format!("{}.{}.txt", m.id, livery.id));
            let found = car_of(&livery, painter.files).and_then(|files| Ok((key(&files, &livery, folder)?, files)));
            match found {
                Ok((key, _)) if whole(&cache.join(&key)) => {
                    if let Err(e) = point(&pointer, &key, cache) {
                        problems.push((place, problem(Some(&livery), e)));
                    }
                }
                Ok((key, _)) => missing.push((place, key, pointer, folder, livery, m)),
                Err(e) => {
                    let _ = fs::remove_file(&pointer);
                    problems.push((place, problem(Some(&livery), e)));
                }
            }
        }
    }
    // First, for its room on the disk.
    forget(cache, SystemTime::now());
    let total = missing.len() as u64;
    if total > 0 {
        job.report(0, total);
    }
    let Painter { files, paint, at_once } = painter;
    let (files, missing, done, problems) = (Mutex::new(files), Mutex::new(missing.into_iter()), Mutex::new(0), Mutex::new(problems));
    let unkept: Mutex<Option<CoreError>> = Mutex::new(None);
    let work = || {
        while job.check().is_ok() {
            let Some((place, key, pointer, folder, livery, m)) = missing.lock().unwrap().next() else { return };
            // What cannot be kept is not worth painting.
            let before = unkept.lock().unwrap().clone();
            let made = before.map_or(Ok(()), Err).and_then(|()| {
                let files = (files.lock().unwrap())(&livery.car)?;
                let car = paint(files, &livery, folder)?;
                keep(cache, &key, &car).and_then(|()| point(&pointer, &key, cache)).inspect_err(|e| *unkept.lock().unwrap() = Some(e.clone()))
            });
            if let Err(e) = made {
                let _ = fs::remove_file(&pointer);
                // Not painted because the player stopped it.
                if job.check().is_err() {
                    return;
                }
                let problem = LiveryProblem {
                    mod_id: m.id.clone(),
                    name: m.name.clone(),
                    livery: Some(livery.name.clone()),
                    id: Some(livery.id.clone()),
                    code: e.code,
                    message: e.message,
                };
                problems.lock().unwrap().push((place, problem));
            }
            let mut done = done.lock().unwrap();
            *done += 1;
            job.report(*done, total);
        }
    };
    thread::scope(|threads| {
        for _ in 1..at_once.min(total as usize) {
            threads.spawn(work);
        }
        work();
    });
    let mut problems = problems.into_inner().unwrap();
    problems.sort_by_key(|(place, _)| *place);
    problems.into_iter().map(|(_, problem)| problem).collect()
}

/// The files of the car the livery was made on.
fn car_of(livery: &Livery, files: &mut dyn FnMut(&str) -> Result<CarFiles>) -> Result<CarFiles> {
    if livery.of_mod().is_some() {
        return Err(CoreError::new(E_LIVERY_OTHER_CAR, "only the game's own cars can be painted yet"));
    }
    let files = files(&livery.car)?;
    let sha256 = files.sha256();
    if sha256 != livery.car_sha256 {
        let message = format!("it was made on another version of the car {}: this game's has the car_sha256 {sha256}", livery.car);
        return Err(CoreError::new(E_LIVERY_OTHER_CAR, message));
    }
    Ok(files)
}

/// The hash of all that a painted car is made from.
fn key(files: &CarFiles, livery: &Livery, folder: &Path) -> Result<String> {
    let mut hash = Sha256::new();
    let mut add = |bytes: &[u8]| {
        hash.update((bytes.len() as u64).to_le_bytes());
        hash.update(bytes);
    };
    add(&PAINTER.to_le_bytes());
    add(serde_json::to_string(&(&files.car, &files.stance)).expect("a car is plain data").as_bytes());
    for bytes in [&files.body, &files.wheel, &files.race_body, &files.race_wheel, &files.info] {
        add(bytes);
    }
    add(livery.render().as_bytes());
    for file in livery.layers.iter().filter_map(|layer| layer.file.as_deref()) {
        add(&fs::read(folder.join(file)).map_err(|e| CoreError::new(E_LIVERY, format!("{file}: {e}")))?);
    }
    Ok(hash.finalize().iter().map(|b| format!("{b:02x}")).collect())
}

/// Whether the car in `folder` is complete.
fn whole(folder: &Path) -> bool {
    let list = fs::read(folder.join(LIST)).ok().and_then(|text| serde_json::from_slice::<BTreeMap<String, u64>>(&text).ok());
    list.is_some_and(|list| list.iter().all(|(name, length)| fs::metadata(folder.join(name)).is_ok_and(|m| m.is_file() && m.len() == *length)))
}

fn failed(path: &Path, e: io::Error) -> CoreError {
    CoreError::new(E_LIVERY_IO, format!("{}: {e}", path.display()))
}

/// Writes the car beside its place and moves it there as a whole.
fn keep(cache: &Path, key: &str, car: &PaintedCar) -> Result<()> {
    static NEXT: AtomicU32 = AtomicU32::new(0);
    let place = cache.join(key);
    let part = cache.join(format!("{key}.{}-{}.part", std::process::id(), NEXT.fetch_add(1, Ordering::Relaxed)));
    let named = |start: &str, paints: &[(String, Vec<u8>)]| paints.iter().map(|(end, bytes)| (format!("{start}{end}"), bytes.clone())).collect::<Vec<_>>();
    let mut files = vec![("car.gtcar".to_string(), car.model.clone()), ("car.race.gtcar".into(), car.race_model.clone()), ("car.png".into(), car.picture.clone())];
    files.extend(named("car", &car.paints));
    files.extend(named("car.race", &car.race_paints));
    files.extend(car.race_game.clone().map(|bytes| ("car.race.psp".to_string(), bytes)));
    let list: BTreeMap<&str, u64> = files.iter().map(|(name, bytes)| (name.as_str(), bytes.len() as u64)).collect();
    let list = serde_json::to_vec(&list).expect("names and numbers");
    let write = || -> io::Result<()> {
        fs::create_dir_all(&part)?;
        // On the disk before the folder has its name: the PC may be switched off at any time.
        for (name, bytes) in files.iter().map(|(name, bytes)| (name.as_str(), &bytes[..])).chain([(LIST, &list[..])]) {
            let mut file = File::create(part.join(name))?;
            file.write_all(bytes)?;
            file.sync_all()?;
        }
        if place.exists() && !whole(&place) {
            fs::remove_dir_all(&place)?;
        }
        fs::rename(&part, &place)
    };
    let written = write();
    if written.is_err() {
        let _ = fs::remove_dir_all(&part);
        // Another launcher was first.
        if whole(&place) {
            return Ok(());
        }
    }
    written.map_err(|e| failed(&place, e))
}

/// Tells the game where the car is, and notes that it is in use.
fn point(pointer: &Path, key: &str, cache: &Path) -> Result<()> {
    let said = || fs::read(pointer).is_ok_and(|text| text == key.as_bytes());
    // Another launcher may write the same at the same moment.
    if !said() && let Err(e) = write_atomic(pointer, key.as_bytes()) && !said() {
        return Err(failed(pointer, e));
    }
    let list = cache.join(key).join(LIST);
    // Not being able to is no reason to leave the car out.
    let _ = File::options().write(true).open(&list).and_then(|file| file.set_modified(SystemTime::now()));
    Ok(())
}

/// The game must not find the cars of before for the mod.
fn unpoint(cache: &Path, mod_id: &str) {
    for path in fs::read_dir(cache).into_iter().flatten().flatten().map(|entry| entry.path()) {
        let name = path.file_name().unwrap_or_default().to_string_lossy();
        let livery = name.strip_prefix(mod_id).and_then(|rest| rest.strip_prefix('.')).and_then(|rest| rest.strip_suffix(".txt"));
        // An id of a mod may have dots, one of a livery has none.
        if livery.is_some_and(|livery| !livery.contains('.')) {
            let _ = fs::remove_file(&path);
        }
    }
}

/// Removes what no start used for [`KEPT`], what was left half written, and the names of cars that are gone.
fn forget(cache: &Path, now: SystemTime) {
    let entries = |folder: &Path| -> Vec<PathBuf> { fs::read_dir(folder).into_iter().flatten().flatten().map(|entry| entry.path()).collect() };
    let older = |path: &Path, than: Duration| {
        let changed = fs::metadata(path).and_then(|m| m.modified());
        changed.is_ok_and(|at| now.duration_since(at).is_ok_and(|age| age > than))
    };
    for path in entries(cache) {
        let name = path.file_name().unwrap_or_default().to_string_lossy().into_owned();
        let half = name.ends_with(".part") && older(&path, UNFINISHED);
        let unused = is_key(&name) && (older(&path.join(LIST), KEPT) || !path.join(LIST).is_file() && older(&path, UNFINISHED));
        if half || unused {
            let _ = fs::remove_dir_all(&path);
        }
    }
    for path in entries(cache).into_iter().filter(|path| path.extension().is_some_and(|end| end == "txt")) {
        let there = fs::read_to_string(&path).is_ok_and(|key| is_key(&key) && cache.join(key).is_dir());
        if !there {
            let _ = fs::remove_file(&path);
        }
    }
}

fn is_key(name: &str) -> bool {
    name.len() == 64 && name.bytes().all(|b| matches!(b, b'0'..=b'9' | b'a'..=b'f'))
}
