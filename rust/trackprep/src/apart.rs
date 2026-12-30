//! The maker in a locked-in helper: it reads what a stranger wrote and may take long. The helper opens no file. It is
//! given the road and the skies through its pipe and answers with the game's files.
//!
//! Frames (`sandbox::write_frame`). Helper: `H` ready, `b` the next file, `c` the metres the road climbs, `E` why no
//! course can be made. Program: `q` the order, `s` the next sky. Files come in the order of [`Made`].

use std::io::{self, Read, Write};
use std::path::Path;
use std::sync::atomic::AtomicBool;
use std::time::Duration;

use gtcore::job::{E_CANCELLED, Job};
use gtcore::{CoreError, Result};
use gttrack::{Reader, Section, Track};
use sandbox::{Gone, Helper, Limits, Talk, read_frame, write_frame};
use serde::{Deserialize, Serialize};
use trackmake::sky::{SkyChoice, SkyPicture};
use trackmake::{Camera, Input, Lens, Lines, Scenery, Time, make_course, sky};

use crate::{E_TRACK_IO, E_TRACK_ROAD, E_TRACK_TIME, Refused, read};

/// The one argument, before the helper's limits, of a program that is to be [`helper_main`] and nothing else.
pub const HELPER_MODE: &str = "make-track";

/// For one track in all its layouts and times of day.
const LIMITS: Limits = Limits {
    time: Duration::from_secs(60),
    memory: 2 << 30,
};
/// The largest answer of a helper. The game takes packs of up to 6.8 MB.
const MOST: u64 = 8 << 20;
/// Farther apart, the points of a line do not say how it goes.
const GAP: f32 = 30.0;

/// The game's files of a track in one direction.
#[derive(Debug, Clone, Default, PartialEq)]
pub struct Made {
    pub ad: Vec<u8>,
    pub cam: Vec<u8>,
    pub cinf: Vec<u8>,
    pub map_ribbon: Vec<u8>,
    pub map_picture: Vec<u8>,
    /// Metres between the lowest and the highest place of the road.
    pub climb: f32,
    pub times: Vec<Lit>,
}

/// Its files at one time of day.
#[derive(Debug, Clone, Default, PartialEq)]
pub struct Lit {
    pub pack: Vec<u8>,
    pub envptr: Vec<u8>,
    pub light: Vec<u8>,
}

#[derive(Serialize, Deserialize)]
struct Order {
    layouts: Vec<Input>,
    times: Vec<Sky>,
}

#[derive(Serialize, Deserialize)]
struct Sky {
    width: usize,
    height: usize,
    turn: f32,
    exposure: f32,
    lamps: bool,
}

/// What the maker takes of a track: one input, and one more when it is driven backwards too.
fn inputs(track: &Track) -> Vec<Input> {
    let line = |input: &Input, n: usize| {
        let solved = &track.lines.get(n)?.solved;
        let across = &input.course.across;
        // The way a whole line goes, from the start line round to it or from one end to the other.
        let (from, to) = match input.course.open {
            true => (across.first()?.at, across.last()?.at),
            false => (0.0, input.course.length),
        };
        let at = (solved.iter().map(|p| p.at)).chain([to]);
        let whole = at.scan(from, |last, at| Some(at - std::mem::replace(last, at)));
        // Else the maker works out its own.
        (whole.fold(0.0, f32::max) <= GAP).then(|| Lines {
            main: solved.iter().map(|p| p.place).collect(),
            ..Lines::default()
        })
    };
    let mut forward = Input {
        road: track.road.clone(),
        walls: track.walls.clone(),
        course: track.course.clone(),
        grid: track.start.grid.map(|p| (p.at, p.ahead)).to_vec(),
        lines: None,
        cameras: (track.cameras.iter())
            .map(|c| Camera {
                at: c.at,
                target: c.target,
                lens: Lens::Degrees(c.fov),
                from: c.from,
                to: c.to,
            })
            .collect(),
    };
    let reverse = track.facts.reverse.then(|| {
        let mut back = forward.reversed();
        back.lines = line(&back, 1);
        back
    });
    forward.lines = line(&forward, 0);
    [Some(forward), reverse].into_iter().flatten().collect()
}

