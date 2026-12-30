//! `gt.track.v1`, the file a mod's race track is made from: the road the game drives on and the scenery our renderer
//! draws. The bytes are in `docs/gttrack-v1.md`; the game reads them with `runtime/mod/gttrack.cpp`, which refuses
//! exactly what [`Reader::open`] and [`Reader::check`] refuse.
//!
//! Metres, +Y up, right-handed; triangles counter-clockwise seen from outside and drawn from that side only, unless
//! their material is two-sided. A track has gigabytes: geometry and pictures are [`Source`]s, ranges of files that are
//! read in pieces, never held whole.

use std::collections::BTreeMap;
use std::path::{Path, PathBuf};
use std::sync::Arc;
use std::sync::atomic::AtomicBool;

mod format;
pub mod limits;

pub use format::{Reader, Section, assemble_from_disc, block_bytes, check_stream, sections, write};
pub use trackmake::road::{Course, Cross, Point, Road, Surface, Triangle, Wall};

/// A track, as plain data. [`write`] refuses one that breaks a rule of the format and says which.
#[derive(Debug, Clone, PartialEq)]
pub struct Track {
    pub facts: Facts,
    pub road: Road,
    /// At least one: left and right of the road.
    pub walls: Vec<Wall>,
    pub start: Start,
    /// The way of the road. `open` makes the track one from A to B: the course then covers all the ground, places
    /// behind the start line have `at < 0`, `length` is the metre of the finish, and the run-off follows it.
    pub course: Course,
    /// The racing line: forward, and then, only if `facts.reverse`, one for the other way.
    pub lines: Vec<Line>,
    pub cameras: Vec<Camera>,
    pub models: Vec<Model>,
    /// What stands where: a model is drawn once for each of these that names it.
    pub placed: Vec<Placed>,
    pub materials: Vec<Material>,
    /// The materials' pictures.
    pub pictures: Vec<Picture>,
    pub lamps: Vec<Lamp>,
    /// 1 to 8; the player picks one before the race.
    pub times: Vec<TimeOfDay>,
    /// The course from above, RGBA8 sRGB, for the race and the menu.
    pub map: Image,
    /// RGBA8 sRGB, up to 4: the first is the track's photo, the second its logo.
    pub menu: Vec<Image>,
}

/// Names by their two letter language code ("en", "fr", "zh"); "en" must be there.
pub type Names = BTreeMap<String, String>;

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Facts {
    pub names: Names,
    /// Two capital letters of ISO 3166 ("JP"), or empty.
    pub country: String,
    pub ground: Ground,
    /// The track is offered backwards too.
    pub reverse: bool,
}

/// What the whole course is, with the number the game has for it. Dirt sections on a tarmac track are triangles of
/// [`Surface::Dirt`]; snow is [`Surface::Dirt`] on a [`Ground::Snow`] track.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
#[repr(u32)]
pub enum Ground {
    Tarmac = 0,
    Dirt = 2,
    Snow = 3,
}

/// A place and the way one looks or drives there, a unit vector.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Pose {
    pub at: Point,
    pub ahead: [f32; 3],
}

/// A start or finish line: its two ends across road and pit lane, seen in the direction of driving.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Gate {
    pub left: Point,
    pub right: Point,
}

#[derive(Debug, Clone, PartialEq)]
pub struct Start {
    pub line: Gate,
    /// The finish line: there for a track from A to B, and only then.
    pub finish: Option<Gate>,
    /// The four places of the grid.
    pub grid: [Pose; 4],
    /// The pit lane, empty when there is none, else two points or more.
    pub pit: Vec<Point>,
}

/// A racing line: the points the author has fixed, and the line solved through them, both in the order of driving.
#[derive(Debug, Clone, Default, PartialEq)]
pub struct Line {
    pub fixed: Vec<Fixed>,
    pub solved: Vec<LinePoint>,
}

/// A point the author holds the line at.
#[derive(Debug, Clone, Copy, PartialEq, Default)]
pub struct Fixed {
    /// Metres from the start line, as [`Cross::at`].
    pub at: f32,
    /// 0 the left edge of the road, 1 the right.
    pub side: f32,
}

#[derive(Debug, Clone, Copy, PartialEq, Default)]
pub struct LinePoint {
    /// Metres from the start line, as [`Cross::at`].
    pub at: f32,
    pub place: Point,
    /// Of the bend here, in metres, positive when turning left; `f32::INFINITY` on a straight.
    pub radius: f32,
    /// Metres a second.
    pub speed: f32,
}

