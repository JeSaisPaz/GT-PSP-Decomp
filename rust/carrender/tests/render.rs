use serde_json::{json, Value};
use carrender::{Background, Camera, FreeCamera, RenderOptions};

struct Glb {
    json: Value,
    bin: Vec<u8>,
}

impl Glb {
    fn new() -> Self {
        Self {
            json: json!({
                "asset": {"version": "2.0"}, "scene": 0, "scenes": [{"nodes": []}],
                "nodes": [], "meshes": [], "materials": [], "accessors": [],
                "bufferViews": [], "buffers": [{"byteLength": 0}], "images": [], "textures": []
            }),
            bin: Vec::new(),
        }
    }

    fn view(&mut self, bytes: &[u8]) -> usize {
        while self.bin.len() % 4 != 0 { self.bin.push(0); }
        let offset = self.bin.len();
        self.bin.extend_from_slice(bytes);
        let index = self.json["bufferViews"].as_array().unwrap().len();
        self.json["bufferViews"].as_array_mut().unwrap().push(json!({
            "buffer": 0, "byteOffset": offset, "byteLength": bytes.len()
        }));
        index
    }

    fn accessor(&mut self, bytes: &[u8], count: usize, kind: &str, component: u32) -> usize {
        let view = self.view(bytes);
        let index = self.json["accessors"].as_array().unwrap().len();
        self.json["accessors"].as_array_mut().unwrap().push(json!({
            "bufferView": view, "componentType": component, "count": count, "type": kind
        }));
        index
    }

    fn texture(&mut self, rgba: [u8; 4]) -> usize {
        self.texture_pixels(1, 1, &rgba)
    }

    fn texture_pixels(&mut self, width: u32, height: u32, rgba: &[u8]) -> usize {
        let mut encoded = Vec::new();
        {
            let mut encoder = png::Encoder::new(&mut encoded, width, height);
            encoder.set_color(png::ColorType::Rgba);
            encoder.set_depth(png::BitDepth::Eight);
            let mut writer = encoder.write_header().unwrap();
            writer.write_image_data(rgba).unwrap();
        }
        let view = self.view(&encoded);
        let image = self.json["images"].as_array().unwrap().len();
        self.json["images"].as_array_mut().unwrap().push(json!({"bufferView": view, "mimeType": "image/png"}));
        self.json["textures"].as_array_mut().unwrap().push(json!({"source": image}));
        image
    }

    fn material(&mut self, material: Value) -> usize {
        let index = self.json["materials"].as_array().unwrap().len();
        self.json["materials"].as_array_mut().unwrap().push(material);
        index
    }

    fn quad(&mut self, name: &str, z: f32, material: usize) {
        self.quad_at(name, z, material, 0.0);
    }

    fn quad_at(&mut self, name: &str, z: f32, material: usize, x: f32) -> usize {
        let positions = [-1.0f32, -1.0, z, 1.0, -1.0, z, 1.0, 1.0, z, -1.0, 1.0, z];
        let normals = [0.0f32, 0.0, 1.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0];
        let tangents = [1.0f32, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0];
        let uvs = [0.0f32, 0.0, 1.0, 0.0, 1.0, 1.0, 0.0, 1.0];
        let indices = [0u16, 1, 2, 0, 2, 3];
        let floats = |values: &[f32]| values.iter().flat_map(|v| v.to_le_bytes()).collect::<Vec<_>>();
        let position = self.accessor(&floats(&positions), 4, "VEC3", 5126);
        self.json["accessors"][position]["min"] = json!([-1.0, -1.0, z]);
        self.json["accessors"][position]["max"] = json!([1.0, 1.0, z]);
        let normal = self.accessor(&floats(&normals), 4, "VEC3", 5126);
        let tangent = self.accessor(&floats(&tangents), 4, "VEC4", 5126);
        let uv = self.accessor(&floats(&uvs), 4, "VEC2", 5126);
        let index = self.accessor(&indices.iter().flat_map(|v| v.to_le_bytes()).collect::<Vec<_>>(), 6, "SCALAR", 5123);
        let mesh = self.json["meshes"].as_array().unwrap().len();
        self.json["meshes"].as_array_mut().unwrap().push(json!({"primitives": [{
            "attributes": {"POSITION": position, "NORMAL": normal, "TANGENT": tangent, "TEXCOORD_0": uv},
            "indices": index, "material": material, "mode": 4
        }]}));
        let node = self.json["nodes"].as_array().unwrap().len();
        self.json["nodes"].as_array_mut().unwrap().push(json!({"name": name, "mesh": mesh, "translation": [x, 0.0, 0.0]}));
        self.json["scenes"][0]["nodes"].as_array_mut().unwrap().push(json!(node));
        node
    }

