//! Faults of a road, each with its place.
//!
//! The road is looked at as the maker takes it: corners under 3 cm joined, T-joints cut, double faces gone. What the
//! maker mends by itself is a note (`stops: false`). `stops` is set only where cars fall through, opponents fail or
//! the game's limits are broken. The input is a stranger's: nothing here panics, and the work is bounded.

use crate::geom::{V2, V3, cross, dot, facing_up, flat, length, sub, to_piece, wide};
use crate::ground::{REACH, Walls};
use crate::join::{self, from_triangle};
use crate::road::{Course, Point, Road, Surface, Triangle, Wall};
use std::collections::{HashMap, HashSet};

/// What is wrong. Each says what the fault's `size` is.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum Kind {
    /// Ground is missing inside the road: square metres.
    Hole,
    /// Two pieces do not meet: metres between them, up to 0.5. Never stops: cars drove over gaps of 0.1, 0.3 and 0.5 m
    /// right across the road at 14 to 180 km/h, and nothing fell.
    Gap,
    /// Two pieces meet at different heights: metres.
    Step,
    /// A face turned down: square metres.
    UpsideDown,
    /// A face without area (note), or with a corner that is no place (stops). 0.
    NoArea,
    /// Also when the ground covers more than the maker takes. How many, or square kilometres.
    TooManyTriangles,
    /// How many.
    TooManyPoints,
    /// Corners of walls, or walls beside one triangle: how many.
    TooManyWalls,
    /// Degrees.
    Steep,
    /// Metres between a wall's end and the next wall.
    WallGap,
    /// Metres the shorter end pokes through.
    WallCrossing,
    /// Ground far from every wall: 100, the metres looked at.
    NoWall,
    /// Metres of the course.
    Length,
    /// Metres the radius is short of 8.
    Bend,
    /// Metres the road is short of 5.
    Narrow,
    /// Metres the road is short of 3.
    MissingRoad,
    /// Percent.
    Climb,
    /// Metres the road is nearer to the other stretch than to its own.
    TwoPlaces,
    /// Metres between two neighbours of the way.
    Jump,
    /// Metres from the line's middle to the road, or the line's length when that is wrong.
    StartOffRoad,
}

/// One fault. Of faults of one kind near each other the largest stands for all.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Fault {
    pub kind: Kind,
    pub place: Point,
    pub size: f32,
    pub stops: bool,
}

const MOST_FAULTS: usize = 200;
/// The game's limits.
const MOST_CORNERS: usize = 65_535;
const MOST_WALL_CORNERS: usize = 32_767;
const MOST_WALLS_BESIDE: usize = 255;
/// As in the maker: the walls a triangle lists, seen from above and in height.
const WALLS_WITHIN: f64 = 8.0;
const STOREY: f64 = 4.0;
/// Square metres of all the triangles' frames together, as the maker's ground takes.
const LARGEST: f64 = 40e6;
/// Different corners in one column of 8 × 8 m; more would make joining them take for ever. A road has some hundred.
const CROWD: u32 = 4_000;
/// A loop of open sides around less than this, in square metres, is a hole; larger is the inside of a ring.
const HOLE: f64 = 1_000.0;
/// A larger one, in square metres, is an island left out on purpose: said, but no reason to stop.
const ISLAND: f64 = 100.0;
/// Metres beyond an open side looked at for ground: at first just beyond, then up to the widest gap.
const BEYOND: f64 = 0.015;
const FARTHER: [f64; 6] = [0.06, 0.12, 0.2, 0.3, 0.4, 0.5];

fn fault(kind: Kind, place: V3, size: f64, stops: bool) -> Fault {
    Fault {
        kind,
        place: place.map(|v| if v.is_finite() { v as f32 } else { 0.0 }),
        size: size as f32,
        stops,
    }
}

/// Those that stop first, then the largest; near ones of one kind are one.
fn listed(mut found: Vec<Fault>) -> Vec<Fault> {
    const NEAR: f32 = 10.0;
    found.sort_by(|a, b| b.stops.cmp(&a.stops).then(b.size.total_cmp(&a.size)));
    let mut out = Vec::new();
    // Places of what is listed already, thinned to one in 4 m.
    let mut taken: HashMap<(Kind, i32, i32), Vec<Point>> = HashMap::new();
    for f in found {
        let cell = |v: f32| (v / NEAR).floor() as i32;
        let (x, z) = (cell(f.place[0]), cell(f.place[2]));
        let mut near = f32::INFINITY;
        for dx in -1..=1 {
            for dz in -1..=1 {
                let key = (f.kind, x.saturating_add(dx), z.saturating_add(dz));
                for p in taken.get(&key).into_iter().flatten() {
                    if (p[1] - f.place[1]).abs() < 3.0 {
                        near = near.min((p[0] - f.place[0]).hypot(p[2] - f.place[2]));
                    }
                }
            }
        }
        if near >= NEAR {
            out.push(f);
            if out.len() == MOST_FAULTS {
                break;
            }
        }
        if near >= 4.0 {
            taken.entry((f.kind, x, z)).or_default().push(f.place);
        }
    }
    out
}

