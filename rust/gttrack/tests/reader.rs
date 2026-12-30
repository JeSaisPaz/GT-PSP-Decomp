//! Memory, and the game's reader, `runtime/mod/gttrack.cpp`, built with a sanitizer, beside ours: both read the same
//! from good files and both refuse the same broken ones.
#![cfg(target_os = "linux")]
mod common;

use std::alloc::{GlobalAlloc, Layout, System};
use std::cell::Cell;
use std::io::{BufRead, BufReader, Write};
use std::os::unix::fs::FileExt;
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};

use common::{a_to_b, ring, written};
use gttrack::limits::*;
use gttrack::*;
use sha2::{Digest, Sha256};

/// Counts the bytes each thread holds, and the most it held.
struct Counting;

thread_local! {
    static HELD: Cell<isize> = const { Cell::new(0) };
    static MOST: Cell<isize> = const { Cell::new(0) };
}

unsafe impl GlobalAlloc for Counting {
    unsafe fn alloc(&self, layout: Layout) -> *mut u8 {
        let held = HELD.get() + layout.size() as isize;
        HELD.set(held);
        MOST.set(MOST.get().max(held));
        unsafe { System.alloc(layout) }
    }
    unsafe fn dealloc(&self, pointer: *mut u8, layout: Layout) {
        HELD.set(HELD.get() - layout.size() as isize);
        unsafe { System.dealloc(pointer, layout) }
    }
}

#[global_allocator]
static COUNTING: Counting = Counting;

/// What `run` gives, and the most memory this thread held for it.
fn most_held<T>(run: impl FnOnce() -> T) -> (T, usize) {
    let before = HELD.get();
    MOST.set(before);
    let out = run();
    (out, (MOST.get() - before) as usize)
}

fn scratch(name: &str) -> PathBuf {
    let dir = Path::new(env!("CARGO_TARGET_TMPDIR")).join(name);
    std::fs::create_dir_all(&dir).unwrap();
    dir
}

const HEAD: usize = 56;
const ENTRY: usize = 56;
const BODY: usize = HEAD + 27 * ENTRY;

fn put(file: &mut [u8], at: usize, value: u64) {
    file[at..at + 8].copy_from_slice(&value.to_le_bytes());
}

/// The table entry of a section: where its count stands.
fn entry(section: Section) -> usize {
    HEAD + section as usize * ENTRY + 4
}

#[test]
fn counts_are_checked_before_memory() {
    let dir = scratch("memory");
    let file = written(&ring(&dir));
    let path = dir.join("claims");
    let refused = |bytes: &[u8]| {
        std::fs::write(&path, bytes).unwrap();
        let (answer, held) = most_held(|| Reader::open(&path).map(drop));
        let why = answer.unwrap_err().to_string();
        assert!(held < 1 << 20, "{held} bytes for {why}");
        why
    };
    // 200 bytes: the head of a track and the first of its table.
    let mut short = file[..200].to_vec();
    put(&mut short, 16, 200);
    assert!(refused(&short).contains("cut short"));
    // The whole table, claiming 5 million triangles and the most of the small things, and no more.
    let claims: [(Section, u32); 5] = [
        (Section::Indices, 3 * MAX_TRIANGLES as u32),
        (Section::Vertices, 3 * MAX_TRIANGLES as u32),
        (Section::Meshes, MAX_MESHES as u32),
        (Section::Placed, MAX_PLACED as u32),
        (Section::Across, MAX_ACROSS as u32),
    ];
    let mut head = file[..BODY].to_vec();
    for (section, count) in claims {
        head[entry(section)..][..4].copy_from_slice(&count.to_le_bytes());
    }
    put(&mut head, 16, BODY as u64);
    assert!(refused(&head).contains("do not fill"));
    put(&mut head, 16, 900 << 20);
    assert!(refused(&head).contains("cut short"));
    head[entry(Section::Indices)..][..4].copy_from_slice(&u32::MAX.to_le_bytes());
    put(&mut head, 16, BODY as u64);
    assert!(refused(&head).contains("section INDX has"));
}

