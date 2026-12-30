//! Every limit of a track file, the same in `runtime/mod/gttrack.hpp`. The first block is the table "The track file"
//! of the design: up to `MAX_*` is allowed, above `ADVISED_*` the Studio warns.

pub const MAX_FILE_BYTES: u64 = 2 << 30;
pub const ADVISED_FILE_BYTES: u64 = 600 << 20;
/// A mod with tracks, all its files together. Counted by the mod tools, not by this crate.
pub const MAX_MOD_BYTES: u64 = 5 << 30;
/// Pictures on the graphics card: those of the materials and one sky.
pub const MAX_CARD_BYTES: u64 = 1536 << 20;
pub const ADVISED_CARD_BYTES: u64 = 600 << 20;
/// Stored in the file, all versions of all models.
pub const MAX_TRIANGLES: u64 = 5_000_000;
pub const ADVISED_TRIANGLES: u64 = 2_000_000;
/// In one picture of the game. Depends on the camera: the Studio's to count, no file is refused for it.
pub const MAX_VIEW_TRIANGLES: u64 = 1_500_000;
pub const ADVISED_VIEW_TRIANGLES: u64 = 700_000;
/// Triangles of the road, and its corners.
pub const MAX_ROAD: u64 = 65_535;
pub const MAX_LAMPS: u64 = 512;
pub const ADVISED_LAMPS: u64 = 120;
/// Lamps that reach one corner of the road.
pub const MAX_LAMPS_AT_ONCE: usize = 8;
pub const ADVISED_LAMPS_AT_ONCE: usize = 4;
pub const MIN_LENGTH: f32 = 500.0;
pub const MAX_LENGTH: f32 = 30_000.0;

// What the format itself allows.
/// Names of the track and of its times, all languages together.
pub const MAX_NAMES: u64 = 144;
pub const MAX_NAME_BYTES: usize = 63;
pub const MAX_WALLS: u64 = 4096;
pub const MAX_WALL_POINTS: u64 = 65_535;
pub const MAX_PIT_POINTS: u64 = 4096;
/// Places along the course, about one in 10 m.
pub const MAX_ACROSS: u64 = 65_535;
/// Of one racing line, as the next.
pub const MAX_FIXED_POINTS: u64 = 2048;
pub const MAX_LINE_POINTS: u64 = 65_535;
pub const MAX_CAMERAS: u64 = 512;
pub const MAX_MODELS: u64 = 16_384;
pub const MAX_LEVELS: usize = 4;
pub const MAX_MESHES: u64 = 65_536;
pub const MAX_PLACED: u64 = 65_536;
pub const MAX_MATERIALS: u64 = 1024;
pub const MAX_PICTURES: u64 = 1024;
/// Of a material's picture, and of the sky's width.
pub const MAX_PICTURE_SIDE: u32 = 4096;
pub const MAX_SKY_HEIGHT: u32 = 2048;
pub const MAX_TIMES: u64 = 8;
/// The map and the menu pictures.
pub const MAX_MENU_PICTURES: u64 = 4;
pub const MAX_IMAGE_SIDE: u32 = 1024;
/// No point of the road, walls, lines, cameras, lamps or placed models lies further from the origin along an axis,
/// and no corner of a model further from the model's own, in metres.
pub const MAX_REACH: f32 = 50_000.0;
/// [`crate::Reader::range`] gives no more at once.
pub const MAX_RANGE: usize = 4 << 20;
