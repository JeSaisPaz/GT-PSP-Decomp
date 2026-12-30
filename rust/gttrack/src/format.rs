//! The bytes of docs/gttrack-v1.md. `runtime/mod/gttrack.cpp` checks the same.
use std::collections::BTreeMap;
use std::fs::File;
use std::io::{self, Read, Seek, Write};
use std::path::Path;
use std::sync::Arc;
use std::sync::atomic::{AtomicBool, Ordering};

use sha2::{Digest, Sha256};

use crate::limits::*;
use crate::*;

const MAGIC: &[u8; 8] = b"gttrack\0";
const VERSION: u32 = 1;
const HEADER: usize = 56;
const ENTRY: usize = 56;
const SECTIONS: usize = 27;
const NONE: u32 = u32::MAX;
/// The header's flag of a track converted from a disc image: such a file is never packed or uploaded.
const FROM_DISC: u32 = 1;

/// The sections in the order they lie in the file. From [`Section::Flat`] on they are large and read in pieces, the
/// ones before whole.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Section {
    Facts,
    Names,
    Points,
    Triangles,
    Walls,
    WallPoints,
    Start,
    Pit,
    Course,
    Across,
    Lines,
    Fixed,
    Solved,
    Cameras,
    Models,
    Meshes,
    Placed,
    Pictures,
    Materials,
    Lamps,
    Times,
    Shown,
    Flat,
    Vertices,
    Indices,
    Blocks,
    Skies,
}

const SMALL: usize = Section::Flat as usize;

/// Name, bytes of a record, least and most records.
const SPECS: [(&[u8; 4], u64, u64, u64); SECTIONS] = [
    (b"FACT", 12, 1, 1),
    (b"NAME", 72, 1, MAX_NAMES),
    (b"PNTS", 12, 3, MAX_ROAD),
    (b"TRIS", 16, 1, MAX_ROAD),
    (b"WALL", 8, 1, MAX_WALLS),
    (b"WPTS", 12, 2, MAX_WALL_POINTS),
    (b"STRT", 148, 1, 1),
    (b"PITL", 12, 0, MAX_PIT_POINTS),
    (b"COUR", 8, 1, 1),
    (b"CRSS", 40, 3, MAX_ACROSS),
    (b"LINE", 8, 1, 2),
    (b"FIXD", 8, 0, 2 * MAX_FIXED_POINTS),
    (b"SOLV", 24, 2, 2 * MAX_LINE_POINTS),
    (b"CAMR", 40, 0, MAX_CAMERAS),
    (b"MODL", 60, 0, MAX_MODELS),
    (b"MESH", 12, 0, MAX_MESHES),
    (b"PLCD", 64, 0, MAX_PLACED),
    (b"PICT", 12, 0, MAX_PICTURES),
    (b"MATL", 52, 0, MAX_MATERIALS),
    (b"LAMP", 52, 0, MAX_LAMPS),
    (b"TIME", 20, 1, MAX_TIMES),
    (b"SHOW", 8, 1, 1 + MAX_MENU_PICTURES),
    (
        b"FLAT",
        4,
        1,
        (1 + MAX_MENU_PICTURES) * (MAX_IMAGE_SIDE as u64 * MAX_IMAGE_SIDE as u64),
    ),
    (b"VERT", 36, 0, 3 * MAX_TRIANGLES),
    (b"INDX", 4, 0, 3 * MAX_TRIANGLES),
    (b"BLCK", 16, 0, MAX_CARD_BYTES / 16),
    (
        b"SKYB",
        4,
        1,
        MAX_TIMES * 2 * (MAX_SKY_HEIGHT as u64 * MAX_SKY_HEIGHT as u64),
    ),
];

/// Records of each section.
type Counts = [u64; SECTIONS];

fn refuse<T>(why: impl Into<String>) -> Result<T, Fault> {
    Err(Fault::Refused(why.into()))
}

/// `Ok` when it holds, else the reason.
fn rule(holds: bool, why: impl FnOnce() -> String) -> Result<(), Fault> {
    if holds { Ok(()) } else { refuse(why()) }
}

/// Where each section lies, and the size of the file; refused when a count or the size is over its limit.
fn layout(counts: &Counts) -> Result<([u64; SECTIONS], u64), Fault> {
    let mut offsets = [0; SECTIONS];
    let mut end = (HEADER + SECTIONS * ENTRY) as u64;
    for (i, &(name, stride, least, most)) in SPECS.iter().enumerate() {
        rule((least..=most).contains(&counts[i]), || {
            let name = String::from_utf8_lossy(name);
            format!(
                "section {name} has {} entries; {least} to {most} are allowed",
                counts[i]
            )
        })?;
        offsets[i] = end.next_multiple_of(16);
        end = offsets[i] + counts[i] * stride; // cannot overflow: the count was bounded just now
    }
    rule(end <= MAX_FILE_BYTES, || {
        format!(
            "the file would have {} MiB; at most {} are allowed",
            end >> 20,
            MAX_FILE_BYTES >> 20
        )
    })?;
    Ok((offsets, end))
}

/// Bytes of a BC7 or BC5 picture with all its smaller sizes.
pub fn block_bytes(width: u32, height: u32) -> u64 {
    sizes(width, height)
        .map(|(w, h)| u64::from(w.div_ceil(4)) * u64::from(h.div_ceil(4)) * 16)
        .sum()
}

/// Pixels of a sky with all the smaller sizes the renderer makes of it: what it takes on the graphics card.
fn sky_on_card(width: u32, height: u32) -> u64 {
    sizes(width, height)
        .map(|(w, h)| u64::from(w) * u64::from(h))
        .sum()
}

/// Every size of a picture, down to 1x1.
fn sizes(width: u32, height: u32) -> impl Iterator<Item = (u32, u32)> {
    (0..32 - width.max(height).leading_zeros())
        .map(move |n| ((width >> n).max(1), (height >> n).max(1)))
}

fn picture_sides(width: u32, height: u32) -> Result<(), Fault> {
    let sides = 1..=MAX_PICTURE_SIDE;
    rule(sides.contains(&width) && sides.contains(&height), || {
        format!(
            "a picture is {width} x {height}; 1 to {MAX_PICTURE_SIDE} pixels are allowed for each side"
        )
    })
}

fn sky_sides(width: u32, height: u32) -> Result<(), Fault> {
    rule(
        (1..=MAX_SKY_HEIGHT).contains(&height) && u64::from(width) == 2 * u64::from(height),
        || {
            format!(
                "a sky is {width} x {height}; it is twice as wide as high, at most 4096 x {MAX_SKY_HEIGHT}"
            )
        },
    )
}

fn image_sides(width: u32, height: u32) -> Result<(), Fault> {
    let sides = 1..=MAX_IMAGE_SIDE;
    rule(sides.contains(&width) && sides.contains(&height), || {
        format!(
            "the map or a menu picture is {width} x {height}; 1 to {MAX_IMAGE_SIDE} pixels are allowed for each side"
        )
    })
}

// The rules of single records.

#[derive(Clone, Copy)]
struct Record<'a>(&'a [u8]);

impl Record<'_> {
    fn u32(self, at: usize) -> u32 {
        u32::from_le_bytes(self.0[at..at + 4].try_into().unwrap())
    }
    fn f32(self, at: usize) -> f32 {
        f32::from_bits(self.u32(at))
    }
    fn f32s<const N: usize>(self, at: usize) -> [f32; N] {
        std::array::from_fn(|i| self.f32(at + 4 * i))
    }
    fn zero(self, from: usize, to: usize) -> bool {
        self.0[from..to].iter().all(|&b| b == 0)
    }
    /// A place in the track.
    fn point(self, at: usize) -> Result<Point, Fault> {
        let point = self.f32s(at);
        rule(within(&point, -MAX_REACH, MAX_REACH), || {
            format!("a point is no number or more than {MAX_REACH} m away")
        })?;
        Ok(point)
    }
    fn direction(self, at: usize) -> Result<[f32; 3], Fault> {
        let v: [f32; 3] = self.f32s(at);
        rule(
            (0.9801..=1.0201).contains(&(v[0] * v[0] + v[1] * v[1] + v[2] * v[2])),
            || "a direction is not of length 1".into(),
        )?;
        Ok(v)
    }
    fn pose(self, at: usize) -> Result<(), Fault> {
        self.point(at)?;
        self.direction(at + 12).map(drop)
    }
    fn gate(self, at: usize) -> Result<(), Fault> {
        rule(self.point(at)? != self.point(at + 12)?, || {
            "a start or finish line has no width".into()
        })
    }
}

