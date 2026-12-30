mod common;

use common::{box_car, box_design, copied_car};
use gtcar::*;

const DATA: &str = concat!(env!("CARGO_MANIFEST_DIR"), "/../../runtime/mod/tests/data/");

/// What is written comes back, and once more gives the same bytes. The file made at the first version of the format
/// (the game's reader is tested with it) can still be read.
#[test]
fn a_car_survives_its_file() {
    let car = box_car();
    let file = write(&car).unwrap();
    let back = read(&file).unwrap();
    let mut expected = car;
    for (part, read) in expected.parts.iter_mut().zip(&back.parts) {
        assert!(read.levels.iter().flatten().flat_map(|m| &m.vertices).all(|v| v.tangent[3].abs() == 1.0));
        part.levels.clone_from(&read.levels); // normals were made
    }
    assert_eq!(back, expected);
    assert_eq!(write(&back).unwrap(), file);

    let first = std::fs::read(format!("{DATA}box.gtcar")).unwrap();
    assert_eq!(write(&read(&first).unwrap()).unwrap(), first);

    assert_eq!(designs(&first).unwrap(), [1]);
    let without = Car { eye: None, ..back };
    assert_eq!(read(&write(&without).unwrap()).unwrap(), without);

    let design = box_design();
    let file = write_design(&design).unwrap();
    assert_eq!(read_design(&file).unwrap(), design);
    assert_eq!(read_design(&std::fs::read(DATA.to_string() + &design_file("box.gtcar", 1)).unwrap()).unwrap(), design);
}

/// Readers of the first version refuse three things, and nothing else is of a newer one.
#[test]
fn what_older_readers_refuse_is_newer() {
    let newer = |change: &dyn Fn(&mut Car)| {
        let mut car = box_car();
        change(&mut car);
        is_newer(&write(&car).unwrap()).unwrap()
    };
    fn material(car: &mut Car, kind: MaterialKind) -> &mut Material {
        car.materials.iter_mut().find(|m| m.kind == kind).unwrap()
    }
    assert!(!newer(&|_| ()));
    assert!(!newer(&|c| material(c, MaterialKind::Plastic).cut_out = true));
    assert!(!newer(&|c| material(c, MaterialKind::Paint).two_sided = true));
    assert!(newer(&|c| material(c, MaterialKind::Paint).cut_out = true));
    assert!(newer(&|c| material(c, MaterialKind::Rubber).game_light = true));
    assert!(is_newer(&write(&copied_car()).unwrap()).unwrap());

    let picture = box_design().pictures[0].1.clone();
    let mut other = (*picture).clone();
    other.blocks[0] ^= 1;
    let design = |pictures| is_newer(&write_design(&PaintDesign { pictures }).unwrap()).unwrap();
    assert!(!design(vec![(0, picture.clone())]));
    assert!(!design(vec![(0, picture.clone()), (2, other.into())]));
    assert!(design(vec![(0, picture.clone()), (2, picture)]));
    assert!(is_newer(b"gtcar").is_err());
}

