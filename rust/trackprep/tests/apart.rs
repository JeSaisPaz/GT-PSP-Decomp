//! The maker in its helper: this program is also the helper.

mod common;

use std::path::PathBuf;
use std::sync::atomic::{AtomicBool, Ordering};
use std::time::{Duration, Instant};

use common::{Temp, of, put, roads};
use gtcore::job::{E_CANCELLED, Job};
use gttrack::{Reader, Surface};
use trackmake::{Input, Scenery, make_course};
use trackprep::{E_TRACK_IO, E_TRACK_ROAD, HELPER_MODE, helper_main, make_apart};

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    if args.first().is_some_and(|mode| mode == HELPER_MODE) {
        std::process::exit(helper_main(&args[1..]));
    }
    let tests: [(&str, fn()); 5] = [
        ("both_ways_at_every_time", both_ways_at_every_time),
        ("from_a_to_b", from_a_to_b),
        ("a_road_that_cannot_be_driven", a_road_that_cannot_be_driven),
        ("it_stops_at_once", it_stops_at_once),
        ("no_helper_is_no_verdict", no_helper_is_no_verdict),
    ];
    for (name, test) in tests {
        if args
            .iter()
            .all(|a| a.starts_with('-') || name.contains(a.as_str()))
        {
            let begun = Instant::now();
            test();
            println!(
                "test {name} ... ok ({:.1} s)",
                begun.elapsed().as_secs_f64()
            );
        }
    }
}

fn here() -> PathBuf {
    std::env::current_exe().unwrap()
}

fn both_ways_at_every_time() {
    let temp = Temp::new("both");
    let mut track = of(&roads::ring(), &temp.0);
    track.facts.reverse = true;
    let file = Reader::open(put(&track, &temp.0, "m", "ring")).unwrap();
    let made = make_apart(&here(), &file, &Job::default()).unwrap();
    assert_eq!(made.len(), 2);
    for layout in &made {
        assert_eq!(layout.times.len(), 2);
        let [day, night] = &layout.times[..] else {
            unreachable!()
        };
        assert!(day.pack.starts_with(b"PACL") && day.light.starts_with(b"gtlight1"));
        assert!(day.pack != night.pack && day.envptr != night.envptr && day.light != night.light);
        assert!((15.0..40.0).contains(&layout.climb), "{}", layout.climb);
    }
    assert_ne!(made[0].ad, made[1].ad);
    // The same as without the helper, but for the lines: those are the track's.
    let direct = Input {
        road: track.road.clone(),
        walls: track.walls.clone(),
        course: track.course.clone(),
        ..Input::default()
    };
    let make = |input: &Input| make_course(input, Scenery::Ours, &AtomicBool::new(false)).unwrap();
    assert_eq!(made[1].map_ribbon, make(&direct.reversed()).map_ribbon);
    assert_eq!(made[1].ad, make(&direct.reversed()).ad);
    assert_eq!(made[0].cam, make(&direct).cam);

    // The author's line counts: here along the left edge.
    let mut left = track.clone();
    for (point, cross) in left.lines[0].solved.iter_mut().zip(&track.course.across) {
        point.place = std::array::from_fn(|k| 0.6 * cross.left[k] + 0.4 * cross.middle[k]);
    }
    let file = Reader::open(put(&left, &temp.0, "m", "left")).unwrap();
    let other = make_apart(&here(), &file, &Job::default()).unwrap();
    assert_ne!(other[0].ad, made[0].ad);
    assert_eq!(other[1].ad, made[1].ad);
}

fn from_a_to_b() {
    let temp = Temp::new("open");
    let track = of(&roads::a_to_b(), &temp.0);
    let file = Reader::open(put(&track, &temp.0, "m", "hill")).unwrap();
    assert!(file.track().course.open);
    let made = make_apart(&here(), &file, &Job::default()).unwrap();
    assert!(made.len() == 1 && made[0].times.len() == 2);
}

fn a_road_that_cannot_be_driven() {
    let temp = Temp::new("hole");
    let mut track = of(&roads::ring(), &temp.0);
    // A hole right across it, far from the start.
    let at = track.course.across[track.course.across.len() / 2].middle;
    let points = track.road.points.clone();
    track.road.triangles.retain(|t| {
        let near = |c: u32| {
            let p = points[c as usize];
            (p[0] - at[0]).hypot(p[2] - at[2]) < 15.0
        };
        t.surface == Surface::Grass || !t.corners.into_iter().any(near)
    });
    let file = Reader::open(put(&track, &temp.0, "m", "hole")).unwrap();
    let refused = make_apart(&here(), &file, &Job::default()).unwrap_err();
    assert_eq!(refused.error.code, E_TRACK_ROAD);
    assert!(
        refused.always && refused.error.message.contains("(at x"),
        "{}",
        refused.error
    );
}

fn it_stops_at_once() {
    let temp = Temp::new("stop");
    let file = Reader::open(put(&of(&roads::ring(), &temp.0), &temp.0, "m", "ring")).unwrap();
    let job = Job::default();
    let cancel = job.cancel.clone();
    let begun = Instant::now();
    std::thread::scope(|threads| {
        threads.spawn(|| {
            std::thread::sleep(Duration::from_millis(100));
            cancel.store(true, Ordering::Relaxed);
        });
        let refused = make_apart(&here(), &file, &job).unwrap_err();
        assert_eq!(refused.error.code, E_CANCELLED);
        assert!(!refused.always);
    });
    assert!(
        begun.elapsed() < Duration::from_secs(2),
        "{:?}",
        begun.elapsed()
    );
}

fn no_helper_is_no_verdict() {
    let temp = Temp::new("none");
    let file = Reader::open(put(&of(&roads::ring(), &temp.0), &temp.0, "m", "ring")).unwrap();
    for program in [temp.0.join("nothing"), PathBuf::from("/bin/true")] {
        let refused = make_apart(&program, &file, &Job::default()).unwrap_err();
        assert!(
            refused.error.code == E_TRACK_IO && !refused.always,
            "{refused:?}"
        );
    }
}