fn within(values: &[f32], least: f32, most: f32) -> bool {
    values.iter().all(|v| (least..=most).contains(v))
}

fn name_text(field: &[u8]) -> Option<&str> {
    let end = field.iter().position(|&b| b == 0).filter(|&n| n > 0)?;
    let name = std::str::from_utf8(&field[..end]).ok()?;
    (field[end..].iter().all(|&b| b == 0) && !name.chars().any(char::is_control)).then_some(name)
}

fn records(
    small: &[Vec<u8>],
    section: Section,
) -> impl ExactSizeIterator<Item = Record<'_>> + Clone {
    small[section as usize]
        .chunks_exact(SPECS[section as usize].1 as usize)
        .map(Record)
}

/// What the small sections say of the whole.
struct Said {
    card_bytes: u64,
    lamps_at_once: usize,
}

/// Every rule of the sections that are read whole. `small` holds their bytes, `counts` the records of all sections,
/// already within their limits.
fn check_small(small: &[Vec<u8>], counts: &Counts) -> Result<Said, Fault> {
    let count = |section: Section| counts[section as usize];
    let all = |section| records(small, section);
    let one = |section| records(small, section).next().unwrap();

    let facts = one(Section::Facts);
    rule(
        facts.0[..2].iter().all(u8::is_ascii_uppercase) && facts.zero(2, 4) || facts.zero(0, 4),
        || "the country is two capital letters or nothing".into(),
    )?;
    rule(matches!(facts.u32(4), 0 | 2 | 3), || {
        "the ground is tarmac, dirt or snow".into()
    })?;
    let reverse = facts.u32(8);
    rule(reverse <= 1, || {
        "it has something this program does not know".into()
    })?;

    let (mut last, mut english) = (None, 0);
    for name in all(Section::Names) {
        let (owner, language) = (u64::from(name.u32(0)), &name.0[4..8]);
        rule(owner <= count(Section::Times), || {
            "a name belongs to nothing".into()
        })?;
        rule(
            language[..2].iter().all(u8::is_ascii_lowercase) && name.zero(6, 8),
            || "a language is two small letters".into(),
        )?;
        rule(last < Some((owner, language)), || {
            "the names are not in their order".into()
        })?;
        last = Some((owner, language));
        english += u64::from(language[..2] == *b"en");
        rule(name_text(&name.0[8..]).is_some(), || {
            "a name is not usable".into()
        })?;
    }
    rule(english == 1 + count(Section::Times), || {
        "the track and each time of day need a name in English".into()
    })?;

    for point in all(Section::Points) {
        point.point(0)?;
    }
    for triangle in all(Section::Triangles) {
        rule(
            (0..3).all(|i| u64::from(triangle.u32(4 * i)) < count(Section::Points)),
            || "a triangle of the road has a corner that is not there".into(),
        )?;
        rule(matches!(triangle.u32(12), 0..=3 | 5), || {
            "a triangle of the road has an unknown surface".into()
        })?;
    }
    let mut wall_points = 0;
    for wall in all(Section::Walls) {
        let (closed, points) = (wall.u32(0), wall.u32(4));
        rule(closed <= 1 && points >= 2 + closed, || {
            "a wall needs two points, a closed one three".into()
        })?;
        wall_points += u64::from(points);
    }
    rule(wall_points == count(Section::WallPoints), || {
        "the walls and their points do not match".into()
    })?;
    for point in all(Section::WallPoints) {
        point.point(0)?;
    }

    let course = one(Section::Course);
    let (open, length) = (course.u32(0), course.f32(4));
    rule(open <= 1, || {
        "it has something this program does not know".into()
    })?;
    rule((MIN_LENGTH..=MAX_LENGTH).contains(&length), || {
        format!("the course is {length} m long; {MIN_LENGTH} to {MAX_LENGTH} are allowed")
    })?;

    let start = one(Section::Start);
    start.gate(0)?;
    rule(start.u32(24) == open, || {
        "a track from A to B has a finish line, a circuit none".into()
    })?;
    if open == 1 {
        start.gate(28)?;
    } else {
        rule(start.zero(28, 52), || "a circuit has no finish line".into())?;
    }
    for place in 0..4 {
        start.pose(52 + 24 * place)?;
    }
    rule(count(Section::Pit) != 1, || {
        "a pit lane needs two points".into()
    })?;
    for point in all(Section::Pit) {
        point.point(0)?;
    }

    // The first and last place along the course: everything else that is a metre of it lies between.
    let (mut first, mut last) = (None, None);
    for cross in all(Section::Across) {
        let at = cross.f32(0);
        cross.point(4)?;
        cross.point(16)?;
        cross.point(28)?;
        rule(
            (-MAX_LENGTH..=2.0 * MAX_LENGTH).contains(&at) && last.is_none_or(|last| at > last),
            || "the places along the course do not rise".into(),
        )?;
        (first, last) = (first.or(Some(at)), Some(at));
    }
    let (first, last) = (
        first.expect("three at least"),
        last.expect("three at least"),
    );
    if open == 0 {
        rule(first == 0.0 && last < length, || {
            "a circuit starts at 0 and ends before its length".into()
        })?;
    } else {
        rule(first <= 0.0 && last >= length, || {
            "a course from A to B reaches from its start to its finish".into()
        })?;
    }
    let course_metres = first..=if open == 0 { length } else { last };

    let lines = all(Section::Lines);
    rule(lines.len() as u64 <= 1 + u64::from(reverse), || {
        "there is a racing line backwards, but the track is not driven backwards".into()
    })?;
    let (mut fixed, mut solved) = (all(Section::Fixed), all(Section::Solved));
    for line in lines {
        let (held, points) = (u64::from(line.u32(0)), u64::from(line.u32(4)));
        rule(held <= MAX_FIXED_POINTS.min(fixed.len() as u64), || {
            "a racing line has too many fixed points".into()
        })?;
        rule(
            (2..=MAX_LINE_POINTS.min(solved.len() as u64)).contains(&points),
            || "a racing line has too few or too many points".into(),
        )?;
        let rising = |last: &mut Option<f32>, at: f32| {
            let holds = course_metres.contains(&at) && last.is_none_or(|last| at > last);
            *last = Some(at);
            rule(holds, || {
                "a racing line does not go forward along the course".into()
            })
        };
        let mut last = None;
        for point in fixed.by_ref().take(held as usize) {
            rising(&mut last, point.f32(0))?;
            rule((0.0..=1.0).contains(&point.f32(4)), || {
                "a fixed point of the racing line is off the road".into()
            })?;
        }
        let mut last = None;
        for point in solved.by_ref().take(points as usize) {
            rising(&mut last, point.f32(0))?;
            point.point(4)?;
            let (radius, speed) = (point.f32(16), point.f32(20));
            rule(
                !radius.is_nan() && radius != f32::NEG_INFINITY && (0.0..=200.0).contains(&speed),
                || "a point of the racing line has a radius or speed that cannot be".into(),
            )?;
        }
    }
    rule(fixed.len() == 0 && solved.len() == 0, || {
        "there are points that belong to no racing line".into()
    })?;

    for camera in all(Section::Cameras) {
        camera.point(0)?;
        match camera.u32(12) {
            0 => drop(camera.point(16)?),
            1 => rule(camera.zero(16, 28), || {
                "a camera along the track has no target".into()
            })?,
            _ => return refuse("it has something this program does not know"),
        }
        let (fov, from, to) = (camera.f32(28), camera.f32(32), camera.f32(36));
        rule((1.0..=150.0).contains(&fov), || {
            "a camera's field of view goes from 1 to 150 degrees".into()
        })?;
        let inside = course_metres.contains(&from) && course_metres.contains(&to);
        rule(inside && from != to && (open == 0 || from < to), || {
            "a camera's stretch of road is not on the course".into()
        })?;
    }

    let mut meshes = 0;
    for model in all(Section::Models) {
        let levels = model.u32(0) as usize;
        rule((1..=MAX_LEVELS).contains(&levels), || {
            format!("a model has {levels} versions; 1 to 4 are allowed")
        })?;
        let mut last = 0.0;
        for level in 0..MAX_LEVELS {
            let (of_level, far) = (
                u64::from(model.u32(4 + 4 * level)),
                model.f32(20 + 4 * level),
            );
            if level < levels {
                rule(
                    of_level > 0 && of_level <= count(Section::Meshes) - meshes,
                    || "a version of a model has a wrong number of meshes".into(),
                )?;
                rule(far > last && far <= 1e9, || {
                    "the distances of a model's versions do not rise".into()
                })?;
                (meshes, last) = (meshes + of_level, far);
            } else {
                rule(
                    of_level == 0 && model.zero(20 + 4 * level, 24 + 4 * level),
                    || "a model has something in a version it does not have".into(),
                )?;
            }
        }
        let (low, high) = (model.point(36)?, model.point(48)?);
        rule((0..3).all(|i| low[i] <= high[i]), || {
            "the box of a model is inside out".into()
        })?;
    }
    rule(meshes == count(Section::Meshes), || {
        "there are meshes that belong to no model".into()
    })?;

    let (mut vertices, mut indices) = (0, 0);
    for mesh in all(Section::Meshes) {
        let [material, of_mesh, corners] = [0, 4, 8].map(|at| u64::from(mesh.u32(at)));
        rule(material < count(Section::Materials), || {
            "a mesh has a material that is not there".into()
        })?;
        rule(
            of_mesh > 0 && of_mesh <= count(Section::Vertices) - vertices,
            || "a mesh has a wrong number of vertices".into(),
        )?;
        rule(
            corners > 0 && corners % 3 == 0 && corners <= count(Section::Indices) - indices,
            || "a mesh has a wrong number of corners".into(),
        )?;
        (vertices, indices) = (vertices + of_mesh, indices + corners);
    }
    rule(
        vertices == count(Section::Vertices) && indices == count(Section::Indices),
        || "there are vertices or triangles that belong to no mesh".into(),
    )?;

    for placed in all(Section::Placed) {
        rule(u64::from(placed.u32(0)) < count(Section::Models), || {
            "a model that is not there is placed".into()
        })?;
        let matrix: [f32; 12] = placed.f32s(4);
        let usable = matrix.iter().enumerate().all(|(i, v)| {
            let most = if i % 4 == 3 { MAX_REACH } else { 1000.0 };
            (-most..=most).contains(v)
        });
        rule(usable && determinant(&matrix) > 1e-9, || {
            "a placed model has a matrix that cannot be, or that mirrors or flattens it".into()
        })?;
        rule(within(&placed.f32s::<3>(52), 0.0, 4.0), || {
            "the tint of a placed model goes from 0 to 4".into()
        })?;
    }

    let mut formats = Vec::with_capacity(count(Section::Pictures) as usize);
    let mut blocks = 0;
    for picture in all(Section::Pictures) {
        let (format, width, height) = (picture.u32(0), picture.u32(4), picture.u32(8));
        rule(format <= 1, || {
            "a picture is of a format this program does not know".into()
        })?;
        picture_sides(width, height)?;
        formats.push(format);
        blocks += block_bytes(width, height) / 16;
    }
    rule(blocks == count(Section::Blocks), || {
        "the pictures and their data do not match".into()
    })?;

    for material in all(Section::Materials) {
        rule(
            within(&material.f32s::<3>(0), 0.0, 4.0)
                && (0.0..=2.0).contains(&material.f32(12))
                && (0.0..=1.0).contains(&material.f32(16))
                && (0.0..=4.0).contains(&material.f32(20))
                && (0.0..=100.0).contains(&material.f32(24))
                && (0.0..=1.0).contains(&material.f32(28))
                && material.u32(32) <= 15,
            || "a material has numbers that cannot be".into(),
        )?;
        for (at, wanted) in [(36, 0), (40, 1), (44, 1), (48, 0)] {
            let picture = material.u32(at);
            rule(
                picture == NONE || formats.get(picture as usize) == Some(&wanted),
                || "a material has a picture that is not there or not of the right format".into(),
            )?;
        }
    }

    let mut lamps = Vec::with_capacity(count(Section::Lamps) as usize);
    for lamp in all(Section::Lamps) {
        let (at, direction) = (lamp.point(0)?, lamp.direction(12)?);
        let (strength, inner, outer, reach) =
            (lamp.f32(36), lamp.f32(40), lamp.f32(44), lamp.f32(48));
        rule(
            within(&lamp.f32s::<3>(24), 0.0, 1.0)
                && strength > 0.0
                && strength <= 1e6
                && -1.0 <= outer
                && outer < inner
                && inner <= 1.0
                && reach > 0.0
                && reach <= 500.0,
            || "a lamp has numbers that cannot be".into(),
        )?;
        lamps.push((at, direction, outer, reach));
    }

    let (mut pixels, mut largest) = (0, 0);
    for time in all(Section::Times) {
        let (width, height) = (time.u32(0), time.u32(4));
        sky_sides(width, height)?;
        let (turn, exposure) = (time.f32(8), time.f32(12));
        rule((0.0..std::f32::consts::TAU).contains(&turn), || {
            "the turn of a sky goes from 0 to 2 pi".into()
        })?;
        rule(exposure > 0.0 && exposure <= 1000.0, || {
            "the exposure goes from above 0 to 1000".into()
        })?;
        rule(time.u32(16) <= 1, || {
            "it has something this program does not know".into()
        })?;
        pixels += u64::from(width) * u64::from(height);
        largest = largest.max(sky_on_card(width, height));
    }
    rule(pixels == count(Section::Skies), || {
        "the skies and their data do not match".into()
    })?;

    let mut shown = 0;
    for image in all(Section::Shown) {
        image_sides(image.u32(0), image.u32(4))?;
        shown += u64::from(image.u32(0)) * u64::from(image.u32(4));
    }
    rule(shown == count(Section::Flat), || {
        "the map and menu pictures and their data do not match".into()
    })?;

    let card_bytes = count(Section::Blocks) * 16 + largest * 4;
    rule(card_bytes <= MAX_CARD_BYTES, || {
        format!(
            "the pictures take {} MiB on the graphics card; at most {} are allowed",
            card_bytes.div_ceil(1 << 20),
            MAX_CARD_BYTES >> 20
        )
    })?;

    let mut lamps_at_once = 0;
    for point in all(Section::Points) {
        let at: [f32; 3] = point.f32s(0);
        let here = lamps.iter().filter(|lamp| reaches(lamp, at)).count();
        rule(here <= MAX_LAMPS_AT_ONCE, || {
            format!(
                "{here} lamps reach the road at {at:?}; at most {MAX_LAMPS_AT_ONCE} are allowed"
            )
        })?;
        lamps_at_once = lamps_at_once.max(here);
    }
    Ok(Said {
        card_bytes,
        lamps_at_once,
    })
}

