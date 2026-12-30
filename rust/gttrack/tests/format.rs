mod common;

use std::path::{Path, PathBuf};
use std::sync::Arc;
use std::sync::atomic::AtomicBool;

use common::{a_to_b, ring, written};
use gttrack::limits::*;
use gttrack::*;

const DATA: &str = concat!(
    env!("CARGO_MANIFEST_DIR"),
    "/../../runtime/mod/tests/data/ring.gttrack"
);

fn scratch(name: &str) -> PathBuf {
    let dir = Path::new(env!("CARGO_TARGET_TMPDIR")).join(name);
    std::fs::create_dir_all(&dir).unwrap();
    dir
}

fn bytes(source: &Source) -> Vec<u8> {
    let file = std::fs::read(&source.file).unwrap();
    file[source.offset as usize..][..source.len as usize].to_vec()
}

/// Every large thing of a track, in one order.
fn large(track: &Track) -> Vec<Vec<u8>> {
    let meshes = track
        .models
        .iter()
        .flat_map(|m| &m.levels)
        .flat_map(|l| &l.meshes);
    (meshes.flat_map(|m| [&m.vertices, &m.indices]))
        .chain(track.pictures.iter().map(|p| &p.data))
        .chain(track.times.iter().map(|t| &t.sky.data))
        .chain(
            std::iter::once(&track.map)
                .chain(&track.menu)
                .map(|i| &i.data),
        )
        .map(bytes)
        .collect()
}

/// The track with every [`Source`] the same, so that the rest can be compared.
fn without_sources(mut track: Track) -> Track {
    let none = Source {
        file: Path::new("").into(),
        offset: 0,
        len: 0,
    };
    let meshes = track
        .models
        .iter_mut()
        .flat_map(|m| &mut m.levels)
        .flat_map(|l| &mut l.meshes);
    for mesh in meshes {
        (mesh.vertices, mesh.indices) = (none.clone(), none.clone());
    }
    track
        .pictures
        .iter_mut()
        .for_each(|p| p.data = none.clone());
    track
        .times
        .iter_mut()
        .for_each(|t| t.sky.data = none.clone());
    std::iter::once(&mut track.map)
        .chain(&mut track.menu)
        .for_each(|i| i.data = none.clone());
    track
}

/// What is written comes back, and once more gives the same bytes. The file made at the first version of the format
/// (the game's reader is tested with it) is what is written today, on every system.
#[test]
fn a_track_comes_back_as_written() {
    let dir = scratch("back");
    for (name, track) in [("ring", ring(&dir)), ("a_to_b", a_to_b(&dir))] {
        let file = written(&track);
        let path = dir.join(name);
        std::fs::write(&path, &file).unwrap();
        let reader = Reader::open(&path).unwrap();
        let mut heard = Vec::new();
        let summary = {
            let progress = std::sync::Mutex::new(&mut heard);
            let report = |done, total| progress.lock().unwrap().push((done, total));
            reader
                .check(&Job {
                    progress: &report,
                    ..Job::default()
                })
                .unwrap()
        };
        let (done, total) = *heard.last().unwrap();
        assert!(done == total && heard.is_sorted(), "{heard:?}");
        assert_eq!(summary.bytes, file.len() as u64);
        assert_eq!(summary.triangles, 8);
        assert_eq!(
            without_sources(reader.track().clone()),
            without_sources(track.clone()),
            "{name}"
        );
        assert_eq!(large(reader.track()), large(&track), "{name}");
        assert_eq!(written(reader.track()), file, "{name}: one way to write it");
        assert_eq!(write(&track, &mut Vec::new()).unwrap(), summary);
    }
    assert_eq!(
        written(&ring(&dir)),
        std::fs::read(DATA).unwrap(),
        "run `cargo run -p gttrack --example ring`"
    );

    let reader = Reader::open(DATA).unwrap();
    let vertices = reader.size(Section::Vertices);
    assert_eq!(vertices, 4 * 4 * Vertex::SIZE as u64);
    assert_eq!(
        reader.range(Section::Vertices, 36, 36).unwrap(),
        large(reader.track())[0][36..72]
    );
    assert!(reader.range(Section::Vertices, vertices - 35, 36).is_err());
    assert!(reader.range(Section::Vertices, u64::MAX, 36).is_err());
    assert!(reader.range(Section::Vertices, 0, MAX_RANGE + 1).is_err());

    let stop = std::sync::atomic::AtomicBool::new(true);
    assert!(matches!(
        reader.check(&Job {
            cancel: &stop,
            ..Job::default()
        }),
        Err(Fault::Cancelled)
    ));
}

