//! What the game lays over the paint of its cars: stripes, numbers and sponsors are surfaces of their own a little above
//! it, most of them see-through. They belong into the picture of the paint, or no layer of an author could lie over them.

use std::collections::{BTreeMap, BTreeSet};

use carmesh::Model;
use image::RgbaImage;

use crate::math::{V3, cross, dot, length, scale, sub};

/// `extras.decal` of a material: [`PAINT`] where it goes with the paint, [`STAYS`] where every colour of the car has it.
pub(crate) const KEY: &str = "decal";
pub(crate) const PAINT: &str = "paint";
pub(crate) const STAYS: &str = "stays";

/// The game's lie up to 2 cm above the paint, the see-through ones; what is solid and farther out is a thing.
const REACH: f32 = 0.03;
const SOLID_REACH: f32 = 0.02;
/// The other way: what is under the paint is the inside of the car.
const UNDER: f32 = 0.002;

/// Places in a triangle that stand for all of it, as shares of its corners.
pub(crate) const SPOTS: [V3; 4] = [[0.34, 0.33, 0.33], [0.8, 0.1, 0.1], [0.1, 0.8, 0.1], [0.1, 0.1, 0.8]];

pub(crate) struct Triangle {
    points: [V3; 3],
    normal: V3,
    /// Twice its area.
    size: f32,
    low: V3,
    high: V3,
}

impl Triangle {
    pub(crate) fn new(points: [V3; 3]) -> Option<Triangle> {
        let normal = cross(sub(points[1], points[0]), sub(points[2], points[0]));
        let size = length(normal);
        let end = |least: bool| [0, 1, 2].map(|i| points.iter().map(|p| p[i]).fold(if least { f32::MAX } else { f32::MIN }, if least { f32::min } else { f32::max }));
        (size > 1e-10).then(|| Triangle { points, normal: scale(normal, 1.0 / size), size, low: end(true), high: end(false) })
    }

    pub(crate) fn is_near(&self, other: &Triangle) -> bool {
        self.faces(other) && (0..3).all(|i| self.low[i] - REACH <= other.high[i] && other.low[i] - REACH <= self.high[i])
    }

    fn faces(&self, other: &Triangle) -> bool {
        dot(self.normal, other.normal) > 0.7
    }

    /// The shares of the three corners at the place where `point` meets the triangle, and how far above it `point` is; none
    /// if it is beside it.
    pub(crate) fn meets(&self, point: V3) -> Option<(V3, f32)> {
        let [a, b, c] = self.points;
        let away = dot(sub(point, a), self.normal);
        if away.abs() > REACH {
            return None;
        }
        let point = sub(point, scale(self.normal, away));
        let whole = dot(cross(sub(b, a), sub(c, a)), self.normal);
        let share = |from: V3, to: V3| dot(cross(sub(to, from), sub(point, from)), self.normal) / whole;
        let shares = [share(b, c), share(c, a), share(a, b)];
        shares.iter().all(|share| *share > -1e-3).then_some((shares, away))
    }
}