/// Of the 3x3 part of a matrix in rows. In f64, the same in C++.
fn determinant(m: &[f32; 12]) -> f64 {
    let at = |row: usize, column: usize| f64::from(m[4 * row + column]);
    let minor = |a: usize, b: usize| at(1, a) * at(2, b) - at(1, b) * at(2, a);
    at(0, 0) * minor(1, 2) - at(0, 1) * minor(0, 2) + at(0, 2) * minor(0, 1)
}

/// Whether a lamp (place, direction, cosine of its outer angle, reach) lights a point. In f64, the same in C++.
fn reaches(&(at, direction, outer, reach): &(Point, [f32; 3], f32, f32), point: Point) -> bool {
    let way: [f64; 3] = std::array::from_fn(|i| f64::from(point[i]) - f64::from(at[i]));
    let square = way[0] * way[0] + way[1] * way[1] + way[2] * way[2];
    let along: f64 = (0..3).map(|i| way[i] * f64::from(direction[i])).sum();
    square <= f64::from(reach) * f64::from(reach) && along >= f64::from(outer) * square.sqrt()
}

// The rules of the large sections, fed piece by piece.

/// The vertices of all meshes in their order: each is checked, and the box of its model grows by it.
struct Vertices {
    /// Vertices and model of each mesh.
    meshes: std::vec::IntoIter<(u32, u32)>,
    left: u32,
    model: usize,
    boxes: Vec<[[f32; 3]; 2]>,
}

impl Vertices {
    fn new(meshes: Vec<(u32, u32)>, models: usize) -> Self {
        let boxes = vec![[[f32::INFINITY; 3], [f32::NEG_INFINITY; 3]]; models];
        Vertices {
            meshes: meshes.into_iter(),
            left: 0,
            model: 0,
            boxes,
        }
    }