/// Lap times belong to the road, the walls and the start: a changed picture keeps them.
#[test]
fn the_keys_tell_tracks_and_roads_apart() {
    let dir = scratch("keys");
    let keys = |change: &dyn Fn(&mut Track)| {
        let mut track = ring(&dir);
        change(&mut track);
        let path = dir.join("track");
        std::fs::write(&path, written(&track)).unwrap();
        let reader = Reader::open(&path).unwrap();
        (reader.key(), reader.road_key())
    };
    let (key, road) = keys(&|_| ());
    assert_eq!(keys(&|_| ()), (key, road));
    let scenery: [&dyn Fn(&mut Track); 3] = [
        &|t| {
            t.facts.names.insert("de".into(), "Testring".into());
        },
        &|t| t.lamps.truncate(1),
        &|t| t.times[1].exposure = 3.0,
    ];
    for change in scenery {
        let (other, same) = keys(change);
        assert!(other != key && same == road);
    }
    let ground: [&dyn Fn(&mut Track); 4] = [
        &|t| t.road.points[0][1] = 0.5,
        &|t| t.road.triangles[0].surface = Surface::Kerb,
        &|t| t.walls[1].points[3][0] += 1.0,
        &|t| t.start.grid.swap(0, 1),
    ];
    for change in ground {
        let (other, changed) = keys(change);
        assert!(other != key && changed != road);
    }
}

fn refused(track: &Track) -> String {
    match write(track, &mut std::io::sink()) {
        Err(Fault::Refused(why)) => why,
        other => panic!("not refused: {other:?}"),
    }
}

/// A source that is not there: a limit is told from its length, before anything is read.
fn unread(len: u64) -> Source {
    Source {
        file: Arc::from(Path::new("/nowhere")),
        offset: 0,
        len,
    }
}

