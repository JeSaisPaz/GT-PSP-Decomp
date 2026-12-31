//! HD textures for the game's own courses (docs/specs/2026-12-31-hd-tracks-design.md):
//! the key of a texture as the game names it, the textures of a course pack, the courses of
//! the game's own list, the joiner, the store and the download pack.

pub mod course;
pub mod image;
pub mod join;
pub mod key;
pub mod nprng;
pub mod pack;
pub mod recipe;
pub mod store;

/// A picture from the joiner: RGBA bytes, top row first.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Image {
    pub width: u32,
    pub height: u32,
    pub rgba: Vec<u8>,
}
