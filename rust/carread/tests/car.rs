//! Cars built here byte by byte in the game's format, and hostile versions of them. With
//! `GT_PSP_GAME=<game> cargo test -p carread --release -- --ignored` every car of the player's own game.

use carread::{Alpha, CarFiles, Colour, GameCar, ImportedCar, MaterialKind, Part, Scene, Stance, convert, read_car, recoloured, to_glb};
use serde_json::Value;

#[derive(Default)]
struct File(Vec<u8>);

impl File {
    fn put(&mut self, at: usize, bytes: &[u8]) {
        self.0.resize(self.0.len().max(at + bytes.len()), 0);
        self.0[at..at + bytes.len()].copy_from_slice(bytes);
    }
    fn word(&mut self, at: usize, value: usize) {
        self.put(at, &(value as u32).to_le_bytes());
    }
    fn half(&mut self, at: usize, value: usize) {
        self.put(at, &(value as u16).to_le_bytes());
    }
    fn end(&self) -> usize {
        self.0.len().next_multiple_of(16)
    }
}

const RESTING: [u8; 4] = [255, 0, 0, 128];
const BLUE: [u8; 4] = [0, 0, 255, 128];

/// A model of `nodes` nodes that all draw one strip of four points, `scale` times the unit square at `x`. Its
/// picture is red in the first colour and blue in the second. While braking another shape is drawn in its place:
/// the same points without a picture.
fn model(nodes: usize, blend: u32, points: [[i16; 3]; 4], scale: [f32; 3]) -> Vec<u8> {
    let mut f = File::default();
    f.put(0, b"3LDM");
    f.word(12, 2);
    f.half(0x10, nodes);
    f.half(0x14, 2);
    f.word(0x30, 0xC4);
    let mut at = 0xC4 + nodes * 0x30;
    for node in 0..nodes {
        f.word(0xC4 + node * 0x30 + 0x18, at);
    }
    // Push, move and scale, choose by braking: shape 0 or shape 1, pop, end.
    let mut code = vec![0x0E, 0x44];
    [0.0, 0.5, 0.0].iter().chain(&scale).for_each(|v: &f32| code.extend(v.to_le_bytes()));
    code.extend([0x05, 0, 0, 2, 2, 0, 4, 0, 0x03, 0, 0x09, 2, 0x03, 1, 0x0F, 0]);
    f.put(at, &code);

    at = f.end();
    f.word(0xA8, at);
    let shapes = at;
    f.word(shapes + 0x3C, 0);
    for shape in 0..2 {
        // Light, picture, blending, two address slots each for points, material and picture, the strip, end.
        let list = f.end();
        let textured = u32::from(shape == 0);
        let words = [0x1700_0001, 0x1E00_0000 | textured, 0x2100_0000 | blend, 0x2200_0000, 0xDF00_0076, 0, 0, 0, 0, 0, 0];
        for (i, word) in words.into_iter().chain([0x1200_0122, 0x0404_0004, 0x0B00_0000]).enumerate() {
            f.word(list + 4 * i, word as usize);
        }
        let start = f.0.len();
        for (i, point) in points.iter().enumerate() {
            let at = start + i * 14;
            f.half(at, 0x4000 * (i % 2));
            f.half(at + 2, 0x4000 * (i / 2));
            f.put(at + 4, &[0, 90, 90]);
            point.iter().enumerate().for_each(|(k, v)| f.put(at + 8 + 2 * k, &v.to_le_bytes()));
        }
        f.put(start + 56, &[0; 8]);
        let fixes = f.end();
        for (i, (place, kind, value)) in [(0x14, 0, start - list), (0x1C, 1, 0), (0x24, 2, 0)].into_iter().enumerate() {
            f.word(fixes + 8 * i, place << 8 | kind);
            f.word(fixes + 8 * i + 4, value);
        }
        f.word(shapes + shape * 0x20, list);
        f.word(shapes + shape * 0x20 + 4, fixes);
        f.word(shapes + shape * 0x20 + 8, fixes - list);
        f.half(shapes + shape * 0x20 + 12, 3);
    }

    let colours = f.end();
    f.word(0x84, colours);
    f.word(colours, colours + 16);
    f.half(colours + 4, 1);
    f.half(colours + 6, 2);
    for colour in 0..2 {
        let row = colours + 16 + colour * 0x1C;
        // Light of its own, light from everywhere, direct light, highlight and its exponent, 16.
        [0x33_3333, 0x66_6666].into_iter().enumerate().for_each(|(i, v)| f.word(row + 4 * i, v));
        f.word(row + 12, 0x7F_7F7F);
        f.word(row + 16, 0xCC_CCCC);
        f.word(row + 20, 0x41_8000);
        f.word(row + 24, 0);
    }

    let set = f.end();
    f.word(0x48, set);
    f.put(set, b"3SXT");
    let (texture, image, palettes, table) = (set + 0x40, set + 0xE0, set + 0x100, set + 0x118);
    [(0x14, 1), (0x16, 1), (0x26, 2)].into_iter().for_each(|(at, v)| f.half(set + at, v));
    [(0x18, texture), (0x1C, image), (0x2C, palettes), (0x30, table)].into_iter().for_each(|(at, v)| f.word(set + at, v));
    f.put(texture + 8, &1.0f32.to_le_bytes());
    f.put(texture + 12, &1.0f32.to_le_bytes());
    [(0x20, 0), (0x24, 4), (0x2C, 0xFF03), (0x34, 0x101)].into_iter().for_each(|(at, v)| f.word(texture + at, v));
    f.put(texture + 0x4C, &[32, 0, 3, 3]); // 32 dots a line, 8 x 8 shown.
    f.word(texture + 0x94, 0);
    [2, 0, 1].into_iter().enumerate().for_each(|(i, v)| f.half(table + 2 * i, v));
    let dots = f.end();
    f.put(dots, &[0; 16 * 8]);
    f.word(image, dots);
    for (i, colour) in [RESTING, BLUE].into_iter().enumerate() {
        let at = f.end();
        f.put(at, &colour.repeat(16));
        f.put(palettes + 12 * i, &[0, 3, 16, 0]);
        f.word(palettes + 12 * i + 4, at);
    }
    let size = f.end();
    f.0.resize(size, 0);
    f.word(4, size);
    f.0
}