#[test]
fn every_limit_is_refused_one_above() {
    let dir = scratch("limits");
    let base = ring(&dir);
    let refuses = |what: &str, part: &str, change: &dyn Fn(&mut Track)| {
        let mut track = base.clone();
        change(&mut track);
        let why = refused(&track);
        assert!(why.contains(part), "{what}: {why}");
    };
    let over = |n: u64| n as usize + 1;

    refuses("road corners", "PNTS", &|t| {
        t.road.points.resize(over(MAX_ROAD), [0.0; 3])
    });
    refuses("road triangles", "TRIS", &|t| {
        t.road.triangles.resize(over(MAX_ROAD), t.road.triangles[0])
    });
    refuses("walls", "WALL", &|t| {
        t.walls.resize(over(MAX_WALLS), t.walls[0].clone())
    });
    refuses("wall points", "WPTS", &|t| {
        t.walls[0]
            .points
            .resize(over(MAX_WALL_POINTS) - 32, [0.0; 3])
    });
    refuses("pit points", "PITL", &|t| {
        t.start.pit.resize(over(MAX_PIT_POINTS), [0.0; 3])
    });
    refuses("places along the course", "CRSS", &|t| {
        t.course.across.resize(over(MAX_ACROSS), t.course.across[0])
    });
    refuses("fixed points", "fixed points", &|t| {
        t.lines[0].fixed = (0..=MAX_FIXED_POINTS)
            .map(|i| Fixed {
                at: i as f32 * 0.2,
                side: 0.5,
            })
            .collect();
    });
    refuses("racing lines", "LINE", &|t| {
        t.lines.push(t.lines[0].clone())
    });
    refuses("cameras", "CAMR", &|t| {
        t.cameras.resize(over(MAX_CAMERAS), t.cameras[0])
    });
    refuses("models", "MODL", &|t| {
        t.models.resize(over(MAX_MODELS), t.models[1].clone())
    });
    refuses("versions", "versions", &|t| {
        let level = t.models[0].levels[1].clone();
        t.models[0].levels.resize(MAX_LEVELS + 1, level);
    });
    refuses("meshes", "MESH", &|t| {
        let mesh = t.models[1].levels[0].meshes[0].clone();
        t.models[1].levels[0].meshes.resize(over(MAX_MESHES), mesh);
    });
    refuses("placed", "PLCD", &|t| {
        t.placed.resize(over(MAX_PLACED), t.placed[0])
    });
    refuses("materials", "MATL", &|t| {
        t.materials.resize(over(MAX_MATERIALS), t.materials[0])
    });
    refuses("pictures", "PICT", &|t| {
        t.pictures.resize(over(MAX_PICTURES), t.pictures[1].clone())
    });
    refuses("lamps", "LAMP", &|t| {
        t.lamps.resize(over(MAX_LAMPS), t.lamps[0])
    });
    refuses("lamps at a place", "lamps reach", &|t| {
        t.lamps = vec![t.lamps[0]; MAX_LAMPS_AT_ONCE + 1]
    });
    refuses("times of day", "TIME", &|t| {
        t.times.resize(over(MAX_TIMES), t.times[0].clone())
    });
    refuses("menu pictures", "SHOW", &|t| {
        t.menu.resize(over(MAX_MENU_PICTURES), t.menu[0].clone())
    });
    refuses("names", "NAME", &|t| {
        for i in 0..MAX_NAMES {
            let language = [b'a' + (i / 26) as u8, b'a' + (i % 26) as u8];
            t.facts
                .names
                .insert(String::from_utf8(language.to_vec()).unwrap(), "x".into());
        }
    });
    refuses("name", "longer than", &|t| {
        t.facts
            .names
            .insert("en".into(), "x".repeat(MAX_NAME_BYTES + 1));
    });
    refuses("short course", "m long", &|t| {
        t.course.length = MIN_LENGTH - 0.5
    });
    refuses("long course", "m long", &|t| {
        t.course.length = MAX_LENGTH + 0.5
    });
    refuses("picture side", "4097", &|t| {
        t.pictures[0].width = MAX_PICTURE_SIDE + 1
    });
    refuses("sky", "4098 x 2049", &|t| {
        (t.times[0].sky.width, t.times[0].sky.height) =
            (2 * MAX_SKY_HEIGHT + 2, MAX_SKY_HEIGHT + 1);
    });
    refuses("menu picture side", "1025", &|t| {
        t.menu[0].height = MAX_IMAGE_SIDE + 1
    });

    // The large things: told from the lengths alone.
    let mesh = |t: &mut Track, triangles: u64, vertices: u64, meshes: usize| {
        let mesh = Mesh {
            material: 0,
            vertices: unread(vertices * 36),
            indices: unread(triangles * 12),
        };
        t.models = vec![Model {
            levels: vec![Level {
                far: 1e9,
                meshes: vec![mesh; meshes],
            }],
        }];
        t.placed.truncate(1);
    };
    refuses("triangles of one mesh", "triangles", &|t| {
        mesh(t, MAX_TRIANGLES + 1, 3, 1)
    });
    refuses("triangles of all", "INDX", &|t| {
        mesh(t, MAX_TRIANGLES / 2 + 1, 3, 2)
    });
    refuses("vertices", "VERT", &|t| {
        mesh(t, 1, 3 * MAX_TRIANGLES / 2 + 1, 2)
    });
    // 4096 x 4096 with all its sizes; 72 of them are 1,920 bytes more than the card takes.
    let large = |t: &mut Track, pictures: usize| {
        let data = unread(22_369_648);
        t.pictures = vec![
            Picture {
                format: PictureFormat::Colour,
                width: 4096,
                height: 4096,
                data
            };
            pictures
        ];
        t.materials.iter_mut().for_each(|m| m.normal_picture = None);
    };
    let large_sky = |t: &mut Track| {
        let (width, height) = (4096, 2048);
        t.times[0].sky = Image {
            width,
            height,
            data: unread(4096 * 2048 * 4),
        };
    };
    refuses("pictures on the card", "BLCK", &|t| large(t, 72));
    refuses("pictures and a sky on the card", "graphics card", &|t| {
        large(t, 71);
        large_sky(t);
    });
    refuses("the whole file", "the file would have", &|t| {
        mesh(t, 1, 3 * MAX_TRIANGLES, 1);
        large(t, 71);
        large_sky(t);
        t.times = vec![t.times[0].clone(); MAX_TIMES as usize];
    });

    // At the limit all is well.
    let mut track = base.clone();
    let far = |i: u64| Lamp {
        at: [1000.0 + i as f32 * 90.0, 10.0, 0.0],
        ..base.lamps[0]
    };
    track.lamps = (0..MAX_LAMPS - MAX_LAMPS_AT_ONCE as u64).map(far).collect();
    track.lamps.extend([base.lamps[0]; MAX_LAMPS_AT_ONCE]);
    track.cameras = vec![base.cameras[0]; MAX_CAMERAS as usize];
    track.times = vec![base.times[0].clone(); MAX_TIMES as usize];
    track.menu = vec![base.menu[0].clone(); MAX_MENU_PICTURES as usize];
    track
        .facts
        .names
        .insert("en".into(), "x".repeat(MAX_NAME_BYTES));
    let summary = write(&track, &mut std::io::sink()).unwrap();
    assert_eq!(summary.lamps_at_once, MAX_LAMPS_AT_ONCE);
}