fn sound(p: Point) -> bool {
    p.iter()
        .all(|v| v.is_finite() && f64::from(v.abs()) <= REACH)
}

/// The normal of a triangle, twice its area long.
fn normal(t: &[V3; 3]) -> V3 {
    let d = |i: usize, a: usize| t[i][a] - t[0][a];
    [
        d(1, 1) * d(2, 2) - d(1, 2) * d(2, 1),
        d(1, 2) * d(2, 0) - d(1, 0) * d(2, 2),
        d(1, 0) * d(2, 1) - d(1, 1) * d(2, 0),
    ]
}

fn size_of(n: V3) -> f64 {
    n.iter().map(|v| v * v).sum::<f64>().sqrt()
}

fn centre(t: &[V3; 3]) -> V3 {
    std::array::from_fn(|a| (t[0][a] + t[1][a] + t[2][a]) / 3.0)
}

fn frame(points: &[V3]) -> (V2, V2) {
    points.iter().fold(
        ([f64::INFINITY; 2], [f64::NEG_INFINITY; 2]),
        |(low, high), p| {
            (
                [low[0].min(p[0]), low[1].min(p[2])],
                [high[0].max(p[0]), high[1].max(p[2])],
            )
        },
    )
}

/// The faults of the ground and its walls.
pub fn ground(road: &Road, walls: &[Wall]) -> Vec<Fault> {
    let mut found = Vec::new();
    if let Some(mesh) = joined(road, &mut found) {
        on_mesh(&mesh, walls, &mut found);
    }
    listed(found)
}

/// The road as the maker joins it, with what is wrong with its faces; `None`: nothing more can be said of it.
fn joined(road: &Road, found: &mut Vec<Fault>) -> Option<Road> {
    let first = road.points.iter().copied().find(|p| sound(*p));
    let first = wide(first.unwrap_or_default());
    // Far beyond the game's limit nothing is looked at.
    if road.triangles.len() > 4 * MOST_CORNERS {
        let n = road.triangles.len() as f64;
        found.push(fault(Kind::TooManyTriangles, first, n, true));
        return None;
    }
    let mut clean = Road::default();
    let mut number: HashMap<u32, u32> = HashMap::new();
    let mut places = HashSet::new();
    let mut columns: HashMap<(i32, i32), u32> = HashMap::new();
    let mut frames = 0.0;
    for t in &road.triangles {
        let corners = t.corners.map(|c| road.points.get(c as usize).copied());
        let [Some(a), Some(b), Some(c)] = corners.map(|p| p.filter(|p| sound(*p))) else {
            let at = corners.into_iter().flatten().find(|p| sound(*p));
            found.push(fault(Kind::NoArea, at.map_or(first, wide), 0.0, true));
            continue;
        };
        let w = [a, b, c].map(wide);
        let n = normal(&w);
        let whole = size_of(n);
        if whole < 2e-4 {
            found.push(fault(Kind::NoArea, centre(&w), 0.0, false));
            continue;
        }
        if n[1] < -0.5 * whole {
            found.push(fault(Kind::UpsideDown, centre(&w), whole / 2.0, false));
        }
        let (low, high) = frame(&w);
        frames += (high[0] - low[0] + 1.0) * (high[1] - low[1] + 1.0);
        let corners = std::array::from_fn(|i| {
            *number.entry(t.corners[i]).or_insert_with(|| {
                let p = [a, b, c][i];
                clean.points.push(p);
                clean.points.len() as u32 - 1
            })
        });
        clean.triangles.push(Triangle {
            corners,
            surface: t.surface,
        });
    }
    if frames > LARGEST {
        found.push(fault(Kind::TooManyTriangles, first, frames / 1e6, true));
        return None;
    }
    for p in &clean.points {
        if places.insert(p.map(f32::to_bits)) {
            let cell = |v: f32| (v / 8.0).floor() as i32;
            let n = columns.entry((cell(p[0]), cell(p[2]))).or_default();
            *n += 1;
            if *n > CROWD {
                let n = clean.points.len() as f64;
                found.push(fault(Kind::TooManyPoints, wide(*p), n, true));
                return None;
            }
        }
    }
    if clean.triangles.is_empty() {
        found.push(fault(Kind::NoArea, first, 0.0, true));
        return None;
    }
    let mesh = join::mesh(&clean);
    let at = mesh.points.first().copied().map_or(first, wide);
    for (kind, n) in [
        (Kind::TooManyTriangles, mesh.triangles.len()),
        (Kind::TooManyPoints, mesh.points.len()),
    ] {
        if n > MOST_CORNERS {
            found.push(fault(kind, at, n as f64, true));
        }
    }
    (mesh.triangles.len() <= 2 * MOST_CORNERS).then_some(mesh)
}

