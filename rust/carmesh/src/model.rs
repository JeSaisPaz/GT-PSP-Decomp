//! Plain data for a car model: parts of indexed triangles with optional normals and uvs.
//!
//! Space is metres, +Y up, +Z forward, right-handed, origin on the ground in the middle
//! between the four wheels (contract in `work/lanes/v040/RULES.md`).

use std::collections::BTreeMap;

use serde::{Deserialize, Serialize};
use serde_json::Value;

/// A car model: a list of named parts, the materials they refer to, and glTF data kept
/// verbatim across a rewrite (pictures, textures, extensions, extras).
#[derive(Debug, Clone, Default, PartialEq)]
pub struct Model {
    pub parts: Vec<Part>,
    pub materials: Vec<Material>,
    pub glb: GlbKeep,
}

/// Parts of the source GLB that this crate does not interpret but must not lose: top-level
/// glTF keys other than the geometry/material containers (images, textures, samplers,
/// extensions, extras, animations ...) and the raw bytes of embedded images.
#[derive(Debug, Clone, Default, PartialEq)]
pub struct GlbKeep {
    pub root: serde_json::Map<String, Value>,
    /// Parallel to `root["images"]`; `Some` when the image was embedded in the BIN chunk.
    pub image_bytes: Vec<Option<Vec<u8>>>,
    /// Primitive-level `extensions` (such as KHR_materials_variants) keyed by material index.
    pub material_primitive_extensions: BTreeMap<u32, Value>,
}

/// One named piece of a model. Vertices are shared across the whole part; each triangle may
/// carry its own material index into [`Model::materials`].
#[derive(Debug, Clone, Default, PartialEq)]
pub struct Part {
    /// Node name from the source file (used to guess wheels, glass, lights ...).
    pub name: String,
    /// Vertex positions.
    pub positions: Vec<[f32; 3]>,
    /// Per-vertex normals, parallel to `positions`; empty when the part has none.
    pub normals: Vec<[f32; 3]>,
    /// Per-vertex texture coordinates (TEXCOORD_0), parallel to `positions`; empty when none.
    pub uvs: Vec<[f32; 2]>,
    /// Second texture coordinate set (TEXCOORD_1), parallel to `positions`; empty when none.
    pub uvs1: Vec<[f32; 2]>,
    /// Third texture coordinate set (TEXCOORD_2, e.g. painted design UVs), parallel to
    /// `positions`; empty when none.
    pub uvs2: Vec<[f32; 2]>,
    /// Per-vertex tangents (xyz + w handedness, TANGENT), parallel to `positions`; empty when
    /// none.
    pub tangents: Vec<[f32; 4]>,
    /// Triangles; indices point into `positions`.
    pub triangles: Vec<Triangle>,
    /// Unknown fields of the source node, written back when the GLB is built.
    pub extra: Option<Value>,
}

/// One triangle: three vertex indices and an optional material index.
#[derive(Debug, Clone, Copy, Default, PartialEq, Eq)]
pub struct Triangle {
    pub v: [u32; 3],
    pub material: Option<u32>,
}

/// A plain glTF-style material.
#[derive(Debug, Clone, PartialEq)]
pub struct Material {
    pub name: String,
    /// RGBA; alpha below 1 means transparent.
    pub base_color: [f32; 4],
    pub metallic: f32,
    pub roughness: f32,
    pub emissive: [f32; 3],
    pub double_sided: bool,
    /// Unknown fields of the source material (textures, extensions, extras ...).
    pub extra: Option<Value>,
}

impl Default for Material {
    fn default() -> Self {
        // glTF 2.0 defaults: white base colour, metallic 1, roughness 1.
        Self {
            name: String::new(),
            base_color: [1.0, 1.0, 1.0, 1.0],
            metallic: 1.0,
            roughness: 1.0,
            emissive: [0.0, 0.0, 0.0],
            double_sided: false,
            extra: None,
        }
    }
}