/// Gives what lies over the paint of `model` materials that say so. `body`: the names of its parts that are the body.
/// `colours`: whether the car's colours tell what is paint; else all of it goes with the paint. Returns the new
/// materials, each with the one it was before.
pub(crate) fn mark(model: &mut Model, body: &BTreeSet<&str>, is_paint: &dyn Fn(&str) -> bool, changing: &BTreeSet<String>, colours: bool) -> Vec<(String, String)> {
    let kinds: Vec<Kind> = model
        .materials
        .iter()
        .map(|material| match (is_paint(&material.name), &material.extra) {
            (true, _) => Kind::Paint,
            (_, Some(extra)) if extra["alphaMode"] == "BLEND" => Kind::SeeThrough,
            _ => Kind::Solid,
        })
        .collect();
    let kind = |triangle: &carmesh::Triangle| triangle.material.and_then(|n| kinds.get(n as usize).copied());
    let shape = |part: &carmesh::Part, triangle: &carmesh::Triangle| Triangle::new(triangle.v.map(|v| part.positions[v as usize]));
    let is_body = |part: &carmesh::Part| body.contains(part.name.as_str());
    let mut paint = Vec::new();
    let mut solid = Vec::new();
    for part in model.parts.iter().filter(|part| is_body(part)) {
        for triangle in &part.triangles {
            match (kind(triangle), shape(part, triangle), triangle.material) {
                (Some(Kind::Paint), Some(shape), _) => paint.push(shape),
                (Some(Kind::Solid), Some(shape), Some(material)) => solid.push((material, shape)),
                _ => {}
            }
        }
    }
    // How far above the nearest of `under` each of the spots of a triangle is.
    let above = |triangle: &Triangle, under: &mut dyn Iterator<Item = &Triangle>| {
        let near: Vec<&Triangle> = under.filter(|under| under.is_near(triangle)).collect();
        let [a, b, c] = triangle.points;
        SPOTS.map(|shares| {
            let spot = [0, 1, 2].map(|i| a[i] * shares[0] + b[i] * shares[1] + c[i] * shares[2]);
            near.iter().filter_map(|under| under.meets(spot)).map(|(_, above)| above).filter(|above| *above > -UNDER).min_by(f32::total_cmp)
        })
    };
    // What is solid lies on the paint as a whole or not at all; what mirrors is the dark behind a window.
    let mirrors = |material: u32| model.materials[material as usize].metallic > 0.5;
    let mut areas: BTreeMap<u32, (f32, f32)> = BTreeMap::new();
    for (material, triangle) in &solid {
        let (all, lying) = areas.entry(*material).or_default();
        *all += triangle.size;
        *lying += if above(triangle, &mut paint.iter()).iter().flatten().filter(|above| **above < SOLID_REACH).count() >= 3 { triangle.size } else { 0.0 };
    }
    let whole: BTreeSet<u32> = areas.into_iter().filter(|(material, (all, lying))| *lying > 0.9 * all && !mirrors(*material)).map(|(material, _)| material).collect();
    solid.retain(|(material, _)| !whole.contains(material));
    // Of what is see-through, the triangles that do; not on another thing that lies there, such as a plate.
    let lies = |triangle: &Triangle| {
        let (paint, solid) = (above(triangle, &mut paint.iter()), above(triangle, &mut solid.iter().map(|(_, triangle)| triangle)));
        paint.iter().zip(solid).filter(|(paint, solid)| paint.is_some_and(|paint| solid.is_none_or(|solid| paint <= solid))).count() >= 3
    };
    let on = model.parts.iter().map(|part| {
        let decal = |triangle: &carmesh::Triangle| match kind(triangle) {
            Some(Kind::Solid) => triangle.material.is_some_and(|material| whole.contains(&material)),
            Some(Kind::SeeThrough) => shape(part, triangle).is_some_and(|triangle| lies(&triangle)),
            _ => false,
        };
        if is_body(part) { part.triangles.iter().map(decal).collect() } else { Vec::new() }
    });
    let on: Vec<Vec<bool>> = on.collect();
    let mut decals: BTreeMap<u32, u32> = BTreeMap::new();
    let mut new = Vec::new();
    for (part, on) in model.parts.iter_mut().zip(on) {
        for (triangle, on) in part.triangles.iter_mut().zip(on) {
            let Some(material) = triangle.material.filter(|_| on) else { continue };
            let decal = *decals.entry(material).or_insert_with(|| {
                let mut decal = model.materials[material as usize].clone();
                let was = std::mem::take(&mut decal.name);
                decal.name = format!("{was} decal");
                let mut extra = decal.extra.take().unwrap_or_else(|| serde_json::json!({}));
                extra["extras"][KEY] = serde_json::json!(if colours && !changing.contains(&was) { STAYS } else { PAINT });
                decal.extra = Some(extra);
                new.push((decal.name.clone(), was));
                model.materials.push(decal);
                model.materials.len() as u32 - 1
            });
            triangle.material = Some(decal);
        }
    }
    new
}

#[derive(Clone, Copy, PartialEq, Eq)]
enum Kind {
    Paint,
    Solid,
    SeeThrough,
}

/// One decal of the marked model.
pub(crate) struct Decal {
    pub triangles: Vec<(Triangle, [[f32; 2]; 3])>,
    pub picture: RgbaImage,
    pub stays: bool,
}

impl Decal {
    /// Those that may lie over `paint`.
    pub(crate) fn near<'a>(&'a self, paint: &Triangle) -> Vec<&'a (Triangle, [[f32; 2]; 3])> {
        self.triangles.iter().filter(|(triangle, _)| triangle.is_near(paint)).collect()
    }
}
