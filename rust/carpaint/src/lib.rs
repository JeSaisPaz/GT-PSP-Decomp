//! Car colours and paint designs, mouse picking, clean UVs and CPU paint baking; what an author says about a car
//! ([`car::CarFile`]) and its `gt.car.v1` build; and [`painted_car`], one of the game's cars with a livery.
//! The crate has no window code and never writes except to an explicit `save` path and [`made`]'s folder. The same car and design give the
//! same bytes on every system.

use serde::{Deserialize, Serialize};

mod bake;
mod build;
pub mod car;
mod check;
mod copy;
mod decal;
mod file;
mod glb;
mod layout;
mod layouts;
pub mod made;
mod math;
mod modcar;
pub mod names;
mod painted;
mod pick;
mod picture;
mod primer;
pub mod problem;
mod show;
mod xatlas;

pub use bake::{bake, bake_image, bake_preview, bake_sized, cannot_draw, text_shape, FULL_TEXTURE_SIZE, PREVIEW_TEXTURE_SIZE};
pub use file::{check, check_design, load, parse, render, save, try_render};
pub use glb::{unwrap, UnwrapResult};
pub use gtcore::livery::{Layer, LayerKind, MAX_LAYERS, Shape};
pub use build::{Built, build_car};
pub use check::{check as check_car, wheelbase_warning};
pub use copy::{Copied, Look, MarkedCopy, copied, mark_copy};
pub use layout::{Flat, Marked, Paint, cover, dressed, flat, has_pictures, has_primers, laid_out, lost_holes, marked, paint_of, shows_colour};
pub use layouts::{LAY_OUT, Layouts, lay_out_for_another};
pub use painted::{PAINTER, PaintedCar, paint_livery, painted_car};
pub use modcar::{ModCar, ModView, Source, find};
pub use pick::pick;
pub use problem::Problem;
pub use show::Shown;

pub const MAX_COLOURS: usize = 32;

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct SolidPaint {
    pub colour: String,
    #[serde(default, skip_serializing_if = "is_zero")]
    pub metallic: f64,
    #[serde(default, skip_serializing_if = "is_zero")]
    pub pearl: f64,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct PaintDesign {
    #[serde(default)]
    pub layers: Vec<Layer>,
    #[serde(default, skip_serializing_if = "is_zero")]
    pub metallic: f64,
    #[serde(default, skip_serializing_if = "is_zero")]
    pub pearl: f64,
    /// The layers lie over the pictures the paint has in the model; else over one colour.
    #[serde(skip)]
    pub over_original: bool,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
#[serde(untagged)]
pub enum ColourPaint {
    Solid(SolidPaint),
    Design(PaintDesign),
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct Colour {
    pub name: String,
    #[serde(flatten)]
    pub paint: ColourPaint,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct PaintFile {
    #[serde(default = "format_version")]
    pub format: u32,
    #[serde(default)]
    pub colours: Vec<Colour>,
    #[serde(skip)]
    pub(crate) source: Option<String>,
}

fn format_version() -> u32 {
    1
}

impl PartialEq for PaintFile {
    fn eq(&self, other: &Self) -> bool {
        self.format == other.format && self.colours == other.colours
    }
}

fn is_zero(value: &f64) -> bool {
    *value == 0.0
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct BakeResult {
    /// The painted texture as PNG bytes.
    pub png: Vec<u8>,
    /// A renderable GLB with this texture assigned to every paint material.
    /// Save this returned model when `unwrapped` is true to keep the clean UV set.
    /// An unchanged `bake_preview` leaves this empty instead of copying the model.
    pub model: Vec<u8>,
    pub uv_set: usize,
    pub unwrapped: bool,
    pub note: Option<String>,
    /// The layers that show nowhere, by their place in the design: they lie beside the car, or on a window.
    pub unseen: Vec<usize>,
    /// How many dots of the picture each layer of the design has where it shows; none for the first, the colour under them.
    pub seen: Vec<usize>,
}

#[derive(Debug, Clone, Copy, Serialize, Deserialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct Ray {
    pub origin: [f32; 3],
    pub direction: [f32; 3],
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct Pick {
    pub point: [f32; 3],
    pub normal: [f32; 3],
    pub part: String,
}

/// A problem with the value at `key`.
pub(crate) fn at(code: &str, message: impl Into<String>, key: impl Into<String>) -> Problem {
    Problem::new(code, message).key(key)
}

pub(crate) fn line_column(source: &str, at: usize) -> (u32, u32) {
    let at = at.min(source.len());
    let before = &source[..at];
    let line = before.bytes().filter(|byte| *byte == b'\n').count() as u32 + 1;
    let column = before.rsplit_once('\n').map_or(before, |(_, tail)| tail).chars().count() as u32 + 1;
    (line, column)
}