    fn finish(mut self) -> Vec<u8> {
        self.json["buffers"][0]["byteLength"] = json!(self.bin.len());
        let mut json = serde_json::to_vec(&self.json).unwrap();
        while json.len() % 4 != 0 { json.push(b' '); }
        while self.bin.len() % 4 != 0 { self.bin.push(0); }
        let length = 12 + 8 + json.len() + 8 + self.bin.len();
        let mut out = Vec::with_capacity(length);
        out.extend_from_slice(b"glTF");
        out.extend_from_slice(&2u32.to_le_bytes());
        out.extend_from_slice(&(length as u32).to_le_bytes());
        out.extend_from_slice(&(json.len() as u32).to_le_bytes());
        out.extend_from_slice(&0x4e4f534au32.to_le_bytes());
        out.extend_from_slice(&json);
        out.extend_from_slice(&(self.bin.len() as u32).to_le_bytes());
        out.extend_from_slice(&0x004e4942u32.to_le_bytes());
        out.extend_from_slice(&self.bin);
        out
    }
}

fn options() -> RenderOptions {
    RenderOptions {
        width: 32,
        height: 32,
        samples: 4,
        threads: 1,
        camera: Camera::Free(FreeCamera {
            eye: [0.0, 0.0, 3.0], target: [0.0, 0.0, 0.0], up: [0.0, 1.0, 0.0],
            fov_y: 60.0, near: 0.05,
        }),
        background: Background::Colour([1.0, 1.0, 1.0]),
        ..RenderOptions::default()
    }
}

fn flat_material(colour: [f32; 4]) -> Value {
    json!({"pbrMetallicRoughness": {"baseColorFactor": colour, "metallicFactor": 0.0, "roughnessFactor": 1.0}, "doubleSided": true})
}

#[test]
fn depth_order_does_not_depend_on_node_order() {
    let render = |reverse: bool| {
        let mut glb = Glb::new();
        let red = glb.material(flat_material([1.0, 0.0, 0.0, 1.0]));
        let blue = glb.material(flat_material([0.0, 0.0, 1.0, 1.0]));
        if reverse {
            glb.quad("far", -1.0, blue);
            glb.quad("near", 0.0, red);
        } else {
            glb.quad("near", 0.0, red);
            glb.quad("far", -1.0, blue);
        }
        carrender::render_bytes(&glb.finish(), &options()).unwrap()
    };
    let first = render(false);
    let second = render(true);
    assert_eq!(first.rgba, second.rgba);
    let centre = first.pixel(16, 16);
    assert!(centre[0] > 150 && centre[2] < 80, "near red quad was not kept: {centre:?}");
}

#[test]
fn base_colour_texture_is_sampled() {
    let mut glb = Glb::new();
    let texture = glb.texture([255, 0, 0, 255]);
    let material = glb.material(json!({
        "pbrMetallicRoughness": {"baseColorFactor": [1.0, 1.0, 1.0, 1.0], "baseColorTexture": {"index": texture}, "metallicFactor": 0.0, "roughnessFactor": 1.0},
        "doubleSided": true
    }));
    glb.quad("body", 0.0, material);
    let picture = carrender::render_bytes(&glb.finish(), &options()).unwrap();
    let centre = picture.pixel(16, 16);
    assert!(centre[0] > 150 && centre[1] < 80 && centre[2] < 80, "base texture was not applied: {centre:?}");
}

#[test]
fn base_colour_texture_is_interpolated() {
    let mut glb = Glb::new();
    let texture = glb.texture_pixels(2, 1, &[255, 0, 0, 255, 0, 0, 255, 255]);
    let material = glb.material(json!({
        "pbrMetallicRoughness": {"baseColorTexture": {"index": texture}, "metallicFactor": 0.0, "roughnessFactor": 1.0},
        "doubleSided": true
    }));
    glb.quad("body", 0.0, material);
    let picture = carrender::render_bytes(&glb.finish(), &options()).unwrap();
    let centre = picture.pixel(16, 16);
    assert!(centre[0] > 60 && centre[2] > 60, "neighbouring texels were not interpolated: {centre:?}");
}

