//! Split a part by material or by connected pieces, and guess what parts and materials are:
//! body, wheels, glass, lights, interior ... and paint, metal, chrome, glass, rubber, plastic,
//! light.

use std::collections::{BTreeMap, HashMap};

use serde::{Deserialize, Serialize};

use crate::fit::{orientation_from, tokens, wheel_name_hints, wheel_part_flags};
use crate::model::{E_NO_NODE, Error, Material, Model, Part, Triangle, dominant_material, qpos, weld_eps};

/// How a node is split.
#[derive(Debug, Clone, Copy, Serialize, Deserialize, PartialEq, Eq)]
#[serde(rename_all = "snake_case")]
pub enum SplitHow {
    /// One part per material.
    Material,
    /// One part per connected piece (shared points).
    Pieces,
}

/// Connected pieces of a part: groups of triangle indices sharing at least one point
/// (within the model's welding tolerance), in first-triangle order.
pub(crate) fn components_of_part(part: &Part, eps: f32) -> Vec<Vec<u32>> {
    let npos = part.positions.len();
    let tcount = part.triangles.len();
    if tcount == 0 || npos == 0 {
        return Vec::new();
    }
    let mut parent: Vec<u32> = (0..tcount as u32).collect();
    fn find(parent: &mut [u32], mut x: u32) -> u32 {
        while parent[x as usize] != x {
            let p = parent[x as usize];
            parent[x as usize] = parent[p as usize];
            x = parent[x as usize];
        }
        x
    }
    let mut owner: HashMap<[i64; 3], u32> = HashMap::with_capacity(npos.min(1 << 20));
    let mut valid = vec![false; tcount];
    for (ti, t) in part.triangles.iter().enumerate() {
        if t.v.iter().any(|&i| i as usize >= npos) {
            continue;
        }
        valid[ti] = true;
        for &vi in &t.v {
            let p = part.positions[vi as usize];
            if !p.iter().all(|c| c.is_finite()) {
                // Odd points still group deterministically by their zeroed key.
            }
            let k = qpos([if p[0].is_finite() { p[0] } else { 0.0 }, if p[1].is_finite() { p[1] } else { 0.0 }, if p[2].is_finite() { p[2] } else { 0.0 }], eps);
            match owner.get(&k) {
                Some(&prev) => {
                    let a = find(&mut parent, ti as u32);
                    let b = find(&mut parent, prev);
                    if a != b {
                        parent[a as usize] = b;
                    }
                }
                None => {
                    owner.insert(k, ti as u32);
                }
            }
        }
    }
    let mut root_group: HashMap<u32, usize> = HashMap::new();
    let mut groups: Vec<Vec<u32>> = Vec::new();
    for ti in 0..tcount {
        if !valid[ti] {
            continue;
        }
        let r = find(&mut parent, ti as u32);
        let gi = match root_group.get(&r) {
            Some(&g) => g,
            None => {
                let g = groups.len();
                root_group.insert(r, g);
                groups.push(Vec::new());
                g
            }
        };
        groups[gi].push(ti as u32);
    }
    groups
}

fn sub_part(part: &Part, name: String, tri_indices: &[usize]) -> Part {
    let npos = part.positions.len();
    let has_uv = part.uvs.len() == npos;
    let has_nrm = part.normals.len() == npos;
    let has_uv1 = part.uvs1.len() == npos;
    let has_uv2 = part.uvs2.len() == npos;
    let has_tan = part.tangents.len() == npos;
    let mut remap = vec![u32::MAX; npos];
    let mut positions = Vec::new();
    let mut uvs = Vec::new();
    let mut uvs1 = Vec::new();
    let mut uvs2 = Vec::new();
    let mut tangents = Vec::new();
    let mut normals = Vec::new();
    let mut triangles = Vec::new();
    for &ti in tri_indices {
        let Some(t) = part.triangles.get(ti) else { continue };
        if t.v.iter().any(|&i| i as usize >= npos) {
            continue;
        }
        let mut nv = [0u32; 3];
        for k in 0..3 {
            let old = t.v[k] as usize;
            if remap[old] == u32::MAX {
                let ni = positions.len() as u32;
                remap[old] = ni;
                positions.push(part.positions[old]);
                if has_uv {
                    uvs.push(part.uvs[old]);
                }
                if has_uv1 {
                    uvs1.push(part.uvs1[old]);
                }
                if has_uv2 {
                    uvs2.push(part.uvs2[old]);
                }
                if has_nrm {
                    normals.push(part.normals[old]);
                }
                if has_tan {
                    tangents.push(part.tangents[old]);
                }
            }
            nv[k] = remap[old];
        }
        triangles.push(Triangle { v: nv, material: t.material });
    }
    Part {
        name,
        positions,
        normals,
        uvs,
        uvs1,
        uvs2,
        tangents,
        triangles,
        extra: part.extra.clone(),
    }
}

