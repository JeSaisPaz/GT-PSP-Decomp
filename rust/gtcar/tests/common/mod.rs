//! A car made of boxes: body, glass, four wheels with two levels of detail, lamps, an interior with a steering wheel
//! and two needles, two colours of which one is a paint design.
use gtcar::*;

const PAINT: u32 = 0;
const GLASS: u32 = 1;
const RUBBER: u32 = 2;
const LIGHT: u32 = 3;
const PLASTIC: u32 = 4;

/// A box around the origin, without normals and tangents: they are made.
fn cuboid(material: u32, size: [f32; 3], at: [f32; 3]) -> Mesh {
    let mut mesh = Mesh { material, ..Mesh::default() };
    for axis in 0..3 {
        for side in [-0.5f32, 0.5] {
            let (u, v) = ((axis + 1) % 3, (axis + 2) % 3);
            let first = mesh.vertices.len() as u32;
            for (a, b) in [(0.0f32, 0.0f32), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0)] {
                let mut position = at;
                position[axis] += side * size[axis];
                position[u] += (a - 0.5) * size[u];
                position[v] += (b - 0.5) * size[v];
                mesh.vertices.push(Vertex { position, uv: [a, 1.0 - b], ..Vertex::default() });
            }
            let corners = if side > 0.0 { [0, 1, 2, 0, 2, 3] } else { [0, 2, 1, 0, 3, 2] };
            mesh.indices.extend(corners.map(|c| first + c));
        }
    }
    mesh
}

/// A wheel around X with `n` sides, normals made smooth.
fn wheel(n: u32) -> Mesh {
    let mut mesh = Mesh { material: RUBBER, ..Mesh::default() };
    for i in 0..=n {
        let (sin, cos) = (i as f32 / n as f32 * std::f32::consts::TAU).sin_cos();
        for x in [-0.1, 0.1] {
            let uv = [i as f32 / n as f32 * 4.0, 0.5 - 5.0 * x];
            mesh.vertices.push(Vertex { position: [x, 0.32 * cos, 0.32 * sin], uv, ..Vertex::default() });
        }
    }
    let hub = mesh.vertices.len() as u32;
    for x in [-0.1, 0.1] {
        mesh.vertices.push(Vertex { position: [x, 0.0, 0.0], ..Vertex::default() });
    }
    for a in (0..n).map(|i| 2 * i) {
        mesh.indices.extend([a, a + 2, a + 1, a + 1, a + 2, a + 3]); // tread
        mesh.indices.extend([hub, a + 2, a, hub + 1, a + 1, a + 3]); // sides
    }
    mesh
}

fn part(kind: PartKind, pivot: [f32; 3], mesh: Mesh) -> Part {
    Part { kind, pivot, turn: None, levels: vec![vec![mesh]] }
}

/// Stripes of `a` over `b`.
fn stripes(side: u32, a: [u8; 4], b: [u8; 4]) -> Vec<u8> {
    (0..side * side).flat_map(|i| if i % side / 4 % 2 == 0 { a } else { b }).collect()
}

