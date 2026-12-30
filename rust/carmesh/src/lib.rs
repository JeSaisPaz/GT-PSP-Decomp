//! `carmesh` — mesh tools for car models held as plain data (triangles,
//! normals, uvs, materials, node names), read from and written to GLB.
//!
//! - [`repair`]: one call, answers a list of what changed.
//! - [`simplify`] / [`make_lods`]: quadric-error simplification keeping outlines, uv seams
//!   and material borders.
//! - [`fit`] / [`guess_wheels`]: real length, turned, on the ground, centred between the
//!   four wheels; guesses the wheels with centres, radius, width and confidence.
//! - [`split`] / [`guess_parts`] / [`guess_materials`]: split a node by material or connected
//!   pieces, guess kinds by material and name.
//!
//! Nothing panics on odd input; the same input gives the same output. Pictures, node and
//! material names and unknown glTF data survive the GLB round trip.

pub mod model;

mod fit;
mod glb;
mod repair;
mod simplify;
mod split;

use std::collections::BTreeMap;

pub use fit::{DEFAULT_LENGTH_M, Fit, FitWish, Wheel, Wheels, fit_model, guess_wheels_model};
pub use glb::{read_glb, write_glb};
pub use model::{Error, GlbKeep, Material, Model, Part, Triangle};
pub use repair::{CREASE_ANGLE_DEG, MAX_HOLE_EDGES, RepairReport, repair_model};
pub use simplify::{make_lods_model, simplify_model};
pub use split::{SplitHow, guess_materials_model, guess_parts_model, split_model};

pub const E_NO_WHEELS: &str = "E_MESH_NO_WHEELS";

/// Repair a GLB model and return the new GLB and what changed.
pub fn repair(glb: &[u8]) -> Result<(Vec<u8>, RepairReport), Error> {
    let mut model = read_glb(glb)?;
    let report = repair::repair_model(&mut model);
    Ok((write_glb(&model), report))
}

/// Simplify a GLB model to at most `triangles` triangles.
pub fn simplify(glb: &[u8], triangles: usize) -> Result<Vec<u8>, Error> {
    let model = read_glb(glb)?;
    let out = simplify::simplify_model(&model, triangles);
    Ok(write_glb(&out))
}

/// Three simpler versions (half, quarter, eighth of the triangles) of a GLB model.
pub fn make_lods(glb: &[u8]) -> Result<[Vec<u8>; 3], Error> {
    let model = read_glb(glb)?;
    let lods = simplify::make_lods_model(&model);
    // Simpler versions are geometry only: the car build takes pictures and material details
    // from the main model and requires matching node and material names, so repeating the
    // embedded pictures in all three files would only multiply their size.
    Ok(lods.map(|mut m| {
        m.glb = GlbKeep::default();
        for mat in &mut m.materials {
            mat.extra = None;
        }
        write_glb(&m)
    }))
}

/// Split the named node (or every node for `""` / `"*"`) by material or connected pieces.
pub fn split(glb: &[u8], node: &str, how: SplitHow) -> Result<Vec<u8>, Error> {
    let mut model = read_glb(glb)?;
    split::split_model(&mut model, node, how)?;
    Ok(write_glb(&model))
}

/// Fit a GLB model into finished space and return the transform (the GLB is not changed).
pub fn fit(glb: &[u8], wish: &FitWish) -> Result<Fit, Error> {
    let model = read_glb(glb)?;
    Ok(fit::fit_model(&model, wish))
}

/// Guess the four wheels of a GLB model, in finished space after applying `fit`.
pub fn guess_wheels(glb: &[u8], fit: &Fit) -> Result<Wheels, Error> {
    let model = read_glb(glb)?;
    fit::guess_wheels_model(&model, fit)
        .ok_or_else(|| Error::new(E_NO_WHEELS, "could not find four similar round wheels in this model"))
}

/// Guess what each node is, in the Studio's car.toml part words; nodes that cannot be told
/// are left out (body is the default).
pub fn guess_parts(glb: &[u8]) -> Result<BTreeMap<String, String>, Error> {
    let model = read_glb(glb)?;
    Ok(split::guess_parts_model(&model))
}

/// Guess each named material's kind: paint, metal, chrome, glass, rubber, plastic or light.
pub fn guess_materials(glb: &[u8]) -> Result<BTreeMap<String, String>, Error> {
    let model = read_glb(glb)?;
    Ok(split::guess_materials_model(&model))
}