/// The walls in pieces.
struct Fence {
    near: Walls,
    /// By the number of each piece: its wall, the metres along it to the piece's ends, and how often the maker lists it
    /// (an open wall is walked there and back).
    pieces: Vec<(usize, f64, f64, usize)>,
    /// Metres along each wall.
    lengths: Vec<f64>,
}

fn fence(walls: &[Wall], found: &mut Vec<Fault>) -> Option<Fence> {
    let corners: usize = walls
        .iter()
        .map(|w| match (w.closed, w.points.len()) {
            (_, 0 | 1) => 0,
            (true, n) => n,
            (false, n) => 2 * n - 2,
        })
        .fold(0, usize::saturating_add);
    let first = walls
        .iter()
        .flat_map(|w| &w.points)
        .copied()
        .find(|p| sound(*p));
    let first = wide(first.unwrap_or_default());
    if corners > MOST_WALL_CORNERS {
        found.push(fault(Kind::TooManyWalls, first, corners as f64, true));
        if corners > 4 * MOST_WALL_CORNERS {
            return None;
        }
    }
    let mut segments = Vec::new();
    let mut pieces = Vec::new();
    let mut lengths = vec![0.0; walls.len()];
    for (w, wall) in walls.iter().enumerate() {
        if wall.points.len() < 2 {
            continue;
        }
        let closed = wall.closed && wall.points.len() > 2;
        let n = wall.points.len() - usize::from(!closed);
        let mut at = 0.0;
        for i in 0..n {
            let (a, b) = (wall.points[i], wall.points[(i + 1) % wall.points.len()]);
            if !sound(a) || !sound(b) {
                found.push(fault(Kind::NoArea, first, 0.0, true));
                continue;
            }
            let (a, b) = (wide(a), wide(b));
            let end = at + length(sub(flat(b), flat(a)));
            segments.push([a, b]);
            pieces.push((w, at, end, if wall.closed { 1 } else { 2 }));
            at = end;
        }
        lengths[w] = at;
    }
    match Walls::of(segments) {
        Ok(near) => Some(Fence {
            near,
            pieces,
            lengths,
        }),
        Err(_) => {
            found.push(fault(Kind::TooManyWalls, first, corners as f64, true));
            None
        }
    }
}

fn on_mesh(mesh: &Road, walls: &[Wall], found: &mut Vec<Fault>) {
    let Some(fence) = fence(walls, found) else {
        return;
    };
    let triangles: Vec<[V3; 3]> = mesh
        .triangles
        .iter()
        .map(|t| t.corners.map(|c| wide(mesh.points[c as usize])))
        .collect();
    let steepest = libm::cos(35f64.to_radians());
    for (t, of) in triangles.iter().zip(&mesh.triangles) {
        let n = normal(t);
        let whole = size_of(n);
        if of.surface.is_road() && whole > 0.02 && n[1] < steepest * whole {
            let degrees = libm::acos((n[1] / whole).clamp(-1.0, 1.0)).to_degrees();
            found.push(fault(Kind::Steep, centre(t), degrees, false));
        }
    }
    wall_ends(walls, &fence, found);
    wall_crossings(&fence, found);
    walls_beside(&triangles, &fence, found);
    far_from_walls(&triangles, &fence, found);
    open_sides(mesh, &triangles, &fence, found);
}