fn split_part_pieces(part: &Part, eps: f32) -> Vec<Part> {
    let comps = components_of_part(part, eps);
    if comps.len() <= 1 {
        return vec![part.clone()];
    }
    let mut out = Vec::with_capacity(comps.len());
    for (i, comp) in comps.iter().enumerate() {
        let name = if i == 0 { part.name.clone() } else { format!("{}#{}", part.name, i) };
        let indices: Vec<usize> = comp.iter().map(|&t| t as usize).collect();
        out.push(sub_part(part, name, &indices));
    }
    out
}

fn split_part_material(part: &Part, materials: &[Material]) -> Vec<Part> {
    let mut order: Vec<Option<u32>> = Vec::new();
    let mut groups: Vec<Vec<usize>> = Vec::new();
    let mut map: HashMap<Option<u32>, usize> = HashMap::new();
    for (ti, t) in part.triangles.iter().enumerate() {
        let key = t.material;
        let gi = match map.get(&key) {
            Some(&g) => g,
            None => {
                let g = groups.len();
                map.insert(key, g);
                order.push(key);
                groups.push(Vec::new());
                g
            }
        };
        groups[gi].push(ti);
    }
    if groups.len() <= 1 {
        return vec![part.clone()];
    }
    let mut out = Vec::with_capacity(groups.len());
    for (i, group) in groups.iter().enumerate() {
        let name = if i == 0 {
            part.name.clone()
        } else {
            let label = match order[i] {
                Some(mi) => match materials.get(mi as usize) {
                    Some(m) if !m.name.trim().is_empty() => m.name.trim().to_string(),
                    _ => mi.to_string(),
                },
                None => "default".to_string(),
            };
            format!("{}#{}", part.name, label)
        };
        out.push(sub_part(part, name, group));
    }
    out
}

/// Split the parts named `node` (or every part for `""` / `"*"`).
pub fn split_model(model: &mut Model, node: &str, how: SplitHow) -> Result<(), Error> {
    let all = node.is_empty() || node == "*";
    let eps = weld_eps(model);
    let materials = model.materials.clone();
    let old = std::mem::take(&mut model.parts);
    let mut out = Vec::with_capacity(old.len());
    let mut matched = false;
    for part in old {
        if all || part.name == node {
            matched = true;
            match how {
                SplitHow::Material => out.extend(split_part_material(&part, &materials)),
                SplitHow::Pieces => out.extend(split_part_pieces(&part, eps)),
            }
        } else {
            out.push(part);
        }
    }
    model.parts = out;
    if !matched {
        return Err(Error::new(E_NO_NODE, format!("no part named {node:?} in this model")));
    }
    Ok(())
}

// ----------------------------- guessing parts -----------------------------

fn has_word(toks: &[String], words: &[&str]) -> bool {
    toks.iter().any(|t| words.contains(&t.as_str()))
}

fn has_sub(lowered: &str, subs: &[&str]) -> bool {
    subs.iter().any(|s| lowered.contains(s))
}

fn has_prefix(toks: &[String], prefixes: &[&str]) -> bool {
    toks.iter().any(|t| prefixes.iter().any(|p| t.starts_with(p)))
}