/// The game's files of `track`, forward and, if it has that, in reverse. `program` ends with [`helper_main`] when its
/// first argument is [`HELPER_MODE`].
pub fn make_apart(program: &Path, track: &Reader, job: &Job) -> Result<Vec<Made>, Refused> {
    let order = Order {
        layouts: inputs(track.track()),
        times: (track.track().times.iter())
            .map(|time| Sky {
                width: time.sky.width as usize,
                height: time.sky.height as usize,
                turn: time.turn,
                exposure: time.exposure,
                lamps: time.lamps_on,
            })
            .collect(),
    };
    let helper = Helper {
        program: program.to_path_buf(),
        mode: HELPER_MODE.to_string(),
        container: "GTBeyond.TrackMaker".to_string(),
    };
    let stop = || job.check().is_err();
    // One that never began says nothing about the track.
    let mut ready = false;
    let end = sandbox::run(&helper, LIMITS, &stop, |input, output| {
        ready = false;
        match serve(input, output, &order, track, &mut ready) {
            Ok(end) => Talk::Done(end),
            Err(_) => Talk::Silent { ready },
        }
    });
    let refused = |code, message: String, always| Refused {
        error: CoreError::new(code, message),
        always,
    };
    match end {
        Ok(made) => made,
        Err(Gone::Start(e)) => Err(refused(
            E_TRACK_IO,
            format!("{}: {e}", program.display()),
            false,
        )),
        Err(Gone::Stopped) => Err(refused(E_CANCELLED, "cancelled".into(), false)),
        Err(Gone::OutOfTime) => {
            let why = format!("it takes longer than {} seconds", LIMITS.time.as_secs());
            Err(refused(E_TRACK_TIME, why, false))
        }
        Err(Gone::Crashed) if !ready => {
            let why = "the program that makes the game's files does not start";
            Err(refused(E_TRACK_IO, why.into(), false))
        }
        Err(Gone::Crashed) => {
            let why = "the program that makes the game's files stopped with a fault of its own";
            Err(refused(E_TRACK_ROAD, why.into(), false))
        }
    }
}

fn nonsense<T>() -> io::Result<T> {
    Err(io::ErrorKind::InvalidData.into())
}

/// Speaks with the helper until it is done. Outer `Err`: it ended or talks nonsense.
fn serve(
    input: &mut dyn Write,
    output: &mut dyn Read,
    order: &Order,
    track: &Reader,
    ready: &mut bool,
) -> io::Result<Result<Vec<Made>, Refused>> {
    if !matches!(read_frame(output, 2)?, (b'H', lock) if lock.len() == 2) {
        return nonsense();
    }
    *ready = true;
    let refused = |error, always| Ok(Err(Refused { error, always }));
    write_frame(input, b'q', &serde_json::to_vec(order)?)?;
    let mut made = Vec::new();
    // A frame, or why there is none.
    let mut next = |tag: u8| -> io::Result<Result<Vec<u8>, CoreError>> {
        match read_frame(output, MOST)? {
            (b'E', why) => {
                let why: String = String::from_utf8_lossy(&why).chars().take(500).collect();
                Ok(Err(CoreError::new(E_TRACK_ROAD, why)))
            }
            (said, data) if said == tag => Ok(Ok(data)),
            _ => nonsense(),
        }
    };
    macro_rules! file {
        ($tag:literal) => {
            match next($tag)? {
                Ok(data) => data,
                Err(error) => return refused(error, true),
            }
        };
    }
    for _ in &order.layouts {
        let mut course = Made {
            ad: file!(b'b'),
            cam: file!(b'b'),
            cinf: file!(b'b'),
            map_ribbon: file!(b'b'),
            map_picture: file!(b'b'),
            ..Made::default()
        };
        let Ok(climb) = <[u8; 4]>::try_from(&file!(b'c')[..]) else {
            return nonsense();
        };
        course.climb = f32::from_le_bytes(climb);
        if !(0.0..1e5).contains(&course.climb) {
            return nonsense();
        }
        made.push(course);
    }
    let mut at = 0;
    for time in &track.track().times {
        let sky = match read(track, Section::Skies, at, time.sky.data.len) {
            Ok(sky) => sky,
            Err(error) => return refused(error, false),
        };
        at += time.sky.data.len;
        write_frame(input, b's', &sky)?;
        for course in &mut made {
            course.times.push(Lit {
                pack: file!(b'b'),
                envptr: file!(b'b'),
                light: file!(b'b'),
            });
        }
    }
    Ok(Ok(made))
}

