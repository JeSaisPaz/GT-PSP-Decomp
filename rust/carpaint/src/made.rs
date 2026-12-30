//! The cars of mods' liveries. A mod holds only the livery (`gtcore::livery`); before the game starts, each is painted on
//! the car from the player's own game, or on that of another mod which is on, and kept for the next start (`gtcore::kept`;
//! in the game `made_car_folder` of `runtime/mod/mod_host.cpp`).

use std::fs;
use std::panic::{AssertUnwindSafe, catch_unwind};
use std::path::{Path, PathBuf};
use std::sync::Mutex;
use std::thread;

use carread::Game;
use gtcore::job::{E_CANCELLED, Job};
use gtcore::kept::{Kept, Key};
use gtcore::launch::LaunchPlan;
use gtcore::livery::{self, E_LIVERY, Livery};
use gtcore::{CoreError, ResolvedProfile, Result};
use serde::Serialize;

use crate::layouts::{E_LAYOUT_FAILED, E_LAYOUT_LATER, E_LAYOUT_SLOW, Layouts};
use crate::problem::E_IO;
use crate::{PAINTER, PaintedCar, Source, find, paint_livery};

pub const E_LIVERY_CAR: &str = "E_LIVERY_CAR";
/// Its car is not there, or another one than it was made for.
pub const E_LIVERY_OTHER_CAR: &str = "E_LIVERY_OTHER_CAR";
/// The painted car could not be written: the disk may be full.
pub const E_LIVERY_IO: &str = "E_LIVERY_IO";
/// Its car takes too long on this PC: tried again the next day.
pub const E_LIVERY_SLOW: &str = "E_LIVERY_SLOW";
/// The time for the cars of mods was over: the next start goes on with it.
pub const E_LIVERY_LATER: &str = "E_LIVERY_LATER";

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
    pub files: &'a mut (dyn FnMut(&str) -> Result<Source> + Send),
    pub paint: &'a (dyn Fn(Source, &Livery, &Path) -> std::result::Result<PaintedCar, Refused> + Sync),
    /// So many cars are painted at once.
    pub at_once: usize,
}

/// Why a car was not painted.
pub struct Refused {
    pub error: CoreError,
    pub again: Again,
}

/// For which cars the next starts say the same without trying.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Again {
    None,
    /// This car with this livery.
    Livery,
    /// This car of a mod with any livery.
    Car,
}

impl From<CoreError> for Refused {
    fn from(error: CoreError) -> Self {
        Self { error, again: Again::None }
    }
}

/// Paints what `plan`'s game needs and has not, and says what is not in the game. `Err` only when the player stopped it.
pub fn prepare_launch(plan: &LaunchPlan, data: &Path, layouts: &Layouts, job: &Job) -> Result<Vec<LiveryProblem>> {
    let Some(cache) = &plan.made_dir else {
        // The mods with liveries may be off for good.
        Kept { folder: &data.join("liveries"), io: E_LIVERY_IO }.forget();
        return Ok(Vec::new());
    };
    let path = Path::new(&plan.profile_resolved_path);
    let failed = |e: String| CoreError::new(E_LIVERY_IO, format!("{}: {e}", path.display()));
    let text = fs::read(path).map_err(|e| failed(e.to_string()))?;
    let profile: ResolvedProfile = serde_json::from_slice(&text).map_err(|e| failed(e.to_string()))?;
    let problems = prepare(&profile, &data.join("disc"), Path::new(cache), layouts, job);
    job.check()?;
    Ok(problems)
}