/// The game's reader, built with the sanitizers, or without them and fast.
fn game(sanitized: bool) -> PathBuf {
    let root = concat!(env!("CARGO_MANIFEST_DIR"), "/../..");
    let program = scratch("game").join(if sanitized {
        "gttrack_sanitized"
    } else {
        "gttrack_fast"
    });
    let flags: &[&str] = if sanitized {
        &[
            "-O1",
            "-g",
            "-fsanitize=address,undefined",
            "-fno-sanitize-recover=all",
        ]
    } else {
        &["-O2"]
    };
    let built = Command::new(std::env::var("CXX").unwrap_or("c++".into()))
        .arg("-std=c++20")
        .args(flags)
        .args([
            &format!("-DGT_REPO_ROOT=\"{root}\""),
            &format!("-I{root}/runtime"),
        ])
        .args(["gttrack.cpp", "tests/gttrack_tests.cpp"].map(|f| format!("{root}/runtime/mod/{f}")))
        .arg("-o")
        .arg(&program)
        .status()
        .expect("a C++ compiler");
    assert!(built.success());
    program
}

#[test]
fn the_game_has_the_same_limits() {
    let out = Command::new(game(false)).arg("limits").output().unwrap();
    let theirs: Vec<u64> = String::from_utf8(out.stdout)
        .unwrap()
        .lines()
        .map(|l| l.parse().unwrap())
        .collect();
    #[rustfmt::skip]
    let ours = [
        MAX_FILE_BYTES, ADVISED_FILE_BYTES, MAX_MOD_BYTES, MAX_CARD_BYTES, ADVISED_CARD_BYTES, MAX_TRIANGLES,
        ADVISED_TRIANGLES, MAX_VIEW_TRIANGLES, ADVISED_VIEW_TRIANGLES, MAX_ROAD, MAX_LAMPS, ADVISED_LAMPS,
        MAX_LAMPS_AT_ONCE as u64, ADVISED_LAMPS_AT_ONCE as u64, MIN_LENGTH as u64, MAX_LENGTH as u64,
        MAX_NAMES, MAX_NAME_BYTES as u64, MAX_WALLS, MAX_WALL_POINTS, MAX_PIT_POINTS, MAX_ACROSS,
        MAX_FIXED_POINTS, MAX_LINE_POINTS, MAX_CAMERAS, MAX_MODELS, MAX_LEVELS as u64, MAX_MESHES,
        MAX_PLACED, MAX_MATERIALS, MAX_PICTURES, MAX_PICTURE_SIDE as u64, MAX_SKY_HEIGHT as u64, MAX_TIMES,
        MAX_MENU_PICTURES, MAX_IMAGE_SIDE as u64, MAX_REACH as u64,
    ];
    assert_eq!(theirs, ours);
}