/// Each rule by itself, with a reason that names what is wrong.
#[test]
fn a_car_that_breaks_a_rule_is_refused() {
    let refused = |what: &str, change: &dyn Fn(&mut Car)| {
        let mut car = box_car();
        change(&mut car);
        let why = write(&car).expect_err(what).0;
        assert!(why.contains(what), "{what}: {why}");
    };
    fn part(car: &mut Car, kind: PartKind) -> &mut Part {
        car.parts.iter_mut().find(|p| p.kind == kind).unwrap()
    }
    refused("no body", &|c| c.parts.retain(|p| p.kind != PartKind::Body));
    refused("four wheels", &|c| part(c, PartKind::WheelRearLeft).kind = PartKind::Glass);
    refused("four wheels", &|c| part(c, PartKind::Glass).kind = PartKind::WheelRearLeft);
    refused("more than one", &|c| part(c, PartKind::SpeedNeedle).kind = PartKind::EngineSpeedNeedle);
    refused("needs an axis", &|c| part(c, PartKind::SpeedNeedle).turn = None);
    refused("only a steering wheel", &|c| {
        part(c, PartKind::Body).turn = Some(Turn { axis: [0.0, 1.0, 0.0], angles: [0.0; 2], values: [0.0, 1.0] })
    });
    refused("smaller one first", &|c| part(c, PartKind::SpeedNeedle).turn.as_mut().unwrap().values = [5.0, 5.0]);
    refused("levels of detail", &|c| {
        let part = part(c, PartKind::Body);
        part.levels = vec![part.levels[1].clone(); 5];
    });
    refused("levels of detail", &|c| {
        let part = part(c, PartKind::Interior);
        part.levels.push(part.levels[0].clone());
    });
    refused("level 0", &|c| part(c, PartKind::Body).levels[0].clear());
    refused("m away", &|c| part(c, PartKind::Glass).pivot[1] = f32::NAN);
    let mesh = |c: &mut Car, change: &dyn Fn(&mut Mesh)| change(&mut part(c, PartKind::Body).levels[0][0]);
    refused("is the car's size right", &|c| mesh(c, &|m| m.vertices[3].position[2] = 400.0));
    refused("vertex that is not there", &|c| mesh(c, &|m| m.indices[4] = 24));
    refused("three corners", &|c| mesh(c, &|m| m.indices.truncate(5)));
    refused("material that is not there", &|c| mesh(c, &|m| m.material = 5));
    refused("no triangles", &|c| mesh(c, &|m| m.indices.clear()));
    refused("too large", &|c| mesh(c, &|m| m.vertices.resize(MAX_VERTICES + 1, m.vertices[0])));
    refused("place in its picture", &|c| mesh(c, &|m| m.vertices[0].uv[0] = f32::INFINITY));
    refused("from 0 to 1", &|c| c.materials[0].roughness = 1.5);
    refused("glow", &|c| c.materials[0].glow[2] = -1.0);
    refused("cut out", &|c| c.materials[1].cut_out = true);
    refused("right format", &|c| c.materials[0].normal_picture = Some(0));
    refused("not there", &|c| c.materials[0].colour_picture = Some(3));
    refused("smaller sizes", &|c| c.pictures[1].blocks.truncate(16));
    refused("4096", &|c| c.pictures[1].width = 8192);
    refused("section COLR", &|c| c.colours.clear());
    refused("section COLR", &|c| c.colours = vec![c.colours[0].clone(); 33]);
    refused("name", &|c| c.colours[0].name.clear());
    refused("name", &|c| c.colours[0].name = "é".repeat(32));
    refused("name", &|c| c.colours[0].name = "Red\n".into());
    refused("name", &|c| c.colours[0].name = "Red\0".into());
    refused("driver's eye", &|c| c.eye.as_mut().unwrap().direction = [0.0, 1.0, 0.0]);
    refused("driver's eye", &|c| c.eye.as_mut().unwrap().position[1] = f32::NAN);
    refused("64 are allowed", &|c| {
        let side = MAX_PICTURE_SIDE;
        let blocks = 16 * (0..13).map(|n| (side >> n).div_ceil(4).pow(2) as usize).sum::<usize>();
        c.pictures.extend(vec![Picture { format: PictureFormat::Pair, width: side, height: side, blocks: vec![0; blocks] }; 3]);
    });

    let mut design = box_design();
    design.pictures.push(design.pictures[0].clone());
    assert!(write_design(&design).unwrap_err().0.contains("rising"));
    assert!(write_design(&PaintDesign::default()).is_err());
}

#[test]
fn a_copy_of_the_games_car_keeps_its_light_and_holes() {
    let file = write(&copied_car()).unwrap();
    let back = read(&file).unwrap();
    assert!(back.materials.iter().all(|m| m.game_light) && back.materials[0].cut_out);
    assert_eq!(write(&back).unwrap(), file);
}

