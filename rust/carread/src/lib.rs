//! Cars from the player's own Gran Turismo PSP files, as GLB, for the Studio and for liveries.
//!
//! [`list_cars`] finds the cars in an installed GT Beyond, a disc image or loose files, [`import_car`] makes one
//! of them into models. [`read_car`] and [`to_glb`] are the two halves of it for files already in memory.
//! Formats and evidence: `docs/obsidian/20 - Format Proofs.md` of the Studio.
//!
//! Space: metres, +Y up, +Z forward, origin on the ground in the middle between the four wheels.

mod bytes;
mod glb;
mod model;
mod picture;
mod scene;
mod source;
mod tables;

pub use glb::to_glb;
pub use picture::{Palettes, Picture, recoloured};
pub use source::{CarFiles, Game, Colour, GameCar, ImportedCar, ImportedModel, car_files, convert, import_car, list_cars};
pub use scene::{Alpha, Look, Material, MaterialKind, Mesh, Node, Part, Scene, Stance, Wheel, read_car};

/// `code` is stable, `message` is one sentence for people.
#[derive(Debug, Clone, PartialEq, Eq, serde::Serialize, serde::Deserialize)]
pub struct Error {
    pub code: String,
    pub message: String,
}

impl Error {
    fn new(code: &str, message: impl Into<String>) -> Self {
        Self { code: code.to_string(), message: message.into() }
    }

    fn damaged(what: impl std::fmt::Display) -> Self {
        Self::new("E_PSP_DAMAGED", format!("The car's file is damaged: {what}."))
    }
}

impl std::fmt::Display for Error {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.write_str(&self.message)
    }
}

impl std::error::Error for Error {}