/// Paints the liveries of `plan`'s mods on the cars of `game` into `cache`, but for those that are there. One that cannot
/// be painted is named and leaves the others on, in the order of the mods and their liveries. Stops when `job` is cancelled.
pub fn prepare(plan: &ResolvedProfile, game: &Path, cache: &Path, layouts: &Layouts, job: &Job) -> Vec<LiveryProblem> {
    let said = |e: carread::Error| CoreError::new(&e.code, e.message);
    let mut opened: Option<std::result::Result<Game, CoreError>> = None;
    let mut game = |car: &str| {
        let game = opened.get_or_insert_with(|| Game::open(game).map_err(said));
        game.as_mut().map_err(|e| e.clone())?.car_files(car).map_err(said)
    };
    let folder = |id: &str| plan.mods.iter().find(|m| m.id == id).map(|m| PathBuf::from(&m.path));
    let mut files = |car: &str| find(car, &folder, &mut game);
    let paint = |files: Source, livery: &Livery, folder: &Path| {
        paint_livery(files, livery, folder, layouts, job).map_err(|problems| {
            let (code, again) = match &*problems.first().map(|p| p.code.clone()).unwrap_or_default() {
                E_LIVERY_OTHER_CAR => (E_LIVERY_OTHER_CAR, Again::Livery),
                E_LAYOUT_LATER => (E_LIVERY_LATER, Again::None),
                E_LAYOUT_SLOW => (E_LIVERY_SLOW, Again::Car),
                E_LAYOUT_FAILED | E_IO | E_CANCELLED => (E_LIVERY_CAR, Again::None),
                _ => (E_LIVERY_CAR, Again::Livery),
            };
            let why: Vec<String> = problems.into_iter().map(|p| p.message).collect();
            Refused { error: CoreError::new(code, why.join(" ")), again }
        })
    };
    prepare_with(plan, cache, job, Painter { files: &mut files, paint: &paint, at_once: at_once() })
}

/// Half the cores: the player goes on using his PC. Four cars at once take up to 1 GB, one up to 360 MB.
fn at_once() -> usize {
    (thread::available_parallelism().map_or(1, usize::from) / 2).clamp(1, 4)
}

