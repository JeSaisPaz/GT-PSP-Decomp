//! The game's reader, `runtime/mod/gtcar.cpp`, built with a sanitizer, beside ours: both read the same from good files
//! and both refuse the same broken ones.
#![cfg(target_os = "linux")]
mod common;

use std::io::Write;
use std::process::{Command, Stdio};

use gtcar::*;

struct Random(u64);

impl Random {
    fn below(&mut self, n: usize) -> usize {
        self.0 ^= self.0 << 13;
        self.0 ^= self.0 >> 7;
        self.0 ^= self.0 << 17;
        (self.0 >> 20) as usize % n
    }
}

/// The game's answer for each file: `None` when refused, else its sum over everything.
fn game(files: &[Vec<u8>]) -> Vec<Option<u64>> {
    let root = concat!(env!("CARGO_MANIFEST_DIR"), "/../..");
    let program = format!("{}/gtcar_reader", env!("CARGO_TARGET_TMPDIR"));
    let built = Command::new(std::env::var("CXX").unwrap_or("c++".into()))
        .args(["-std=c++20", "-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"])
        .args([&format!("-DGT_REPO_ROOT=\"{root}\""), &format!("-I{root}/runtime")])
        .args(["gtcar.cpp", "tests/gtcar_tests.cpp"].map(|f| format!("{root}/runtime/mod/{f}")))
        .args(["-o", &program, "-lz"])
        .status()
        .expect("a C++ compiler");
    assert!(built.success());
    let mut child =
        Command::new(program).arg("answer").stdin(Stdio::piped()).stdout(Stdio::piped()).spawn().unwrap();
    let mut stdin = child.stdin.take().unwrap();
    let output = std::thread::scope(|scope| {
        scope.spawn(move || {
            for file in files {
                stdin.write_all(&(file.len() as u32).to_le_bytes()).unwrap();
                stdin.write_all(file).unwrap();
            }
        });
        child.wait_with_output().unwrap()
    });
    assert!(output.status.success(), "the reader stopped: {}", output.status);
    let answers = String::from_utf8(output.stdout).unwrap();
    answers.lines().map(|l| (l != "no").then(|| u64::from_str_radix(l, 16).unwrap())).collect()
}

/// The same sum as `sum_of` in gtcar_tests.cpp, from what we read.
fn ours(file: &[u8]) -> Option<u64> {
    let mut sum = 0xcbf2_9ce4_8422_2325u64;
    let mut add = |word: u32| sum = (sum ^ u64::from(word)).wrapping_mul(0x100_0000_01b3);
    fn picture(p: &Picture, add: &mut impl FnMut(u32)) {
        [p.format as u32, p.width, p.height].into_iter().chain(p.blocks.iter().map(|&b| u32::from(b))).for_each(add);
    }
    if let Ok(design) = read_design(file) {
        for (material, p) in &design.pictures {
            add(*material);
            picture(p, &mut add);
        }
        return Some(sum);
    }
    let car = read(file).ok()?;
    for part in &car.parts {
        let turn = part.turn.unwrap_or(Turn { axis: [0.0; 3], angles: [0.0; 2], values: [0.0; 2] });
        add(part.kind as u32);
        add(part.levels.len() as u32);
        part.pivot.iter().chain(&turn.axis).chain(&turn.angles).chain(&turn.values).for_each(|f| add(f.to_bits()));
        for mesh in part.levels.iter().flatten() {
            add(u32::from(car.materials[mesh.material as usize].roughness != 0.0));
            [mesh.material, mesh.vertices.len() as u32, mesh.indices.len() as u32].into_iter().for_each(&mut add);
            for &i in &mesh.indices {
                add(i);
                add(mesh.vertices[i as usize].uv[0].to_bits());
            }
            for v in &mesh.vertices {
                v.position.iter().chain(&v.normal).chain(&v.tangent).chain(&v.uv).for_each(|f| add(f.to_bits()));
            }
        }
    }
    for m in &car.materials {
        [m.kind as u32, u32::from(m.two_sided), u32::from(m.cut_out), u32::from(m.game_light)].into_iter().for_each(&mut add);
        m.colour.iter().chain(&m.glow).chain(&[m.roughness, m.metal]).for_each(|f| add(f.to_bits()));
        for picture in [m.colour_picture, m.normal_picture, m.surface_picture] {
            add(picture.unwrap_or(u32::MAX));
        }
    }
    car.pictures.iter().for_each(|p| picture(p, &mut add));
    for c in &car.colours {
        c.name.bytes().for_each(|b| add(u32::from(b)));
        c.paint.iter().chain(&[c.metallic]).chain(&c.pearl).chain(&[c.pearl_strength]).for_each(|f| add(f.to_bits()));
        add(u32::from(c.design));
    }
    if let Some(eye) = &car.eye {
        eye.position.iter().chain(&eye.direction).for_each(|f| add(f.to_bits()));
    }
    Some(sum)
}