fn wall_ends(walls: &[Wall], fence: &Fence, found: &mut Vec<Fault>) {
    const NARROWEST: f64 = 0.5;
    const WIDEST: f64 = 8.0;
    let mut near = Vec::new();
    let mut budget = 5_000_000usize;
    for (w, wall) in walls.iter().enumerate() {
        if wall.closed || wall.points.len() < 2 {
            continue;
        }
        let last = wall.points.len() - 1;
        let ends = [
            (wall.points[0], wall.points[1], 0.0),
            (wall.points[last], wall.points[last - 1], fence.lengths[w]),
        ];
        for (end, before, along) in ends {
            if !sound(end) || !sound(before) {
                continue;
            }
            let (e, before) = (wide(end), flat(wide(before)));
            fence.near.near(
                [e[0] - WIDEST, e[2] - WIDEST],
                [e[0] + WIDEST, e[2] + WIDEST],
                &mut near,
            );
            let Some(left) = budget.checked_sub(near.len()) else {
                return;
            };
            budget = left;
            let mut best = f64::INFINITY;
            for &i in &near {
                let (other, from, to, _) = fence.pieces[i as usize];
                // Its own wall counts only farther along than the widest gap.
                if other == w && (from - along).max(along - to) <= WIDEST {
                    continue;
                }
                let [a, b] = fence.near.pieces[i as usize];
                let (off, t) = to_piece(flat(e), flat(a), flat(b));
                if (a[1] + (b[1] - a[1]) * t - e[1]).abs() < 3.0 {
                    // An end that went through the other wall leaves no gap.
                    let through = cut(flat(e), before, flat(a), flat(b));
                    best = best.min(if through { 0.0 } else { off });
                }
            }
            if best > NARROWEST && best <= WIDEST {
                found.push(fault(Kind::WallGap, e, best, false));
            }
        }
    }
}

fn wall_crossings(fence: &Fence, found: &mut Vec<Fault>) {
    /// Walls that only touch do not cross.
    const THROUGH: f64 = 0.05;
    let mut near = Vec::new();
    let mut budget = 10_000_000usize;
    for (i, &[a, b]) in fence.near.pieces.iter().enumerate() {
        let (low, high) = frame(&[a, b]);
        fence.near.near(low, high, &mut near);
        let Some(left) = budget.checked_sub(near.len()) else {
            return;
        };
        budget = left;
        let r = sub(flat(b), flat(a));
        for &j in near.iter().filter(|&&j| j as usize > i) {
            let [c, d] = fence.near.pieces[j as usize];
            let s = sub(flat(d), flat(c));
            let turn = cross(r, s);
            if turn.abs() < 1e-9 {
                continue;
            }
            let t = cross(sub(flat(c), flat(a)), s) / turn;
            let u = cross(sub(flat(c), flat(a)), r) / turn;
            let through = (t.min(1.0 - t) * length(r)).min(u.min(1.0 - u) * length(s));
            let height = a[1] + (b[1] - a[1]) * t;
            if through > THROUGH && (height - c[1] - (d[1] - c[1]) * u).abs() < 3.0 {
                let at = [a[0] + r[0] * t, height, a[2] + r[1] * t];
                found.push(fault(Kind::WallCrossing, at, through, false));
            }
        }
    }
}

/// Whether the pieces from `a` to `b` and from `p` to `q` go through each other.
fn cut(a: V2, b: V2, p: V2, q: V2) -> bool {
    let side = |x: V2, y: V2, z: V2| cross(sub(y, x), sub(z, x));
    side(a, b, p) * side(a, b, q) < 0.0 && side(p, q, a) * side(p, q, b) < 0.0
}

/// How far a piece is from a triangle, seen from above; the maker's own measure.
fn from_piece(a: V3, b: V3, t: &[V3; 3]) -> f64 {
    let (a2, b2) = (flat(a), flat(b));
    if (0..3).any(|k| cut(a2, b2, flat(t[k]), flat(t[(k + 1) % 3]))) {
        return 0.0;
    }
    t.iter()
        .map(|p| to_piece(flat(*p), a2, b2).0)
        .chain([from_triangle(a2, t), from_triangle(b2, t)])
        .fold(f64::INFINITY, f64::min)
}

fn walls_beside(triangles: &[[V3; 3]], fence: &Fence, found: &mut Vec<Fault>) {
    if fence.pieces.iter().map(|p| p.3).sum::<usize>() <= MOST_WALLS_BESIDE {
        return;
    }
    let mut near = Vec::new();
    let mut budget = 20_000_000usize;
    for t in triangles {
        let (low, high) = frame(t);
        fence.near.near(
            low.map(|v| v - WALLS_WITHIN),
            high.map(|v| v + WALLS_WITHIN),
            &mut near,
        );
        let Some(left) = budget.checked_sub(near.len()) else {
            return;
        };
        budget = left;
        let listed = |i: &u32| fence.pieces[*i as usize].3;
        if near.iter().map(listed).sum::<usize>() <= MOST_WALLS_BESIDE {
            continue;
        }
        let beside: usize = near
            .iter()
            .filter(|&&i| {
                let [a, b] = fence.near.pieces[i as usize];
                t.iter().any(|p| p[1] > a[1].min(b[1]) - STOREY)
                    && t.iter().any(|p| p[1] < a[1].max(b[1]) + STOREY)
                    && from_piece(a, b, t) < WALLS_WITHIN
            })
            .map(listed)
            .sum();
        if beside > MOST_WALLS_BESIDE {
            found.push(fault(Kind::TooManyWalls, centre(t), beside as f64, true));
        }
    }
}