    /// `bytes` are whole vertices, no more than the meshes have.
    fn take(&mut self, bytes: &[u8]) -> Result<(), Fault> {
        for vertex in bytes
            .as_chunks::<{ Vertex::SIZE }>()
            .0
            .iter()
            .map(|v| Record(v))
        {
            while self.left == 0 {
                let (vertices, model) = self.meshes.next().expect("counted before");
                (self.left, self.model) = (vertices, model as usize);
            }
            self.left -= 1;
            let position: [f32; 3] = vertex.f32s(0);
            rule(within(&position, -MAX_REACH, MAX_REACH), || {
                "a vertex is no number or too far away".into()
            })?;
            let normal: [i64; 4] = std::array::from_fn(|i| {
                i64::from(i16::from_le_bytes([
                    vertex.0[12 + 2 * i],
                    vertex.0[13 + 2 * i],
                ]))
            });
            let square: i64 = normal[..3].iter().map(|v| v * v).sum();
            // Between 0.98 and 1.02 of the square of 32767.
            let full = 32767 * 32767;
            rule(
                normal[3] == 0 && square * 50 >= full * 49 && square * 50 <= full * 51,
                || "a vertex has a normal that is not of length 1".into(),
            )?;
            let tangent: [i64; 4] = std::array::from_fn(|i| i64::from(vertex.0[20 + i] as i8));
            let square: i64 = tangent[..3].iter().map(|v| v * v).sum();
            // Between 0.96 and 1.04 of the square of 127: a byte is coarse.
            let full = 127 * 127;
            rule(
                tangent[3].abs() == 127 && square * 25 >= full * 24 && square * 25 <= full * 26,
                || "a vertex has a tangent that is not of length 1".into(),
            )?;
            rule(within(&vertex.f32s::<2>(24), -10_000.0, 10_000.0), || {
                "a vertex has u or v too large".into()
            })?;
            let around = &mut self.boxes[self.model];
            for i in 0..3 {
                // + 0.0: there is one zero in a box.
                around[0][i] = around[0][i].min(position[i]) + 0.0;
                around[1][i] = around[1][i].max(position[i]) + 0.0;
            }
        }
        Ok(())
    }
}

/// The indices of all meshes in their order: each names a vertex of its mesh.
struct Indices {
    /// Vertices and indices of each mesh.
    meshes: std::vec::IntoIter<(u32, u32)>,
    left: u32,
    vertices: u32,
}

impl Indices {
    fn new(meshes: Vec<(u32, u32)>) -> Self {
        Indices {
            meshes: meshes.into_iter(),
            left: 0,
            vertices: 0,
        }
    }

    fn take(&mut self, bytes: &[u8]) -> Result<(), Fault> {
        for index in bytes.as_chunks::<4>().0.iter().map(|i| Record(i)) {
            while self.left == 0 {
                (self.vertices, self.left) = self.meshes.next().expect("counted before");
            }
            self.left -= 1;
            rule(index.u32(0) < self.vertices, || {
                "a triangle has a vertex that is not there".into()
            })?;
        }
        Ok(())
    }
}

// Files.

fn read_at(file: &File, mut buffer: &mut [u8], mut offset: u64) -> io::Result<()> {
    while !buffer.is_empty() {
        #[cfg(unix)]
        let read = std::os::unix::fs::FileExt::read_at(file, buffer, offset);
        #[cfg(windows)]
        let read = std::os::windows::fs::FileExt::seek_read(file, buffer, offset);
        // A converter in the box has no files and reads none; it only makes sections.
        #[cfg(not(any(unix, windows)))]
        let read: io::Result<usize> = {
            let _ = (file, offset);
            Err(io::ErrorKind::Unsupported.into())
        };
        match read {
            Ok(0) => return Err(io::ErrorKind::UnexpectedEof.into()),
            Ok(n) => {
                buffer = &mut buffer[n..];
                offset += n as u64;
            }
            Err(error) if error.kind() == io::ErrorKind::Interrupted => {}
            Err(error) => return Err(error),
        }
    }
    Ok(())
}

/// Where the bytes of a track are read: a file, or something that comes once from its start.
trait Bytes {
    fn read_at(&mut self, buffer: &mut [u8], offset: u64) -> io::Result<()>;
}

impl Bytes for &File {
    fn read_at(&mut self, buffer: &mut [u8], offset: u64) -> io::Result<()> {
        read_at(self, buffer, offset)
    }
}

/// Everything that asks it asks in the order of the file.
struct Once<'a> {
    from: &'a mut dyn Read,
    at: u64,
}

impl Bytes for Once<'_> {
    fn read_at(&mut self, buffer: &mut [u8], offset: u64) -> io::Result<()> {
        assert_eq!(self.at, offset, "a track is read from its start to its end");
        self.from.read_exact(buffer)?;
        self.at += buffer.len() as u64;
        Ok(())
    }
}

/// Gives a range of a file to `take`, in pieces of whole records of `stride` bytes.
fn pieces(
    from: &mut dyn Bytes,
    mut offset: u64,
    mut length: u64,
    stride: u64,
    buffer: &mut Vec<u8>,
    mut take: impl FnMut(&[u8]) -> Result<(), Fault>,
) -> Result<(), Fault> {
    let most = MAX_RANGE as u64 / stride * stride;
    while length > 0 {
        let now = length.min(most);
        buffer.resize(now as usize, 0);
        from.read_at(buffer, offset)?;
        take(buffer)?;
        (offset, length) = (offset + now, length - now);
    }
    Ok(())
}

// Writing.

/// The sources one after the other. The last file stays open: a track's meshes often lie in one.
#[derive(Default)]
struct Sources {
    open: Option<(Arc<Path>, File)>,
    buffer: Vec<u8>,
}

impl Sources {
    fn read(
        &mut self,
        source: &Source,
        stride: u64,
        take: impl FnMut(&[u8]) -> Result<(), Fault>,
    ) -> Result<(), Fault> {
        if self
            .open
            .as_ref()
            .is_none_or(|(path, _)| *path != source.file)
        {
            self.open = Some((source.file.clone(), File::open(&source.file)?));
        }
        let (_, file) = self.open.as_ref().expect("opened");
        pieces(
            &mut &*file,
            source.offset,
            source.len,
            stride,
            &mut self.buffer,
            take,
        )
    }
}

fn u32s(out: &mut Vec<u8>, values: impl IntoIterator<Item = u32>) {
    out.extend(values.into_iter().flat_map(u32::to_le_bytes));
}

fn f32s(out: &mut Vec<u8>, values: &[f32]) {
    out.extend(values.iter().flat_map(|v| v.to_le_bytes()));
}

fn gate(out: &mut Vec<u8>, gate: &Gate) {
    f32s(out, &gate.left);
    f32s(out, &gate.right);
}

/// The sources of each large section, in their order.
type Large<'a> = [Vec<&'a Source>; SECTIONS - SMALL];

