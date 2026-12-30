#![allow(dead_code)] // not every test uses all of it

use std::collections::BTreeMap;

use carpaint::car::{About, CarFile, Colour, Data, Fit, Kind, Material, Turn, Wheel, Wheels};
use carmesh::{Material as GlbMaterial, Model, Part, Triangle};

pub const PAINT: u32 = 0;
pub const GLASS: u32 = 1;
pub const RUBBER: u32 = 2;
pub const LIGHT: u32 = 3;
pub const PLASTIC: u32 = 4;

fn cuboid(name: &str, centre: [f32; 3], size: [f32; 3], material: u32) -> Part {
    let mut part = Part { name: name.into(), ..Part::default() };
    for axis in 0..3 {
        for side in [-0.5f32, 0.5] {
            let (u, v) = ((axis + 1) % 3, (axis + 2) % 3);
            let first = part.positions.len() as u32;
            for (a, b) in [(0.0f32, 0.0f32), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0)] {
                let mut position = centre;
                position[axis] += side * size[axis];
                position[u] += (a - 0.5) * size[u];
                position[v] += (b - 0.5) * size[v];
                part.positions.push(position);
            }
            let corners = if side > 0.0 { [0, 1, 2, 0, 2, 3] } else { [0, 2, 1, 0, 3, 2] };
            for triangle in corners.chunks_exact(3) {
                part.triangles.push(Triangle {
                    v: [first + triangle[0], first + triangle[1], first + triangle[2]],
                    material: Some(material),
                });
            }
        }
    }
    part
}

fn material(name: &str, colour: [f32; 4], metallic: f32, roughness: f32) -> GlbMaterial {
    GlbMaterial {
        name: name.into(),
        base_color: colour,
        metallic,
        roughness,
        ..GlbMaterial::default()
    }
}

pub fn model() -> Model {
    let mut glass = material("Glass", [0.1, 0.12, 0.12, 0.35], 0.0, 0.05);
    glass.double_sided = true;
    let mut light = material("Light", [0.8, 0.8, 0.8, 1.0], 0.0, 0.2);
    light.emissive = [1.0, 0.9, 0.7];
    Model {
        parts: vec![
            cuboid("body", [0.0, 0.6, 0.0], [1.8, 0.6, 4.0], PAINT),
            cuboid("wheel_fl", [0.8, 0.32, 1.3], [0.2, 0.64, 0.64], RUBBER),
            cuboid("wheel_fr", [-0.8, 0.32, 1.3], [0.2, 0.64, 0.64], RUBBER),
            cuboid("wheel_rl", [0.8, 0.32, -1.3], [0.2, 0.64, 0.64], RUBBER),
            cuboid("wheel_rr", [-0.8, 0.32, -1.3], [0.2, 0.64, 0.64], RUBBER),
            cuboid("windscreen", [0.0, 0.95, 0.2], [1.5, 0.4, 0.08], GLASS),
            cuboid("head_light_left", [0.55, 0.65, 2.0], [0.3, 0.15, 0.05], LIGHT),
            cuboid("steering_wheel", [0.35, 0.9, 0.2], [0.35, 0.35, 0.05], PLASTIC),
            cuboid("needle_speed", [0.35, 1.0, 0.1], [0.02, 0.15, 0.02], LIGHT),
        ],
        materials: vec![
            material("Paint", [0.6, 0.01, 0.01, 1.0], 0.2, 0.3),
            glass,
            material("Rubber", [0.02, 0.02, 0.02, 1.0], 0.0, 0.9),
            light,
            material("Plastic", [0.05, 0.05, 0.05, 1.0], 0.0, 0.6),
        ],
        glb: Default::default(),
    }
}

pub fn small_car() -> Vec<u8> {
    carmesh::write_glb(&model())
}

pub fn png() -> Vec<u8> {
    let pixels: Vec<u8> = (0..4 * 4).flat_map(|i| [i * 10, 255 - i * 10, 80, 255]).collect();
    let image = image::RgbaImage::from_raw(4, 4, pixels).unwrap();
    let mut bytes = std::io::Cursor::new(Vec::new());
    image::DynamicImage::ImageRgba8(image).write_to(&mut bytes, image::ImageFormat::Png).unwrap();
    bytes.into_inner()
}

