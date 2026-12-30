//! Track files that can be driven, made of the roads `trackmake` is tested with.
#![allow(dead_code)]

#[path = "../../../trackmake/tests/common/mod.rs"]
pub mod roads;

use std::collections::BTreeMap;
use std::fs;
use std::path::{Path, PathBuf};

use gttrack::{Facts, Gate, Ground, Image, Names, Pose, Source, Start, TimeOfDay, Track, write};
use trackmake::{course, join};

pub struct Temp(pub PathBuf);

impl Temp {
    pub fn new(name: &str) -> Self {
        let root = std::env::temp_dir().join(format!("trackprep-{name}-{}", std::process::id()));
        let _ = fs::remove_dir_all(&root);
        fs::create_dir_all(&root).unwrap();
        Self(root)
    }
}

impl Drop for Temp {
    fn drop(&mut self) {
        let _ = fs::remove_dir_all(&self.0);
    }
}

fn names(en: &str) -> Names {
    BTreeMap::from([("en".to_string(), en.to_string())])
}

/// `road` as a track with a day and a night. Its pictures lie in `folder`.
pub fn of(road: &roads::Track, folder: &Path) -> Track {
    let (walls, mesh) = (road.walls(), join::mesh(&road.road));
    let course = course::find(&mesh, &walls, road.start, road.finish).unwrap();
    // One file for all of them: skies of 128 x 64, a grey one and a dark one, and pixels of a map.
    let pixels = 128 * 64;
    let grey = |light: u32| (15 << 27 | light << 18 | light << 9 | light).to_le_bytes();
    let bytes: Vec<u8> = [300, 4, 511]
        .into_iter()
        .flat_map(|light| grey(light).repeat(pixels))
        .collect();
    let file = folder.join("pictures.bin");
    fs::write(&file, bytes).unwrap();
    let image = |n: u64, width: u32, height: u32| Image {
        width,
        height,
        data: Source {
            file: file.clone().into(),
            offset: n * pixels as u64 * 4,
            len: u64::from(width * height) * 4,
        },
    };
    let time = |name: &str, n: u64, lamps_on: bool| TimeOfDay {
        names: names(name),
        sky: image(n, 128, 64),
        turn: 0.0,
        exposure: 1.0,
        lamps_on,
    };
    let gate = |g: trackmake::road::Gate| Gate {
        left: g.left,
        right: g.right,
    };
    // Behind the start line, one behind the other.
    let start = course.across.iter().position(|c| c.at >= 0.0).unwrap();
    let count = course.across.len();
    let grid = std::array::from_fn(|i| {
        let place = |back: usize| course.across[(start + count - back) % count].middle;
        let (at, to) = (place(i + 1), place(i));
        let way: [f32; 3] = std::array::from_fn(|k| to[k] - at[k]);
        let long = way.iter().map(|v| v * v).sum::<f32>().sqrt();
        Pose {
            at,
            ahead: way.map(|v| v / long),
        }
    });
    let line = |course| gttrack::Line {
        fixed: Vec::new(),
        solved: trackmake::line::solve(course, &[], &Default::default())
            .into_iter()
            .map(|p| gttrack::LinePoint {
                at: p.at,
                place: p.place,
                radius: p.radius,
                speed: p.speed,
            })
            .collect(),
    };
    Track {
        facts: Facts {
            names: names("Test ring"),
            country: "JP".into(),
            ground: Ground::Tarmac,
            reverse: false,
        },
        road: mesh,
        walls,
        start: Start {
            line: gate(road.start),
            finish: road.finish.map(gate),
            grid,
            pit: Vec::new(),
        },
        lines: vec![line(&course)],
        course,
        cameras: Vec::new(),
        models: Vec::new(),
        placed: Vec::new(),
        materials: Vec::new(),
        pictures: Vec::new(),
        lamps: Vec::new(),
        times: vec![time("Day", 0, false), time("Night", 1, true)],
        map: image(2, 64, 64),
        menu: Vec::new(),
    }
}

/// Writes `track` where a mod in `mods` has it.
pub fn put(track: &Track, mods: &Path, of: &str, id: &str) -> PathBuf {
    let folder = mods.join(of).join("tracks");
    fs::create_dir_all(&folder).unwrap();
    let path = folder.join(format!("{id}.gttrack"));
    let mut out = Vec::new();
    write(track, &mut out).unwrap();
    fs::write(&path, out).unwrap();
    path
}
