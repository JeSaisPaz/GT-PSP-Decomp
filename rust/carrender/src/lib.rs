//! `carrender` — CPU pictures of car GLB files, with no window or graphics card.
//!
//! The renderer uses a z-buffer, at most four worker threads, one sun and a small procedural
//! surrounding for sky light and reflections. It supports metallic/roughness, base-colour,
//! normal and occlusion textures, transparent glass, contact shadows, fitted cameras, part
//! selection, wireframe and wheel markers. The only files it writes are explicit PNG outputs.

mod camera;
mod image;
mod math;
mod render;
mod scene;

pub use camera::{Camera, FreeCamera};
pub use image::Picture;

use std::path::Path;
use serde::{Deserialize, Serialize};

/// One problem in the shape the other Studio crates use.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct Problem {
    pub code: String,
    pub message: String,
}

impl Problem {
    pub fn new(code: &str, message: impl Into<String>) -> Self { Self { code: code.to_string(), message: message.into() } }
}
impl std::fmt::Display for Problem {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result { write!(f, "{}: {}", self.code, self.message) }
}
impl std::error::Error for Problem {}

#[derive(Clone, Copy, Debug, Default, Serialize, Deserialize, PartialEq)]
#[serde(rename_all = "snake_case")]
pub enum Background {
    #[default]
    Transparent,
    Colour([f32; 3]),
}

#[derive(Clone, Debug, Serialize, Deserialize, PartialEq)]
#[serde(default, deny_unknown_fields)]
pub struct RenderOptions {
    pub width: u32,
    pub height: u32,
    /// Samples per output pixel, from 4 to 16. Zero threads selects at most four automatically.
    pub samples: u32,
    pub threads: usize,
    pub camera: Camera,
    pub background: Background,
    /// A node name, or a path of node names separated by `/`. Children are included.
    pub part: Option<String>,
    pub wireframe: bool,
    pub wheel_markers: bool,
}

impl Default for RenderOptions {
    fn default() -> Self {
        Self { width: 1280, height: 720, samples: 4, threads: 0, camera: Camera::ThreeQuarterFront, background: Background::Transparent, part: None, wireframe: false, wheel_markers: false }
    }
}

/// Render one GLB file to an explicit PNG path.
pub fn render(glb: &Path, out: &Path, options: &RenderOptions) -> Result<(), Problem> {
    let bytes = read_limited(glb)?;
    render_bytes(&bytes, options)?.write_png(out)
}

/// Render GLB bytes and return the picture. External buffer and image URIs are refused.
pub fn render_bytes(bytes: &[u8], options: &RenderOptions) -> Result<Picture, Problem> {
    let scene = scene::load(bytes)?;
    render::render_scene(&scene, options)
}

fn read_limited(path: &Path) -> Result<Vec<u8>, Problem> {
    let file = std::fs::File::open(path).map_err(|error| Problem::new("E_IO", format!("Could not read {}: {error}.", path.display())))?;
    let length = file.metadata().map_err(|error| Problem::new("E_IO", format!("Could not inspect {}: {error}.", path.display())))?.len();
    if length > scene::MAX_GLB_BYTES as u64 { return Err(Problem::new("E_GLB_TOO_LARGE", "The GLB is larger than the 256 MiB limit.")); }
    use std::io::Read;
    let mut bytes = Vec::with_capacity(length as usize);
    file.take(scene::MAX_GLB_BYTES as u64 + 1).read_to_end(&mut bytes).map_err(|error| Problem::new("E_IO", format!("Could not read {}: {error}.", path.display())))?;
    Ok(bytes)
}
