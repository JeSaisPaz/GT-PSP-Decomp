//! The road as every part of this crate sees it: metres, +Y up, right-handed; triangles counter-clockwise from above.

use serde::{Deserialize, Serialize};

pub type Point = [f32; 3];

/// What a wheel stands on, with the number the game has for it. Snow is `Dirt` on a course of snow.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, Serialize, Deserialize)]
#[repr(u8)]
pub enum Surface {
    Tarmac = 0,
    Kerb = 1,
    Grass = 2,
    Gravel = 3,
    Dirt = 5,
}

impl Surface {
    /// Cars are meant to drive here: the racing line and the width of the road count only these.
    pub fn is_road(self) -> bool {
        matches!(self, Self::Tarmac | Self::Kerb | Self::Dirt)
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
pub struct Triangle {
    pub corners: [u32; 3],
    pub surface: Surface,
}

/// The ground cars drive on, grass and gravel beside the road included.
#[derive(Debug, Clone, Default, PartialEq, Serialize, Deserialize)]
pub struct Road {
    pub points: Vec<Point>,
    pub triangles: Vec<Triangle>,
}

/// A wall in the order it is walked; `closed`: the last point leads to the first.
#[derive(Debug, Clone, Default, PartialEq, Serialize, Deserialize)]
pub struct Wall {
    pub points: Vec<Point>,
    pub closed: bool,
}

/// A line across the road, its two ends seen in the direction of driving: the start line, or the finish of an open
/// road. It reaches over the road and the pit lane beside it.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Gate {
    pub left: Point,
    pub right: Point,
}

/// The road cut across at `at` metres from the start line. `left` and `right` are the edges of what `is_road`, seen in
/// the direction of driving.
#[derive(Debug, Clone, Copy, PartialEq, Serialize, Deserialize)]
pub struct Cross {
    pub at: f32,
    pub left: Point,
    pub middle: Point,
    pub right: Point,
}

/// The way of the road, about every 10 metres.
///
/// A ring (`open == false`) begins at the start line with `at == 0`, goes on from the last to the first, and `length`
/// is the whole way round. An open road runs over its whole ground: what lies behind the start line has `at < 0`, and
/// `length` is the metre of the finish line, behind which the run-off follows with `at > length`.
#[derive(Debug, Clone, Default, PartialEq, Serialize, Deserialize)]
pub struct Course {
    pub open: bool,
    pub length: f32,
    pub across: Vec<Cross>,
}

/// Why no course can be made of a road. The text is a sentence for the author.
#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
pub struct Fault {
    pub text: String,
    /// Which sentence it is, for a program that says it in another language; empty when nobody asked for one.
    pub code: &'static str,
    /// Where on the track, if it is one place.
    pub at: Option<Point>,
}

impl Fault {
    pub(crate) fn new(text: impl Into<String>) -> Self {
        Self {
            text: text.into(),
            code: "",
            at: None,
        }
    }

    pub(crate) fn at(text: impl Into<String>, at: [f64; 3]) -> Self {
        Self {
            text: text.into(),
            code: "",
            at: Some(at.map(|v| v as f32)),
        }
    }
}

impl Fault {
    pub(crate) fn coded(mut self, code: &'static str) -> Self {
        self.code = code;
        self
    }
}

impl std::fmt::Display for Fault {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self.at {
            Some([x, y, z]) => write!(f, "{} (at x {x:.0}, y {y:.0}, z {z:.0})", self.text),
            None => f.write_str(&self.text),
        }
    }
}

impl std::error::Error for Fault {}