/// The same sum as `sum_of` in gttrack_tests.cpp, from what we read; `None` when we refuse.
fn ours(path: &Path) -> Option<u64> {
    let reader = Reader::open(path).ok()?;
    reader.check(&Job::default()).ok()?;
    let t = reader.track();
    let file = std::fs::File::open(path).unwrap();
    let sum = Cell::new(0xcbf2_9ce4_8422_2325u64);
    let n = |word: u32| sum.set((sum.get() ^ u64::from(word)).wrapping_mul(0x100_0000_01b3));
    let f = |values: &[f32]| values.iter().for_each(|v| n(v.to_bits()));
    let first = |source: &Source| {
        let mut word = [0; 4];
        file.read_exact_at(&mut word, source.offset).unwrap();
        n(u32::from_le_bytes(word));
    };
    let names = |owner: u32, names: &Names| {
        for (language, name) in names {
            n(owner);
            language
                .bytes()
                .chain(name.bytes())
                .for_each(|b| n(b.into()));
        }
    };

    n(t.facts.country.len() as u32);
    t.facts.country.bytes().for_each(|b| n(b.into()));
    n(t.facts.ground as u32);
    n(t.facts.reverse.into());
    names(0, &t.facts.names);
    t.times
        .iter()
        .enumerate()
        .for_each(|(i, time)| names(i as u32 + 1, &time.names));
    t.road.points.iter().for_each(|p| f(p));
    for triangle in &t.road.triangles {
        triangle.corners.into_iter().for_each(n);
        n(triangle.surface as u32);
    }
    for wall in &t.walls {
        n(wall.closed.into());
        n(wall.points.len() as u32);
        wall.points.iter().for_each(|p| f(p));
    }
    f(&t.start.line.left);
    f(&t.start.line.right);
    n(t.start.finish.is_some().into());
    if let Some(finish) = &t.start.finish {
        f(&finish.left);
        f(&finish.right);
    }
    t.start
        .grid
        .iter()
        .for_each(|place| (f(&place.at), f(&place.ahead)).0);
    t.start.pit.iter().for_each(|p| f(p));
    n(t.course.open.into());
    f(&[t.course.length]);
    for c in &t.course.across {
        f(&[c.at]);
        f(&c.left);
        f(&c.middle);
        f(&c.right);
    }
    for line in &t.lines {
        n(line.fixed.len() as u32);
        line.fixed.iter().for_each(|p| f(&[p.at, p.side]));
        n(line.solved.len() as u32);
        for p in &line.solved {
            f(&[p.at]);
            f(&p.place);
            f(&[p.radius, p.speed]);
        }
    }
    for c in &t.cameras {
        f(&c.at);
        n(c.target.is_none().into());
        f(&c.target.unwrap_or_default());
        f(&[c.fov, c.from, c.to]);
    }
    for model in &t.models {
        n(model.levels.len() as u32);
        for level in &model.levels {
            f(&[level.far]);
            n(level.meshes.len() as u32);
            for mesh in &level.meshes {
                n(mesh.material);
                n((mesh.vertices.len / Vertex::SIZE as u64) as u32);
                n((mesh.indices.len / 4) as u32);
                first(&mesh.vertices);
                first(&mesh.indices);
            }
        }
    }
    for p in &t.placed {
        n(p.model);
        p.matrix.iter().for_each(|row| f(row));
        f(&p.tint);
    }
    for p in &t.pictures {
        [p.format as u32, p.width, p.height].into_iter().for_each(n);
        first(&p.data);
    }
    for m in &t.materials {
        f(&m.tint);
        f(&[m.roughness, m.metal, m.bump, m.glow, m.specular]);
        n(u32::from(m.cut_out)
            + 2 * u32::from(m.two_sided)
            + 4 * u32::from(m.leaf)
            + 8 * u32::from(m.glow_by_colour));
        [
            m.colour_picture,
            m.normal_picture,
            m.surface_picture,
            m.glow_picture,
        ]
        .into_iter()
        .for_each(|p| n(p.unwrap_or(u32::MAX)));
    }
    for l in &t.lamps {
        f(&l.at);
        f(&l.direction);
        f(&l.colour);
        f(&[l.strength, l.cone[0], l.cone[1], l.reach]);
    }
    for time in &t.times {
        n(time.sky.width);
        n(time.sky.height);
        f(&[time.turn, time.exposure]);
        n(time.lamps_on.into());
        first(&time.sky.data);
    }
    for image in std::iter::once(&t.map).chain(&t.menu) {
        n(image.width);
        n(image.height);
        first(&image.data);
    }
    reader
        .road_key()
        .into_iter()
        .chain(reader.key())
        .for_each(|b| n(b.into()));
    Some(sum.get())
}

struct Random(u64);

impl Random {
    fn below(&mut self, n: usize) -> usize {
        self.0 ^= self.0 << 13;
        self.0 ^= self.0 >> 7;
        self.0 ^= self.0 << 17;
        (self.0 >> 20) as usize % n
    }
}

/// Puts the file's size and every section's hash right, so that the rules behind them are reached.
fn seal(file: &mut [u8]) {
    if file.len() < BODY {
        return;
    }
    let size = file.len() as u64;
    put(file, 16, size);
    for at in (HEAD..BODY).step_by(ENTRY) {
        let number = |at: usize| u64::from_le_bytes(file[at..at + 8].try_into().unwrap());
        let (offset, bytes) = (number(at + 8), number(at + 16));
        if offset.checked_add(bytes).is_some_and(|end| end <= size) {
            let hash = Sha256::digest(&file[offset as usize..][..bytes as usize]);
            file[at + 24..at + ENTRY].copy_from_slice(&hash);
        }
    }
}