pub fn prepare_with(plan: &ResolvedProfile, cache: &Path, job: &Job, painter: Painter<'_>) -> Vec<LiveryProblem> {
    let kept = Kept { folder: cache, io: E_LIVERY_IO };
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
                kept.unpoint_all(&m.id);
                problems.push((places.next(), problem(None, e)));
                continue;
            }
        };
        for livery in liveries {
            if job.check().is_err() {
                return problems.into_iter().map(|(_, problem)| problem).collect();
            }
            let place = places.next();
            let found = car_of(&livery, painter.files).and_then(|files| Ok((key(&files, &livery, folder)?, files)));
            match found.and_then(|(key, files)| if kept.whole(&key) { Ok((key, true)) } else { tried(&kept, &key, &files).map(|()| (key, false)) }) {
                Ok((key, true)) => {
                    if let Err(e) = kept.point(&m.id, &livery.id, &key) {
                        problems.push((place, problem(Some(&livery), e)));
                    }
                }
                Ok((key, false)) => missing.push((place, key, folder, livery, m)),
                Err(e) => {
                    kept.unpoint(&m.id, &livery.id);
                    problems.push((place, problem(Some(&livery), e)));
                }
            }
        }
    }
    // Their time is counted from the first one on.
    missing.sort_by_key(|(.., livery, _)| livery.of_mod().is_none());
    // First, for its room on the disk.
    kept.forget();
    let total = missing.len() as u64;
    if total > 0 {
        job.report(0, total);
    }
    let Painter { files, paint, at_once } = painter;
    let (files, missing, done, problems) = (Mutex::new(files), Mutex::new(missing.into_iter()), Mutex::new(0), Mutex::new(problems));
    let unkept: Mutex<Option<CoreError>> = Mutex::new(None);
    let work = || {
        while job.check().is_ok() {
            let Some((place, key, folder, livery, m)) = missing.lock().unwrap().next() else { return };
            // What cannot be kept is not worth painting.
            let before = unkept.lock().unwrap().clone();
            let made = before.map_or(Ok(()), Err).and_then(|()| {
                let files = (files.lock().unwrap())(&livery.car)?;
                // Another livery's car may have been this one.
                tried(&kept, &key, &files)?;
                let of_car = car_key(&files);
                // A fault of the painter's own takes one car out, not the game.
                let car = catch_unwind(AssertUnwindSafe(|| paint(files, &livery, folder))).unwrap_or_else(|fault| {
                    let why = fault.downcast_ref::<String>().map(String::as_str).or(fault.downcast_ref::<&str>().copied()).unwrap_or("it has no reason");
                    Err(CoreError::new(E_LIVERY_CAR, format!("the painter stopped with a fault of its own: {why}")).into())
                });
                let car = car.map_err(|Refused { error, again }| {
                    let of = match again {
                        Again::None => None,
                        Again::Livery => Some(&key),
                        Again::Car => of_car.as_ref(),
                    };
                    if let Some(of) = of {
                        kept.failed_for(of, &error);
                    }
                    error
                })?;
                keep(&kept, &key, &car).and_then(|()| kept.point(&m.id, &livery.id, &key)).inspect_err(|e| *unkept.lock().unwrap() = Some(e.clone()))
            });
            if let Err(e) = made {
                kept.unpoint(&m.id, &livery.id);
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

/// The car of a mod with any livery.
fn car_key(source: &Source) -> Option<String> {
    let Source::Mod(car) = source else { return None };
    let mut hash = Key::new(PAINTER);
    car.bytes().for_each(|bytes| hash.add(bytes));
    Some(hash.text())
}

/// `Err` when an earlier start could not paint it.
fn tried(kept: &Kept<'_>, key: &str, source: &Source) -> Result<()> {
    kept.tried_slow(key, E_LIVERY_SLOW)?;
    car_key(source).map_or(Ok(()), |key| kept.tried_slow(&key, E_LIVERY_SLOW))
}

/// The files of the car the livery was made on. Every player has the same cars of the game; that of a mod changes with the
/// mod, and is painted as it is now.
fn car_of(livery: &Livery, files: &mut dyn FnMut(&str) -> Result<Source>) -> Result<Source> {
    let files = files(&livery.car)?;
    let sha256 = files.sha256();
    if livery.of_mod().is_none() && sha256 != livery.car_sha256 {
        let message = format!("it was made on another version of the car {}: this game's has the car_sha256 {sha256}", livery.car);
        return Err(CoreError::new(E_LIVERY_OTHER_CAR, message));
    }
    Ok(files)
}

/// The hash of all that a painted car is made from.
fn key(source: &Source, livery: &Livery, folder: &Path) -> Result<String> {
    let mut hash = Key::new(PAINTER);
    let mut add = |bytes: &[u8]| hash.add(bytes);
    match source {
        Source::Game(files) => {
            add(serde_json::to_string(&(&files.car, &files.stance)).expect("a car is plain data").as_bytes());
            [&files.body, &files.wheel, &files.race_body, &files.race_wheel, &files.info].into_iter().for_each(|bytes| add(bytes));
        }
        Source::Mod(car) => {
            add(car.name.as_bytes());
            car.bytes().for_each(&mut add);
        }
    }
    add(livery.render().as_bytes());
    for file in livery.layers.iter().filter_map(|layer| layer.file.as_deref()) {
        add(&fs::read(folder.join(file)).map_err(|e| CoreError::new(E_LIVERY, format!("{file}: {e}")))?);
    }
    Ok(hash.text())
}

fn keep(kept: &Kept<'_>, key: &str, car: &PaintedCar) -> Result<()> {
    let named = |start: &str, paints| -> Vec<(String, &[u8])> {
        let paints: &Vec<(String, Vec<u8>)> = paints;
        paints.iter().map(|(end, bytes)| (format!("{start}{end}"), &bytes[..])).collect()
    };
    let mut files = vec![("car.gtcar".to_string(), &car.model[..]), ("car.png".into(), &car.picture)];
    files.extend(car.race_model.as_deref().map(|bytes| ("car.race.gtcar".to_string(), bytes)));
    files.extend(named("car", &car.paints));
    files.extend(named("car.race", &car.race_paints));
    files.extend(car.race_game.as_deref().map(|bytes| ("car.race.psp".to_string(), bytes)));
    kept.keep(key, &files)
}
