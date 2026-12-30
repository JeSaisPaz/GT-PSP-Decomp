#![allow(dead_code)]

use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicUsize, Ordering};

use serde_json::{json, Value};

static NEXT: AtomicUsize = AtomicUsize::new(0);

#[derive(Clone, Copy)]
pub enum UvMode {
    Clean,
    Overlap,
    Mirrored,
    Missing,
}

pub fn temp_dir() -> PathBuf {
    let n = NEXT.fetch_add(1, Ordering::Relaxed);
    let dir = std::env::temp_dir().join(format!("carpaint-{}-{n}", std::process::id()));
    let _ = std::fs::remove_dir_all(&dir);
    std::fs::create_dir_all(&dir).unwrap();
    dir
}

fn push_bytes(bin: &mut Vec<u8>, views: &mut Vec<Value>, bytes: &[u8], target: u32) -> usize {
    while bin.len() % 4 != 0 {
        bin.push(0);
    }
    let offset = bin.len();
    bin.extend_from_slice(bytes);
    views.push(json!({"buffer": 0, "byteOffset": offset, "byteLength": bytes.len(), "target": target}));
    views.len() - 1
}

fn push_f32(bin: &mut Vec<u8>, views: &mut Vec<Value>, accessors: &mut Vec<Value>, values: &[f32], kind: &str, target: u32) -> usize {
    let mut bytes = Vec::with_capacity(values.len() * 4);
    for value in values {
        bytes.extend_from_slice(&value.to_le_bytes());
    }
    let view = push_bytes(bin, views, &bytes, target);
    let components = if kind == "VEC2" { 2 } else { 3 };
    let mut accessor = json!({"bufferView": view, "componentType": 5126, "count": values.len() / components, "type": kind});
    if kind == "VEC3" && target == 34962 {
        let min: Vec<f32> = (0..3).map(|c| values.iter().skip(c).step_by(3).copied().fold(f32::INFINITY, f32::min)).collect();
        let max: Vec<f32> = (0..3).map(|c| values.iter().skip(c).step_by(3).copied().fold(f32::NEG_INFINITY, f32::max)).collect();
        accessor["min"] = json!(min);
        accessor["max"] = json!(max);
    }
    accessors.push(accessor);
    accessors.len() - 1
}