/// Damage that somebody meant: mostly in the records, sometimes in the table, the header or the large sections.
fn meant_damage(file: &mut Vec<u8>, random: &mut Random) {
    let at = HEAD + Section::Flat as usize * ENTRY + 8;
    let flat = u64::from_le_bytes(file[at..at + 8].try_into().unwrap()) as usize;
    for _ in 0..1 + random.below(2) {
        let (mut from, mut to) = match random.below(16) {
            0 => (0, HEAD),
            1 => (HEAD, BODY),
            2..5 => (flat, file.len()),
            _ => (BODY, flat),
        };
        to = to.min(file.len());
        if to <= from + 4 {
            (from, to) = (BODY, file.len());
        }
        let at = (from + random.below(to - from - 3)) & !3;
        let word =
            |file: &[u8], at: usize| u32::from_le_bytes(file[at..at + 4].try_into().unwrap());
        let old = word(file, at);
        #[rustfmt::skip]
        let likely = [0, 1, 2, 3, 5, 16, u32::MAX, i32::MAX as u32, 1 << 31, 0x7fc0_0000, 0x7f80_0000, 0xff80_0000,
            0x3f80_0000, 0xbf80_0000, 500f32.to_bits(), 1e6f32.to_bits()];
        let new = match random.below(6) {
            0 => likely[random.below(likely.len())],
            1 => old.wrapping_add(random.below(9) as u32).wrapping_sub(4),
            2 => old ^ 1 << random.below(32),
            3 => word(file, random.below(file.len() - 3) & !3),
            4 => old ^ (random.below(256) as u32) << 24,
            _ => {
                if random.below(2) == 0 {
                    file.truncate((BODY + random.below(file.len() - BODY)).max(at + 4));
                } else {
                    file.resize(file.len() + 1 + random.below(64), 0);
                }
                old
            }
        };
        file[at..at + 4].copy_from_slice(&new.to_le_bytes());
    }
    seal(file);
}

/// `GTTRACK_FILES=100000` for the long run.
#[test]
fn both_readers_refuse_the_same_files() {
    let dir = scratch("both");
    let damaged: usize = std::env::var("GTTRACK_FILES").map_or(4000, |n| n.parse().unwrap());
    let good = [written(&ring(&dir)), written(&a_to_b(&dir))];
    let path = dir.join("file");
    let mut game = Command::new(game(true))
        .arg("answer")
        .stdin(Stdio::piped())
        .stdout(Stdio::piped())
        .spawn()
        .unwrap();
    let mut to_game = game.stdin.take().unwrap();
    let mut answers = BufReader::new(game.stdout.take().unwrap()).lines();
    let mut number = 0;
    let mut both = |file: &[u8]| {
        std::fs::write(&path, file).unwrap();
        writeln!(to_game, "{}", path.display()).unwrap();
        let answer = answers.next().expect("the game's reader stopped").unwrap();
        let theirs = (answer != "no").then(|| u64::from_str_radix(&answer, 16).unwrap());
        assert_eq!(
            ours(&path),
            theirs,
            "file {number}, left in {}",
            path.display()
        );
        // As it comes from a package, once from its start; and with a byte more behind it.
        let stream = |mut file: &[u8]| check_stream(&mut file, &Job::default());
        assert_eq!(stream(file).is_ok(), theirs.is_some(), "file {number}");
        assert!(stream(&[file, &[0]].concat()).is_err());
        number += 1;
        theirs.is_some()
    };

    for file in &good {
        assert!(both(file));
    }
    // The mark of a track converted from a disc image: both know it, and nothing but 0 and 1.
    let mut marked = good[0].clone();
    marked[24] = 1;
    assert!(both(&marked));
    for at in [24, 25, 28] {
        let mut unknown = good[0].clone();
        unknown[at] = 2;
        assert!(!both(&unknown), "byte {at}");
    }
    let mut random = Random(0x9e37_79b9_7f4a_7c15);
    // Every stretch of 256 bytes once missing, once changed, and the file ending before it: refused.
    for file in &good {
        for from in (0..file.len()).step_by(256) {
            let to = (from + 256).min(file.len());
            let mut changed = file.clone();
            changed[from + random.below(to - from)] ^= 1 << random.below(8);
            for broken in [
                file[..from].to_vec(),
                [&file[..from], &file[to..]].concat(),
                changed,
            ] {
                assert!(!both(&broken));
            }
        }
    }
    // Damage with right hashes: refused, or read alike.
    let mut accepted = 0;
    for i in 0..damaged {
        let mut file = good[usize::from(i % 4 == 0)].clone();
        meant_damage(&mut file, &mut random);
        accepted += usize::from(both(&file));
    }
    drop(to_game);
    assert!(
        game.wait().unwrap().success(),
        "the game's reader found a fault of its own"
    );
    println!("{damaged} damaged files, {accepted} of them still tracks");
    assert!(
        (damaged / 20..damaged * 19 / 20).contains(&accepted),
        "{accepted} of {damaged} damaged files are still tracks: the test looks at one side only"
    );
}

