//! Race tracks of mods. The launcher and the Studio work with the same road here: what the Studio checks is what the
//! game gets. Nothing in this crate reads the disc.

pub mod check;
pub mod course;
pub mod join;
pub mod line;
pub mod make;
pub mod map;
pub mod names;
pub mod query;
pub mod road;
pub mod sky;

pub use cam::Lens;
pub use light::Light;
pub use make::{
    Camera, CourseFiles, GameFiles, Input, Lines, LitFiles, Scenery, Time, make, make_course,
};
pub use scene::Sky;

mod ad;
mod bytes;
mod cam;
mod drift;
mod geom;
mod ground;
mod light;
mod pack;
mod pieces;
mod race_map;
mod rnw4;
mod scene;
mod spline;
