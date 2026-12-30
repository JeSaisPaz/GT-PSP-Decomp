//! The race tracks of mods. A mod holds only the track (`gttrack`); before the game starts, the road, lines and
//! cameras are written in the game's own format, and kept for the next start (`gtcore::kept`): `<mod id>.<track id>.txt`
//! in the cache folder names the folder that holds
//!
//! - `track.json`: what the menus and the race need to know;
//! - `forward/`, and `reverse/` when the track is driven backwards too: `course.ad`, `.cam` and `.cinf`, `map.bin` and
//!   `.img`, and for each time of day `t0`, `t1`, ... its `.pack`, `.envptr` and `.light` (the one of our renderer);
//! - `map.png`, `image.png`, `logo.png`: the menus' pictures; only the first is always there.

mod apart;

use std::collections::{BTreeMap, BTreeSet};
use std::fs;
use std::io;
use std::path::{Path, PathBuf};
use std::sync::Mutex;
use std::thread;
use std::time::{SystemTime, UNIX_EPOCH};

use gtcore::job::Job;
use gtcore::kept::{Kept, Key};
use gtcore::launch::LaunchPlan;
use gtcore::profile::ResolvedMod;
use gtcore::{CoreError, ResolvedProfile, Result, stamp, track};
use gttrack::{Ground, Image, Names, Reader, Section};
use serde::Serialize;

pub use apart::{HELPER_MODE, Lit, Made, helper_main, make_apart};

/// The track file is damaged or breaks a rule of the format.
pub const E_TRACK_FILE: &str = "E_TRACK_FILE";
/// The game cannot use this road: the message is for its author.
pub const E_TRACK_ROAD: &str = "E_TRACK_ROAD";
/// It takes too long to make.
pub const E_TRACK_TIME: &str = "E_TRACK_TIME";
/// Its files could not be read or written.
pub const E_TRACK_IO: &str = "E_TRACK_IO";
/// There is no room on the disk for them.
pub const E_TRACK_ROOM: &str = "E_TRACK_ROOM";

/// Tracks made by another number are made anew: what this crate writes, and `trackmake`'s own.
const VERSION: u32 = 1 << 16 | trackmake::make::VERSION;
/// The most the track cache holds: 78 tracks of about 6.6 MB fit many times over.
const CACHE_ROOM: u64 = 4 << 30;

/// A track that is not in the game this time.
#[derive(Debug, Clone, PartialEq, Eq, Serialize)]
pub struct TrackProblem {
    pub mod_id: String,
    /// The mod's name.
    pub name: String,
    /// The track's id, the name of its file.
    pub id: String,
    /// Its names by language; none when its file cannot be read.
    pub track: Option<Names>,
    pub code: String,
    pub message: String,
    /// With [`E_TRACK_ROOM`].
    pub room: Option<Room>,
}

/// Bytes on the disk.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize)]
pub struct Room {
    pub need: u64,
    pub free: u64,
}

/// Why the game's files of a track were not made.
#[derive(Debug, Clone)]
pub struct Refused {
    pub error: CoreError,
    /// The next starts say the same without trying: this file with this maker ends like that each time.
    pub always: bool,
}

/// Makes the files of a track, forward and, if it has that, in reverse.
pub type Make<'a> = dyn Fn(&Reader, &Job) -> Result<Vec<Made>, Refused> + Sync + 'a;

/// How the files of a track are made and kept.
pub struct Maker<'a> {
    /// What another number made is made anew.
    pub version: u32,
    pub make: &'a Make<'a>,
    /// Free bytes of the disk a folder is on.
    pub free: &'a (dyn Fn(&Path) -> io::Result<u64> + Sync),
    /// So many tracks are made at once.
    pub at_once: usize,
}