fn has_ext(m: &Material, key: &str) -> bool {
    m.extra.as_ref().and_then(|e| e.get("extensions")).and_then(|e| e.get(key)).is_some()
}

fn transmission(m: &Material) -> f64 {
    m.extra
        .as_ref()
        .and_then(|e| e.get("extensions"))
        .and_then(|e| e.get("KHR_materials_transmission"))
        .and_then(|e| e.get("transmissionFactor"))
        .and_then(|v| v.as_f64())
        .unwrap_or(0.0)
}

fn has_emissive_texture(m: &Material) -> bool {
    m.extra.as_ref().and_then(|e| e.get("emissiveTexture")).is_some()
}

fn emissive_lum(m: &Material) -> f32 {
    if m.emissive.iter().all(|v| v.is_finite()) {
        0.2126 * m.emissive[0] + 0.7152 * m.emissive[1] + 0.0722 * m.emissive[2]
    } else {
        0.0
    }
}

fn lum(c: [f32; 3]) -> f32 {
    if c.iter().all(|v| v.is_finite()) {
        0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2]
    } else {
        f32::NAN
    }
}

/// Material kind in the Studio's words: paint, metal, chrome, glass, rubber, plastic, light.
pub(crate) fn material_kind(m: &Material) -> &'static str {
    let name = m.name.to_lowercase();
    let toks = tokens(&m.name);
    let alpha_glass = m.base_color[3].is_finite() && m.base_color[3] < 0.95;
    if m.name.trim().is_empty() {
        // Unnamed helper materials (black emissive pictures, gaskets ...) are plain paint.
        return "paint";
    }
    if alpha_glass
        || transmission(m) > 0.0001
        || has_sub(&name, &["glass", "window", "windscreen", "windshield", "transparent"])
    {
        return "glass";
    }
    if has_sub(&name, &["light", "lamp", "emissive"])
        || (emissive_lum(m) > 0.02 && !has_emissive_texture(m))
    {
        return "light";
    }
    if has_sub(&name, &["rubber", "tire", "tyre", "tread", "whitewall"]) {
        return "rubber";
    }
    if has_sub(&name, &["paint", "lacquer"])
        || has_ext(m, "KHR_materials_clearcoat")
        || has_ext(m, "KHR_materials_iridescence")
        || has_word(&toks, &["body"])
    {
        return "paint";
    }
    if has_sub(&name, &["chrome", "mirror"]) {
        return "chrome";
    }
    if has_sub(&name, &["mechanical", "hardware", "brake", "disc", "metal", "steel", "alloy", "exhaust", "chassis"])
        || has_prefix(&toks, &["rim"])
    {
        return "metal";
    }
    if has_sub(&name, &["interior", "dashboard", "plastic", "floormat", "license", "licence", "panel", "trim", "cabin", "seat", "carpet"])
        || has_word(&toks, &["interior", "dashboard", "floor", "plastic", "trim", "panel", "panels", "license", "licence", "seat", "seats", "console", "carpet"])
    {
        return "plastic";
    }
    // Fall back on the physical values.
    let metal = if m.metallic.is_finite() { m.metallic } else { 1.0 };
    let rough = if m.roughness.is_finite() { m.roughness } else { 1.0 };
    if metal > 0.8 && rough < 0.15 {
        "chrome"
    } else if metal >= 0.5 {
        "metal"
    } else if metal < 0.3 && rough >= 0.75 && lum([m.base_color[0], m.base_color[1], m.base_color[2]]) < 0.15 {
        "rubber"
    } else if metal < 0.3 && rough >= 0.45 {
        "plastic"
    } else {
        "paint"
    }
}

// ----------------------------- guessing parts -----------------------------

fn is_wheel_excluded_name(lowered: &str, toks: &[String]) -> bool {
    has_word(toks, &["caliper", "calipers", "pad", "pads", "axle", "axles"]) || lowered.contains("caliper")
}