/// Stable error with a message for people; serialized for the Studio's problem shape.
#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct Error {
    pub code: String,
    pub message: String,
}

pub const E_GLB_HEADER: &str = "E_MESH_GLB_HEADER";
pub const E_GLB_JSON: &str = "E_MESH_GLB_JSON";
pub const E_GLB_BUFFER: &str = "E_MESH_GLB_BUFFER";
pub const E_NO_NODE: &str = "E_MESH_NO_NODE";

impl Error {
    pub(crate) fn new(code: &str, message: impl Into<String>) -> Self {
        Self { code: code.to_string(), message: message.into() }
    }
}

impl std::fmt::Display for Error {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "{}: {}", self.code, self.message)
    }
}

impl std::error::Error for Error {}

impl Part {
    pub fn triangle_count(&self) -> usize {
        self.triangles.len()
    }
}

impl Model {
    pub fn triangle_count(&self) -> usize {
        self.parts.iter().map(|p| p.triangles.len()).sum()
    }
}

/// Model-wide scale used for welding tolerances: the bounding box diagonal, at least tiny.
pub(crate) fn model_scale(model: &Model) -> f32 {
    let mut min = [f32::INFINITY; 3];
    let mut max = [f32::NEG_INFINITY; 3];
    let mut any = false;
    for part in &model.parts {
        for p in &part.positions {
            if p.iter().all(|v| v.is_finite()) {
                any = true;
                for a in 0..3 {
                    min[a] = min[a].min(p[a]);
                    max[a] = max[a].max(p[a]);
                }
            }
        }
    }
    if !any {
        return 0.0;
    }
    let d2: f64 = (0..3).map(|a| ((max[a] - min[a]) as f64).powi(2)).sum();
    (d2.sqrt() as f32).min(f32::MAX as f32)
}

pub(crate) fn weld_eps(model: &Model) -> f32 {
    (model_scale(model) * 1e-6).max(1e-7)
}

/// Quantise one coordinate to an integer grid step `eps`; odd values never panic.
pub(crate) fn quantize(x: f32, eps: f32) -> i64 {
    if !x.is_finite() || eps <= 0.0 {
        return 0;
    }
    let v = (x as f64 / eps as f64).round();
    if v <= i64::MIN as f64 {
        i64::MIN
    } else if v >= i64::MAX as f64 {
        i64::MAX
    } else {
        v as i64
    }
}

pub(crate) fn qpos(p: [f32; 3], eps: f32) -> [i64; 3] {
    [quantize(p[0], eps), quantize(p[1], eps), quantize(p[2], eps)]
}

/// Bounds of all finite positions: `(min, max)`. `None` when there is no finite position.
pub(crate) fn bounds(model: &Model) -> Option<([f32; 3], [f32; 3])> {
    let mut min = [f32::INFINITY; 3];
    let mut max = [f32::NEG_INFINITY; 3];
    let mut any = false;
    for part in &model.parts {
        for p in &part.positions {
            if p.iter().all(|v| v.is_finite()) {
                any = true;
                for a in 0..3 {
                    min[a] = min[a].min(p[a]);
                    max[a] = max[a].max(p[a]);
                }
            }
        }
    }
    any.then_some((min, max))
}

/// Dominant material of a part: most triangles, ties to the lower index; `None` when the
/// triangles have no material or there are none.
pub(crate) fn dominant_material(part: &Part, material_count: usize) -> Option<usize> {
    let mut counts: Vec<(usize, u32, usize)> = Vec::new();
    for t in &part.triangles {
        let Some(m) = t.material else { continue };
        let m = m as usize;
        if m >= material_count {
            continue;
        }
        if let Some(e) = counts.iter_mut().find(|e| e.1 as usize == m) {
            e.0 += 1;
        } else {
            counts.push((1, m as u32, m));
        }
    }
    counts.sort_by(|a, b| b.0.cmp(&a.0).then(a.2.cmp(&b.2)));
    counts.first().map(|e| e.2)
}