/// The small sections of a track, the boxes of the models still empty, and the sources of the large ones.
fn encode(track: &Track) -> Result<(Vec<Vec<u8>>, Large<'_>, Counts), Fault> {
    let mut small = vec![Vec::new(); SMALL];
    let mut large: Large<'_> = Default::default();
    let out = &mut small;
    let at = |section: Section| section as usize;

    let facts = &track.facts;
    let country = facts.country.as_bytes();
    rule(country.is_empty() || country.len() == 2, || {
        "the country is two capital letters or nothing".into()
    })?;
    out[at(Section::Facts)].extend_from_slice(country);
    out[at(Section::Facts)].resize(4, 0);
    u32s(
        &mut out[at(Section::Facts)],
        [facts.ground as u32, u32::from(facts.reverse)],
    );

    let names: Vec<&Names> = std::iter::once(&facts.names)
        .chain(track.times.iter().map(|t| &t.names))
        .collect();
    for (owner, names) in names.iter().enumerate() {
        for (language, name) in names.iter() {
            rule(language.len() == 2, || {
                format!("\"{language}\" is no language code")
            })?;
            rule(name.len() <= MAX_NAME_BYTES && !name.contains('\0'), || {
                format!(
                    "the name \"{name}\" is longer than {MAX_NAME_BYTES} bytes or has a letter that is none"
                )
            })?;
            let records = &mut out[at(Section::Names)];
            u32s(records, [owner as u32]);
            records.extend_from_slice(language.as_bytes());
            records.extend([0; 2]);
            let end = records.len() + 64;
            records.extend_from_slice(name.as_bytes());
            records.resize(end, 0);
        }
    }

    track
        .road
        .points
        .iter()
        .for_each(|p| f32s(&mut out[at(Section::Points)], p));
    for triangle in &track.road.triangles {
        u32s(&mut out[at(Section::Triangles)], triangle.corners);
        u32s(&mut out[at(Section::Triangles)], [triangle.surface as u32]);
    }
    for wall in &track.walls {
        let points = u32::try_from(wall.points.len()).unwrap_or(u32::MAX);
        u32s(
            &mut out[at(Section::Walls)],
            [u32::from(wall.closed), points],
        );
        wall.points
            .iter()
            .for_each(|p| f32s(&mut out[at(Section::WallPoints)], p));
    }

    let start = &mut out[at(Section::Start)];
    gate(start, &track.start.line);
    u32s(start, [u32::from(track.start.finish.is_some())]);
    match &track.start.finish {
        Some(finish) => gate(start, finish),
        None => start.resize(52, 0),
    }
    for place in &track.start.grid {
        f32s(start, &place.at);
        f32s(start, &place.ahead);
    }
    track
        .start
        .pit
        .iter()
        .for_each(|p| f32s(&mut out[at(Section::Pit)], p));

    u32s(
        &mut out[at(Section::Course)],
        [u32::from(track.course.open)],
    );
    f32s(&mut out[at(Section::Course)], &[track.course.length]);
    for cross in &track.course.across {
        let records = &mut out[at(Section::Across)];
        f32s(records, &[cross.at]);
        f32s(records, &cross.left);
        f32s(records, &cross.middle);
        f32s(records, &cross.right);
    }

    for line in &track.lines {
        let length = |n: usize| u32::try_from(n).unwrap_or(u32::MAX);
        u32s(
            &mut out[at(Section::Lines)],
            [length(line.fixed.len()), length(line.solved.len())],
        );
        line.fixed
            .iter()
            .for_each(|p| f32s(&mut out[at(Section::Fixed)], &[p.at, p.side]));
        for point in &line.solved {
            let records = &mut out[at(Section::Solved)];
            f32s(records, &[point.at]);
            f32s(records, &point.place);
            f32s(records, &[point.radius, point.speed]);
        }
    }

    for camera in &track.cameras {
        let records = &mut out[at(Section::Cameras)];
        f32s(records, &camera.at);
        u32s(records, [u32::from(camera.target.is_none())]);
        f32s(records, &camera.target.unwrap_or_default());
        f32s(records, &[camera.fov, camera.from, camera.to]);
    }

    let (mut vertex_count, mut index_count) = (0u64, 0u64);
    for model in &track.models {
        let levels = &model.levels;
        // Too many versions or meshes cannot be put in a record; the rest is left to `check_small`.
        rule((1..=MAX_LEVELS).contains(&levels.len()), || {
            format!(
                "a model has {} versions; 1 to {MAX_LEVELS} are allowed",
                levels.len()
            )
        })?;
        let records = &mut out[at(Section::Models)];
        u32s(records, [levels.len() as u32]);
        u32s(
            records,
            (0..MAX_LEVELS).map(|l| levels.get(l).map_or(0, |l| l.meshes.len() as u32)),
        );
        (0..MAX_LEVELS).for_each(|l| f32s(records, &[levels.get(l).map_or(0.0, |l| l.far)]));
        records.resize(records.len() + 24, 0);
        for mesh in levels.iter().flat_map(|l| &l.meshes) {
            let (vertices, indices) = (mesh.vertices.len, mesh.indices.len);
            rule(vertices % Vertex::SIZE as u64 == 0, || {
                "the vertices of a mesh do not end with a whole one".into()
            })?;
            rule(indices % 12 == 0, || {
                "the indices of a mesh do not end with a whole triangle".into()
            })?;
            let (vertices, indices) = (vertices / Vertex::SIZE as u64, indices / 4);
            rule(
                vertices <= 3 * MAX_TRIANGLES && indices <= 3 * MAX_TRIANGLES,
                || format!("a mesh is too large: at most {MAX_TRIANGLES} triangles are allowed"),
            )?;
            u32s(
                &mut out[at(Section::Meshes)],
                [mesh.material, vertices as u32, indices as u32],
            );
            (vertex_count, index_count) = (vertex_count + vertices, index_count + indices);
            large[at(Section::Vertices) - SMALL].push(&mesh.vertices);
            large[at(Section::Indices) - SMALL].push(&mesh.indices);
        }
    }

    for placed in &track.placed {
        let records = &mut out[at(Section::Placed)];
        u32s(records, [placed.model]);
        placed.matrix.iter().for_each(|row| f32s(records, row));
        f32s(records, &placed.tint);
    }

    let mut block_count = 0;
    for picture in &track.pictures {
        picture_sides(picture.width, picture.height)?;
        let bytes = block_bytes(picture.width, picture.height);
        rule(picture.data.len == bytes, || {
            "a picture does not have all its smaller sizes".into()
        })?;
        u32s(
            &mut out[at(Section::Pictures)],
            [picture.format as u32, picture.width, picture.height],
        );
        block_count += bytes / 16;
        large[at(Section::Blocks) - SMALL].push(&picture.data);
    }

    for material in &track.materials {
        let records = &mut out[at(Section::Materials)];
        f32s(records, &material.tint);
        f32s(
            records,
            &[
                material.roughness,
                material.metal,
                material.bump,
                material.glow,
                material.specular,
            ],
        );
        let flags = [
            material.cut_out,
            material.two_sided,
            material.leaf,
            material.glow_by_colour,
        ];
        u32s(
            records,
            [flags
                .iter()
                .rev()
                .fold(0, |all, &flag| all << 1 | u32::from(flag))],
        );
        let pictures = [
            material.colour_picture,
            material.normal_picture,
            material.surface_picture,
            material.glow_picture,
        ];
        u32s(records, pictures.map(|p| p.unwrap_or(NONE)));
    }

    for lamp in &track.lamps {
        let records = &mut out[at(Section::Lamps)];
        f32s(records, &lamp.at);
        f32s(records, &lamp.direction);
        f32s(records, &lamp.colour);
        f32s(
            records,
            &[lamp.strength, lamp.cone[0], lamp.cone[1], lamp.reach],
        );
    }

    let mut sky_count = 0;
    for time in &track.times {
        let sky = &time.sky;
        sky_sides(sky.width, sky.height)?;
        let pixels = u64::from(sky.width) * u64::from(sky.height);
        rule(sky.data.len == pixels * 4, || {
            "a sky does not have its pixels".into()
        })?;
        let records = &mut out[at(Section::Times)];
        u32s(records, [sky.width, sky.height]);
        f32s(records, &[time.turn, time.exposure]);
        u32s(records, [u32::from(time.lamps_on)]);
        sky_count += pixels;
        large[at(Section::Skies) - SMALL].push(&sky.data);
    }

    let mut flat_count = 0;
    for image in std::iter::once(&track.map).chain(&track.menu) {
        image_sides(image.width, image.height)?;
        let pixels = u64::from(image.width) * u64::from(image.height);
        rule(image.data.len == pixels * 4, || {
            "the map or a menu picture does not have its pixels".into()
        })?;
        u32s(&mut out[at(Section::Shown)], [image.width, image.height]);
        flat_count += pixels;
        large[at(Section::Flat) - SMALL].push(&image.data);
    }

    let mut counts = [0; SECTIONS];
    for (i, bytes) in small.iter().enumerate() {
        counts[i] = bytes.len() as u64 / SPECS[i].1;
    }
    counts[at(Section::Flat)] = flat_count;
    counts[at(Section::Vertices)] = vertex_count;
    counts[at(Section::Indices)] = index_count;
    counts[at(Section::Blocks)] = block_count;
    counts[at(Section::Skies)] = sky_count;
    Ok((small, large, counts))
}