#[test]
fn normal_map_green_channel_faces_the_sun() {
    let render = |normal: [u8; 4]| {
        let mut glb = Glb::new();
        let texture = glb.texture(normal);
        let material = glb.material(json!({
            "pbrMetallicRoughness": {"baseColorFactor": [0.5, 0.5, 0.5, 1.0], "metallicFactor": 0.0, "roughnessFactor": 1.0},
            "normalTexture": {"index": texture}, "doubleSided": true
        }));
        glb.quad("body", 0.0, material);
        carrender::render_bytes(&glb.finish(), &options()).unwrap()
    };
    let flat = render([128, 128, 255, 255]).pixel(16, 16);
    let tilted = render([128, 255, 128, 255]).pixel(16, 16);
    assert!(tilted[0] > flat[0] + 10, "normal map was ignored or its green channel was reversed: flat={flat:?}, tilted={tilted:?}");
}

#[test]
fn glass_shows_the_surface_behind_it() {
    let mut glb = Glb::new();
    let red = glb.material(flat_material([1.0, 0.0, 0.0, 1.0]));
    let glass = glb.material(json!({
        "pbrMetallicRoughness": {"baseColorFactor": [1.0, 1.0, 1.0, 0.25], "metallicFactor": 0.0, "roughnessFactor": 0.0},
        "alphaMode": "BLEND", "doubleSided": true
    }));
    glb.quad("behind", -1.0, red);
    glb.quad("glass", 0.0, glass);
    let picture = carrender::render_bytes(&glb.finish(), &options()).unwrap();
    let centre = picture.pixel(16, 16);
    assert!(centre[0] > centre[1] + 40 && centre[1] > 20, "glass hid or completely replaced the red surface: {centre:?}");
}

#[test]
fn one_part_has_no_geometry_or_shadow_from_other_parts() {
    let render = |include_other: bool| {
        let mut glb = Glb::new();
        let red = glb.material(flat_material([1.0, 0.0, 0.0, 1.0]));
        let blue = glb.material(flat_material([0.0, 0.0, 1.0, 1.0]));
        let chosen = glb.quad_at("chosen", 0.0, red, -1.0);
        glb.json["nodes"][chosen]["rotation"] = json!([0.7071068, 0.0, 0.0, 0.7071068]);
        glb.json["nodes"][chosen]["translation"] = json!([-1.0, -1.0, 0.0]);
        if include_other {
            let other = glb.quad_at("other", 0.0, blue, 1.0);
            glb.json["nodes"][other]["rotation"] = json!([0.7071068, 0.0, 0.0, 0.7071068]);
            glb.json["nodes"][other]["translation"] = json!([1.0, -1.0, 0.0]);
        }
        let mut options = options();
        options.width = 64;
        options.height = 64;
        options.part = Some("chosen".into());
        options.background = Background::Transparent;
        options.camera = Camera::Free(FreeCamera {
            eye: [0.0, 5.0, 0.0], target: [0.0, 0.0, 0.0], up: [0.0, 0.0, -1.0], fov_y: 60.0, near: 0.05,
        });
        carrender::render_bytes(&glb.finish(), &options).unwrap()
    };
    let with_other = render(true);
    assert!(with_other.rgba.chunks_exact(4).any(|pixel| pixel[3] > 0), "the test must see a contact shadow");
    assert_eq!(with_other.rgba, render(false).rgba);
}

/// As the game's: a small car is a small car, and one larger than any of its own is still whole.
#[test]
fn a_list_picture_shows_the_whole_car() {
    let seen = |half: f32| {
        let mut glb = Glb::new();
        let red = glb.material(flat_material([1.0, 0.0, 0.0, 1.0]));
        let car = glb.quad_at("car", 0.0, red, 0.0);
        glb.json["nodes"][car]["scale"] = json!([half, half, 1.0]);
        glb.json["nodes"][car]["translation"] = json!([0.0, half, 0.0]);
        let options = RenderOptions { width: 224, height: 168, camera: Camera::List, background: Background::Transparent, ..options() };
        let picture = carrender::render_bytes(&glb.finish(), &options).unwrap();
        let at: Vec<usize> = (0..224 * 168).filter(|n| picture.rgba[n * 4 + 3] > 200).collect();
        let edge = at.iter().any(|n| n % 224 == 0 || n % 224 == 223 || n / 224 == 0 || n / 224 == 167);
        (at.len(), edge)
    };
    let ((small, _), (car, _), (bus, edge)) = (seen(0.4), seen(0.7), seen(4.0));
    assert!(small * 2 < car && car < bus * 2 && !edge, "{small} {car} {bus} {edge}");
}

#[test]
fn rejects_sample_counts_outside_the_supported_range() {
    let mut glb = Glb::new();
    let material = glb.material(flat_material([1.0, 0.0, 0.0, 1.0]));
    glb.quad("body", 0.0, material);
    let bytes = glb.finish();
    for samples in [0, 3, 17] {
        let mut options = options();
        options.samples = samples;
        assert!(carrender::render_bytes(&bytes, &options).is_err());
    }
}
