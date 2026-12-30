//! Real glTF features the free cars use: sparse accessors, node hierarchies and instancing,
//! KHR material / variant / texture-transform data, and cars turned about any axis with
//! wheels split into several parts (the brake caliper must stay out of the spinning wheel).

use std::collections::BTreeMap;

use serde_json::{json, Value};
use carmesh::*;

fn make_glb(json: &Value, bin: &[u8]) -> Vec<u8> {
    let mut bytes = serde_json::to_vec(json).unwrap();
    while bytes.len() % 4 != 0 {
        bytes.push(b' ');
    }
    let total = 12 + 8 + bytes.len() + 8 + bin.len();
    let mut out = Vec::with_capacity(total);
    out.extend_from_slice(b"glTF");
    out.extend_from_slice(&2u32.to_le_bytes());
    out.extend_from_slice(&(total as u32).to_le_bytes());
    out.extend_from_slice(&(bytes.len() as u32).to_le_bytes());
    out.extend_from_slice(&0x4E4F534Au32.to_le_bytes());
    out.extend_from_slice(&bytes);
    out.extend_from_slice(&(bin.len() as u32).to_le_bytes());
    out.extend_from_slice(&0x004E4942u32.to_le_bytes());
    out.extend_from_slice(bin);
    out
}

#[test]
fn sparse_position_accessor_is_read() {
    // Three positions live only in the sparse values (the base accessor has no bufferView).
    let positions: [[f32; 3]; 3] = [[0.0, 0.0, 0.0], [1.0, 0.0, 0.0], [0.0, 2.0, 0.0]];
    let mut bin = Vec::new();
    for v in positions {
        for x in v {
            bin.extend_from_slice(&x.to_le_bytes());
        }
    }
    let values_off = 0usize;
    let sparse_idx_off = 36usize;
    for i in 0u16..3 {
        bin.extend_from_slice(&i.to_le_bytes());
    }
    while bin.len() % 4 != 0 {
        bin.push(0);
    }
    let idx_off = bin.len();
    for i in 0u16..3 {
        bin.extend_from_slice(&i.to_le_bytes());
    }
    let json = json!({
        "asset": {"version": "2.0"},
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": [{"name": "sparse", "mesh": 0}],
        "meshes": [{"primitives": [{"attributes": {"POSITION": 0}, "indices": 1}]}],
        "accessors": [
            {
                "componentType": 5126,
                "count": 3,
                "type": "VEC3",
                "sparse": {
                    "count": 3,
                    "indices": {"bufferView": 1, "componentType": 5123},
                    "values": {"bufferView": 0}
                }
            },
            {"bufferView": 2, "componentType": 5123, "count": 3, "type": "SCALAR"}
        ],
        "bufferViews": [
            {"buffer": 0, "byteOffset": values_off, "byteLength": 36},
            {"buffer": 0, "byteOffset": sparse_idx_off, "byteLength": 6},
            {"buffer": 0, "byteOffset": idx_off, "byteLength": 6}
        ],
        "buffers": [{"byteLength": bin.len()}]
    });
    let glb = make_glb(&json, &bin);
    let model = read_glb(&glb).expect("sparse GLB reads");
    assert_eq!(model.parts.len(), 1);
    let p = &model.parts[0];
    assert_eq!(p.name, "sparse");
    assert_eq!(p.positions, positions.to_vec());
    assert_eq!(p.triangles.len(), 1);
    assert_eq!(p.triangles[0].v, [0, 1, 2]);
}