/// The same picture on all of the paint is in the file once.
#[test]
fn one_picture_does_for_all_paint() {
    let one = box_design();
    let mut three = one.clone();
    three.pictures.extend([2, 5].map(|material| (material, one.pictures[0].1.clone())));
    let file = write_design(&three).unwrap();
    assert!(file.len() < write_design(&one).unwrap().len() + 64);
    assert_eq!(read_design(&file).unwrap(), three);
}

/// The reasons a player or author may meet, by what happened to the file.
#[test]
fn a_damaged_file_says_what_is_wrong() {
    let file = write(&box_car()).unwrap();
    let why = |file: &[u8]| check(file).unwrap_err().0;
    assert!(why(b"").contains("no car file"));
    assert!(why(&write_design(&box_design()).unwrap()).contains("no car file"));
    assert!(why(&file[..file.len() - 1]).contains("cut short"));
    let mut newer = file.clone();
    newer[8] = 2;
    assert!(why(&newer).contains("up to date"));
    let mut changed = file;
    *changed.last_mut().unwrap() ^= 1;
    assert!(why(&changed).contains("damaged"));
}

fn mesh_after_writing(mesh: Mesh) -> Mesh {
    let mut car = box_car();
    car.parts[0].levels = vec![vec![mesh]];
    read(&write(&car).unwrap()).unwrap().parts.swap_remove(0).levels.swap_remove(0).swap_remove(0)
}

/// Eight shared corners of a box: every side stays flat, and gets corners of its own.
#[test]
fn made_normals_keep_edges_sharp() {
    let corner = |i: u32| Vertex { position: [i & 1, i >> 1 & 1, i >> 2].map(|b| b as f32), ..Vertex::default() };
    let sides = [[0, 4, 6, 2], [1, 3, 7, 5], [0, 1, 5, 4], [2, 6, 7, 3], [0, 2, 3, 1], [4, 5, 7, 6]];
    let indices = sides.iter().flat_map(|s| [s[0], s[1], s[2], s[0], s[2], s[3]]).collect();
    let mesh = mesh_after_writing(Mesh { material: 0, vertices: (0..8).map(corner).collect(), indices });
    assert_eq!(mesh.vertices.len(), 24);
    for (side, corners) in mesh.indices.chunks(6).enumerate() {
        let mut out = [0.0; 3];
        out[side / 2] = if side % 2 == 0 { -1.0 } else { 1.0 };
        assert!(corners.iter().all(|&i| mesh.vertices[i as usize].normal == out), "side {side}");
    }
}

/// A round tube whose rows of vertices are doubled at the picture's seam: normals point away from the middle, at the
/// seam too. A triangle without an area does no harm.
#[test]
fn made_normals_are_round_where_the_model_is() {
    let n = 24;
    let mut mesh = Mesh::default();
    for i in 0..=n {
        let (sin, cos) = ((i % n) as f32 / n as f32 * std::f32::consts::TAU).sin_cos();
        for x in [0.0, 1.0] {
            mesh.vertices.push(Vertex { position: [x, cos, sin], uv: [i as f32, x], ..Vertex::default() });
        }
    }
    mesh.indices = (0..n).flat_map(|i| [2 * i, 2 * i + 2, 2 * i + 1, 2 * i + 1, 2 * i + 2, 2 * i + 3]).collect();
    mesh.indices.extend([0, 0, 1]);
    let mesh = mesh_after_writing(mesh);
    assert_eq!(mesh.vertices.len(), 2 * (n as usize + 1));
    for v in &mesh.vertices {
        let out = v.normal[1] * v.position[1] + v.normal[2] * v.position[2];
        assert!(out > 0.999, "{v:?}");
    }
}