fn info() -> Vec<u8> {
    let mut f = File::default();
    f.put(0, b"CAR4");
    f.word(0x10, 0x18);
    f.word(0x18 + 0x40, 27);
    f.word(0x18 + 0x44, 0x60);
    [-0.4f32, -0.9, -0.3].iter().enumerate().for_each(|(i, v)| f.put(0x60 + 26 * 0x20 + 4 * i, &v.to_le_bytes()));
    f.0
}

/// The roof of a car 4 m long; its front right corner, as the driver sees it, comes first.
fn body(blend: u32) -> Vec<u8> {
    const S: i16 = 0x4000;
    model(4, blend, [[S, S, -S], [-S, S, -S], [S, S, S], [-S, S, S]], [1.6, 1.0, 4.0])
}

/// A square of 0.6 m, 0.2 m wide, whose inner face is at 0.
fn wheel() -> Vec<u8> {
    const S: i16 = 0x4000;
    model(4, 0, [[0, S, 0], [S, 0, S], [0, 0, -S], [S, -S, 0]], [0.4, 0.6, 0.6])
}

fn unmoved(file: &mut [u8]) -> &mut [u8] {
    // The wheel's nodes do not move their shapes.
    let code = u32::from_le_bytes(file[0xDC..0xE0].try_into().unwrap()) as usize;
    file[code + 6..code + 10].fill(0);
    file
}

fn car(blend: u32) -> Scene {
    read_car(&body(blend), unmoved(&mut wheel()), &info()).unwrap()
}

fn close(a: [f32; 3], b: [f32; 3]) -> bool {
    a.iter().zip(b).all(|(a, b)| (a - b).abs() < 1e-3)
}