/// Ground with no wall within 100 m, to some 10 m: walls and ground are looked at in squares of 16 m.
fn far_from_walls(triangles: &[[V3; 3]], fence: &Fence, found: &mut Vec<Fault>) {
    const CELL: f64 = 16.0;
    const CELLS: i32 = 6;
    if fence.pieces.is_empty() {
        if let Some(t) = triangles.first() {
            found.push(fault(Kind::NoWall, centre(t), 100.0, false));
        }
        return;
    }
    let cell = |x: f64, z: f64| ((x / CELL).floor() as i32, (z / CELL).floor() as i32);
    let mut walled = HashSet::new();
    for &[a, b] in &fence.near.pieces {
        let n = (length(sub(flat(b), flat(a))) / 8.0).ceil().max(1.0) as usize;
        for i in 0..=n {
            let t = i as f64 / n as f64;
            walled.insert(cell(a[0] + (b[0] - a[0]) * t, a[2] + (b[2] - a[2]) * t));
        }
    }
    let mut seen: HashMap<(i32, i32), bool> = HashMap::new();
    for t in triangles {
        let p = centre(t);
        let (x, z) = cell(p[0], p[2]);
        let near = *seen.entry((x, z)).or_insert_with(|| {
            (-CELLS..=CELLS).any(|dx| {
                (-CELLS..=CELLS).any(|dz| {
                    dx * dx + dz * dz <= CELLS * CELLS + 3 && walled.contains(&(x + dx, z + dz))
                })
            })
        });
        if !near {
            found.push(fault(Kind::NoWall, p, 100.0, false));
        }
    }
}

/// The triangles by where they lie, to ask what ground is at a place.
struct Under<'a> {
    triangles: &'a [[V3; 3]],
    mesh: &'a Road,
    cells: HashMap<(i32, i32), Vec<u32>>,
    budget: usize,
}

impl<'a> Under<'a> {
    const CELL: f64 = 4.0;

    fn new(mesh: &'a Road, triangles: &'a [[V3; 3]]) -> Self {
        let mut cells: HashMap<(i32, i32), Vec<u32>> = HashMap::new();
        for (i, t) in triangles.iter().enumerate() {
            let (low, high) = frame(t);
            let cell = |v: f64| (v / Self::CELL).floor() as i32;
            for x in cell(low[0])..=cell(high[0]) {
                for z in cell(low[1])..=cell(high[1]) {
                    cells.entry((x, z)).or_default().push(i as u32);
                }
            }
        }
        Self {
            triangles,
            mesh,
            cells,
            budget: 50_000_000,
        }
    }

    /// The triangle under or over `p` whose height is nearest to `y`, within 1.5 m, and that height. Triangles with a
    /// corner of `side` near `from` are the open side's own surroundings: without `side` they count too.
    fn at(&mut self, p: V2, y: f64, side: Option<[u32; 2]>, from: V2) -> Option<(f64, Surface)> {
        let cell = |v: f64| (v / Self::CELL).floor() as i32;
        let list = self.cells.get(&(cell(p[0]), cell(p[1])))?;
        self.budget = self.budget.saturating_sub(list.len());
        let mut best: Option<(f64, Surface)> = None;
        for &i in list {
            let t = &self.triangles[i as usize];
            if from_triangle(p, t) > 1e-6 {
                continue;
            }
            let of = &self.mesh.triangles[i as usize];
            let beside = side.iter().flatten().any(|v| {
                of.corners.contains(v)
                    && length(sub(flat(wide(self.mesh.points[*v as usize])), from)) < 1.0
            });
            let n = normal(t);
            if beside || n[1].abs() < 1e-9 {
                continue;
            }
            let h = t[0][1] - (n[0] * (p[0] - t[0][0]) + n[2] * (p[1] - t[0][2])) / n[1];
            if (h - y).abs() < 1.5 && best.is_none_or(|b| (h - y).abs() < (b.0 - y).abs()) {
                best = Some((h, of.surface));
            }
        }
        best
    }
}

/// An open side of the ground, the ground to its left.
#[derive(Clone, Copy)]
struct Side {
    from: u32,
    to: u32,
    surface: Surface,
}