/// A camera of replays.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Camera {
    pub at: Point,
    /// What it looks at; `None`: it follows the car along the track.
    pub target: Option<Point>,
    /// Field of view: degrees across the picture from left to right, 1 to 150.
    pub fov: f32,
    /// The stretch of road it films, in metres along the course. On a ring `from > to` goes over the start line.
    pub from: f32,
    pub to: f32,
}

/// A thing of the scenery, in 1 to 4 versions, the finest first.
#[derive(Debug, Clone, PartialEq)]
pub struct Model {
    pub levels: Vec<Level>,
}

#[derive(Debug, Clone, PartialEq)]
pub struct Level {
    /// Drawn up to this distance, more than the finer version before; 1e9 for ever. The distance is metres from the
    /// camera to the middle of the model's box where it stands, divided by the matrix's scale (the cube root of its
    /// determinant).
    pub far: f32,
    pub meshes: Vec<Mesh>,
}

/// Triangles of one material.
#[derive(Debug, Clone, PartialEq)]
pub struct Mesh {
    /// Place in [`Track::materials`].
    pub material: u32,
    /// [`Vertex::SIZE`] bytes each.
    pub vertices: Source,
    /// u32 little-endian, three for each triangle, into `vertices`.
    pub indices: Source,
}

/// A corner of a model as the file and the graphics card have it.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Vertex {
    pub position: [f32; 3],
    /// Unit vector times 32767, the fourth 0.
    pub normal: [i16; 4],
    /// Unit vector along u times 127, the fourth 127 or -127: `cross(normal, tangent) * w` points up in the picture.
    pub tangent: [i8; 4],
    /// (0, 0) is the picture's upper left corner. Pictures repeat.
    pub uv: [f32; 2],
    /// Multiplies the material's colour; alpha is not used.
    pub colour: [u8; 4],
}

impl Vertex {
    pub const SIZE: usize = 36;

    pub fn bytes(&self) -> [u8; Self::SIZE] {
        let mut out = [0; Self::SIZE];
        let values = (self.position.iter().flat_map(|v| v.to_le_bytes()))
            .chain(self.normal.iter().flat_map(|v| v.to_le_bytes()))
            .chain(self.tangent.iter().map(|&v| v as u8))
            .chain(self.uv.iter().flat_map(|v| v.to_le_bytes()))
            .chain(self.colour);
        out.iter_mut().zip(values).for_each(|(o, v)| *o = v);
        out
    }
}

/// Where one model stands.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Placed {
    /// Place in [`Track::models`].
    pub model: u32,
    /// Three rows: a point p of the model lies at `rows * (p, 1)` in the track. It neither mirrors nor flattens (its
    /// determinant is above 0): for a mirrored thing turn the triangles instead.
    pub matrix: [[f32; 4]; 3],
    /// Multiplies the colour, 0 to 4 each.
    pub tint: [f32; 3],
}

/// Pictures multiply the numbers beside them. Colours here are linear light.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Material {
    /// 0 to 4.
    pub tint: [f32; 3],
    /// Multiplies the surface picture's, 0 to 2; alone it is the roughness.
    pub roughness: f32,
    pub metal: f32,
    /// How deep the normal picture's relief is, 0 to 4.
    pub bump: f32,
    /// Light it gives off when the lamps are on, 0 to 100.
    pub glow: f32,
    /// What is mirrored straight on, 0 to 1; 0.04 for most things.
    pub specular: f32,
    /// Nothing is drawn where the colour picture's alpha is low (leaves, fences).
    pub cut_out: bool,
    /// Shown from behind too.
    pub two_sided: bool,
    /// Light shines through it (leaves, grass).
    pub leaf: bool,
    /// Glows with the colour picture, only while the lamps are on.
    pub glow_by_colour: bool,
    /// Places in [`Track::pictures`]: the first of [`PictureFormat::Colour`] ...
    pub colour_picture: Option<u32>,
    /// ... x and y of the normal, 0..1 for -1..1 ([`PictureFormat::Pair`]) ...
    pub normal_picture: Option<u32>,
    /// ... roughness, and how much light reaches it from everywhere ([`PictureFormat::Pair`]) ...
    pub surface_picture: Option<u32>,
    /// ... and what glows ([`PictureFormat::Colour`]); without one all of it does.
    pub glow_picture: Option<u32>,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