#[test]
fn a_car_faces_the_studios_front_with_its_wheels_at_the_corners() {
    let scene = car(0);
    let roof = scene.nodes.iter().find(|n| n.part != Part::Wheel).unwrap();
    // The right side of a car is at -X when it drives towards +Z.
    assert!(close(roof.meshes[0].positions[0], [-0.8, 1.0, 2.0]), "{:?}", roof.meshes[0].positions);
    assert_eq!(roof.meshes[0].triangles.len(), 2);
    assert!(close(scene.eye.unwrap(), [-0.4, 0.9, -0.3]));

    let corners: Vec<_> = scene.wheels.iter().map(|w| (w.name.as_str(), w.centre[0] > 0.0, w.centre[2] > 0.0)).collect();
    assert_eq!(corners, [("fl", true, true), ("fr", false, true), ("rl", true, false), ("rr", false, false)]);
    for wheel in &scene.wheels {
        assert!((wheel.radius - 0.3).abs() < 1e-3 && (wheel.width - 0.2).abs() < 1e-3, "{wheel:?}");
        assert_eq!(wheel.centre[1], wheel.radius);
        let node = scene.nodes.iter().find(|n| n.name == wheel.parts[0]).unwrap();
        assert_eq!(node.place, wheel.centre);
        assert_eq!(scene.materials[node.meshes[0].material].kind, MaterialKind::Rubber);
        // It turns about its middle.
        let across: Vec<f32> = node.meshes.iter().flat_map(|m| &m.positions).map(|p| p[0]).collect();
        assert!(across.iter().sum::<f32>().abs() < 1e-3, "{across:?}");
    }
}

#[test]
fn each_colour_has_its_own_picture() {
    let scene = car(0);
    assert_eq!(scene.colours.len(), 2);
    let looks = &scene.materials[scene.nodes[0].meshes[0].material].looks;
    let dot = |look: usize| scene.pictures[looks[look].picture.unwrap()].rgba[..4].to_vec();
    assert_eq!((dot(0), dot(1)), (vec![255, 0, 0, 255], vec![0, 0, 255, 255]));
}

/// The game's file stays its own but for the colours of the first look.
#[test]
fn a_car_of_the_game_takes_other_colours() {
    let file = body(0);
    assert_eq!(recoloured(&file, |_| None).unwrap(), None);
    let green = recoloured(&file, |palettes| {
        assert_eq!((palettes.len(), palettes[0].colours[0][0], palettes[0].colours[1][0]), (1, [255, 0, 0, 0x80], [0, 0, 255, 0x80]));
        Some(palettes.iter().map(|all| vec![[10, 200, 30]; all.colours[0].len()]).collect())
    });
    let scene = read_car(&green.unwrap().unwrap(), unmoved(&mut wheel()), &info()).unwrap();
    let looks = &scene.materials[scene.nodes[0].meshes[0].material].looks;
    let dot = |look: usize| scene.pictures[looks[look].picture.unwrap()].rgba[..4].to_vec();
    assert_eq!((dot(0), dot(1)), (vec![10, 200, 30, 255], vec![0, 0, 255, 255]));
}

/// Else the one that is no paint would put the old colours back.
#[test]
fn pictures_that_share_a_palette_take_one_colour() {
    let mut file = body(0);
    let word = |file: &[u8], at: usize| u32::from_le_bytes(file[at..at + 4].try_into().unwrap()) as usize;
    let set = word(&file, 0x48);
    let (texture, more) = (word(&file, set + 0x18), file.len());
    let entry = file[texture..texture + 0x98].to_vec();
    file.extend(entry.repeat(2));
    let table = file.len();
    // The second picture is the same in both colours.
    file.extend([2u16, 0, 0, 1, 0].iter().flat_map(|v| v.to_le_bytes()));
    file.resize(file.len().next_multiple_of(16), 0);
    let size = file.len();
    file[set + 0x14] = 2;
    for (at, value) in [(set + 0x18, more), (set + 0x30, table), (4, size)] {
        file[at..at + 4].copy_from_slice(&(value as u32).to_le_bytes());
    }
    let new = recoloured(&file, |palettes| {
        assert_eq!((palettes.len(), palettes[0].colours[1][0]), (1, [0, 0, 255, 0x80]));
        Some(vec![vec![[10, 200, 30]; 16]])
    });
    assert!(new.unwrap().is_some());
}

#[test]
fn what_changes_while_braking_is_a_brake_light() {
    let scene = car(0);
    assert_eq!(scene.nodes[0].part, Part::BrakeLight);
    assert_eq!(scene.materials[scene.nodes[0].meshes[0].material].kind, MaterialKind::Light);
    // 0x80 is solid for the game: nothing to see through, though it is drawn with blending.
    assert_eq!(car(1).materials[0].alpha, Alpha::Solid);
}