/// Writes the track as a file, reading its sources twice: once to check them and take their hashes, once to copy
/// them. The same track gives the same bytes.
pub fn write(track: &Track, out: &mut dyn Write) -> Result<Summary, Fault> {
    let (mut small, large, counts) = encode(track)?;
    // Every limit of counts and sizes, before a source is read.
    let (offsets, size) = layout(&counts)?;
    let said = check_small(&small, &counts)?;

    let (mut vertices, mut indices) = checkers(track, &small);
    let mut sources = Sources::default();
    let mut hashes = [[0u8; 32]; SECTIONS];
    for (i, list) in large.iter().enumerate() {
        let section = SMALL + i;
        let mut hash = Sha256::new();
        for source in list {
            sources.read(source, SPECS[section].1, |piece| {
                hash.update(piece);
                if section == Section::Vertices as usize {
                    vertices.take(piece)?;
                } else if section == Section::Indices as usize {
                    indices.take(piece)?;
                }
                Ok(())
            })?;
        }
        hashes[section] = hash.finalize().into();
    }
    put_boxes(&mut small, &vertices);
    for (i, bytes) in small.iter().enumerate() {
        hashes[i] = Sha256::digest(bytes).into();
    }

    let mut head = Vec::with_capacity(HEADER + SECTIONS * ENTRY);
    head.extend(MAGIC);
    u32s(&mut head, [VERSION, SECTIONS as u32]);
    head.extend(size.to_le_bytes());
    head.resize(HEADER, 0);
    for (i, &(name, stride, ..)) in SPECS.iter().enumerate() {
        head.extend(name);
        u32s(&mut head, [counts[i] as u32]);
        head.extend(offsets[i].to_le_bytes());
        head.extend((counts[i] * stride).to_le_bytes());
        head.extend(hashes[i]);
    }
    out.write_all(&head)?;
    let mut end = head.len() as u64;
    for i in 0..SECTIONS {
        out.write_all(&[0; 16][..(offsets[i] - end) as usize])?;
        end = offsets[i] + counts[i] * SPECS[i].1;
        if i < SMALL {
            out.write_all(&small[i])?;
            continue;
        }
        let mut hash = Sha256::new();
        for source in &large[i - SMALL] {
            sources.read(source, SPECS[i].1, |piece| {
                hash.update(piece);
                Ok(out.write_all(piece)?)
            })?;
        }
        rule(<[u8; 32]>::from(hash.finalize()) == hashes[i], || {
            "a source changed while the track was written".into()
        })?;
    }
    out.flush()?;
    Ok(summary(size, &counts, &said))
}

fn summary(bytes: u64, counts: &Counts, said: &Said) -> Summary {
    Summary {
        bytes,
        triangles: counts[Section::Indices as usize] / 3,
        card_bytes: said.card_bytes,
        lamps_at_once: said.lamps_at_once,
    }
}

/// The sections of a track whose large data lies in memory, as `bytes` gives each [`Source`]: what a converter of a
/// disc image hands over, by their numbers. Checked as [`write`] checks them. `PICT` and `BLCK` are not among them:
/// the launcher makes them from the pictures handed to it, and the [`Picture`]s here only count them.
pub fn sections<'a>(
    track: &Track,
    bytes: &dyn Fn(&Source) -> &'a [u8],
) -> Result<Vec<(u32, Vec<u8>)>, Fault> {
    let (mut small, large, counts) = encode(track)?;
    layout(&counts)?;
    check_small(&small, &counts)?;
    let (mut vertices, mut indices) = checkers(track, &small);
    let mut out = Vec::new();
    for (i, list) in large.iter().enumerate() {
        let section = SMALL + i;
        if section == Section::Blocks as usize {
            continue;
        }
        let mut all = Vec::new();
        for source in list {
            let piece = bytes(source);
            rule(piece.len() as u64 == source.len, || "a source is not all there".into())?;
            all.extend_from_slice(piece);
        }
        if section == Section::Vertices as usize {
            vertices.take(&all)?;
        } else if section == Section::Indices as usize {
            indices.take(&all)?;
        }
        out.push((section as u32, all));
    }
    put_boxes(&mut small, &vertices);
    out.extend(
        small
            .into_iter()
            .enumerate()
            .filter(|&(i, _)| i != Section::Pictures as usize)
            .map(|(i, bytes)| (i as u32, bytes)),
    );
    out.sort_by_key(|s| s.0);
    Ok(out)
}

/// What checks the large sections of an encoded track as they are read.
fn checkers(track: &Track, small: &[Vec<u8>]) -> (Vertices, Indices) {
    let meshes: Vec<(u32, u32, u32)> = (records(small, Section::Meshes))
        .zip(track.models.iter().enumerate().flat_map(|(n, m)| {
            m.levels
                .iter()
                .flat_map(|l| &l.meshes)
                .map(move |_| n as u32)
        }))
        .map(|(mesh, model)| (mesh.u32(4), mesh.u32(8), model))
        .collect();
    (
        Vertices::new(
            meshes.iter().map(|m| (m.0, m.2)).collect(),
            track.models.len(),
        ),
        Indices::new(meshes.iter().map(|m| (m.0, m.1)).collect()),
    )
}

/// The boxes of the models, once every vertex has gone by.
fn put_boxes(small: &mut [Vec<u8>], vertices: &Vertices) {
    for (record, around) in small[Section::Models as usize]
        .as_chunks_mut::<60>()
        .0
        .iter_mut()
        .zip(&vertices.boxes)
    {
        let bytes = around.iter().flatten().flat_map(|v| v.to_le_bytes());
        record[36..].iter_mut().zip(bytes).for_each(|(o, v)| *o = v);
    }
}

/// Writes a track whose sections already lie as bytes of the format, one file for each (a section without one is
/// empty): what a converter of a disc image hands over. The table and its hashes are made here, and the file is
/// marked as made from a disc. Only counts and sizes are checked: [`Reader::open`] and [`Reader::check`] the rest.
pub fn assemble_from_disc(
    sections: &BTreeMap<u32, std::path::PathBuf>,
    out: &mut std::fs::File,
    cancel: &AtomicBool,
) -> Result<(), Fault> {
    let stopped = || cancel.load(Ordering::Relaxed).then_some(Fault::Cancelled);
    if let Some(fault) = stopped() {
        return Err(fault);
    }
    let mut counts = [0; SECTIONS];
    for (&kind, path) in sections {
        let (name, stride, ..) = *SPECS
            .get(kind as usize)
            .ok_or_else(|| Fault::Refused(format!("there is no section {kind}")))?;
        let bytes = std::fs::metadata(path)?.len();
        rule(bytes % stride == 0, || {
            format!(
                "section {} is not whole records of {stride} bytes",
                String::from_utf8_lossy(name)
            )
        })?;
        counts[kind as usize] = bytes / stride;
    }
    let (offsets, size) = layout(&counts)?;
    let mut head = Vec::with_capacity(HEADER + SECTIONS * ENTRY);
    head.extend(MAGIC);
    u32s(&mut head, [VERSION, SECTIONS as u32]);
    head.extend(size.to_le_bytes());
    u32s(&mut head, [FROM_DISC]);
    head.resize(HEADER + SECTIONS * ENTRY, 0);
    out.write_all(&head)?;
    let (mut end, mut piece) = (head.len() as u64, vec![0; 1 << 20]);
    for (i, &(name, stride, ..)) in SPECS.iter().enumerate() {
        if let Some(fault) = stopped() {
            return Err(fault);
        }
        out.write_all(&[0; 16][..(offsets[i] - end) as usize])?;
        let bytes = counts[i] * stride;
        end = offsets[i] + bytes;
        let mut hash = Sha256::new();
        if let Some(path) = sections.get(&(i as u32)) {
            let mut source = File::open(path)?.take(bytes);
            let mut copied = 0;
            loop {
                if let Some(fault) = stopped() {
                    return Err(fault);
                }
                let read = source.read(&mut piece)?;
                if read == 0 {
                    break;
                }
                hash.update(&piece[..read]);
                out.write_all(&piece[..read])?;
                copied += read as u64;
            }
            rule(copied == bytes, || {
                "a section changed while the track was written".into()
            })?;
        }
        let entry = &mut head[HEADER + i * ENTRY..][..ENTRY];
        entry[..4].copy_from_slice(name);
        entry[4..8].copy_from_slice(&(counts[i] as u32).to_le_bytes());
        entry[8..16].copy_from_slice(&offsets[i].to_le_bytes());
        entry[16..24].copy_from_slice(&bytes.to_le_bytes());
        entry[24..].copy_from_slice(&<[u8; 32]>::from(hash.finalize()));
    }
    out.seek(io::SeekFrom::Start(0))?;
    out.write_all(&head)?;
    out.flush()?;
    Ok(())
}

// Reading.

#[derive(Debug, Clone, Copy, Default)]
struct Entry {
    offset: u64,
    bytes: u64,
    hash: [u8; 32],
}

/// An opened track file. [`Reader::open`] reads and checks all but the large sections, [`Reader::check`] those.
#[derive(Debug)]
pub struct Reader {
    file: File,
    known: Known,
}

/// Checks a track that comes once from its start, as [`Reader::open`] and [`Reader::check`] do together. Nothing is read
/// behind what is wrong.
pub fn check_stream(from: &mut dyn Read, job: &Job) -> Result<Summary, Fault> {
    let mut from = Once { from, at: 0 };
    let cut = |fault| match fault {
        Fault::Io(e) if e.kind() == io::ErrorKind::UnexpectedEof => {
            Fault::Refused("the file is cut short".into())
        }
        fault => fault,
    };
    let known = Known::read(&mut from, None, &Arc::from(Path::new(""))).map_err(cut)?;
    let summary = known.check(&mut from, job).map_err(cut)?;
    let more = from.from.take(1).read(&mut [0])?;
    rule(more == 0, || "the file has something added".into())?;
    Ok(summary)
}