/// A part whose one surface has no picture kept no place in it for the others either.
#[test]
fn a_surface_without_picture_leaves_the_others_theirs() {
    let mut part = box_part("body", [0.0; 3], [1.0; 3], Some(0));
    part.uvs = (0..part.positions.len()).map(|n| [n as f32 / 100.0, 0.5]).collect();
    part.triangles[0].material = Some(1);
    let model = Model { parts: vec![part.clone()], materials: vec![Default::default(); 2], ..Model::default() };
    let glb = carmesh::write_glb(&model);
    let length = u32::from_le_bytes(glb[12..16].try_into().unwrap()) as usize;
    let mut json: Value = serde_json::from_slice(&glb[20..20 + length]).unwrap();
    let bare = json["meshes"][0]["primitives"].as_array_mut().unwrap().iter_mut().find(|p| p["material"] == 1).unwrap();
    bare["attributes"].as_object_mut().unwrap().remove("TEXCOORD_0");
    let read = carmesh::read_glb(&make_glb(&json, &glb[28 + length..])).unwrap();
    let part = &read.parts[0];
    assert_eq!(part.uvs.len(), part.positions.len());
    let kept = part.triangles.iter().filter(|t| t.material == Some(0)).all(|t| t.v.iter().all(|v| part.uvs[*v as usize][1] == 0.5));
    assert!(kept);
}

#[test]
fn node_hierarchy_and_instancing_are_baked() {
    let positions: [[f32; 3]; 3] = [[0.0, 0.0, 0.0], [1.0, 0.0, 0.0], [0.0, 1.0, 0.0]];
    let indices: [u16; 3] = [0, 1, 2];
    let mut bin = Vec::new();
    for v in positions {
        for x in v {
            bin.extend_from_slice(&x.to_le_bytes());
        }
    }
    let index_off = bin.len();
    for i in indices {
        bin.extend_from_slice(&i.to_le_bytes());
    }
    let json = json!({
        "asset": {"version": "2.0"},
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": [
            {"name": "car_root", "translation": [10.0, 0.0, 0.0], "children": [1, 2]},
            {"name": "part_left", "mesh": 0, "translation": [0.0, 1.0, 0.0]},
            {"name": "part_group", "translation": [0.0, 0.0, 3.0], "children": [3]},
            {"mesh": 0}
        ],
        "meshes": [{"name": "triangle", "primitives": [{"attributes": {"POSITION": 0}, "indices": 1, "material": 0}]}],
        "materials": [{"name": "Paint"}],
        "accessors": [
            {"bufferView": 0, "componentType": 5126, "count": 3, "type": "VEC3", "min": [0, 0, 0], "max": [1, 1, 0]},
            {"bufferView": 1, "componentType": 5123, "count": 3, "type": "SCALAR"}
        ],
        "bufferViews": [
            {"buffer": 0, "byteOffset": 0, "byteLength": 36},
            {"buffer": 0, "byteOffset": index_off, "byteLength": 6}
        ],
        "buffers": [{"byteLength": bin.len()}]
    });
    let glb = make_glb(&json, &bin);
    let model = read_glb(&glb).unwrap();
    assert_eq!(model.parts.len(), 2, "the shared mesh is instanced twice");
    let left = model.parts.iter().find(|p| p.name == "part_left").unwrap();
    assert_eq!(left.positions[0], [10.0, 1.0, 0.0]);
    assert_eq!(left.triangles.len(), 1);
    // The unnamed child inherits the group's name and the group's transform.
    let group = model.parts.iter().find(|p| p.name == "part_group").unwrap();
    assert_eq!(group.positions[0], [10.0, 0.0, 3.0]);
    // Names, materials and geometry survive a write/read cycle.
    let back = read_glb(&write_glb(&model)).unwrap();
    assert_eq!(back.parts.len(), 2);
    assert_eq!(back.materials[0].name, "Paint");
    assert_eq!(back.parts.iter().map(|p| p.name.clone()).collect::<Vec<_>>().len(), 2);
}