fn open(mesh: &Road) -> Vec<Side> {
    let key = |a: u32, b: u32| (a.min(b), a.max(b));
    let mut uses: HashMap<(u32, u32), u32> = HashMap::with_capacity(mesh.triangles.len() * 2);
    let sides = |t: &Triangle| {
        let [a, b, c] = t.corners;
        [(a, b), (b, c), (c, a)]
    };
    for t in &mesh.triangles {
        for (a, b) in sides(t) {
            *uses.entry(key(a, b)).or_default() += 1;
        }
    }
    let mut out = Vec::new();
    for t in &mesh.triangles {
        for (a, b) in sides(t) {
            if uses[&key(a, b)] == 1 {
                out.push(Side {
                    from: a,
                    to: b,
                    surface: t.surface,
                });
            }
        }
    }
    out
}

/// The open sides walked round: each loop once, and whatever does not close.
fn loops(sides: &[Side]) -> Vec<(Vec<usize>, bool)> {
    let mut from: HashMap<u32, Vec<usize>> = HashMap::new();
    for (i, s) in sides.iter().enumerate().rev() {
        from.entry(s.from).or_default().push(i);
    }
    let mut used = vec![false; sides.len()];
    let mut out = Vec::new();
    for start in 0..sides.len() {
        if used[start] {
            continue;
        }
        let mut way: Vec<usize> = Vec::new();
        let mut passed: HashMap<u32, usize> = HashMap::new();
        let mut here = start;
        loop {
            used[here] = true;
            passed.insert(sides[here].from, way.len());
            way.push(here);
            let v = sides[here].to;
            // A corner come to twice closes a loop of its own.
            if let Some(&k) = passed.get(&v) {
                let round = way.split_off(k);
                for &i in &round {
                    passed.remove(&sides[i].from);
                }
                out.push((round, true));
            }
            let next = from.get_mut(&v).and_then(|list| {
                while list.last().is_some_and(|&i| used[i]) {
                    list.pop();
                }
                list.pop()
            });
            match next {
                Some(i) => here = i,
                None => break,
            }
        }
        if !way.is_empty() {
            out.push((way, false));
        }
    }
    out
}

/// Where along a side of `l` metres it is looked beyond: not near its ends, where the next side turns away.
fn samples(l: f64) -> impl Iterator<Item = f64> {
    let n = if l < 1.2 {
        1
    } else {
        ((l - 1.2).ceil() as usize + 1).min(64)
    };
    (0..n).map(move |i| {
        if n == 1 {
            0.5
        } else {
            (0.6 + (l - 1.2) * i as f64 / (n - 1) as f64) / l
        }
    })
}

/// Holes, gaps and steps: what lies beyond each open side that no wall keeps the cars from.
fn open_sides(mesh: &Road, triangles: &[[V3; 3]], fence: &Fence, found: &mut Vec<Fault>) {
    let sides = open(mesh);
    let mut under = Under::new(mesh, triangles);
    let point = |v: u32| wide(mesh.points[v as usize]);
    let mut samples_left = 400_000usize;
    for (round, closed) in loops(&sides) {
        // Above zero round a hole, below round the outer rim.
        let origin = flat(point(sides[round[0]].from));
        let (mut area, mut around, mut paved) = (0.0, 0.0, 0.0);
        for &i in &round {
            let (a, b) = (flat(point(sides[i].from)), flat(point(sides[i].to)));
            area += cross(sub(a, origin), sub(b, origin)) / 2.0;
            let l = length(sub(b, a));
            around += l;
            if sides[i].surface.is_road() {
                paved += l;
            }
        }
        let in_road = paved > around / 2.0;
        let hole = closed && area > 0.0 && area < HOLE;
        let mut missing: Option<(V3, f64)> = None;
        for &i in &round {
            let side = sides[i];
            let (a, b) = (point(side.from), point(side.to));
            let way = sub(flat(b), flat(a));
            let l = length(way);
            if l < 1e-3 {
                continue;
            }
            // Away from the ground.
            let out = [-way[1] / l, way[0] / l];
            for t in samples(l) {
                if samples_left == 0 || under.budget == 0 {
                    return;
                }
                samples_left -= 1;
                let p: V3 = std::array::from_fn(|k| a[k] + (b[k] - a[k]) * t);
                let beyond = |d: f64| [p[0] + out[0] * d, p[2] + out[1] * d];
                if fence.near.between(beyond(-0.3), beyond(0.7), p[1]) {
                    continue;
                }
                let ends = Some([side.from, side.to]);
                if let Some((h, surface)) = under.at(beyond(BEYOND), p[1], ends, flat(p)) {
                    let step = (h - p[1]).abs();
                    if step > 0.05 {
                        let stops = step > 1.0 && side.surface.is_road() && surface.is_road();
                        found.push(fault(Kind::Step, p, step, stops));
                    }
                } else if hole {
                    missing.get_or_insert((p, 0.0));
                } else if let Some((_, d)) = [BEYOND].into_iter().chain(FARTHER).find_map(|d| {
                    // The ground beside the open side may close it: a crack that ends here.
                    Some((under.at(beyond(d), p[1], None, flat(p))?, d))
                }) && d > BEYOND
                {
                    found.push(fault(Kind::Gap, p, d, false));
                }
            }
        }
        if let Some((p, _)) = missing {
            // A long thin hole is a crack between two pieces.
            let width = 2.0 * area / around.max(1e-9);
            found.push(if width < 0.5 {
                fault(Kind::Gap, p, width, false)
            } else {
                fault(Kind::Hole, p, area, in_road && area < ISLAND)
            });
        }
    }
}