#[test]
fn the_glb_is_whole() {
    let glb = to_glb(&car(0)).unwrap();
    let word = |at: usize| u32::from_le_bytes(glb[at..at + 4].try_into().unwrap()) as usize;
    assert_eq!((&glb[..4], word(4), word(8)), (&b"glTF"[..], 2, glb.len()));
    let text = word(12);
    let root: serde_json::Value = serde_json::from_slice(&glb[20..20 + text]).unwrap();
    let binary = word(20 + text);
    assert_eq!(glb.len(), 28 + text + binary);
    for view in root["bufferViews"].as_array().unwrap() {
        let (from, size) = (view["byteOffset"].as_u64().unwrap(), view["byteLength"].as_u64().unwrap());
        assert!(from % 4 == 0 && from + size <= binary as u64);
    }
    let variants = root["extensions"]["KHR_materials_variants"]["variants"].as_array().unwrap().len();
    assert_eq!(variants, 2);
    for mesh in root["meshes"].as_array().unwrap() {
        for primitive in mesh["primitives"].as_array().unwrap() {
            for mapping in primitive["extensions"]["KHR_materials_variants"]["mappings"].as_array().unwrap_or(&Vec::new()) {
                assert!((mapping["material"].as_u64().unwrap() as usize) < root["materials"].as_array().unwrap().len());
            }
        }
    }
}

fn json(glb: &[u8]) -> Value {
    let text = u32::from_le_bytes(glb[12..16].try_into().unwrap()) as usize;
    serde_json::from_slice(&glb[20..20 + text]).unwrap()
}

/// `race`: the height of the roof on the course; 1 m in the menus.
fn imported(race: f32) -> ImportedCar {
    const S: i16 = 0x4000;
    let roof = |height| model(4, 0, [[S, S, -S], [-S, S, -S], [S, S, S], [-S, S, S]], [1.6, height, 4.0]);
    let colours = ["Red", "Blue"].map(|name| Colour { name: name.into(), colour: "#ff0000".into() }).to_vec();
    let mut wheel = wheel();
    let wheel = unmoved(&mut wheel).to_vec();
    convert(CarFiles {
        car: GameCar { id: "box".into(), name: "Box".into(), maker: "box".into(), colours },
        stance: Stance { wheelbase: 2.5, track: [1.5, 1.5], ride: 0.125 },
        body: roof(1.0),
        wheel: wheel.clone(),
        race_body: roof(race),
        race_wheel: wheel,
        info: info(),
    })
    .unwrap()
}

/// The file's zero is where the body hangs, not the ground; a race has a body of its own.
#[test]
fn menu_and_race_have_a_model_each_that_stands_at_its_height() {
    let car = imported(1.5);
    let height = |glb: &[u8], node: &str| {
        let root = json(glb);
        let mesh = root["nodes"].as_array().unwrap().iter().find(|n| n["name"] == node).unwrap()["mesh"].as_u64().unwrap();
        let points = &root["meshes"][mesh as usize]["primitives"][0]["attributes"]["POSITION"];
        root["accessors"][points.as_u64().unwrap() as usize]["max"][1].as_f64().unwrap() as f32
    };
    let (menu, race) = (height(&car.menu.glb, "brake_light"), height(&car.race.glb, "brake_light"));
    assert!((menu - 1.125).abs() < 1e-3 && (race - (0.5 + 0.75 + 0.125)).abs() < 1e-3, "{menu} {race}");
    assert_eq!(car.menu.wheels[0].centre, [0.75, car.menu.wheels[0].radius, 1.25]);
    assert!((car.eye.unwrap()[1] - 1.025).abs() < 1e-3);
}

/// What the game draws only while braking lies over the lamp as a part of its own, which has all light of its own.
#[test]
fn a_lamp_that_is_on_is_a_part_of_its_own() {
    let car = imported(1.0);
    for model in [&car.menu, &car.race] {
        assert_eq!((model.parts["brake_light"], model.parts["brake_glow"]), (Part::BrakeLight, Part::BrakeLight));
        let root = json(&model.glb);
        let own = |node: &str| {
            let mesh = root["nodes"].as_array().unwrap().iter().find(|n| n["name"] == node).unwrap()["mesh"].as_u64().unwrap();
            let material = &root["meshes"][mesh as usize]["primitives"][0]["material"];
            root["materials"][material.as_u64().unwrap() as usize]["extras"]["light"]["own"].as_f64().unwrap()
        };
        assert!(own("brake_glow") == 1.0 && own("brake_light") < 1.0);
    }
}