#[test]
#[ignore = "writes 1.9 GB: cargo test --release -p gttrack --test reader -- --ignored --nocapture"]
fn a_track_of_1_9_gb_is_read_in_little_memory() {
    let dir = scratch("large");
    let mut track = ring(&dir);
    // Pictures and the sky are zeros that take no room on the disk; the geometry is one block of each, used again.
    const PICTURE: u64 = 22_369_648; // 4096 x 4096 BC7 with all its sizes
    const SKY: u64 = 4096 * 2048 * 4;
    const VERTICES: u32 = 100_000;
    const TRIANGLES: u32 = 33_333;
    let zeros: std::sync::Arc<Path> = dir.join("zeros").into();
    std::fs::File::create(&zeros).unwrap().set_len(SKY).unwrap();
    let zero = |len| Source {
        file: zeros.clone(),
        offset: 0,
        len,
    };
    let block: Vec<u8> = (0..VERTICES)
        .flat_map(|i| {
            Vertex {
                position: [(i % 100) as f32, 0.0, (i / 100) as f32],
                normal: [0, 32767, 0, 0],
                tangent: [127, 0, 0, 127],
                uv: [0.0; 2],
                colour: [255; 4],
            }
            .bytes()
        })
        .collect();
    let corners: Vec<u8> = (0..3 * TRIANGLES).flat_map(u32::to_le_bytes).collect();
    std::fs::write(dir.join("vertices"), &block).unwrap();
    std::fs::write(dir.join("indices"), &corners).unwrap();
    let mesh = Mesh {
        material: 0,
        vertices: Source::whole(dir.join("vertices")).unwrap(),
        indices: Source::whole(dir.join("indices")).unwrap(),
    };
    track.models = vec![Model {
        levels: vec![Level {
            far: 1e9,
            meshes: vec![mesh; 93],
        }],
    }];
    track.placed.truncate(1);
    let picture = Picture {
        format: PictureFormat::Colour,
        width: 4096,
        height: 4096,
        data: zero(PICTURE),
    };
    track.pictures = vec![picture; 67];
    track
        .materials
        .iter_mut()
        .for_each(|m| m.normal_picture = None);
    track.times[0].sky = Image {
        width: 4096,
        height: 2048,
        data: zero(SKY),
    };

    let path = dir.join("large.gttrack");
    let mut out = std::io::BufWriter::new(std::fs::File::create(&path).unwrap());
    let (summary, writing) = most_held(|| write(&track, &mut out).unwrap());
    drop(out);
    assert!(summary.bytes > 1_900_000_000, "{summary:?}");
    let (checked, reading) = most_held(|| {
        let reader = Reader::open(&path).unwrap();
        reader.check(&Job::default()).unwrap()
    });
    assert_eq!(checked, summary);
    let out = Command::new(game(false))
        .arg("check")
        .arg(&path)
        .output()
        .unwrap();
    let out = String::from_utf8(out.stdout).unwrap();
    let game_kib: usize = out.strip_prefix("ok ").expect(&out).trim().parse().unwrap();
    println!(
        "{} bytes, {} triangles; most held: writing {writing}, reading {reading} bytes; the game's whole program {game_kib} KiB",
        summary.bytes, summary.triangles
    );
    assert!(reading < 64 << 20 && writing < 64 << 20 && game_kib < 64 << 10);
    std::fs::remove_dir_all(dir).unwrap();
}