/// Makes what `plan`'s game needs and has not, and says what is not in the game. `program` ends with [`helper_main`]
/// when its first argument is [`HELPER_MODE`]. `Err` only when the player stopped it.
pub fn prepare_launch(
    plan: &LaunchPlan,
    data: &Path,
    program: &Path,
    job: &Job,
) -> Result<Vec<TrackProblem>> {
    let Some(cache) = &plan.tracks_dir else {
        // The mods with tracks may be off for good.
        Kept {
            folder: &data.join("tracks"),
            io: E_TRACK_IO,
        }
        .forget();
        return Ok(Vec::new());
    };
    let path = Path::new(&plan.profile_resolved_path);
    let failed = |e: String| CoreError::new(E_TRACK_IO, format!("{}: {e}", path.display()));
    let text = fs::read(path).map_err(|e| failed(e.to_string()))?;
    let profile: ResolvedProfile =
        serde_json::from_slice(&text).map_err(|e| failed(e.to_string()))?;
    let maker = Maker {
        version: VERSION,
        make: &|track, job| make_apart(program, track, job),
        free: &|folder| fs4::available_space(folder),
        at_once: at_once(),
    };
    let problems = prepare(&profile.mods, Path::new(cache), &maker, job);
    job.check()?;
    Ok(problems)
}

/// Half the cores: the player goes on using his PC. A track takes 100 to 300 MB.
fn at_once() -> usize {
    (thread::available_parallelism().map_or(1, usize::from) / 2).clamp(1, 4)
}

/// One track of a mod.
struct Found<'a> {
    of: &'a ResolvedMod,
    id: String,
    path: PathBuf,
}

impl Found<'_> {
    fn problem(&self, track: Option<Names>, why: Why) -> TrackProblem {
        TrackProblem {
            mod_id: self.of.id.clone(),
            name: self.of.name.clone(),
            id: self.id.clone(),
            track,
            code: why.error.code,
            message: why.error.message,
            room: why.room,
        }
    }

    fn open(&self) -> Result<Reader> {
        Reader::open(&self.path).map_err(|fault| file_error(&fault))
    }

    fn outside_name(&self) -> String {
        format!("{}:{}", self.of.id, self.id)
    }

    /// The hash of all its files are made from.
    fn key(&self, track: &Reader, version: u32) -> String {
        let mut key = Key::new(version);
        key.add(self.outside_name().as_bytes());
        key.add(&track.key());
        key.text()
    }
}

fn names(track: &Reader) -> Names {
    track.track().facts.names.clone()
}

struct Why {
    error: CoreError,
    room: Option<Room>,
}

impl From<CoreError> for Why {
    fn from(error: CoreError) -> Self {
        Self { error, room: None }
    }
}

fn file_error(fault: &gttrack::Fault) -> CoreError {
    let code = match fault {
        gttrack::Fault::Refused(_) => E_TRACK_FILE,
        gttrack::Fault::Io(_) | gttrack::Fault::Cancelled => E_TRACK_IO,
    };
    CoreError::new(code, fault.to_string())
}

/// The tracks of `mods`, each mod's by their names: those in its folder, and those converted from the player's disc.
fn tracks(mods: &[ResolvedMod]) -> Vec<Found<'_>> {
    let mut all = Vec::new();
    for of in mods {
        let mut own = BTreeMap::new();
        // The mod's own file counts before a converted one of the same name.
        for folder in [Some(&of.path), of.converted.as_ref()]
            .into_iter()
            .flatten()
        {
            let folder = Path::new(folder).join(track::FOLDER);
            for entry in fs::read_dir(folder).into_iter().flatten().flatten() {
                let (name, path) = (entry.file_name(), entry.path());
                let name = format!("{}{}", track::FOLDER, name.to_string_lossy());
                if let Some(id) = track::id(&name).filter(|_| path.is_file()) {
                    own.entry(id.to_string()).or_insert(path);
                }
            }
        }
        all.extend((own.into_iter()).take(track::MAX_TRACKS).map(|(id, path)| Found { of, id, path }));
    }
    all
}