fn is_interior_name(lowered: &str, toks: &[String]) -> bool {
    has_sub(lowered, &["interior", "dashboard", "pedal", "cockpit", "cabin", "carpet", "console", "floormat"])
        || has_word(toks, &["interior", "seat", "seats", "dash", "pedal", "pedals", "steering"])
}

fn is_lamp_word(lowered: &str, toks: &[String]) -> bool {
    has_sub(lowered, &["light", "lamp", "indicator", "blinker", "turnsignal", "foglight"])
        || has_word(toks, &["light", "lights", "lamp", "lamps", "lens", "led"])
}

/// Guess the kind of each node, in the Studio's car.toml words:
/// body, wheel, glass, head_light, tail_light, brake_light, reverse_light, indicator, plate,
/// interior, steering_wheel, needle_speed, needle_rpm. Nodes that cannot be told are left out.
pub fn guess_parts_model(model: &Model) -> BTreeMap<String, String> {
    let geom_wheel = wheel_part_flags(model);
    let needs_light_pos = model.parts.iter().any(|p| {
        let l = p.name.to_lowercase();
        l.contains("light") || l.contains("lamp") || l.contains("beam") || l.contains("lens")
    });
    let basis = if needs_light_pos {
        let raw = crate::fit::guess_wheels_raw(model);
        orientation_from(model, raw.as_ref())
    } else {
        None
    };
    let model_base = crate::model::bounds(model).map(|(mn, mx)| {
        [
            (mn[0] as f64 + mx[0] as f64) * 0.5,
            (mn[1] as f64 + mx[1] as f64) * 0.5,
            (mn[2] as f64 + mx[2] as f64) * 0.5,
        ]
    });

    let mut out = BTreeMap::new();
    for (pi, part) in model.parts.iter().enumerate() {
        if part.name.is_empty() {
            continue;
        }
        let mat = dominant_material(part, model.materials.len()).and_then(|i| model.materials.get(i));
        let is_front = |part: &Part| -> bool {
            let (Some(b), Some(base)) = (&basis, &model_base) else { return false };
            let mut sum = [0.0f64; 3];
            let mut n = 0usize;
            for p in &part.positions {
                if p.iter().all(|c| c.is_finite()) {
                    for a in 0..3 {
                        sum[a] += p[a] as f64;
                    }
                    n += 1;
                }
            }
            if n == 0 {
                return false;
            }
            let c = [sum[0] / n as f64, sum[1] / n as f64, sum[2] / n as f64];
            let pc = c[0] * b.z[0] + c[1] * b.z[1] + c[2] * b.z[2];
            let mc = base[0] as f64 * b.z[0] + base[1] as f64 * b.z[1] + base[2] as f64 * b.z[2];
            pc >= mc
        };
        if let Some(kind) = classify_part(&part.name, part, mat, geom_wheel.get(pi).copied().unwrap_or(false), &is_front) {
            out.insert(part.name.clone(), kind.to_string());
        }
    }
    out
}