pub fn box_car() -> Car {
    use PartKind::*;
    let turn = |axis, angles, values| Some(Turn { axis, angles, values });
    let mut parts = vec![
        Part {
            levels: vec![
                vec![cuboid(PAINT, [1.7, 0.5, 4.0], [0.0, 0.55, 0.0]), cuboid(PLASTIC, [1.72, 0.1, 3.0], [0.0, 0.3, 0.0])],
                vec![cuboid(PAINT, [1.7, 0.6, 4.0], [0.0, 0.5, 0.0])],
            ],
            ..part(Body, [0.0; 3], Mesh::default())
        },
        part(Glass, [0.0, 1.0, -0.2], cuboid(GLASS, [1.4, 0.45, 1.8], [0.0; 3])),
        part(NumberPlate, [0.0, 0.5, -2.01], cuboid(PLASTIC, [0.5, 0.11, 0.01], [0.0; 3])),
        part(Interior, [0.0, 0.8, 0.3], cuboid(PLASTIC, [1.4, 0.2, 0.3], [0.0; 3])),
        Part {
            turn: turn([0.0, 0.0, -1.0], [-7.8, 7.8], [-1.0, 1.0]),
            ..part(SteeringWheel, [0.35, 0.95, 0.1], cuboid(PLASTIC, [0.36, 0.36, 0.02], [0.0; 3]))
        },
        Part {
            turn: turn([0.0, 0.0, 1.0], [0.0, 4.5], [0.0, 260.0]),
            ..part(SpeedNeedle, [0.4, 0.92, 0.14], cuboid(LIGHT, [0.004, 0.05, 0.002], [0.0, 0.02, 0.0]))
        },
        Part {
            turn: turn([0.0, 0.0, 1.0], [0.0, 4.5], [0.0, 8000.0]),
            ..part(EngineSpeedNeedle, [0.3, 0.92, 0.14], cuboid(LIGHT, [0.004, 0.05, 0.002], [0.0, 0.02, 0.0]))
        },
    ];
    for (kind, x, z) in [(WheelFrontLeft, 0.75, 1.25), (WheelFrontRight, -0.75, 1.25), (WheelRearLeft, 0.75, -1.25), (WheelRearRight, -0.75, -1.25)] {
        parts.push(Part { levels: vec![vec![wheel(32)], vec![wheel(10)]], ..part(kind, [x, 0.32, z], Mesh::default()) });
    }
    for x in [0.6, -0.6] {
        for (kind, y, z) in [(HeadLight, 0.6, 2.0), (TailLight, 0.65, -2.0), (BrakeLight, 0.55, -2.0), (ReverseLight, 0.45, -2.0), (Indicator, 0.45, 2.0)] {
            parts.push(part(kind, [x, y, z], cuboid(LIGHT, [0.25, 0.08, 0.02], [0.0; 3])));
        }
    }
    let material = |kind, colour, roughness| Material {
        kind,
        colour,
        glow: [0.0; 3],
        roughness,
        metal: 0.0,
        colour_picture: None,
        normal_picture: None,
        surface_picture: None,
        two_sided: false,
        cut_out: false,
        game_light: false,
    };
    let dents: Vec<u8> = (0..16 * 8).flat_map(|i| [128 + (i % 16 * 7) as u8, 128 - (i / 16 * 9) as u8, 230, 255]).collect();
    let colour = |name: &str, paint, metallic, design| Colour {
        name: name.into(),
        paint,
        metallic,
        pearl: [0.1, 0.2, 0.9],
        pearl_strength: metallic / 2.0,
        design,
    };
    Car {
        parts,
        materials: vec![
            Material { colour_picture: Some(0), ..material(MaterialKind::Paint, [1.0; 4], 0.3) },
            material(MaterialKind::Glass, [0.1, 0.12, 0.12, 0.35], 0.02),
            Material { normal_picture: Some(1), ..material(MaterialKind::Rubber, [0.02, 0.02, 0.02, 1.0], 0.9) },
            Material { glow: [4.0, 3.5, 3.0], two_sided: true, ..material(MaterialKind::Light, [0.8, 0.8, 0.8, 1.0], 0.2) },
            Material {
                surface_picture: Some(2),
                cut_out: true,
                ..material(MaterialKind::Plastic, [0.05, 0.05, 0.05, 1.0], 0.6)
            },
        ],
        pictures: vec![
            Picture::colour(32, 32, &stripes(32, [0, 0, 0, 0], [255, 255, 255, 40])).unwrap(),
            Picture::normals(16, 8, &dents).unwrap(),
            Picture::surface(10, 6, &[0, 200, 20, 255].repeat(60)).unwrap(),
        ],
        colours: vec![
            colour("Signal Red", [0.6, 0.01, 0.01], 0.0, false),
            colour("Bleu métallisé", [0.02, 0.05, 0.4], 0.8, true),
        ],
        eye: Some(Eye { position: [0.35, 1.05, -0.3], direction: [0.0, 0.0, 1.0] }),
    }
}

/// The box as a copy of one of the game's cars: lit as those, with holes in its paint.
#[allow(dead_code)] // not every test that has this file uses it
pub fn copied_car() -> Car {
    let mut car = box_car();
    for material in &mut car.materials {
        material.game_light = true;
    }
    car.materials[PAINT as usize].cut_out = true;
    car
}

pub fn box_design() -> PaintDesign {
    let picture = Picture::colour(64, 64, &stripes(64, [250, 200, 0, 255], [0, 0, 0, 0])).unwrap();
    PaintDesign { pictures: vec![(PAINT, picture.into())] }
}