/// Makes the tracks of `mods` into `cache`, but for those that are there. One that cannot be made is named and leaves
/// the others on. Stops when `job` is cancelled.
pub fn prepare(
    mods: &[ResolvedMod],
    cache: &Path,
    maker: &Maker<'_>,
    job: &Job,
) -> Vec<TrackProblem> {
    let kept = Kept {
        folder: cache,
        io: E_TRACK_IO,
    };
    let mut per_mod: BTreeMap<&str, usize> = BTreeMap::new();
    let found: Vec<Found<'_>> = (tracks(mods).into_iter())
        .filter(|one| {
            let seen = per_mod.entry(one.of.id.as_str()).or_default();
            *seen += 1;
            *seen <= track::MAX_TRACKS
        })
        .collect();
    let mut problems = Vec::new();
    let mut missing = Vec::new();
    for (place, one) in found.iter().enumerate() {
        if job.check().is_err() {
            break;
        }
        let (known, there) = match one.open() {
            Ok(track) => {
                let key = one.key(&track, maker.version);
                let there = if kept.whole(&key) {
                    kept.point(&one.of.id, &one.id, &key).map(|()| true)
                } else {

                    kept.tried_slow(&key, E_TRACK_TIME).map(|()| false)
                };
                (Some(track), there)
            }
            Err(error) => (None, Err(error)),
        };
        match there {
            Ok(true) => {}
            Ok(false) => missing.push((place, one)),
            Err(error) => {
                kept.unpoint(&one.of.id, &one.id);
                let known = known.map(|known| names(&known));
                problems.push((place, one.problem(known, error.into())));
            }
        }
    }
    // First, for its room on the disk.
    kept.forget();
    let total = missing.len() as u64;
    if total > 0 {
        job.report(0, total);
    }
    let (missing, done, problems) = (
        Mutex::new(missing.into_iter()),
        Mutex::new(0),
        Mutex::new(problems),
    );
    // One is written at a time: the free room counts for the next one.
    let disk = Mutex::new(());
    let work = || {
        while job.check().is_ok() {
            let Some((place, one)) = missing.lock().unwrap().next() else {
                return;
            };
            let made = one
                .open()
                .map_err(|error| Box::new(one.problem(None, error.into())))
                .and_then(|track| {
                    make_one(one, &track, &kept, maker, &disk, job)
                        .map_err(|why| Box::new(one.problem(Some(names(&track)), why)))
                });
            if let Err(problem) = made {
                kept.unpoint(&one.of.id, &one.id);
                // Not made because the player stopped it.
                if job.check().is_err() {
                    return;
                }
                problems.lock().unwrap().push((place, *problem));
            }
            let mut done = done.lock().unwrap();
            *done += 1;
            job.report(*done, total);
        }
    };
    thread::scope(|threads| {
        for _ in 1..maker.at_once.min(total as usize) {
            threads.spawn(work);
        }
        work();
    });
    let mut problems = problems.into_inner().unwrap();
    problems.sort_by_key(|(place, _)| *place);
    problems.into_iter().map(|(_, problem)| problem).collect()
}