/// A source shorter than it says, and one that is changed between the two readings.
#[test]
fn a_bad_source_writes_nothing_good() {
    let dir = scratch("sources");
    let mut track = ring(&dir);
    track.map.data.offset += 1_000_000;
    assert!(matches!(
        write(&track, &mut std::io::sink()),
        Err(Fault::Io(_))
    ));

    struct Changes(PathBuf);
    impl std::io::Write for Changes {
        fn write(&mut self, bytes: &[u8]) -> std::io::Result<usize> {
            // The head is written before the large sources are read the second time.
            std::fs::write(&self.0, vec![0; 100_000])?;
            Ok(bytes.len())
        }
        fn flush(&mut self) -> std::io::Result<()> {
            Ok(())
        }
    }
    let track = ring(&dir);
    let why = write(&track, &mut Changes(dir.join("ring.assets")))
        .unwrap_err()
        .to_string();
    assert!(why.contains("changed"), "{why}");
}

/// What a converter of a disc image hands over, section by section, becomes the same track, marked as from a disc.
#[test]
fn a_track_assembled_from_its_sections_is_the_same_but_marked() {
    let dir = scratch("assembled");
    let file = written(&ring(&dir));
    let mut sections = std::collections::BTreeMap::new();
    for kind in 0..27u32 {
        let entry = &file[56 + 56 * kind as usize..][..56];
        let number = |at: usize| u64::from_le_bytes(entry[at..at + 8].try_into().unwrap()) as usize;
        if number(16) > 0 {
            let path = dir.join(format!("{kind}"));
            std::fs::write(&path, &file[number(8)..][..number(16)]).unwrap();
            sections.insert(kind, path);
        }
    }
    let out = dir.join("out.gttrack");
    let open = || std::fs::File::create(&out).unwrap();
    let never = AtomicBool::new(false);
    assemble_from_disc(&sections, &mut open(), &never).unwrap();
    let assembled = std::fs::read(&out).unwrap();
    assert_eq!((file[24], assembled[24]), (0, 1));
    assert!(assembled[..24] == file[..24] && assembled[25..] == file[25..]);
    let reader = Reader::open(&out).unwrap();
    assert!(reader.from_disc());
    reader.check(&Job::default()).unwrap();
    // Cancel is heard while a track is put together.
    let stopped = AtomicBool::new(true);
    assert!(matches!(assemble_from_disc(&sections, &mut open(), &stopped), Err(Fault::Cancelled)));

    // Not whole records, and no section of the format.
    std::fs::write(dir.join("2"), [0; 13]).unwrap();
    let why = assemble_from_disc(&sections, &mut open(), &never)
        .unwrap_err()
        .to_string();
    assert!(why.contains("PNTS"), "{why}");
    let unknown = [(27, dir.join("0"))].into_iter().collect();
    assert!(assemble_from_disc(&unknown, &mut open(), &never).is_err());
    // A section the track cannot do without.
    sections.remove(&0);
    sections.remove(&2);
    assert!(assemble_from_disc(&sections, &mut open(), &never).is_err());
}