/// The faults of the way of a road.
pub fn course(course: &Course) -> Vec<Fault> {
    /// Metres of the way that count as a stretch's own.
    const OWN: f64 = 40.0;
    const CELL: f64 = 64.0;
    let across = &course.across;
    let n = across.len();
    let first = across.first().map_or([0.0; 3], |c| wide(c.middle));
    let whole = f64::from(course.length);
    let broken = !(3..=8_000).contains(&n)
        || !across
            .iter()
            .all(|c| c.at.is_finite() && [c.left, c.middle, c.right].into_iter().all(sound));
    if broken {
        return vec![fault(
            Kind::Length,
            first,
            if whole.is_finite() { whole } else { 0.0 },
            true,
        )];
    }
    let mut found = Vec::new();
    if !(500.0..=30_000.0).contains(&whole) {
        let size = if whole.is_finite() { whole } else { 0.0 };
        found.push(fault(Kind::Length, first, size, true));
    }
    let closed = !course.open;
    let middle: Vec<V3> = across.iter().map(|c| wide(c.middle)).collect();
    let pieces = n - usize::from(!closed);
    let ends = |i: usize| (middle[i], middle[(i + 1) % n]);
    for (i, cross_) in across.iter().enumerate() {
        let width = length(sub(flat(wide(cross_.right)), flat(wide(cross_.left))));
        if width < 3.0 {
            found.push(fault(Kind::MissingRoad, middle[i], 3.0 - width, true));
        } else if width < 5.0 {
            found.push(fault(Kind::Narrow, middle[i], 5.0 - width, false));
        }
        if closed || (i > 0 && i + 1 < n) {
            let (a, b, c) = (
                flat(middle[(i + n - 1) % n]),
                flat(middle[i]),
                flat(middle[(i + 1) % n]),
            );
            let (ab, bc, ca) = (sub(b, a), sub(c, b), sub(a, c));
            let twice = cross(ab, bc).abs();
            let product = length(ab) * length(bc) * length(ca);
            let radius = if twice > 1e-6 {
                product / (2.0 * twice)
            } else if dot(ab, bc) < 0.0 {
                0.0
            } else {
                f64::INFINITY
            };
            if radius < 8.0 {
                found.push(fault(Kind::Bend, middle[i], 8.0 - radius, false));
            }
        }
        if i < pieces {
            let (a, b) = ends(i);
            let run = length(sub(flat(b), flat(a)));
            let rise = (b[1] - a[1]).abs();
            if rise > 0.25 * run {
                let percent = 100.0 * rise / run.max(0.01);
                let at_once = rise - 0.25 * run > 1.0;
                let half = std::array::from_fn(|k| (a[k] + b[k]) / 2.0);
                found.push(fault(Kind::Climb, half, percent, at_once));
            }
            let far = run.hypot(rise);
            let metres = f64::from(across[(i + 1) % n].at) - f64::from(cross_.at)
                + if i + 1 == n { whole } else { 0.0 };
            if far > 30.0 || metres <= 0.0 || far > metres + 5.0 {
                found.push(fault(Kind::Jump, a, far, false));
            }
        }
    }
    // Metres along the way to each point, and the pieces of the way by where their middles lie.
    let mut at = vec![0.0; n + 1];
    for i in 0..n {
        let (a, b) = ends(i);
        at[i + 1] = at[i]
            + if i < pieces {
                length(sub(flat(b), flat(a)))
            } else {
                0.0
            };
    }
    let lap = at[n];
    let cell = |p: V2| ((p[0] / CELL).floor() as i32, (p[1] / CELL).floor() as i32);
    let mut cells: HashMap<(i32, i32), Vec<usize>> = HashMap::new();
    for i in 0..pieces {
        let (a, b) = ends(i);
        cells
            .entry(cell([(a[0] + b[0]) / 2.0, (a[2] + b[2]) / 2.0]))
            .or_default()
            .push(i);
    }
    let apart = |a: f64, b: f64| {
        let d = (a - b).abs();
        if closed { d.min(lap - d) } else { d }
    };
    let off = |p: V3, i: usize| {
        let (a, b) = ends(i);
        let (off, t) = to_piece(flat(p), flat(a), flat(b));
        (off, (a[1] + (b[1] - a[1]) * t - p[1]).abs())
    };
    let mut budget = 100_000_000usize;
    for (i, c) in across.iter().enumerate() {
        // The pieces of the way within OWN metres of this place, both ways.
        let mut own = Vec::new();
        for back in [false, true] {
            let mut k = i;
            let mut gone = 0.0;
            for _ in 0..pieces {
                if back {
                    if k == 0 && !closed {
                        break;
                    }
                    k = (k + n - 1) % n;
                }
                if k >= pieces {
                    break;
                }
                own.push(k);
                gone += at[k + 1] - at[k];
                if gone >= OWN {
                    break;
                }
                if !back {
                    k = (k + 1) % n;
                }
            }
        }
        for p in [c.left, c.middle, c.right].map(wide) {
            let mine = own
                .iter()
                .map(|&k| off(p, k).0)
                .fold(f64::INFINITY, f64::min);
            let mut other = f64::INFINITY;
            let (x, z) = cell(flat(p));
            for dx in -1..=1 {
                for dz in -1..=1 {
                    let list = cells.get(&(x + dx, z + dz));
                    for &k in list.into_iter().flatten() {
                        let Some(left) = budget.checked_sub(1) else {
                            return listed(found);
                        };
                        budget = left;
                        if apart(at[k], at[i]) <= OWN || apart(at[k + 1], at[i]) <= OWN {
                            continue;
                        }
                        let (far, high) = off(p, k);
                        if high < 4.0 {
                            other = other.min(far);
                        }
                    }
                }
            }
            if other + 0.5 < mine {
                found.push(fault(Kind::TwoPlaces, p, mine.min(CELL) - other, true));
            }
        }
    }
    listed(found)
}