fn make_one(
    one: &Found<'_>,
    track: &Reader,
    kept: &Kept<'_>,
    maker: &Maker<'_>,
    disk: &Mutex<()>,
    job: &Job,
) -> Result<(), Why> {
    let key = one.key(track, maker.version);
    let refuse = |refused: Refused| {
        // A timeout is no fault of the track: remember it for a day only (`tried_slow`).
        if (refused.always || refused.error.code == E_TRACK_TIME) && job.check().is_ok() {
            kept.failed_for(&key, &refused.error);
        }
        Why::from(refused.error)
    };
    // The game draws from this file without looking at the hashes again.
    let watched = gttrack::Job {
        cancel: &job.cancel,
        progress: &|_, _| {},
    };
    track.check(&watched).map_err(|fault| {
        let always = matches!(fault, gttrack::Fault::Refused(_));
        let error = file_error(&fault);
        refuse(Refused { error, always })
    })?;
    let layouts = (maker.make)(track, job).map_err(refuse)?;
    let files = files(&one.outside_name(), track, &layouts)?;
    let files: Vec<(String, &[u8])> = (files.iter())
        .map(|(name, bytes)| (name.clone(), &bytes[..]))
        .collect();

    let _one_at_a_time = disk.lock().unwrap();
    let need = files.iter().map(|(_, bytes)| bytes.len() as u64).sum();
    let unknown =
        |e: io::Error| CoreError::new(E_TRACK_IO, format!("{}: {e}", kept.folder.display()));
    fs::create_dir_all(kept.folder).map_err(unknown)?;
    let room = cache_room(kept.folder, need);
    if need > room {
        let error = CoreError::new(
            E_TRACK_ROOM,
            format!("its files need {need} bytes in the track cache, and {room} are free"),
        );
        return Err(Why { error, room: Some(Room { need, free: room }) });
    }
    let free = (maker.free)(kept.folder).map_err(unknown)?;
    if need > free {
        let error = CoreError::new(
            E_TRACK_ROOM,
            format!("its files need {need} bytes on this disk, and {free} are free"),
        );
        let room = Some(Room { need, free });
        return Err(Why { error, room });
    }
    kept.keep(&key, &files)?;
    kept.point(&one.of.id, &one.id, &key)?;
    Ok(())
}

/// Bytes on the disk under `path`, links not followed.
fn tree_bytes(path: &Path) -> u64 {
    let Ok(meta) = fs::symlink_metadata(path) else {
        return 0;
    };
    if meta.file_type().is_symlink() {
        return 0;
    }
    if meta.is_file() {
        return meta.len();
    }
    if !meta.is_dir() {
        return 0;
    }
    (fs::read_dir(path).into_iter().flatten().flatten())
        .map(|entry| tree_bytes(&entry.path()))
        .sum()
}

fn cache_key(name: &str) -> bool {
    name.len() == 64 && name.bytes().all(|b| matches!(b, b'0'..=b'9' | b'a'..=b'f'))
}

/// Bytes free under [`CACHE_ROOM`] after dropping the least recently used tracks that no pointer names.
fn cache_room(cache: &Path, need: u64) -> u64 {
    if need > CACHE_ROOM {
        return CACHE_ROOM;
    }
    let mut total = tree_bytes(cache);
    let entries: Vec<_> = fs::read_dir(cache).into_iter().flatten().flatten().collect();
    let pointed: BTreeSet<String> = (entries.iter())
        .filter(|entry| entry.file_name().to_string_lossy().ends_with(".txt"))
        .filter_map(|entry| fs::read_to_string(entry.path()).ok())
        .collect();
    let mut unused: Vec<(SystemTime, PathBuf, u64)> = (entries.iter())
        .filter_map(|entry| {
            let name = entry.file_name();
            let name = name.to_str()?;
            let is_dir = entry.file_type().is_ok_and(|kind| kind.is_dir());
            if !cache_key(name) || !is_dir || pointed.contains(name) {
                return None;
            }
            let dir = entry.path();
            let used = fs::metadata(dir.join("files.json"))
                .and_then(|meta| meta.modified())
                .unwrap_or(UNIX_EPOCH);
            let bytes = tree_bytes(&dir);
            Some((used, dir, bytes))
        })
        .collect();
    unused.sort_by_key(|(used, ..)| *used);
    for (_, dir, bytes) in unused {
        if total.saturating_add(need) <= CACHE_ROOM {
            break;
        }
        if fs::remove_dir_all(&dir).is_ok() {
            total = total.saturating_sub(bytes);
        }
    }
    CACHE_ROOM.saturating_sub(total)
}

/// `track.json`.
#[derive(Serialize)]
struct Told<'a> {
    format: u32,
    /// As scripts and saves name it.
    id: &'a str,
    name: &'a Names,
    country: &'a str,
    kind: &'a str,
    surface: &'a str,
    length: f32,
    climb: f32,
    reverse: bool,
    times: Vec<ToldTime<'a>>,
    road_key: String,
}