/// All of a track but what the large sections hold.
#[derive(Debug)]
struct Known {
    size: u64,
    counts: Counts,
    entries: [Entry; SECTIONS],
    table: Vec<u8>,
    track: Track,
    /// The vertices, indices and model of every mesh.
    meshes: Vec<(u32, u32, u32)>,
    boxes: Vec<[[f32; 3]; 2]>,
    card_bytes: u64,
    lamps_at_once: usize,
    from_disc: bool,
}

impl Known {
    /// Reads the file's table and the small sections. `length` is the file's, where it is known.
    fn read(from: &mut dyn Bytes, length: Option<u64>, path: &Arc<Path>) -> Result<Known, Fault> {
        let mut head = [0; HEADER + SECTIONS * ENTRY];
        let known = length.map_or(head.len(), |length| head.len().min(length as usize));
        let (magic, rest) = head[..known].split_at_mut(known.min(MAGIC.len()));
        from.read_at(magic, 0)?;
        rule(magic == MAGIC, || "this is no track file".into())?;
        from.read_at(rest, MAGIC.len() as u64)?;
        rule(known == head.len(), || "the file is cut short".into())?;
        let header = Record(&head);
        rule(header.u32(8) == VERSION, || {
            format!(
                "its format has version {}, this program knows version {VERSION}; is GT Beyond up to date?",
                header.u32(8)
            )
        })?;
        let said = u64::from_le_bytes(head[16..24].try_into().unwrap());
        let length = length.unwrap_or(said);
        rule(length <= MAX_FILE_BYTES, || {
            format!("the file is larger than {} MiB", MAX_FILE_BYTES >> 20)
        })?;
        rule(said == length, || {
            format!(
                "the file is cut short or has something added: it has {length} bytes and says {said}"
            )
        })?;
        rule(
            header.u32(12) as usize == SECTIONS
                && header.u32(24) <= FROM_DISC
                && header.zero(28, HEADER),
            || "it has something this program does not know".into(),
        )?;

        let table = head[HEADER..].to_vec();
        let mut counts = [0; SECTIONS];
        for (i, entry) in table
            .as_chunks::<ENTRY>()
            .0
            .iter()
            .map(|e| Record(e))
            .enumerate()
        {
            rule(entry.0[..4] == *SPECS[i].0, || {
                format!(
                    "section {} is not where it belongs",
                    String::from_utf8_lossy(SPECS[i].0)
                )
            })?;
            counts[i] = u64::from(entry.u32(4));
        }
        let (offsets, size) = layout(&counts)?;
        rule(size == length, || {
            "the sections do not fill the file".into()
        })?;
        let mut entries = [Entry::default(); SECTIONS];
        for (i, entry) in table.as_chunks::<ENTRY>().0.iter().enumerate() {
            let (offset, bytes) = (offsets[i], counts[i] * SPECS[i].1);
            rule(
                entry[8..16] == offset.to_le_bytes() && entry[16..24] == bytes.to_le_bytes(),
                || {
                    format!(
                        "section {} is not where it belongs",
                        String::from_utf8_lossy(SPECS[i].0)
                    )
                },
            )?;
            entries[i] = Entry {
                offset,
                bytes,
                hash: entry[24..].try_into().unwrap(),
            };
        }

        let mut small = Vec::with_capacity(SMALL);
        let mut end = head.len() as u64;
        for (i, entry) in entries[..SMALL].iter().enumerate() {
            between(from, end, entry)?;
            end = entry.offset + entry.bytes;
            // As much as comes, not as much as is claimed.
            let mut bytes = Vec::new();
            while (bytes.len() as u64) < entry.bytes {
                let have = bytes.len();
                let now = (entry.bytes as usize - have).min(MAX_RANGE);
                bytes.resize(have + now, 0);
                from.read_at(&mut bytes[have..], entry.offset + have as u64)?;
            }
            rule(
                <[u8; 32]>::from(Sha256::digest(&bytes)) == entry.hash,
                || damaged(i),
            )?;
            small.push(bytes);
        }
        let said = check_small(&small, &counts)?;
        let (track, meshes, boxes) = decode(&small, &entries, path);
        let Said {
            card_bytes,
            lamps_at_once,
        } = said;
        let from_disc = Record(&head).u32(24) == FROM_DISC;
        Ok(Known {
            from_disc,
            size,
            counts,
            entries,
            table,
            track,
            meshes,
            boxes,
            card_bytes,
            lamps_at_once,
        })
    }

    /// Reads every large section, in pieces, and checks its hash, the vertices and the indices.
    fn check(&self, from: &mut dyn Bytes, job: &Job) -> Result<Summary, Fault> {
        let models = self.boxes.len();
        let mut vertices = Vertices::new(self.meshes.iter().map(|m| (m.0, m.2)).collect(), models);
        let mut indices = Indices::new(self.meshes.iter().map(|m| (m.0, m.1)).collect());
        let total = self.entries[SMALL..].iter().map(|e| e.bytes).sum();
        let (mut done, mut buffer) = (0, Vec::new());
        for i in SMALL..SECTIONS {
            let (before, entry) = (self.entries[i - 1], self.entries[i]);
            between(from, before.offset + before.bytes, &entry)?;
            let mut hash = Sha256::new();
            pieces(
                from,
                entry.offset,
                entry.bytes,
                SPECS[i].1,
                &mut buffer,
                |piece| {
                    if job.cancel.load(Ordering::Relaxed) {
                        return Err(Fault::Cancelled);
                    }
                    hash.update(piece);
                    if i == Section::Vertices as usize {
                        vertices.take(piece)?;
                    } else if i == Section::Indices as usize {
                        indices.take(piece)?;
                    }
                    done += piece.len() as u64;
                    (job.progress)(done, total);
                    Ok(())
                },
            )?;
            rule(<[u8; 32]>::from(hash.finalize()) == entry.hash, || {
                damaged(i)
            })?;
        }
        rule(vertices.boxes == self.boxes, || {
            "the box of a model is not that of its vertices".into()
        })?;
        let said = Said {
            card_bytes: self.card_bytes,
            lamps_at_once: self.lamps_at_once,
        };
        Ok(summary(self.size, &self.counts, &said))
    }
}

/// Nothing may stand between two sections, the first of which goes to `end`.
fn between(from: &mut dyn Bytes, end: u64, next: &Entry) -> Result<(), Fault> {
    let mut padding = [0; 16];
    from.read_at(&mut padding[..(next.offset - end) as usize], end)?;
    rule(padding == [0; 16], || {
        "there is something between the sections".into()
    })
}

impl Reader {
    /// The file's table and every section that is read whole, checked. Memory is taken only for what the file holds.
    pub fn open(path: impl AsRef<Path>) -> Result<Reader, Fault> {
        let path: Arc<Path> = path.as_ref().into();
        let file = File::open(&path)?;
        let length = file.metadata()?.len();
        let known = Known::read(&mut &file, Some(length), &path)?;
        for i in SMALL..SECTIONS {
            let before = known.entries[i - 1];
            between(&mut &file, before.offset + before.bytes, &known.entries[i])?;
        }
        Ok(Reader { file, known })
    }

    /// Converted from a disc image on this PC: not to be packed, published or taken into a project.
    pub fn from_disc(&self) -> bool {
        self.known.from_disc
    }

    /// The track. Its [`Source`]s are ranges of this file.
    pub fn track(&self) -> &Track {
        &self.known.track
    }

    /// Bytes of a section.
    pub fn size(&self, section: Section) -> u64 {
        self.known.entries[section as usize].bytes
    }

    /// A piece of a section, at most [`MAX_RANGE`] bytes, as it lies in the file: [`Reader::check`] checks it.
    pub fn range(&self, section: Section, offset: u64, len: usize) -> Result<Vec<u8>, Fault> {
        let entry = self.known.entries[section as usize];
        let inside = offset
            .checked_add(len as u64)
            .is_some_and(|end| end <= entry.bytes);
        rule(len <= MAX_RANGE && inside, || {
            "that range is not in the section, or too long".into()
        })?;
        let mut bytes = vec![0; len];
        read_at(&self.file, &mut bytes, entry.offset + offset)?;
        Ok(bytes)
    }

    /// The hash of the table, which has the hash of every section: another track, another key.
    pub fn key(&self) -> [u8; 32] {
        Sha256::digest(&self.known.table).into()
    }