#[test]
fn khr_material_texture_transform_and_variants_survive() {
    let mut mat = Material {
        name: "Clearcoat Paint".into(),
        base_color: [0.9, 0.1, 0.1, 1.0],
        metallic: 0.4,
        roughness: 0.25,
        emissive: [0.0; 3],
        double_sided: true,
        extra: Some(json!({
            "normalTexture": {"index": 0, "extensions": {"KHR_texture_transform": {"scale": [30, 30], "rotation": 0.5}}},
            "extensions": {"KHR_materials_clearcoat": {"clearcoatFactor": 0.25}}
        })),
    };
    let glass = Material {
        name: "Glass".into(),
        extra: Some(json!({"extensions": {"KHR_materials_transmission": {"transmissionFactor": 1.0}}})),
        ..Default::default()
    };
    let no_lamp = Material {
        name: "Panel".into(),
        base_color: [0.01, 0.01, 0.01, 1.0],
        metallic: 0.0,
        roughness: 0.8,
        emissive: [1.0, 1.0, 1.0],
        extra: Some(json!({"emissiveTexture": {"index": 1}})),
        ..Default::default()
    };
    let mut part = Part {
        name: "body".into(),
        positions: vec![[0.0; 3], [1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [1.0, 1.0, 0.0]],
        normals: Vec::new(),
        uvs: vec![[0.0, 0.0], [1.0, 0.0], [0.0, 1.0], [1.0, 1.0]],
        triangles: vec![
            Triangle { v: [0, 1, 2], material: Some(0) },
            Triangle { v: [1, 3, 2], material: Some(1) },
        ],
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    };
    part.triangles.push(Triangle { v: [0, 1, 2], material: Some(2) });
    let root: serde_json::Map<String, Value> = serde_json::from_value(json!({
        "extensionsUsed": ["KHR_materials_variants", "KHR_materials_transmission", "KHR_texture_transform", "KHR_materials_clearcoat"],
        "extensions": {"KHR_materials_variants": {"variants": [{"name": "Red"}, {"name": "Blue"}]}},
        "images": [{"mimeType": "image/png", "name": "normal.png"}],
        "extras": {"author": "test"}
    }))
    .unwrap();
    let mut primitive_ext = BTreeMap::new();
    primitive_ext.insert(0u32, json!({"KHR_materials_variants": {"mappings": [{"material": 0, "variants": [0]}]}}));
    let model = Model {
        parts: vec![part],
        materials: vec![mat.clone(), glass.clone(), no_lamp.clone()],
        glb: GlbKeep { root, image_bytes: vec![Some(vec![1, 2, 3, 4, 5])], material_primitive_extensions: primitive_ext },
    };
    let glb = write_glb(&model);
    let back = read_glb(&glb).unwrap();
    let m0 = &back.materials[0];
    assert_eq!(m0.name, "Clearcoat Paint");
    assert_eq!(
        m0.extra.as_ref().unwrap()["normalTexture"]["extensions"]["KHR_texture_transform"]["rotation"],
        json!(0.5)
    );
    assert!(m0.extra.as_ref().unwrap()["extensions"]["KHR_materials_clearcoat"].is_object());
    assert_eq!(
        back.glb.root["extensions"]["KHR_materials_variants"]["variants"][1]["name"],
        json!("Blue")
    );
    assert_eq!(back.glb.image_bytes[0].as_deref(), Some(&[1u8, 2, 3, 4, 5][..]));
    assert_eq!(
        back.glb.material_primitive_extensions[&0]["KHR_materials_variants"]["mappings"][0]["material"],
        json!(0)
    );
    let kinds = guess_materials_model(&back);
    assert_eq!(kinds.get("Clearcoat Paint").map(String::as_str), Some("paint"));
    assert_eq!(kinds.get("Glass").map(String::as_str), Some("glass"));
    assert_eq!(kinds.get("Panel").map(String::as_str), Some("plastic"), "emissive picture alone is no lamp");
    let _ = mat.extra.take();
}

// ----------------------------- turned car and wheel group -----------------------------

fn cross(a: [f64; 3], b: [f64; 3]) -> [f64; 3] {
    [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
}

fn orient_outward(positions: &[[f32; 3]], tris: &mut [[u32; 3]], center: [f32; 3]) {
    for t in tris.iter_mut() {
        let a = positions[t[0] as usize];
        let b = positions[t[1] as usize];
        let c = positions[t[2] as usize];
        let u = [b[0] as f64 - a[0] as f64, b[1] as f64 - a[1] as f64, b[2] as f64 - a[2] as f64];
        let v = [c[0] as f64 - a[0] as f64, c[1] as f64 - a[1] as f64, c[2] as f64 - a[2] as f64];
        let n = cross(u, v);
        let cx = (a[0] as f64 + b[0] as f64 + c[0] as f64) / 3.0 - center[0] as f64;
        let cy = (a[1] as f64 + b[1] as f64 + c[1] as f64) / 3.0 - center[1] as f64;
        let cz = (a[2] as f64 + b[2] as f64 + c[2] as f64) / 3.0 - center[2] as f64;
        if n[0] * cx + n[1] * cy + n[2] * cz < 0.0 {
            t.swap(1, 2);
        }
    }
}

fn box_geometry(center: [f32; 3], size: [f32; 3]) -> (Vec<[f32; 3]>, Vec<[u32; 3]>) {
    let mut positions = Vec::with_capacity(8);
    for i in 0..8 {
        positions.push([
            center[0] + if i & 1 == 0 { -0.5 } else { 0.5 } * size[0],
            center[1] + if i & 2 == 0 { -0.5 } else { 0.5 } * size[1],
            center[2] + if i & 4 == 0 { -0.5 } else { 0.5 } * size[2],
        ]);
    }
    let mut tris = vec![
        [0, 1, 5], [0, 5, 4], [2, 3, 7], [2, 7, 6], [0, 2, 3], [0, 3, 1], [4, 6, 7], [4, 7, 5],
        [0, 2, 6], [0, 6, 4], [1, 3, 7], [1, 7, 5],
    ];
    orient_outward(&positions, &mut tris, center);
    (positions, tris)
}

fn cylinder_geometry(center: [f32; 3], axis: usize, radius: f32, width: f32, segments: usize) -> (Vec<[f32; 3]>, Vec<[u32; 3]>) {
    let ua = (axis + 1) % 3;
    let va = (axis + 2) % 3;
    let n = segments.max(3);
    let mut positions = Vec::with_capacity(2 * n + 2);
    for side in [-0.5f32, 0.5] {
        for j in 0..n {
            let a = std::f32::consts::TAU * j as f32 / n as f32;
            let mut p = center;
            p[axis] = center[axis] + side * width;
            p[ua] = center[ua] + radius * a.cos();
            p[va] = center[va] + radius * a.sin();
            positions.push(p);
        }
    }
    let c0 = positions.len() as u32;
    positions.push({
        let mut p = center;
        p[axis] = center[axis] - 0.5 * width;
        p
    });
    let c1 = positions.len() as u32;
    positions.push({
        let mut p = center;
        p[axis] = center[axis] + 0.5 * width;
        p
    });
    let mut tris = Vec::new();
    for j in 0..n {
        let jn = (j + 1) % n;
        let a = j as u32;
        let b = jn as u32;
        let c = (n + j) as u32;
        let d = (n + jn) as u32;
        tris.push([a, b, d]);
        tris.push([a, d, c]);
        tris.push([c0, b, a]);
        tris.push([c1, c, d]);
    }
    orient_outward(&positions, &mut tris, center);
    (positions, tris)
}

fn box_part(name: &str, center: [f32; 3], size: [f32; 3], material: Option<u32>) -> Part {
    let (positions, tris) = box_geometry(center, size);
    Part {
        name: name.into(),
        positions,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles: tris.into_iter().map(|v| Triangle { v, material }).collect(),
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    }
}

fn cylinder_part(name: &str, center: [f32; 3], axis: usize, radius: f32, width: f32, segments: usize, material: Option<u32>) -> Part {
    let (positions, tris) = cylinder_geometry(center, axis, radius, width, segments);
    Part {
        name: name.into(),
        positions,
        normals: Vec::new(),
        uvs: Vec::new(),
        triangles: tris.into_iter().map(|v| Triangle { v, material }).collect(),
        extra: None,
        uvs1: Vec::new(),
        uvs2: Vec::new(),
        tangents: Vec::new(),
    }
}

fn car_parts() -> Vec<Part> {
    let mut parts = vec![box_part("body", [0.0, 0.75, 0.0], [1.5, 1.0, 4.0], Some(0))];
    let corners = [
        ("wheel_fl", [0.8f32, 0.3, 1.3]),
        ("wheel_fr", [-0.8, 0.3, 1.3]),
        ("wheel_rl", [0.8, 0.3, -1.3]),
        ("wheel_rr", [-0.8, 0.3, -1.3]),
    ];
    for (name, c) in corners {
        parts.push(cylinder_part(name, c, 0, 0.3, 0.2, 16, Some(1)));
    }
    parts
}

fn rotate_point(p: [f32; 3], axis: [f64; 3], angle: f64) -> [f32; 3] {
    let l = (axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]).sqrt();
    let k = [axis[0] / l, axis[1] / l, axis[2] / l];
    let v = [p[0] as f64, p[1] as f64, p[2] as f64];
    let c = angle.cos();
    let s = angle.sin();
    let kxv = [k[1] * v[2] - k[2] * v[1], k[2] * v[0] - k[0] * v[2], k[0] * v[1] - k[1] * v[0]];
    let kd = k[0] * v[0] + k[1] * v[1] + k[2] * v[2];
    let out = [
        v[0] * c + kxv[0] * s + k[0] * kd * (1.0 - c),
        v[1] * c + kxv[1] * s + k[1] * kd * (1.0 - c),
        v[2] * c + kxv[2] * s + k[2] * kd * (1.0 - c),
    ];
    [out[0] as f32, out[1] as f32, out[2] as f32]
}

#[test]
fn car_turned_about_any_axis_is_fitted_and_wheels_found() {
    let mut parts = car_parts();
    let axis = [0.35, 0.82, 0.45];
    let angle = 0.73f64;
    for part in &mut parts {
        for p in &mut part.positions {
            *p = rotate_point(*p, axis, angle);
        }
    }
    let model = Model {
        parts,
        materials: vec![Material::default(), Material::default()],
        glb: GlbKeep::default(),
    };
    let glb = write_glb(&model);
    let fit = fit(&glb, &FitWish { length: 4.0 }).unwrap();
    // Turn is a real rotation, not the identity.
    assert!(fit.turn.iter().any(|a| a.abs() > 1.0), "turn {:?}", fit.turn);
    let mut mn = [f32::INFINITY; 3];
    let mut mx = [f32::NEG_INFINITY; 3];
    for part in &model.parts {
        for &p in &part.positions {
            let q = fit.apply_point(p);
            for a in 0..3 {
                mn[a] = mn[a].min(q[a]);
                mx[a] = mx[a].max(q[a]);
            }
        }
    }
    assert!((mx[2] - mn[2] - 4.0).abs() < 1e-3, "length {}", mx[2] - mn[2]);
    assert!(mn[1].abs() < 1e-3, "ground at 0, min y {}", mn[1]);

    let wheels = guess_wheels(&glb, &fit).unwrap();
    assert!(wheels.confidence > 0.5, "confidence {}", wheels.confidence);
    let close = |a: [f32; 3], b: [f32; 3]| (0..3).all(|i| (a[i] - b[i]).abs() < 3e-2);
    assert!(close(wheels.fl.centre, [0.8, 0.3, 1.3]), "fl {:?}", wheels.fl.centre);
    assert!(close(wheels.fr.centre, [-0.8, 0.3, 1.3]), "fr {:?}", wheels.fr.centre);
    assert!(close(wheels.rl.centre, [0.8, 0.3, -1.3]), "rl {:?}", wheels.rl.centre);
    assert!(close(wheels.rr.centre, [-0.8, 0.3, -1.3]), "rr {:?}", wheels.rr.centre);
    assert!((wheels.fl.radius - 0.3).abs() < 3e-2);
    assert!((wheels.fl.width - 0.2).abs() < 3e-2);
    assert_eq!(wheels.fl.parts, vec!["wheel_fl".to_string()]);
}

#[test]
fn wheel_in_many_parts_keeps_caliper_out_of_the_spin() {
    let mut parts = vec![box_part("body", [0.0, 0.75, 0.0], [1.5, 1.0, 4.0], Some(0))];
    let materials = vec![
        Material { name: "Paint".into(), ..Default::default() },
        Material { name: "Tyre".into(), ..Default::default() },
        Material { name: "Rim".into(), ..Default::default() },
        Material { name: "BrakeDisc".into(), ..Default::default() },
        Material { name: "Caliper".into(), ..Default::default() },
    ];
    let corners = [
        ("fl", [0.8f32, 0.3, 1.3]),
        ("fr", [-0.8, 0.3, 1.3]),
        ("rl", [0.8, 0.3, -1.3]),
        ("rr", [-0.8, 0.3, -1.3]),
    ];
    for (tag, c) in corners {
        parts.push(cylinder_part(&format!("wheel_{tag}_tyre"), c, 0, 0.3, 0.2, 16, Some(1)));
        parts.push(cylinder_part(&format!("wheel_{tag}_rim"), c, 0, 0.24, 0.18, 12, Some(2)));
        parts.push(cylinder_part(&format!("wheel_{tag}_disc"), c, 0, 0.14, 0.03, 12, Some(3)));
        // The brake caliper sits off-centre and must never spin with the wheel.
        parts.push(box_part(&format!("wheel_{tag}_brake_caliper"), [c[0] + 0.2, c[1] + 0.05, c[2]], [0.1, 0.14, 0.18], Some(4)));
    }
    let model = Model { parts, materials, glb: GlbKeep::default() };
    let wheels = guess_wheels_model(&model, &Fit::default()).expect("wheels found");
    let close = |a: [f32; 3], b: [f32; 3]| (0..3).all(|i| (a[i] - b[i]).abs() < 2e-2);
    assert!(close(wheels.fl.centre, [0.8, 0.3, 1.3]));
    assert!((wheels.fl.radius - 0.3).abs() < 2e-2);
    assert!((wheels.fl.width - 0.2).abs() < 2e-2);
    for w in [&wheels.fl, &wheels.fr, &wheels.rl, &wheels.rr] {
        assert!(w.parts.iter().any(|p| p.ends_with("_tyre")), "{:?}", w.parts);
        assert!(w.parts.iter().any(|p| p.ends_with("_rim")), "{:?}", w.parts);
        assert!(w.parts.iter().any(|p| p.ends_with("_disc")), "{:?}", w.parts);
        assert!(w.parts.iter().all(|p| !p.contains("caliper")), "caliper must not spin: {:?}", w.parts);
    }
    // The guessed wheel nodes are not misreported as wheels or lamps elsewhere.
    let kinds = guess_parts_model(&model);
    assert_eq!(kinds.get("wheel_fl_rim").map(String::as_str), Some("wheel"));
    assert!(kinds.get("wheel_fl_brake_caliper").is_none(), "{kinds:?}");
}

#[test]
fn uv_sets_and_tangents_survive_repair_fit_split_and_lods() {
    // An 8x8 grid (128 triangles) with TEXCOORD_0/1/2 and TANGENT. The extra UV sets and
    // tangents are affine in the position so a surviving vertex can be checked against it.
    let n = 8usize;
    let side = n + 1;
    let mut positions = Vec::new();
    let mut normals = Vec::new();
    let mut uv0 = Vec::new();
    let mut uv1 = Vec::new();
    let mut uv2 = Vec::new();
    let mut tangents = Vec::new();
    for i in 0..side {
        for j in 0..side {
            let x = i as f32 / n as f32;
            let z = j as f32 / n as f32;
            positions.push([x, 0.0, z]);
            normals.push([0.0, 1.0, 0.0]);
            uv0.push([x, z]);
            uv1.push([0.5 * x + 0.25, 0.5 * z + 0.25]);
            uv2.push([1.0 - x, 2.0 * z]);
            tangents.push([1.0, 0.0, 0.0, 1.0]);
        }
    }
    let mut indices: Vec<u16> = Vec::new();
    for i in 0..n {
        for j in 0..n {
            let a = (i * side + j) as u16;
            let b = ((i + 1) * side + j) as u16;
            let c = (i * side + j + 1) as u16;
            let d = ((i + 1) * side + j + 1) as u16;
            indices.extend_from_slice(&[a, c, b, b, c, d]);
        }
    }
    assert_eq!(indices.len() / 3, 128);
    let mut bin = Vec::new();
    let push3 = |bin: &mut Vec<u8>, vals: &[[f32; 3]]| {
        for v in vals {
            for x in v {
                bin.extend_from_slice(&x.to_le_bytes());
            }
        }
    };
    let push2 = |bin: &mut Vec<u8>, vals: &[[f32; 2]]| {
        for v in vals {
            for x in v {
                bin.extend_from_slice(&x.to_le_bytes());
            }
        }
    };
    let push4 = |bin: &mut Vec<u8>, vals: &[[f32; 4]]| {
        for v in vals {
            for x in v {
                bin.extend_from_slice(&x.to_le_bytes());
            }
        }
    };
    let pos_off = bin.len();
    push3(&mut bin, &positions);
    let pos_len = bin.len() - pos_off;
    let nrm_off = bin.len();
    push3(&mut bin, &normals);
    let nrm_len = bin.len() - nrm_off;
    let uv0_off = bin.len();
    push2(&mut bin, &uv0);
    let uv0_len = bin.len() - uv0_off;
    let uv1_off = bin.len();
    push2(&mut bin, &uv1);
    let uv1_len = bin.len() - uv1_off;
    let uv2_off = bin.len();
    push2(&mut bin, &uv2);
    let uv2_len = bin.len() - uv2_off;
    let tan_off = bin.len();
    push4(&mut bin, &tangents);
    let tan_len = bin.len() - tan_off;
    let idx_off = bin.len();
    for i in &indices {
        bin.extend_from_slice(&i.to_le_bytes());
    }
    let idx_len = bin.len() - idx_off;
    let count = positions.len();
    let json = json!({
        "asset": {"version": "2.0"},
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": [{"name": "body", "mesh": 0}],
        "meshes": [{"name": "body", "primitives": [{
            "attributes": {
                "POSITION": 0, "NORMAL": 1,
                "TEXCOORD_0": 2, "TEXCOORD_1": 3, "TEXCOORD_2": 4, "TANGENT": 5
            },
            "indices": 6, "material": 0
        }]}],
        "materials": [{"name": "Paint"}],
        "accessors": [
            {"bufferView": 0, "componentType": 5126, "count": count, "type": "VEC3", "min": [0, 0, 0], "max": [1, 0, 1]},
            {"bufferView": 1, "componentType": 5126, "count": count, "type": "VEC3"},
            {"bufferView": 2, "componentType": 5126, "count": count, "type": "VEC2"},
            {"bufferView": 3, "componentType": 5126, "count": count, "type": "VEC2"},
            {"bufferView": 4, "componentType": 5126, "count": count, "type": "VEC2"},
            {"bufferView": 5, "componentType": 5126, "count": count, "type": "VEC4"},
            {"bufferView": 6, "componentType": 5123, "count": indices.len(), "type": "SCALAR"}
        ],
        "bufferViews": [
            {"buffer": 0, "byteOffset": pos_off, "byteLength": pos_len},
            {"buffer": 0, "byteOffset": nrm_off, "byteLength": nrm_len},
            {"buffer": 0, "byteOffset": uv0_off, "byteLength": uv0_len},
            {"buffer": 0, "byteOffset": uv1_off, "byteLength": uv1_len},
            {"buffer": 0, "byteOffset": uv2_off, "byteLength": uv2_len},
            {"buffer": 0, "byteOffset": tan_off, "byteLength": tan_len},
            {"buffer": 0, "byteOffset": idx_off, "byteLength": idx_len}
        ],
        "buffers": [{"byteLength": bin.len()}]
    });
    let glb = make_glb(&json, &bin);

    let check = |part: &Part, tol: f32| {
        let n = part.positions.len();
        assert!(n > 0);
        assert_eq!(part.uvs.len(), n, "uv0");
        assert_eq!(part.uvs1.len(), n, "uv1");
        assert_eq!(part.uvs2.len(), n, "uv2");
        assert_eq!(part.tangents.len(), n, "tangents");
        for i in 0..n {
            let p = part.positions[i];
            let a = part.uvs[i];
            let b = part.uvs1[i];
            let c = part.uvs2[i];
            let t = part.tangents[i];
            assert!(a.iter().chain(b.iter()).chain(c.iter()).chain(t.iter()).all(|v| v.is_finite()));
            assert!((a[0] - p[0]).abs() < tol && (a[1] - p[2]).abs() < tol, "uv0 {a:?} at {p:?}");
            assert!((b[0] - (0.5 * p[0] + 0.25)).abs() < tol, "uv1 {b:?} at {p:?}");
            assert!((b[1] - (0.5 * p[2] + 0.25)).abs() < tol, "uv1 {b:?} at {p:?}");
            assert!((c[0] - (1.0 - p[0])).abs() < tol, "uv2 {c:?} at {p:?}");
            assert!((c[1] - 2.0 * p[2]).abs() < tol, "uv2 {c:?} at {p:?}");
            assert!((t[0] - 1.0).abs() < tol && t[1].abs() < tol && t[2].abs() < tol, "tangent {t:?}");
            assert!((t[3] - 1.0).abs() < tol, "tangent w {t:?}");
        }
    };

    let mut model = read_glb(&glb).expect("grid GLB reads");
    assert_eq!(model.parts.len(), 1);
    check(&model.parts[0], 1e-5);

    let report = repair_model(&mut model);
    assert_eq!(report.faces_flipped, 0);
    assert_eq!(report.normals_rebuilt, 0);
    check(&model.parts[0], 1e-4);
    let repaired = write_glb(&model);
    let reread = read_glb(&repaired).expect("repaired GLB reads");
    check(&reread.parts[0], 1e-4);

    let fit = fit(&repaired, &FitWish { length: 4.0 }).expect("fits");
    assert!(fit.scale.is_finite() && fit.scale > 0.0);
    for p in &reread.parts[0].positions {
        assert!(fit.apply_point(*p).iter().all(|c| c.is_finite()));
    }
    // Fit only returns a transform; the GLB and its attributes are unchanged.
    let after_fit = read_glb(&repaired).expect("GLB after fit reads");
    check(&after_fit.parts[0], 1e-4);

    let split_glb = split(&repaired, "body", SplitHow::Pieces).expect("splits");
    let split_model = read_glb(&split_glb).expect("split GLB reads");
    assert_eq!(split_model.parts.len(), 1);
    check(&split_model.parts[0], 1e-4);

    let lods = make_lods(&repaired).expect("LODs");
    for (k, lod) in lods.iter().enumerate() {
        let m = read_glb(lod).expect("LOD GLB reads");
        let part = &m.parts[0];
        assert!(!part.triangles.is_empty());
        assert!(part.triangles.len() <= 128 >> (k + 1), "LOD{} triangles {}", k + 1, part.triangles.len());
        check(part, 5e-3);
    }
}