/// A picture on a wall, seen from +Z, upright and mirrored: the tangent runs to its right, the bitangent to its top.
#[test]
fn made_tangents_follow_the_picture() {
    for mirrored in [false, true] {
        let corner = |x: f32, y: f32| Vertex {
            position: [x, y, 0.0],
            normal: [0.0, 0.0, 1.0],
            uv: [if mirrored { 1.0 - x } else { x }, 1.0 - y],
            ..Vertex::default()
        };
        let vertices = vec![corner(0.0, 0.0), corner(1.0, 0.0), corner(1.0, 1.0), corner(0.0, 1.0)];
        let mesh = mesh_after_writing(Mesh { material: 0, vertices, indices: vec![0, 1, 2, 0, 2, 3] });
        let expected = if mirrored { [-1.0, 0.0, 0.0, -1.0] } else { [1.0, 0.0, 0.0, 1.0] };
        assert!(mesh.vertices.iter().all(|v| v.tangent == expected), "{:?}", mesh.vertices);
    }
}

/// Two walls beside each other, one with its picture mirrored: the corners between them are doubled, no others, and
/// each side has the tangents of its picture.
#[test]
fn made_tangents_split_where_the_picture_is_mirrored() {
    let vertices = (0..6)
        .map(|i| {
            let (x, y) = ((i % 3) as f32, (i / 3) as f32);
            Vertex { position: [x, y, 0.0], normal: [0.0, 0.0, 1.0], uv: [(x - 1.0).abs(), 1.0 - y], ..Vertex::default() }
        })
        .collect();
    let mesh = mesh_after_writing(Mesh { material: 0, vertices, indices: vec![0, 1, 4, 0, 4, 3, 1, 2, 5, 1, 5, 4] });
    assert_eq!(mesh.vertices.len(), 8);
    for (corner, &i) in mesh.indices.iter().enumerate() {
        let expected = if corner < 6 { [-1.0, 0.0, 0.0, -1.0] } else { [1.0, 0.0, 0.0, 1.0] };
        assert_eq!(mesh.vertices[i as usize].tangent, expected, "corner {corner}");
    }
}

/// Whatever numbers an imported model has, the answer is a file or a reason: nonsense, holes and doubles, tiny and
/// huge, with and without normals.
#[test]
fn strange_meshes_do_no_harm() {
    let mut state = 88_172_645_463_325_252u64;
    let mut below = |n: u64| {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        (state >> 16) % n
    };
    let numbers = [0.0, -0.0, 1.0, -1.0, 0.5, 1e-30, 1e-3, 49.0, 0.70710677, f32::NAN, f32::INFINITY, 1e30];
    let (mut good, mut car) = (0, box_car());
    let small = car.parts[1].levels.clone(); // so that a thousand cars take seconds
    car.parts.iter_mut().for_each(|part| part.levels.clone_from(&small));
    for round in 0..1000 {
        let kinds = if round % 5 == 0 { numbers.len() } else { 9 } as u64;
        let mut number = || numbers[below(kinds) as usize];
        let vertices: Vec<_> = (0..12)
            .map(|_| Vertex {
                position: [number(), number(), number()],
                normal: if round % 2 == 0 { [0.0; 3] } else { [0.0, 1.0, 0.0] },
                uv: [number(), number()],
                ..Vertex::default()
            })
            .collect();
        let indices = (0..60).map(|_| below(12) as u32).collect();
        car.parts[0].levels = vec![vec![Mesh { material: 0, vertices, indices }]];
        good += usize::from(write(&car).is_ok());
        assert!(round % 5 == 0 || good > 0);
    }
    assert!((800..1000).contains(&good), "{good}");
}

/// A million faces around one point must not take minutes.
#[test]
fn many_faces_at_one_place_are_no_trap() {
    let n = 200_000u32;
    let mut vertices = vec![Vertex::default()];
    // Directions all over the sphere.
    vertices.extend((0..n).map(|i| {
        let (y, a) = (1.0 - 2.0 * (i as f32 + 0.5) / n as f32, i as f32 * 2.4);
        let r = (1.0 - y * y).sqrt();
        Vertex { position: [r * a.cos(), y, r * a.sin()], ..Vertex::default() }
    }));
    let indices = (0..n).flat_map(|i| [0, 1 + i, 1 + (i * 7 + 1) % n]).collect();
    let start = std::time::Instant::now();
    mesh_after_writing(Mesh { material: 0, vertices, indices });
    assert!(start.elapsed().as_secs() < 30, "{:?}", start.elapsed());
}