/// Changes a few numbers and puts size and checksum right again, so that every later check is reached.
fn meant_damage(file: &mut Vec<u8>, random: &mut Random) {
    for _ in 0..1 + random.below(2) {
        // Mostly the records: they are few beside the vertices and pictures.
        let reach = if random.below(4) == 0 { file.len() } else { file.len().min(5000) };
        let at = random.below(reach - 4) & !3;
        let old = u32::from_le_bytes(file[at..at + 4].try_into().unwrap());
        let likely = [0, 1, 2, 3, 16, u32::MAX, i32::MAX as u32, 0x7fc0_0000, 0x7f80_0000, 0x3f80_0000, 0xbf80_0000];
        let new = match random.below(5) {
            0 => likely[random.below(likely.len())],
            1 => old.wrapping_add(random.below(9) as u32).wrapping_sub(4),
            2 => old ^ 1 << random.below(32),
            3 => {
                file.truncate((40 + random.below(file.len() - 40)).max(at + 4));
                old
            }
            _ => {
                let other = random.below(file.len() - 4) & !3;
                u32::from_le_bytes(file[other..other + 4].try_into().unwrap())
            }
        };
        file[at..at + 4].copy_from_slice(&new.to_le_bytes());
    }
    let size = file.len() as u64;
    file[16..24].copy_from_slice(&size.to_le_bytes());
    let crc = crc32fast::hash(&file[16..]);
    file[12..16].copy_from_slice(&crc.to_le_bytes());
}

#[test]
fn the_game_reads_what_we_write_and_refuses_what_we_refuse() {
    let car = write(&common::box_car()).unwrap();
    let design = write_design(&common::box_design()).unwrap();
    let copy = write(&common::copied_car()).unwrap();
    let mut shared = common::box_design();
    shared.pictures.push((3, shared.pictures[0].1.clone()));
    let shared = write_design(&shared).unwrap();
    let mut files = vec![car.clone(), design.clone(), copy, shared.clone()];
    let whole = files.len();
    let mut random = Random(0x9e37_79b9_7f4a_7c15);

    // Every stretch of 256 bytes once missing, once changed, and the file ending before it: refused by the checksum.
    for file in [&car, &design] {
        for from in (0..file.len()).step_by(256) {
            let to = (from + 256).min(file.len());
            files.push(file[..from].to_vec());
            files.push([&file[..from], &file[to..]].concat());
            let mut changed = file.clone();
            changed[from + random.below(to - from)] ^= 1 << random.below(8);
            files.push(changed);
        }
    }
    let accidents = files.len();
    // Damage with a right checksum: refused, or read alike.
    for i in 0..4000 {
        let mut file = if i % 8 == 0 { shared.clone() } else if i % 4 == 0 { design.clone() } else { car.clone() };
        meant_damage(&mut file, &mut random);
        files.push(file);
    }

    let theirs = game(&files);
    assert_eq!(theirs.len(), files.len());
    for (i, (file, theirs)) in files.iter().zip(&theirs).enumerate() {
        assert_eq!(ours(file), *theirs, "file {i}: {:?} {:?}", check(file), check_design(file));
        assert_eq!(theirs.is_some(), i < whole || (i >= accidents && theirs.is_some()), "file {i}");
    }
    let good = theirs[accidents..].iter().flatten().count();
    assert!((200..3800).contains(&good), "{good} of the damaged files are still cars: the test looks at one side only");
}
