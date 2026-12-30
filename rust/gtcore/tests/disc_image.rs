mod common;

use std::path::PathBuf;

use common::disc::Made;
use gtcore::disc_image::{DiscImage, E_DISC_GONE, E_DISC_NOT_GAME, E_DISC_NOT_ISO, identify};

fn scratch(name: &str) -> PathBuf {
    let dir = PathBuf::from(env!("CARGO_TARGET_TMPDIR")).join(format!("disc-image-{name}"));
    std::fs::create_dir_all(&dir).unwrap();
    dir
}

fn read(name: &str, bytes: &[u8]) -> gtcore::Result<DiscImage> {
    let path = scratch(name).join("image.iso");
    std::fs::write(&path, bytes).unwrap();
    identify(&path)
}

#[test]
fn a_disc_is_named_by_its_program_and_the_start_of_its_volume() {
    let made = Made::game();
    let disc = read("named", &made.image()).unwrap();
    assert_eq!((disc.boot.as_str(), disc.version.as_str()), ("SCES_502.94", "2.00"));
    assert_eq!((disc.title().as_str(), disc.region()), ("Gran Turismo 3", "europe"));
    assert_eq!(disc.part.len(), 64);
    // The same disc gives the same name; another program or index another; what lies far in the volume does not count.
    let part = |made: &Made| read("parts", &made.image()).unwrap().part;
    assert_eq!(part(&made), disc.part);
    let mut other = made.clone();
    other.program[4999] ^= 1;
    assert_ne!(part(&other), disc.part);
    let mut other = made.clone();
    other.volume[131_071] ^= 1;
    assert_ne!(part(&other), disc.part);
    let mut other = made.clone();
    other.volume[131_072] ^= 1;
    assert_eq!(part(&other), disc.part);
    let japan = Made {
        boot: "SCPS_150.09",
        version: "1.00",
        ..made
    };
    let disc = read("japan", &japan.image()).unwrap();
    assert_eq!((disc.region(), disc.version.as_str()), ("japan", "1.00"));
}

#[test]
fn what_is_no_disc_is_said_so() {
    let code = |name: &str, bytes: &[u8]| read(name, bytes).unwrap_err().code;
    assert_eq!(code("empty", &[]), E_DISC_NOT_ISO);
    assert_eq!(code("zeros", &[0; 100_000]), E_DISC_NOT_ISO);
    let mut image = Made::game().image();
    image[18 * 2048..19 * 2048].fill(0);
    assert_eq!(code("no-cnf", &image), E_DISC_NOT_GAME);
    let made = Made {
        boot: "bad boot",
        ..Made::game()
    };
    assert_eq!(code("bad-boot", &made.image()), E_DISC_NOT_GAME);
    let image = Made::game().image();
    assert_eq!(code("cut", &image[..19 * 2048 + 100]), E_DISC_NOT_GAME);
    assert_eq!(identify(&scratch("gone").join("no.iso")).unwrap_err().code, E_DISC_GONE);
    assert_eq!(identify(&scratch("folder")).unwrap_err().code, E_DISC_NOT_ISO);
}

/// Whatever an image says, reading which disc it is neither panics nor takes much time.
#[test]
fn damaged_images_are_answered() {
    let image = Made {
        volume: vec![3; 4096],
        ..Made::game()
    }
    .image();
    let mut state = 0x9e37_79b9_7f4a_7c15u64;
    let mut below = |n: usize| {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        (state >> 20) as usize % n
    };
    let numbers = [
        0,
        1,
        33,
        34,
        255,
        2048,
        u32::MAX,
        i32::MAX as u32,
        1 << 22,
        (1 << 22) + 1,
    ];
    let start = std::time::Instant::now();
    let mut good = 0;
    for _ in 0..1000 {
        let mut changed = image.clone();
        for _ in 0..1 + below(3) {
            // The descriptor, the folder, SYSTEM.CNF.
            let sector = [16, 18, 19][below(3)];
            let reach = if below(2) == 0 { 220 } else { 2040 };
            let at = sector * 2048 + below(reach);
            if below(2) == 0 {
                changed[at] = below(256) as u8;
            } else {
                changed[at..at + 4].copy_from_slice(&numbers[below(numbers.len())].to_le_bytes());
            }
        }
        good += usize::from(read("damaged", &changed).is_ok());
    }
    assert!(good > 30, "{good}: the damage never gets past the first look");
    assert!(start.elapsed().as_secs() < 60);
}

fn with_disc(api: &str, disc: &str) -> gtcore::Result<gtcore::Manifest> {
    gtcore::Manifest::parse_str(&format!(
        "id = \"m\"\nname = \"M\"\nversion = \"1.0.0\"\nauthor = \"a\"\ngame = \"{}\"\napi = \"{api}\"\n{disc}",
        gtcore::GAME_ID
    ))
}

#[test]
fn a_mod_says_what_it_converts_from() {
    let part = "a".repeat(64);
    let good = format!(
        "[disc]\ngame = \"gtx\"\nname = \"Gran Turismo 3 A-Spec\"\nconverter = \"convert.wasm\"\nmakes = [\"tracks\"]\nspace = 900\n[[disc.versions]]\nlabel = \"Europe, 2.00\"\nboot = \"SCES_502.94\"\npart = \"{part}\"\n"
    );
    let manifest = with_disc("^1.8", &good).unwrap();
    assert_eq!(manifest.disc.as_ref().unwrap().versions[0].label, "Europe, 2.00");
    // An older GT Beyond could not read it: it must say why.
    assert!(with_disc("^1.7", &good).is_err());
    for (from, to) in [
        ("\"gtx\"", "\"GT X\""),
        ("\"convert.wasm\"", "\"../convert.wasm\""),
        ("\"convert.wasm\"", "\"convert.exe\""),
        ("[\"tracks\"]", "[]"),
        ("[\"tracks\"]", "[\"cars\"]"),
        ("900", "0"),
        ("900", "5121"),
        ("\"SCES_502.94\"", "\"..\\\\x\""),
        (part.as_str(), "abc"),
        ("\"Europe, 2.00\"", "\"\""),
        ("space = 900\n", "space = 900\nurl = \"x\"\n"),
    ] {
        assert!(
            with_disc("^1.8", &good.replacen(from, to, 1)).is_err(),
            "{from} -> {to}"
        );
    }
}
