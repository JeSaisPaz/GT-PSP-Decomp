//! `gt.car.v1`, the file a mod's car is drawn from, and `gt.carpaint.v1`, a paint design beside it. The bytes are in
//! `docs/gtcar-v1.md`; the game reads them with `runtime/mod/gtcar.cpp`, which refuses exactly what [`check`] refuses.
//!
//! Metres, +Y up, +Z forward, right-handed: **+X is the car's left**. The origin lies on the ground in the middle
//! between the four wheels. Triangles are counter-clockwise seen from outside, as in glTF.

use std::sync::Arc;

mod format;
mod mesh;
#[cfg(feature = "encode")]
mod picture;

pub use format::{check, check_design, designs, is_newer, read, read_design, write, write_design};
#[cfg(feature = "encode")]
pub use picture::Source;

/// The library's version of the first GT Beyond that reads all of the format. Those before refuse what [`is_newer`].
pub const SINCE: (u64, u64) = (1, 6);

/// A car, as plain data. [`write`] refuses one that breaks a rule of the format and says which.
#[derive(Debug, Clone, PartialEq, Default)]
pub struct Car {
    /// At least one body and exactly one of each wheel; everything else is optional.
    pub parts: Vec<Part>,
    pub materials: Vec<Material>,
    pub pictures: Vec<Picture>,
    /// What the car is sold in, 1 to 32. The place in this list is the number the save keeps.
    pub colours: Vec<Colour>,
    /// Where the driver's eyes are. The view from the driver's seat starts here when the car has an interior of its
    /// own; without either it stays that of the car this one is based on.
    pub eye: Option<Eye>,
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Eye {
    /// In the car's space.
    pub position: [f32; 3],
    /// Unit vector to where he looks, (0, 0, 1) for straight ahead; not straight up or down.
    pub direction: [f32; 3],
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, PartialOrd, Ord)]
#[repr(u32)]
pub enum PartKind {
    Body = 0,
    WheelFrontLeft = 1,
    WheelFrontRight = 2,
    WheelRearLeft = 3,
    WheelRearRight = 4,
    Glass = 5,
    /// The lamps. The material's `glow` is what a lamp adds when it is on; which side it is on says its pivot's x.
    HeadLight = 6,
    TailLight = 7,
    BrakeLight = 8,
    ReverseLight = 9,
    Indicator = 10,
    NumberPlate = 11,
    /// From here on only the view from the driver's seat shows them; at most one of each but `Interior`.
    Interior = 12,
    SteeringWheel = 13,
    SpeedNeedle = 14,
    EngineSpeedNeedle = 15,
}

/// A piece of the car. A kind may have several parts (two head lights) unless its description says otherwise.
#[derive(Debug, Clone, PartialEq)]
pub struct Part {
    pub kind: PartKind,
    /// Where the part's own origin lies in the car. The part's vertices are relative to it, and it turns around it:
    /// a wheel's centre, a needle's axle. (0, 0, 0) for the body.
    pub pivot: [f32; 3],
    /// Needed by the steering wheel and the needles, `None` for every other kind. Wheels turn around X and steer around Y.
    pub turn: Option<Turn>,
    /// 1 to 4 levels of detail, the finest first; exactly 1 for the interior's kinds.
    pub levels: Vec<Vec<Mesh>>,
}

/// How a value of the game turns a part around its pivot: straight between the two ends, held at them outside.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Turn {
    /// Unit vector in the car's space; angles follow the right-hand rule around it.
    pub axis: [f32; 3],
    /// Radians away from how the model stands, at `values[0]` and `values[1]`.
    pub angles: [f32; 2],
    /// `values[0] < values[1]`. Speed needle: km/h. Engine speed needle: turns per minute.
    /// Steering wheel: -1 is the front wheels turned fully to the right, 1 fully to the left.
    pub values: [f32; 2],
}

/// Triangles of one material.
#[derive(Debug, Clone, PartialEq, Default)]
pub struct Mesh {
    /// Place in [`Car::materials`].
    pub material: u32,
    pub vertices: Vec<Vertex>,
    /// Three for each triangle, into `vertices`.
    pub indices: Vec<u32>,
}