/// All that a program does as the helper; `args` are those after [`HELPER_MODE`]. Returns the code to end with. To be
/// called first thing in `main`, before other threads.
pub fn helper_main(args: &[String]) -> i32 {
    let locked = sandbox::lock_from(args);
    let (mut input, mut output) = (io::stdin().lock(), io::stdout().lock());
    let lock = [u8::from(locked.files), u8::from(locked.network)];
    let answered = write_frame(&mut output, b'H', &lock)
        .and_then(|()| answer(&mut input, &mut output))
        .and_then(|answer| match answer {
            Ok(()) => Ok(()),
            Err(why) => write_frame(&mut output, b'E', why.as_bytes()),
        });
    i32::from(answered.is_err())
}

/// Inner `Err`: why no course can be made.
fn answer(input: &mut dyn Read, output: &mut dyn Write) -> io::Result<Result<(), String>> {
    let (_, order) = read_frame(input, u64::MAX)?;
    let order: Order = serde_json::from_slice(&order)?;
    let mut courses = Vec::new();
    for (n, layout) in order.layouts.iter().enumerate() {
        let course = match make_course(layout, Scenery::Ours, &AtomicBool::new(false)) {
            Ok(course) => course,
            Err(fault) if n == 0 => return Ok(Err(fault.to_string())),
            Err(fault) => return Ok(Err(format!("In reverse: {fault}"))),
        };
        for file in [
            &course.ad,
            &course.cam,
            &course.cinf,
            &course.map_ribbon,
            &course.map_picture,
        ] {
            write_frame(output, b'b', file)?;
        }
        write_frame(output, b'c', &course.climb.to_le_bytes())?;
        courses.push(course);
    }
    for time in &order.times {
        let (_, pixels) = read_frame(input, u64::MAX)?;
        let light: Vec<[f32; 3]> = (pixels.as_chunks::<4>().0.iter())
            .map(|pixel| shared_exponent(u32::from_le_bytes(*pixel)))
            .collect();
        drop(pixels);
        let picture = SkyPicture {
            width: time.width,
            height: time.height,
            light: &light,
        };
        let choice = SkyChoice {
            turn: time.turn,
            exposure: time.exposure,
            lamps: time.lamps,
        };
        let lit = match sky::light(&picture, &choice) {
            Ok(light) => Time::from(&light),
            Err(why) => return Ok(Err(why.to_string())),
        };
        drop(light);
        for course in &courses {
            let files = match course.at(&lit) {
                Ok(files) => files,
                Err(fault) => return Ok(Err(fault.to_string())),
            };
            for file in [&files.pack, &files.envptr, &files.light.unwrap_or_default()] {
                write_frame(output, b'b', file)?;
            }
        }
    }
    Ok(Ok(()))
}

/// A pixel of `VK_FORMAT_E5B9G9R9_UFLOAT_PACK32`.
fn shared_exponent(pixel: u32) -> [f32; 3] {
    let scale = 2.0f32.powi((pixel >> 27) as i32 - 24);
    [0, 9, 18].map(|shift| (pixel >> shift & 0x1ff) as f32 * scale)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_shared_exponent_is_read_as_the_card_reads_it() {
        // 1.0 is 256 with the exponent 16, 0.5 is 128; the largest number is 511 with 31.
        let pixel = 16 << 27 | 128 << 18 | 256;
        assert_eq!(shared_exponent(pixel), [1.0, 0.0, 0.5]);
        assert_eq!(shared_exponent(31 << 27 | 0x1ff << 9)[1], 65408.0);
    }
}