pub fn cube_glb(mode: UvMode) -> Vec<u8> {
    let faces = [
        ([[-1., -1., 1.], [1., -1., 1.], [1., 1., 1.], [-1., 1., 1.]], [0., 0., 1.]),
        ([[1., -1., -1.], [-1., -1., -1.], [-1., 1., -1.], [1., 1., -1.]], [0., 0., -1.]),
        ([[1., -1., 1.], [1., -1., -1.], [1., 1., -1.], [1., 1., 1.]], [1., 0., 0.]),
        ([[-1., -1., -1.], [-1., -1., 1.], [-1., 1., 1.], [-1., 1., -1.]], [-1., 0., 0.]),
        ([[-1., 1., 1.], [1., 1., 1.], [1., 1., -1.], [-1., 1., -1.]], [0., 1., 0.]),
        ([[-1., -1., -1.], [1., -1., -1.], [1., -1., 1.], [-1., -1., 1.]], [0., -1., 0.]),
    ];
    let mut positions = Vec::new();
    let mut normals = Vec::new();
    let mut uvs = Vec::new();
    let mut indices = Vec::new();
    for (face, (points, normal)) in faces.iter().enumerate() {
        for point in points {
            positions.extend_from_slice(point);
            normals.extend_from_slice(normal);
        }
        let (col, row) = (face % 3, face / 3);
        let (u0, v0) = (col as f32 / 3.0, row as f32 / 3.0);
        let (u1, v1) = ((col + 1) as f32 / 3.0, (row + 1) as f32 / 3.0);
        let mut face_uv = [[u0, v0], [u1, v0], [u1, v1], [u0, v1]];
        match mode {
            UvMode::Clean | UvMode::Missing => {}
            UvMode::Overlap => face_uv = [[0., 0.], [1., 0.], [1., 1.], [0., 1.]],
            UvMode::Mirrored => {
                if face == 0 {
                    face_uv = [[u0, v1], [u1, v1], [u1, v0], [u0, v0]];
                }
            }
        }
        for uv in face_uv {
            uvs.extend_from_slice(&uv);
        }
        let base = face as u16 * 4;
        indices.extend_from_slice(&[base, base + 1, base + 2, base, base + 2, base + 3]);
    }
    let mut bin = Vec::new();
    let mut views = Vec::new();
    let mut accessors = Vec::new();
    let position = push_f32(&mut bin, &mut views, &mut accessors, &positions, "VEC3", 34962);
    let normal = push_f32(&mut bin, &mut views, &mut accessors, &normals, "VEC3", 34962);
    let uv = push_f32(&mut bin, &mut views, &mut accessors, &uvs, "VEC2", 34962);
    let mut index_bytes = Vec::new();
    for index in &indices {
        index_bytes.extend_from_slice(&index.to_le_bytes());
    }
    let index_view = push_bytes(&mut bin, &mut views, &index_bytes, 34963);
    accessors.push(json!({"bufferView": index_view, "componentType": 5123, "count": indices.len(), "type": "SCALAR"}));
    let index = accessors.len() - 1;
    let mut attributes = json!({"POSITION": position, "NORMAL": normal});
    if !matches!(mode, UvMode::Missing) {
        attributes["TEXCOORD_0"] = json!(uv);
    }
    let document = json!({
        "asset": {"version": "2.0"},
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": [{"name": "body", "mesh": 0}],
        "meshes": [{"name": "body", "primitives": [{"attributes": attributes, "indices": index, "material": 0}]}],
        "materials": [{"name": "Paint", "pbrMetallicRoughness": {"baseColorFactor": [1., 1., 1., 1.]}}],
        "buffers": [{"byteLength": bin.len()}],
        "bufferViews": views,
        "accessors": accessors
    });
    glb(document, &bin)
}

/// Two front-facing sheets with separate UV halves, the nearer at z = 1 and the farther at z = 0.8.
pub fn two_sheets_glb() -> Vec<u8> {
    let sheets = [
        (1.0f32, 0.0f32, 0.5f32),
        (0.8f32, 0.5f32, 1.0f32),
    ];
    let mut positions = Vec::new();
    let mut normals = Vec::new();
    let mut uvs = Vec::new();
    let mut indices = Vec::new();
    for (z, u0, u1) in sheets {
        positions.extend_from_slice(&[-1., -1., z, 1., -1., z, 1., 1., z, -1., 1., z]);
        for _ in 0..4 {
            normals.extend_from_slice(&[0., 0., 1.]);
        }
        uvs.extend_from_slice(&[u0, 0., u1, 0., u1, 1., u0, 1.]);
        let base = (positions.len() / 3) as u16 - 4;
        indices.extend_from_slice(&[base, base + 1, base + 2, base, base + 2, base + 3]);
    }
    let mut bin = Vec::new();
    let mut views = Vec::new();
    let mut accessors = Vec::new();
    let position = push_f32(&mut bin, &mut views, &mut accessors, &positions, "VEC3", 34962);
    let normal = push_f32(&mut bin, &mut views, &mut accessors, &normals, "VEC3", 34962);
    let uv = push_f32(&mut bin, &mut views, &mut accessors, &uvs, "VEC2", 34962);
    let mut index_bytes = Vec::new();
    for index in &indices {
        index_bytes.extend_from_slice(&index.to_le_bytes());
    }
    let index_view = push_bytes(&mut bin, &mut views, &index_bytes, 34963);
    accessors.push(json!({"bufferView": index_view, "componentType": 5123, "count": indices.len(), "type": "SCALAR"}));
    let index = accessors.len() - 1;
    let attributes = json!({"POSITION": position, "NORMAL": normal, "TEXCOORD_0": uv});
    let document = json!({
        "asset": {"version": "2.0"},
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": [{"name": "body", "mesh": 0}],
        "meshes": [{"name": "body", "primitives": [{"attributes": attributes, "indices": index, "material": 0}]}],
        "materials": [{"name": "Paint", "pbrMetallicRoughness": {"baseColorFactor": [1., 1., 1., 1.]}}],
        "buffers": [{"byteLength": bin.len()}],
        "bufferViews": views,
        "accessors": accessors
    });
    glb(document, &bin)
}