/// As the GPU reads it: 48 bytes, no padding.
#[derive(Debug, Clone, Copy, PartialEq, Default)]
#[repr(C)]
pub struct Vertex {
    pub position: [f32; 3],
    /// Unit vector. (0, 0, 0) stands for "none": [`write`] then makes them for the whole mesh.
    pub normal: [f32; 3],
    /// Unit vector along u, and in w 1 or -1: `cross(normal, tangent) * w` points up in the picture, as in glTF.
    /// w = 0 stands for "none": [`write`] then makes them for the whole mesh.
    pub tangent: [f32; 4],
    /// (0, 0) is the picture's upper left corner. Pictures repeat.
    pub uv: [f32; 2],
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
#[repr(u32)]
pub enum MaterialKind {
    /// Takes the chosen [`Colour`] in place of `colour`. The colour picture lies over it by its alpha, like a sticker;
    /// a paint design takes that picture's place.
    Paint = 0,
    Metal = 1,
    Chrome = 2,
    /// Seen through by 1 - alpha.
    Glass = 3,
    Rubber = 4,
    Plastic = 5,
    Light = 6,
}

/// Pictures multiply the numbers beside them. Every colour here is linear light, not sRGB.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Material {
    pub kind: MaterialKind,
    pub colour: [f32; 4],
    /// Light it gives off when on (lamps, dials); (0, 0, 0) for none. The colour picture multiplies it. Up to 100.
    pub glow: [f32; 3],
    /// 0 is a mirror, 1 is chalk.
    pub roughness: f32,
    pub metal: f32,
    /// Place in [`Car::pictures`] of a [`PictureFormat::Colour`] picture.
    pub colour_picture: Option<u32>,
    /// ... of a [`PictureFormat::Pair`] picture: x and y of the normal, 0..1 for -1..1 (glTF's kind).
    pub normal_picture: Option<u32>,
    /// ... of a [`PictureFormat::Pair`] picture: roughness and metal.
    pub surface_picture: Option<u32>,
    /// Shown from behind too.
    pub two_sided: bool,
    /// Nothing is drawn where the colour picture's alpha is under one half (a grille). Not for glass.
    pub cut_out: bool,
    /// Of a copy of one of the game's cars: lit as the game lights its own. Then `colour` answers direct light alone,
    /// `glow` is light of its own (1: only there while the lamp is on), the highlight, and the answer to light from
    /// everywhere; `roughness` is 1 / the highlight's exponent, and `metal` how much of the surroundings is added.
    pub game_light: bool,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
#[repr(u32)]
pub enum PictureFormat {
    /// BC7, sRGB with alpha.
    Colour = 0,
    /// BC5, two plain numbers from 0 to 1.
    Pair = 1,
}

/// A picture ready for the GPU: blocks of 4x4 pixels, 16 bytes each, row by row; the whole picture first, then every
/// smaller size down to 1x1, each side half the one before, rounded down. Made by `Picture::colour`, `normals`, `surface`.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Picture {
    pub format: PictureFormat,
    pub width: u32,
    pub height: u32,
    pub blocks: Vec<u8>,
}

/// One paint the car is sold in.
#[derive(Debug, Clone, PartialEq)]
pub struct Colour {
    /// Shown to the player, 1 to 63 bytes.
    pub name: String,
    /// Linear light. With a design: the paint under it, and what small colour fields show.
    pub paint: [f32; 3],
    /// 0 plain, 1 full of metal flakes.
    pub metallic: f32,
    /// The colour the paint turns to where it is seen from the side, and how much of it, 0 for none.
    pub pearl: [f32; 3],
    pub pearl_strength: f32,
    /// Whether a paint design belongs to it: the file [`design_file`] names, beside the car's.
    pub design: bool,
}

/// `gt.carpaint.v1`: a paint design, in a file of its own so that a car with many stays under [`MAX_FILE_BYTES`].
#[derive(Debug, Clone, PartialEq, Default)]
pub struct PaintDesign {
    /// Pictures that take the place of a paint material's colour picture, with that material's place in the car;
    /// materials in rising order, at least one. All of the paint often has the same one.
    pub pictures: Vec<(u32, Arc<Picture>)>,
}

/// The name of the paint design of a colour: `cars/fox.gtcar` and colour 3 give `cars/fox.3.gtpaint`.
pub fn design_file(car: &str, colour: usize) -> String {
    format!("{}.{colour}.gtpaint", car.strip_suffix(".gtcar").unwrap_or(car))
}

/// The simpler model of the same car that the game draws in races, beside the model `cars/<id>.gtcar`. It may be missing.
pub fn race_file(model: &str) -> String {
    format!("{}.race.gtcar", model.strip_suffix(".gtcar").unwrap_or(model))
}

// The limits, the same in runtime/mod/gtcar.hpp. Generous until they are measured in a race of four new cars.
/// A mod's file may not be larger (`gtcore::archive::Limits`).
pub const MAX_FILE_BYTES: usize = 64 << 20;
pub const MAX_PARTS: usize = 256;
pub const MAX_LEVELS: usize = 4;
pub const MAX_MESHES: usize = 4096;
pub const MAX_MATERIALS: usize = 256;
pub const MAX_PICTURES: usize = 256;
pub const MAX_PICTURE_SIDE: u32 = 4096;
pub const MAX_COLOURS: usize = 32;
/// Of all parts and levels together, as the next.
pub const MAX_VERTICES: usize = 1_000_000;
pub const MAX_TRIANGLES: usize = 2_000_000;
/// No vertex and no pivot lies further from its origin along an axis, in metres.
pub const MAX_REACH: f32 = 50.0;
pub const MAX_NAME_BYTES: usize = 63;

/// Why a file or a car is refused, in words for the author.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Error(pub String);

impl std::fmt::Display for Error {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.write_str(&self.0)
    }
}

impl std::error::Error for Error {}