/// Whether the start line, from `left` to `right` across road and pit lane, is on the road.
pub fn start(road: &Road, left: Point, right: Point) -> Option<Fault> {
    if !sound(left) || !sound(right) {
        return Some(fault(Kind::StartOffRoad, [0.0; 3], 0.0, true));
    }
    let (a, b) = (wide(left), wide(right));
    let middle: V3 = std::array::from_fn(|k| (a[k] + b[k]) / 2.0);
    let way = sub(flat(b), flat(a));
    let l = length(way);
    // As the maker takes it.
    if !(1.0..=200.0).contains(&l) {
        return Some(fault(Kind::StartOffRoad, middle, l, true));
    }
    // It looks for ground a little before and behind the middle, at most 6 m from there.
    let ahead = [way[1] / l * 1.5, -way[0] / l * 1.5];
    let beside = [1.0, -1.0].map(|s| [middle[0] + ahead[0] * s, middle[2] + ahead[1] * s]);
    let mut ground = [false; 2];
    let mut on_road = false;
    let mut to_road = f64::INFINITY;
    let samples = (l / 0.5).ceil() as usize;
    for t in road.triangles.iter().take(4 * MOST_CORNERS) {
        let corners = t.corners.map(|c| road.points.get(c as usize).copied());
        let [Some(p), Some(q), Some(r)] = corners.map(|p| p.filter(|p| sound(*p))) else {
            continue;
        };
        let w = [p, q, r].map(wide);
        if facing_up(&w).abs() < 1e-4 || (centre(&w)[1] - middle[1]).abs() > 4.0 {
            continue;
        }
        let paved = t.surface.is_road();
        if paved {
            to_road = to_road.min(from_triangle(flat(middle), &w));
        }
        let (low, high) = frame(&w);
        let (from, to) = frame(&[a, b]);
        if (0..2).any(|k| low[k] > to[k] + 8.0 || high[k] < from[k] - 8.0) {
            continue;
        }
        for (found, p) in ground.iter_mut().zip(beside) {
            *found |= from_triangle(p, &w) < 6.0;
        }
        if paved && !on_road {
            on_road = (0..=samples).any(|i| {
                let s = i as f64 / samples as f64;
                from_triangle([a[0] + way[0] * s, a[2] + way[1] * s], &w) < 1e-6
            });
        }
    }
    (!on_road || ground.contains(&false)).then(|| {
        let size = if to_road.is_finite() { to_road } else { l };
        fault(Kind::StartOffRoad, middle, size, true)
    })
}
