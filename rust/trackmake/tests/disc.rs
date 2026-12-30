//! Roads of the player's own disc, from loose triangles. Without its files there is nothing to try.

mod common;

use std::path::Path;
use std::sync::atomic::AtomicBool;
use trackmake::{Input, Scenery, Time, course, join, make};

#[test]
fn the_games_own_roads_come_back_from_loose_triangles() {
    let disc = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../extracted/vol/crs");
    if !disc.is_dir() {
        println!("skipped: no files of the game in {}", disc.display());
        return;
    }
    // A short one, and one that crosses under itself.
    for (name, length) in [("c041", 765.0), ("c020", 5808.0)] {
        let track = common::loose(&std::fs::read(disc.join(format!("{name}x"))).unwrap());
        let (road, walls) = (join::mesh(&track.road), join::walls(&track.walls));
        let course = course::find(&road, &walls, track.start, None)
            .unwrap_or_else(|fault| panic!("{name}: {fault}"));
        let input = Input {
            road,
            walls,
            course,
            ..Input::default()
        };
        let ways = match name {
            "c041" => vec![input.reversed(), input],
            _ => vec![input],
        };
        for input in ways {
            let made = make(&input, &Time::DAY, Scenery::Plain, &AtomicBool::new(false))
                .unwrap_or_else(|fault| panic!("{name}: {fault}"));
            assert!(
                (made.course.length - length).abs() < 0.005 * length,
                "{name}: {} m",
                made.course.length
            );
        }
    }
}