pub fn textured_car() -> Vec<u8> {
    let mut model = model();
    model.glb.root.insert("images".into(), serde_json::json!([{ "mimeType": "image/png" }]));
    model.glb.root.insert("textures".into(), serde_json::json!([{ "source": 0 }]));
    model.glb.image_bytes = vec![Some(png())];
    model.parts[0].uvs = model.parts[0].positions.iter().map(|position| [position[0], position[1]]).collect();
    let transform = serde_json::json!({
        "scale": [2.0, 3.0],
        "rotation": std::f32::consts::FRAC_PI_2,
        "offset": [0.5, -1.0]
    });
    let texture = || serde_json::json!({ "index": 0, "extensions": { "KHR_texture_transform": transform.clone() } });
    model.materials[PAINT as usize].extra = Some(serde_json::json!({
        "pbrMetallicRoughness": {
            "baseColorTexture": texture(),
            "metallicRoughnessTexture": texture()
        },
        "normalTexture": texture(),
        "extensions": { "KHR_materials_clearcoat": { "clearcoatFactor": 1.0 } }
    }));
    model.materials[GLASS as usize].extra = Some(serde_json::json!({
        "extensions": { "KHR_materials_transmission": { "transmissionFactor": 1.0 } }
    }));
    model.materials[LIGHT as usize].extra = Some(serde_json::json!({
        "extensions": { "KHR_materials_emissive_strength": { "emissiveStrength": 3.0 } }
    }));
    carmesh::write_glb(&model)
}

pub fn wheel(centre: [f32; 3], node: &str) -> Wheel {
    Wheel { centre, radius: 0.32, width: 0.2, parts: vec![node.into()] }
}

pub fn manifest() -> CarFile {
    let mut parts = BTreeMap::new();
    parts.insert("windscreen".into(), Kind::Glass);
    parts.insert("head_light_left".into(), Kind::HeadLight);
    parts.insert("steering_wheel".into(), Kind::SteeringWheel);
    parts.insert("needle_speed".into(), Kind::NeedleSpeed);
    let mut turns = BTreeMap::new();
    turns.insert(
        "steering_wheel".into(),
        Turn { pivot: Some([0.35, 0.9, 0.2]), axis: [0.0, 0.0, -1.0], angles: [-450.0, 450.0], values: [-1.0, 1.0] },
    );
    turns.insert(
        "needle_speed".into(),
        Turn { pivot: Some([0.35, 1.0, 0.1]), axis: [0.0, 0.0, 1.0], angles: [0.0, 270.0], values: [0.0, 260.0] },
    );
    let mut materials = BTreeMap::new();
    materials.insert(
        "Paint".into(),
        Material { kind: Some(carpaint::car::Finish::Paint), colour: Some("#b01020".into()), rough: Some(0.3), metal: Some(0.6), ..Material::default() },
    );
    materials.insert("Glass".into(), Material { kind: Some(carpaint::car::Finish::Glass), ..Material::default() });
    materials.insert("Rubber".into(), Material { kind: Some(carpaint::car::Finish::Rubber), ..Material::default() });
    materials.insert(
        "Light".into(),
        Material { kind: Some(carpaint::car::Finish::Light), glow: Some(2.0), ..Material::default() },
    );
    materials.insert("Plastic".into(), Material { kind: Some(carpaint::car::Finish::Plastic), ..Material::default() });
    CarFile {
        eye: None,
        format: 1,
        car: About {
            name: "Test Car".into(),
            like: "s2000_99".into(),
            replaces: false,
            maker: Some("honda".into()),
            price: Some(25_000),
            year: Some(2026),
        },
        data: Some(Data { power: Some(300), weight: Some(1200), drive: Some("FR".into()), ..Data::default() }),
        fit: Fit::default(),
        wheels: Wheels {
            fl: Some(wheel([0.8, 0.32, 1.3], "wheel_fl")),
            fr: Some(wheel([-0.8, 0.32, 1.3], "wheel_fr")),
            rl: Some(wheel([0.8, 0.32, -1.3], "wheel_rl")),
            rr: Some(wheel([-0.8, 0.32, -1.3], "wheel_rr")),
        },
        parts,
        turns,
        materials,
        colours: vec![Colour {
            name: "Red".into(),
            colour: "#b01020".into(),
            metallic: 0.5,
            pearl_colour: None,
            pearl: 0.0,
            design: BTreeMap::new(),
            layers: Vec::new(),
        }],
        engine: None,
    }
}