pub fn cube_glb_inward_normals() -> Vec<u8> {
    let mut bytes = cube_glb(UvMode::Clean);
    let document = glb_json(&bytes);
    let primitive = &document["meshes"][0]["primitives"][0];
    let accessor = &document["accessors"][primitive["attributes"]["NORMAL"].as_u64().unwrap() as usize];
    let view = &document["bufferViews"][accessor["bufferView"].as_u64().unwrap() as usize];
    let json_length = u32::from_le_bytes(bytes[12..16].try_into().unwrap()) as usize;
    let start = 20 + json_length + 8 + view["byteOffset"].as_u64().unwrap_or(0) as usize + accessor["byteOffset"].as_u64().unwrap_or(0) as usize;
    for index in 0..accessor["count"].as_u64().unwrap() as usize * 3 {
        let at = start + index * 4;
        let value = f32::from_le_bytes(bytes[at..at + 4].try_into().unwrap());
        bytes[at..at + 4].copy_from_slice(&(-value).to_le_bytes());
    }
    bytes
}

pub fn glb(mut document: Value, bin: &[u8]) -> Vec<u8> {
    let mut json = serde_json::to_vec(&document).unwrap();
    while json.len() % 4 != 0 {
        json.push(b' ');
    }
    let mut binary = bin.to_vec();
    while binary.len() % 4 != 0 {
        binary.push(0);
    }
    document["buffers"][0]["byteLength"] = json!(binary.len());
    json = serde_json::to_vec(&document).unwrap();
    while json.len() % 4 != 0 {
        json.push(b' ');
    }
    let length = 12 + 8 + json.len() + 8 + binary.len();
    let mut out = Vec::with_capacity(length);
    out.extend_from_slice(b"glTF");
    out.extend_from_slice(&2u32.to_le_bytes());
    out.extend_from_slice(&(length as u32).to_le_bytes());
    out.extend_from_slice(&(json.len() as u32).to_le_bytes());
    out.extend_from_slice(b"JSON");
    out.extend_from_slice(&json);
    out.extend_from_slice(&(binary.len() as u32).to_le_bytes());
    out.extend_from_slice(b"BIN\0");
    out.extend_from_slice(&binary);
    out
}

pub fn glb_json(bytes: &[u8]) -> Value {
    let length = u32::from_le_bytes(bytes[12..16].try_into().unwrap()) as usize;
    serde_json::from_slice(&bytes[20..20 + length]).unwrap()
}

pub fn png(path: &Path, colour: [u8; 4]) {
    image::RgbaImage::from_pixel(8, 8, image::Rgba(colour)).save(path).unwrap();
}

pub fn red_pixels(image: &image::RgbaImage) -> Vec<(u32, u32)> {
    image
        .enumerate_pixels()
        .filter(|(_, _, p)| p[0] > 200 && p[1] < 80 && p[2] < 80 && p[3] > 200)
        .map(|(x, y, _)| (x, y))
        .collect()
}

pub fn bounds(pixels: &[(u32, u32)]) -> (u32, u32, u32, u32) {
    let min_x = pixels.iter().map(|p| p.0).min().unwrap();
    let max_x = pixels.iter().map(|p| p.0).max().unwrap();
    let min_y = pixels.iter().map(|p| p.1).min().unwrap();
    let max_y = pixels.iter().map(|p| p.1).max().unwrap();
    (min_x, min_y, max_x, max_y)
}