    /// The hash of the road, the walls and the start alone: lap times belong to it.
    pub fn road_key(&self) -> [u8; 32] {
        use Section::{Pit, Points, Start, Triangles, WallPoints, Walls};
        let mut hash = Sha256::new();
        for section in [Points, Triangles, Walls, WallPoints, Start, Pit] {
            hash.update(SPECS[section as usize].0);
            hash.update(self.known.entries[section as usize].hash);
        }
        hash.finalize().into()
    }

    /// Reads every large section, in pieces, and checks its hash, the vertices and the indices.
    pub fn check(&self, job: &Job) -> Result<Summary, Fault> {
        self.known.check(&mut &self.file, job)
    }
}

fn damaged(section: usize) -> String {
    format!(
        "the file is damaged: section {} is not what was written",
        String::from_utf8_lossy(SPECS[section].0)
    )
}

/// The track of small sections that [`check_small`] took; its meshes and the boxes of its models.
#[allow(clippy::type_complexity)]
fn decode(
    small: &[Vec<u8>],
    entries: &[Entry; SECTIONS],
    path: &Arc<Path>,
) -> (Track, Vec<(u32, u32, u32)>, Vec<[[f32; 3]; 2]>) {
    let all = |section| records(small, section);
    let one = |section| records(small, section).next().unwrap();
    let points = |section| {
        all(section)
            .map(|r: Record<'_>| r.f32s(0))
            .collect::<Vec<Point>>()
    };
    // Ranges of the large sections, one after the other.
    let mut next: Vec<u64> = entries.iter().map(|e| e.offset).collect();
    let mut source = |section: Section, len: u64| {
        let offset = next[section as usize];
        next[section as usize] += len;
        Source {
            file: path.clone(),
            offset,
            len,
        }
    };

    let mut names = vec![BTreeMap::new(); 1 + all(Section::Times).len()];
    for name in all(Section::Names) {
        let language = String::from_utf8_lossy(&name.0[4..6]).into_owned();
        names[name.u32(0) as usize].insert(
            language,
            name_text(&name.0[8..]).unwrap_or_default().to_string(),
        );
    }
    let mut names = names.into_iter();

    let facts = one(Section::Facts);
    let facts = Facts {
        names: names.next().unwrap_or_default(),
        country: String::from_utf8_lossy(&facts.0[..if facts.0[0] == 0 { 0 } else { 2 }])
            .into_owned(),
        ground: match facts.u32(4) {
            0 => Ground::Tarmac,
            2 => Ground::Dirt,
            _ => Ground::Snow,
        },
        reverse: facts.u32(8) == 1,
    };

    let road = Road {
        points: points(Section::Points),
        triangles: all(Section::Triangles)
            .map(|t| Triangle {
                corners: [t.u32(0), t.u32(4), t.u32(8)],
                surface: match t.u32(12) {
                    0 => Surface::Tarmac,
                    1 => Surface::Kerb,
                    2 => Surface::Grass,
                    3 => Surface::Gravel,
                    _ => Surface::Dirt,
                },
            })
            .collect(),
    };
    let mut wall_points = all(Section::WallPoints).map(|r| r.f32s(0));
    let walls = all(Section::Walls)
        .map(|w| Wall {
            points: wall_points.by_ref().take(w.u32(4) as usize).collect(),
            closed: w.u32(0) == 1,
        })
        .collect();

    let gate = |r: Record<'_>, at| Gate {
        left: r.f32s(at),
        right: r.f32s(at + 12),
    };
    let start = one(Section::Start);
    let start = Start {
        line: gate(start, 0),
        finish: (start.u32(24) == 1).then(|| gate(start, 28)),
        grid: std::array::from_fn(|i| Pose {
            at: start.f32s(52 + 24 * i),
            ahead: start.f32s(64 + 24 * i),
        }),
        pit: points(Section::Pit),
    };
    let course = one(Section::Course);
    let course = Course {
        open: course.u32(0) == 1,
        length: course.f32(4),
        across: all(Section::Across)
            .map(|c| Cross {
                at: c.f32(0),
                left: c.f32s(4),
                middle: c.f32s(16),
                right: c.f32s(28),
            })
            .collect(),
    };

    let mut fixed = all(Section::Fixed).map(|p| Fixed {
        at: p.f32(0),
        side: p.f32(4),
    });
    let mut solved = all(Section::Solved).map(|p| LinePoint {
        at: p.f32(0),
        place: p.f32s(4),
        radius: p.f32(16),
        speed: p.f32(20),
    });
    let lines = all(Section::Lines)
        .map(|l| Line {
            fixed: fixed.by_ref().take(l.u32(0) as usize).collect(),
            solved: solved.by_ref().take(l.u32(4) as usize).collect(),
        })
        .collect();

    let cameras = all(Section::Cameras)
        .map(|c| Camera {
            at: c.f32s(0),
            target: (c.u32(12) == 0).then(|| c.f32s(16)),
            fov: c.f32(28),
            from: c.f32(32),
            to: c.f32(36),
        })
        .collect();

    let mut mesh_records = all(Section::Meshes);
    let (mut meshes, mut boxes) = (Vec::new(), Vec::new());
    let models = all(Section::Models)
        .enumerate()
        .map(|(n, model)| {
            boxes.push([model.f32s(36), model.f32s(48)]);
            let levels = (0..model.u32(0) as usize)
                .map(|level| Level {
                    far: model.f32(20 + 4 * level),
                    meshes: mesh_records
                        .by_ref()
                        .take(model.u32(4 + 4 * level) as usize)
                        .map(|m| {
                            meshes.push((m.u32(4), m.u32(8), n as u32));
                            Mesh {
                                material: m.u32(0),
                                vertices: source(
                                    Section::Vertices,
                                    u64::from(m.u32(4)) * Vertex::SIZE as u64,
                                ),
                                indices: source(Section::Indices, u64::from(m.u32(8)) * 4),
                            }
                        })
                        .collect(),
                })
                .collect();
            Model { levels }
        })
        .collect();

    let placed = all(Section::Placed)
        .map(|p| Placed {
            model: p.u32(0),
            matrix: std::array::from_fn(|row| p.f32s(4 + 16 * row)),
            tint: p.f32s(52),
        })
        .collect();

    let pictures = all(Section::Pictures)
        .map(|p| {
            let (width, height) = (p.u32(4), p.u32(8));
            let format = if p.u32(0) == 0 {
                PictureFormat::Colour
            } else {
                PictureFormat::Pair
            };
            Picture {
                format,
                width,
                height,
                data: source(Section::Blocks, block_bytes(width, height)),
            }
        })
        .collect();

    let materials = all(Section::Materials)
        .map(|m| {
            let picture = |at| Some(m.u32(at)).filter(|&p| p != NONE);
            let flags = m.u32(32);
            Material {
                tint: m.f32s(0),
                roughness: m.f32(12),
                metal: m.f32(16),
                bump: m.f32(20),
                glow: m.f32(24),
                specular: m.f32(28),
                cut_out: flags & 1 != 0,
                two_sided: flags & 2 != 0,
                leaf: flags & 4 != 0,
                glow_by_colour: flags & 8 != 0,
                colour_picture: picture(36),
                normal_picture: picture(40),
                surface_picture: picture(44),
                glow_picture: picture(48),
            }
        })
        .collect();

    let lamps = all(Section::Lamps)
        .map(|l| Lamp {
            at: l.f32s(0),
            direction: l.f32s(12),
            colour: l.f32s(24),
            strength: l.f32(36),
            cone: l.f32s(40),
            reach: l.f32(48),
        })
        .collect();

    let times = all(Section::Times)
        .map(|t| {
            let (width, height) = (t.u32(0), t.u32(4));
            TimeOfDay {
                names: names.next().unwrap_or_default(),
                sky: Image {
                    width,
                    height,
                    data: source(Section::Skies, u64::from(width) * u64::from(height) * 4),
                },
                turn: t.f32(8),
                exposure: t.f32(12),
                lamps_on: t.u32(16) == 1,
            }
        })
        .collect();

    let mut shown = all(Section::Shown).map(|s| {
        let (width, height) = (s.u32(0), s.u32(4));
        Image {
            width,
            height,
            data: source(Section::Flat, u64::from(width) * u64::from(height) * 4),
        }
    });
    let map = shown.next().expect("counted before");
    let menu = shown.collect();

    let track = Track {
        facts,
        road,
        walls,
        start,
        course,
        lines,
        cameras,
        models,
        placed,
        materials,
        pictures,
        lamps,
        times,
        map,
        menu,
    };
    (track, meshes, boxes)
}