#[repr(u32)]
pub enum PictureFormat {
    /// BC7, sRGB with alpha.
    Colour = 0,
    /// BC5, two plain numbers from 0 to 1.
    Pair = 1,
}

/// A picture ready for the graphics card: blocks of 4x4 pixels, 16 bytes each, row by row; the whole picture first,
/// then every smaller size down to 1x1, each side half the one before, rounded down.
#[derive(Debug, Clone, PartialEq)]
pub struct Picture {
    pub format: PictureFormat,
    pub width: u32,
    pub height: u32,
    pub data: Source,
}

/// A picture of plain pixels, 4 bytes each, row by row from the top. For [`Track::map`] and [`Track::menu`]: RGBA8,
/// one size. For a sky: see [`TimeOfDay::sky`].
#[derive(Debug, Clone, PartialEq)]
pub struct Image {
    pub width: u32,
    pub height: u32,
    pub data: Source,
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Lamp {
    pub at: Point,
    /// Unit vector it shines along.
    pub direction: [f32; 3],
    /// Linear light, 0 to 1 each.
    pub colour: [f32; 3],
    /// More than 0, up to 1e6: at a distance of d metres a surface facing it gets `strength / (d * d + 1)`.
    pub strength: f32,
    /// Cosines of the half angles from `direction`: full light within the first, none outside the second (the smaller).
    pub cone: [f32; 2],
    /// Metres, up to 500. No light beyond.
    pub reach: f32,
}

#[derive(Debug, Clone, PartialEq)]
pub struct TimeOfDay {
    pub names: Names,
    /// All round, in latitude and longitude: twice as wide as high, at most 4096x2048, linear light as
    /// `VK_FORMAT_E5B9G9R9_UFLOAT_PACK32`, one size: the renderer makes the smaller ones. The direction (x, y, z) is at
    /// u = atan2(x, z) / 2π + 0.5, v = acos(y) / π, before `turn`.
    pub sky: Image,
    /// Radians the sky is turned around +Y (from +Z towards +X), 0 up to 2π.
    pub turn: f32,
    /// What all light of this time, the sky's and the lamps', is multiplied by before it is shown; up to 1000.
    pub exposure: f32,
    pub lamps_on: bool,
}

/// A range of a file.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Source {
    pub file: Arc<Path>,
    pub offset: u64,
    pub len: u64,
}

impl Source {
    /// The whole of a file.
    pub fn whole(path: impl Into<PathBuf>) -> std::io::Result<Source> {
        let path = path.into();
        let len = std::fs::metadata(&path)?.len();
        Ok(Source {
            file: path.into(),
            offset: 0,
            len,
        })
    }
}

/// What [`write`] and [`Reader::check`] found.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Summary {
    /// Of the whole file.
    pub bytes: u64,
    /// Stored, all versions of all models.
    pub triangles: u64,
    /// Pictures on the graphics card: the materials' and the largest sky.
    pub card_bytes: u64,
    /// Most lamps that reach one corner of the road.
    pub lamps_at_once: usize,
}

/// A long check: the flag that stops it and who hears how far it is, in bytes done of bytes in all.
pub struct Job<'a> {
    pub cancel: &'a AtomicBool,
    pub progress: &'a (dyn Fn(u64, u64) + Sync),
}

/// A job nobody watches and nobody stops.
impl Default for Job<'_> {
    fn default() -> Self {
        static NEVER: AtomicBool = AtomicBool::new(false);
        Job {
            cancel: &NEVER,
            progress: &|_, _| {},
        }
    }
}

#[derive(Debug)]
pub enum Fault {
    /// The track or the file breaks a rule, in words for the author.
    Refused(String),
    /// Reading or writing failed (a full disk, a file that is gone).
    Io(std::io::Error),
    Cancelled,
}

impl From<std::io::Error> for Fault {
    fn from(error: std::io::Error) -> Self {
        Fault::Io(error)
    }
}

impl std::fmt::Display for Fault {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            Fault::Refused(why) => f.write_str(why),
            Fault::Io(error) => error.fmt(f),
            Fault::Cancelled => f.write_str("cancelled"),
        }
    }
}

impl std::error::Error for Fault {}