fn classify_part(
    name: &str,
    part: &Part,
    mat: Option<&Material>,
    geom_wheel: bool,
    is_front: &dyn Fn(&Part) -> bool,
) -> Option<&'static str> {
    let lowered = name.to_lowercase();
    let toks = tokens(name);
    let mat_lower = mat.map(|m| m.name.to_lowercase()).unwrap_or_default();
    let mat_kind = mat.map(material_kind);
    let mat_lamp = mat_kind == Some("light") || has_sub(&mat_lower, &["light", "lamp"]);
    let excluded_wheel = is_wheel_excluded_name(&lowered, &toks);

    let steering = has_sub(&lowered, &["steering"]) || has_word(&toks, &["steering", "steeringwheel"]);
    let inside_without_steering = has_sub(&lowered, &["interior", "dashboard", "pedal", "cockpit", "cabin", "carpet", "console", "floormat"])
        || has_word(&toks, &["interior", "seat", "seats", "dash", "pedal", "pedals"]);
    // An explicitly named steering wheel without an interior prefix; interior parts win.
    if steering && (has_word(&toks, &["wheel"]) || lowered.contains("steeringwheel")) && !inside_without_steering {
        return Some("steering_wheel");
    }
    if is_interior_name(&lowered, &toks) || steering {
        return Some("interior");
    }
    if has_sub(&lowered, &["needle"]) || has_word(&toks, &["needle", "needles"]) {
        if has_sub(&lowered, &["rpm", "tach", "rev"]) || has_word(&toks, &["rpm"]) {
            return Some("needle_rpm");
        }
        return Some("needle_speed");
    }
    if has_sub(&lowered, &["plate"]) || has_word(&toks, &["plate", "numberplate", "licence", "license", "regplate"]) {
        return Some("plate");
    }

    let panel_like = has_word(
        &toks,
        &["panel", "panels", "housing", "frame", "cover", "casing", "mount", "bracket", "gasket", "seal", "trim", "base", "wiper", "wipers"],
    ) || has_sub(&lowered, &["panel", "gasket", "wiper", "housing", "bracket"]);
    let part_lamp = is_lamp_word(&lowered, &toks);
    if !panel_like && (part_lamp || (mat_lamp && !lowered.contains("body"))) {
        let part_specific = |needles: &[&str]| needles.iter().any(|s| lowered.contains(s));
        let mat_specific = |needles: &[&str]| needles.iter().any(|s| mat_lower.contains(s));
        if part_specific(&["brake", "stop"]) && (part_lamp || mat_kind == Some("light")) {
            return Some("brake_light");
        }
        if part_specific(&["reverse", "backup", "reversing"]) {
            return Some("reverse_light");
        }
        if part_specific(&["indicator", "blinker", "turnsignal", "turn_signal"]) {
            return Some("indicator");
        }
        if part_specific(&["headlight", "headlamp", "head_light", "foglight"])
            || (has_word(&toks, &["head"]) && (part_lamp || mat_lamp))
        {
            return Some("head_light");
        }
        if part_specific(&["taillight", "taillamp", "tail_light", "rearlight"])
            || (has_word(&toks, &["tail"]) && (part_lamp || mat_lamp))
        {
            return Some("tail_light");
        }
        // Material names can tell brake / reverse / indicator lamps apart even when the
        // node name is generic; head versus tail falls back on where the lamp sits.
        if mat_specific(&["brake"]) {
            return Some("brake_light");
        }
        if mat_specific(&["reverse", "backup", "reversing"]) {
            return Some("reverse_light");
        }
        if mat_specific(&["indicator", "blinker", "turnsignal", "turn_signal", "signallight"]) {
            return Some("indicator");
        }
        if part_lamp || mat_lamp {
            return Some(if is_front(part) { "head_light" } else { "tail_light" });
        }
    }

    if !excluded_wheel && (geom_wheel || wheel_name_hints(name).0) {
        return Some("wheel");
    }

    let glass_excluded = has_word(
        &toks,
        &["gasket", "gaskets", "wiper", "wipers", "base", "frame", "seal", "motor", "trim", "mirror", "handle", "switch", "button"],
    ) || has_sub(&lowered, &["gasket", "wiper"]);
    let glass_material = mat_kind == Some("glass") || has_sub(&mat_lower, &["glass", "window", "windscreen"]);
    if !glass_excluded
        && (has_sub(&lowered, &["glass", "window", "windshield", "windscreen", "rearwindow", "visor"])
            || glass_material)
    {
        return Some("glass");
    }

    if has_sub(&lowered, &["body"]) || has_word(&toks, &["body", "chassis", "shell", "bodywork", "hull"]) {
        return Some("body");
    }
    None
}

/// Guess each named material's kind: paint, metal, chrome, glass, rubber, plastic or light.
pub fn guess_materials_model(model: &Model) -> BTreeMap<String, String> {
    let mut out = BTreeMap::new();
    for m in &model.materials {
        if m.name.is_empty() {
            continue;
        }
        out.insert(m.name.clone(), material_kind(m).to_string());
    }
    out
}
