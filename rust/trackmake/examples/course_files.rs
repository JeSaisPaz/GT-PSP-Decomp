//! Makes the game's files of a course and puts them where a mod has them, to try them in the game:
//!
//! `course_files OUT WHAT MODEL LABEL [reverse] [dirt] [plain] [evening]`
//!
//! WHAT is `ring`, `a-to-b` or `two-way`, the tests' own tracks, or a pack of the player's disc (`crs/c020x`): then the road is
//! taken apart into loose triangles in any order, and only those, its walls and the start line are used again.

#[path = "../tests/common/mod.rs"]
mod common;

use std::path::Path;
use std::sync::atomic::AtomicBool;
use std::time::Instant;
use trackmake::road::{Surface, Wall};
use trackmake::{Input, Scenery, Time, course, join, make};

fn main() {
    let words: Vec<String> = std::env::args().skip(1).collect();
    let [out, what, model, label, flags @ ..] = &words[..] else {
        eprintln!("course_files OUT WHAT MODEL LABEL [reverse] [dirt] [plain] [evening]");
        std::process::exit(2);
    };
    let has = |f: &str| flags.iter().any(|w| w == f);
    let mut track = match what.as_str() {
        "ring" => common::ring(),
        "a-to-b" => common::a_to_b(),
        "two-way" => common::two_way(),
        pack => common::loose(&std::fs::read(pack).unwrap()),
    };
    if has("dirt") {
        track
            .road
            .triangles
            .iter_mut()
            .filter(|t| t.surface.is_road())
            .for_each(|t| t.surface = Surface::Dirt);
    }
    let begin = Instant::now();
    let walls: Vec<Wall> = join::walls(&track.walls);
    let road = join::mesh(&track.road);
    let course =
        course::find(&road, &walls, track.start, track.finish).unwrap_or_else(|f| panic!("{f}"));
    let found = begin.elapsed();
    let mut input = Input {
        road,
        walls,
        course,
        ..Input::default()
    };
    if has("reverse") {
        input = input.reversed();
    }
    let scenery = if has("plain") {
        Scenery::Plain
    } else {
        Scenery::Ours
    };
    let time = if has("evening") {
        common::evening()
    } else {
        Time::DAY
    };
    let made =
        make(&input, &time, scenery, &AtomicBool::new(false)).unwrap_or_else(|f| panic!("{f}"));
    println!(
        "{what}: {:.0} m, climbs {:.0} m, pack {} bytes, way found in {found:.2?}, all in {:.2?}",
        made.course.length,
        made.course.climb,
        made.lit.pack.len(),
        begin.elapsed()
    );
    let put = |folder: &str, name: String, bytes: &[u8]| {
        let folder = Path::new(out).join(folder);
        std::fs::create_dir_all(&folder).unwrap();
        std::fs::write(folder.join(name), bytes).unwrap();
    };
    put("crs", format!("{model}x"), &made.lit.pack);
    put("crs", format!("{model}.ad"), &made.course.ad);
    put("crs", format!("{model}.cam"), &made.course.cam);
    put("crs", format!("{model}.cinf"), &made.course.cinf);
    put("crs", format!("{model}.envptr"), &made.lit.envptr);
    if let Some(light) = &made.lit.light {
        put("crs", format!("{model}.light"), light);
    }
    put(
        "piece_gt5m/course_map_race",
        format!("{label}.bin"),
        &made.course.map_ribbon,
    );
    put(
        "piece_gt5m/course_map_race",
        format!("{label}.img"),
        &made.course.map_picture,
    );
}