#[derive(Serialize)]
struct ToldTime<'a> {
    id: String,
    name: &'a Names,
    lamps: bool,
}

/// What lies in the folder of a track.
fn files(id: &str, reader: &Reader, layouts: &[Made]) -> Result<Vec<(String, Vec<u8>)>> {
    let track = reader.track();
    let mut files = Vec::new();
    for (made, folder) in layouts.iter().zip(["forward", "reverse"]) {
        let mut add = |name: &str, bytes: &[u8]| {
            files.push((format!("{folder}/{name}"), bytes.to_vec()));
        };
        add("course.ad", &made.ad);
        add("course.cam", &made.cam);
        add("course.cinf", &made.cinf);
        add("map.bin", &made.map_ribbon);
        add("map.img", &made.map_picture);
        for (n, lit) in made.times.iter().enumerate() {
            add(&format!("t{n}.pack"), &lit.pack);
            add(&format!("t{n}.envptr"), &lit.envptr);
            add(&format!("t{n}.light"), &lit.light);
        }
    }
    let pictures = [Some(&track.map), track.menu.first(), track.menu.get(1)];
    let mut at = 0;
    for (image, name) in pictures.into_iter().zip(["map", "image", "logo"]) {
        let Some(image) = image else { continue };
        files.push((format!("{name}.png"), picture(reader, image, &mut at)?));
    }
    let told = Told {
        format: 1,
        id,
        name: &track.facts.names,
        country: &track.facts.country,
        kind: if track.course.open {
            "a_to_b"
        } else {
            "circuit"
        },
        surface: match track.facts.ground {
            Ground::Tarmac => "tarmac",
            Ground::Dirt => "dirt",
            Ground::Snow => "snow",
        },
        length: track.course.length,
        climb: layouts.first().map_or(0.0, |made| made.climb),
        reverse: track.facts.reverse,
        times: (track.times.iter().enumerate())
            .map(|(n, time)| ToldTime {
                id: format!("t{n}"),
                name: &time.names,
                lamps: time.lamps_on,
            })
            .collect(),
        road_key: (reader.road_key().iter())
            .map(|b| format!("{b:02x}"))
            .collect(),
    };
    let told = serde_json::to_vec_pretty(&told).expect("texts and numbers");
    files.push(("track.json".to_string(), told));
    Ok(files)
}

/// A picture of the file as PNG. `at`: where its pixels begin; then where the next one's do.
fn picture(reader: &Reader, image: &Image, at: &mut u64) -> Result<Vec<u8>> {
    let pixels = read(reader, Section::Flat, *at, image.data.len)?;
    *at += image.data.len;
    let mut out = Vec::new();
    let mut encoder = png::Encoder::new(&mut out, image.width, image.height);
    encoder.set_color(png::ColorType::Rgba);
    encoder.set_depth(png::BitDepth::Eight);
    let written = (encoder.write_header()).and_then(|mut to| to.write_image_data(&pixels));
    written.map_err(|e| CoreError::new(E_TRACK_FILE, e.to_string()))?;
    if reader.from_disc() {
        out = stamp::png(&out).ok_or_else(|| CoreError::new(E_TRACK_FILE, "a picture that is no PNG"))?;
    }
    Ok(out)
}

/// A range of a section, however long.
fn read(reader: &Reader, section: Section, at: u64, len: u64) -> Result<Vec<u8>> {
    let mut all = Vec::with_capacity(len as usize);
    while (all.len() as u64) < len {
        let now = (len - all.len() as u64).min(gttrack::limits::MAX_RANGE as u64);
        let piece = reader.range(section, at + all.len() as u64, now as usize);
        all.extend(piece.map_err(|fault| file_error(&fault))?);
    }
    Ok(all)
}