/// The game's numbers for the light, and its normals: turned by the matrix that stretches the car, as the chip does.
#[test]
fn the_light_is_the_games_own() {
    let scene = car(0);
    let glb = json(&to_glb(&scene).unwrap());
    let light = &glb["materials"][0]["extras"]["light"];
    let is = |key: &str, wanted: f64| assert!((light[key].as_f64().unwrap() - wanted).abs() < 1e-3, "{light}");
    [("own", 0.2), ("ambient", 0.4), ("highlight", 0.8), ("sharpness", 16.0)].into_iter().for_each(|(key, wanted)| is(key, wanted));
    let direct = glb["materials"][0]["pbrMetallicRoughness"]["baseColorFactor"][0].as_f64().unwrap();
    assert!((direct - 0.2122).abs() < 1e-3, "{direct}");
    // Slanted by half a right angle in the file, whose body is four times as long as it is high.
    let normal = scene.nodes[0].meshes[0].normals[0];
    assert!(close(normal, [0.0, 0.2425, -0.9701]), "{normal:?}");
}

#[test]
fn damaged_files_give_an_answer_and_never_a_panic() {
    let (body, mut wheel, info) = (body(1), wheel(), info());
    let wheel = unmoved(&mut wheel);
    let try_car = |body: &[u8], wheel: &[u8], info: &[u8]| {
        if let Ok(scene) = read_car(body, wheel, info) {
            to_glb(&scene).unwrap();
        }
    };
    let spoil = |file: &[u8], run: &dyn Fn(&[u8])| {
        for at in 0..file.len() {
            let mut bad = file.to_vec();
            for value in [0x80, 0xFF, file[at] ^ 1] {
                bad[at] = value;
                run(&bad);
            }
            if at % 16 == 0 {
                run(&file[..at]);
            }
        }
    };
    spoil(&body, &|bad| try_car(bad, wheel, &info));
    spoil(wheel, &|bad| try_car(&body, bad, &info));
    spoil(&info, &|bad| try_car(&body, wheel, bad));
}

#[test]
#[ignore = "needs the player's own game: GT_PSP_GAME"]
fn every_car_of_the_game_stands_on_its_wheels() {
    let game = std::path::PathBuf::from(std::env::var_os("GT_PSP_GAME").expect("GT_PSP_GAME"));
    let cars = carread::list_cars(&game).unwrap();
    assert_eq!(cars.len(), 837);
    for car in cars {
        let done = carread::import_car(&game, &car.id).unwrap_or_else(|e| panic!("{}: {e}", car.id));
        let size = |model: &[u8]| {
            let text = u32::from_le_bytes(model[12..16].try_into().unwrap()) as usize;
            let root: serde_json::Value = serde_json::from_slice(&model[20..20 + text]).unwrap();
            let body = root["meshes"].as_array().unwrap().iter().find(|m| m["name"].as_str().unwrap().starts_with("body")).unwrap();
            let ends = |which: &str, pick: fn(f64, f64) -> f64| -> [f64; 3] {
                let all = body["primitives"].as_array().unwrap().iter().map(|p| {
                    let bounds = &root["accessors"][p["attributes"]["POSITION"].as_u64().unwrap() as usize][which];
                    [0, 1, 2].map(|i| bounds[i].as_f64().unwrap())
                });
                all.reduce(|a, b| [0, 1, 2].map(|i| pick(a[i], b[i]))).unwrap()
            };
            (ends("min", f64::min), ends("max", f64::max))
        };
        for model in [&done.menu, &done.race] {
            let (low, high) = size(&model.glb);
            assert!((2.4..6.5).contains(&(high[2] - low[2])), "{}: length {}", car.id, high[2] - low[2]);
            assert!((1.2..2.8).contains(&(high[0] - low[0])), "{}: width {}", car.id, high[0] - low[0]);
            assert!(low[1] > -0.25 && high[1] < 2.8, "{}: height {} to {}", car.id, low[1], high[1]);
            for wheel in &model.wheels {
                let z = f64::from(wheel.centre[2]);
                assert!(z > low[2] && z < high[2], "{}: wheel {} at {z}", car.id, wheel.name);
                assert!((0.2..0.45).contains(&wheel.radius), "{}: radius {}", car.id, wheel.radius);
            }
        }
    }
}
