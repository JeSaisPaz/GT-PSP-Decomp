//! The game's road, a file of the kind `RNW4`: triangles found through a tree, walls, the checkpoints a lap is
//! counted by, the start grid. What the game asks it is written again in [`crate::query`].

use crate::bytes::Bytes;
use crate::course::{Sideways, Way, sideways};
use crate::geom::{V2, V3, along, cross, distance, dot, flat, length, sub, wide};
use crate::ground::{Ground, Walls};
use crate::join::from_triangle;
use crate::road::{Fault, Road, Wall};
use std::collections::{BTreeSet, HashMap};

/// Between two checkpoints there are at most so many metres, and the road is at most so far off the line between them.
const APART: f64 = 20.0;
const OFF: f64 = 0.1;
/// A checkpoint reaches so far beyond the ground, or into the ground of another stretch.
const BEYOND: f64 = 2.5;
/// Cars look for walls within this of a triangle, seen from above.
const WALLS_WITHIN: f64 = 8.0;
const STOREY: f64 = 4.0;
/// Numbers of walls and checkpoints have a sign, and so has the length of the checkpoints' list.
const MOST_LISTED: usize = 32_767;
const HEAD: usize = 0xc0;

/// Which places of a [`Way`] matter. On an open road the game's metre 0 is the finish: behind it comes the run-off,
/// then the road from its beginning.
#[derive(Debug, Clone, Copy)]
pub struct Marks {
    pub start: usize,
    /// Of an open road.
    pub finish: Option<usize>,
}

pub struct Checkpoint {
    pub left: V3,
    pub middle: V3,
    pub right: V3,
    /// Metres from the start line of a ring or from the finish of an open road.
    pub at: f64,
}

/// A place of the grid and the way the car looks there.
#[derive(Debug, Clone, Copy)]
pub struct Stand {
    pub at: V3,
    pub ahead: V2,
}

pub struct Made {
    pub bytes: Vec<u8>,
    /// The whole way round, as the game measures it.
    pub length: f64,
}

/// `road` has to be joined ([`crate::join::mesh`]) and `ground` made of it.
pub fn make(
    road: &Road,
    ground: &Ground,
    walls: &[Wall],
    way: &Way,
    marks: Marks,
    grid: &[Stand],
) -> Result<Made, Fault> {
    let limit = |n: usize, most: usize, what: &str| {
        if n <= most {
            Ok(())
        } else {
            Err(Fault::new(format!(
                "The road has {n} {what}. The game takes {most}."
            )))
        }
    };
    limit(road.points.len(), 65_535, "corners")?;
    limit(road.triangles.len(), 65_535, "triangles")?;
    let reachable = ground.reachable(way.points[marks.start]);
    let chains = chains(ground, walls, &reachable);
    let (checks, length) = checkpoints(ground, way, marks, &chains, &reachable)?;
    limit(checks.len(), MOST_LISTED, "checkpoints")?;

    let triangles: Vec<[V3; 3]> = road
        .triangles
        .iter()
        .map(|t| t.corners.map(|c| wide(road.points[c as usize])))
        .collect();
    let edge = |axis: usize, high: bool| {
        let all = road.points.iter().map(|p| f64::from(p[axis]));
        let room = if axis == 1 { 8.0 } else { 1.0 };
        if high {
            all.fold(f64::NEG_INFINITY, f64::max).ceil() + room
        } else {
            all.fold(f64::INFINITY, f64::min).floor() - room
        }
    };
    let (low, high): (V3, V3) = (
        std::array::from_fn(|a| edge(a, false)),
        std::array::from_fn(|a| edge(a, true)),
    );
    let tree = Tree::new(&triangles, low, high);
    let cells = Cells::new(&triangles);
    let beside = beside(&triangles, &cells, &checks, marks.finish.is_some());
    let mut checks_listed = Lists::new(checks.len());
    let leaves: Vec<(usize, usize, usize)> = tree
        .leaves
        .iter()
        .map(|leaf| {
            let near: BTreeSet<u16> = leaf
                .iter()
                .flat_map(|&t| beside[usize::from(t)].iter().copied())
                .collect();
            let near: Vec<u16> = near.into_iter().collect();
            (leaf.len(), near.len(), checks_listed.place(&near))
        })
        .collect();
    limit(
        checks_listed.all.len(),
        MOST_LISTED,
        "checkpoints in its lists",
    )?;

    let corners: Vec<V3> = chains.iter().flatten().copied().collect();
    limit(corners.len(), MOST_LISTED, "corners of walls")?;
    let mut walls_listed = Lists::new(corners.len());
    let near = walls_near(&triangles, &cells, &chains);
    let mut wall_lists = Vec::with_capacity(triangles.len());
    for (near, t) in near.iter().zip(&triangles) {
        if near.len() > 255 {
            let text = "There are more than 255 pieces of wall beside one triangle of the road. Make the triangle smaller or the wall simpler.";
            return Err(Fault::at(text, t[0]));
        }
        wall_lists.push(walls_listed.place(near) as u32 | (near.len() as u32) << 24);
    }
    limit(
        walls_listed.all.len(),
        (1 << 24) - 1,
        "pieces of wall in its lists",
    )?;

    let mut b = Bytes::zeros(HEAD);
    let mut place = [0; 16];
    let [
        sections,
        stands,
        checked,
        listed,
        points,
        faces,
        nodes,
        groups,
        wall,
        wall_list,
        pits,
        ..,
    ] = &mut place;
    *sections = b.align(16);
    // Two sector times, at a third and two thirds of the lap; an open road has none.
    let splits = if marks.finish.is_some() { 0 } else { 2 };
    if splits > 0 {
        b.u32(splits)
            .u32(*sections as u32 + 16)
            .u32(0)
            .u32(0)
            .floats(&[(length / 3.0) as f32, (length * 2.0 / 3.0) as f32]);
    }
    *stands = b.align(16);
    for s in grid {
        b.floats(&s.at.map(|v| v as f32))
            .floats(&[libm::atan2(s.ahead[0], s.ahead[1]) as f32]);
    }
    *checked = b.align(16);
    for c in &checks {
        [c.left, c.middle, c.right]
            .iter()
            .for_each(|p| _ = b.floats(&p.map(|v| v as f32)));
        b.floats(&[c.at as f32]);
    }
    *listed = b.align(16);
    checks_listed.all.iter().for_each(|v| _ = b.u16(*v));
    *points = b.align(16);
    for p in &road.points {
        // No lamp reaches it, all of the sun and half of the sky.
        b.floats(p).0.extend([0xff, 0xff, 255, 127]);
    }
    *faces = b.len();
    let mut kinds = 0u32;
    for (t, list) in road.triangles.iter().zip(&wall_lists) {
        t.corners.iter().for_each(|&c| _ = b.u16(c as u16));
        b.0.extend([t.surface as u8, 0]);
        b.u32(*list);
        kinds |= 1 << t.surface as u32;
    }
    *nodes = b.len();
    b.0.extend(&tree.nodes);
    *groups = b.align(16);
    let mut leaf_at = b.len() + 16 * tree.leaves.len();
    for (n, near, first) in leaves {
        b.u16(n as u16)
            .u16(near as u16)
            .u16(first as u16)
            .u16(0)
            .u32(leaf_at as u32)
            .u32(0);
        leaf_at += 2 * n;
    }
    tree.leaves.iter().flatten().for_each(|t| _ = b.u16(*t));
    *wall = b.align(16);
    for chain in &chains {
        for (i, p) in chain.iter().enumerate() {
            let n = chain.len() as i16;
            let link = if i == 0 {
                n
            } else if i + 1 == chain.len() {
                -n
            } else {
                0
            };
            b.floats(&p.map(|v| v as f32)).u16(link as u16).u16(0);
        }
    }
    *wall_list = b.align(16);
    walls_listed.all.iter().for_each(|v| _ = b.u16(*v));
    *pits = b.align(16);
    let size = b.len() as u32;
    b.put(0, b"RNW4");
    b.put_u32(8, &[size, 0, 4]);
    // Whoever stands beyond this metre on the grid of an open road is on lap 1 from the beginning.
    let begin = marks
        .finish
        .map_or(0.0, |_| metre_of(way, marks, marks.start, length) - 100.0);
    b.put_floats(0x14, &[length as f32, begin as f32, 0.0]);
    b.put_floats(
        0x20,
        &[low, high]
            .concat()
            .iter()
            .map(|v| *v as f32)
            .collect::<Vec<_>>(),
    );
    let counts = [
        usize::from(splits > 0),
        grid.len(),
        checks.len(),
        checks_listed.all.len(),
        0,
        0,
        0,
        road.points.len(),
        road.triangles.len(),
        tree.leaves.len(),
        tree.depth,
        corners.len(),
    ];
    b.put_u16(0x38, &counts.map(|n| n as u16));
    let at = |p: &usize| *p as u32;
    b.put_u32(
        0x58,
        &[
            at(sections),
            at(stands),
            at(checked),
            at(listed),
            at(pits),
            at(pits),
            at(pits),
            at(points),
            at(faces),
            at(groups),
            at(nodes),
            at(wall),
        ],
    );
    b.put_u32(
        0x88,
        &[
            walls_listed.all.len() as u32,
            at(wall_list),
            at(pits),
            kinds,
            0,
            size,
        ],
    );
    Ok(Made { bytes: b.0, length })
}

/// The game's metre of a place of the way.
pub fn metre_of(way: &Way, marks: Marks, place: usize, length: f64) -> f64 {
    let at = along(&way.points, way.closed).0;
    let from = at[marks.finish.unwrap_or(marks.start)];
    (at[place] - from).rem_euclid(length)
}

/// Walls as closed walks with the road on their right. A wall that is open is walked there and back.
fn chains(ground: &Ground, walls: &[Wall], reachable: &[bool]) -> Vec<Vec<V3>> {
    let mut out = Vec::new();
    for wall in walls {
        let mut points: Vec<V3> = Vec::with_capacity(wall.points.len());
        for p in wall.points.iter().copied().map(wide) {
            if points.last().is_none_or(|l| distance(*l, p) > 0.01) {
                points.push(p);
            }
        }
        if points.len() < 2 {
            continue;
        }
        if !wall.closed || points.len() == 2 {
            let back: Vec<V3> = points[1..points.len() - 1].iter().rev().copied().collect();
            points.extend(back);
            out.push(points);
            continue;
        }
        if distance(points[0], points[points.len() - 1]) <= 0.01 {
            points.pop();
        }
        let next = |i: usize| points[(i + 1) % points.len()];
        let (mut inside, mut whole, mut round) = (0.0, 0.0, 0.0);
        for (i, &p) in points.iter().enumerate() {
            let q = next(i);
            let way = sub(flat(q), flat(p));
            let l = length(way);
            round += cross(flat(p), flat(q));
            if l < 1e-6 {
                continue;
            }
            whole += l;
            let right = [way[1] / l, -way[0] / l];
            for out in [1.0, 2.0, 3.0] {
                for side in [1.0, -1.0] {
                    let at = [
                        (p[0] + q[0]) / 2.0 + right[0] * out * side,
                        (p[2] + q[2]) / 2.0 + right[1] * out * side,
                    ];
                    if ground
                        .near(at, (p[1] + q[1]) / 2.0, 2.0)
                        .is_some_and(|i| reachable[i as usize])
                    {
                        inside += l * side;
                    }
                }
            }
        }
        // With ground on both sides it stands around an island: the road is outside.
        if if f64::abs(inside) > 0.35 * whole {
            inside < 0.0
        } else {
            round < 0.0
        } {
            points.reverse();
        }
        out.push(points);
    }
    out
}

/// How often a ring goes round a point.
fn winding(ring: &[V3], p: V3) -> f64 {
    let mut sum = 0.0;
    for (i, a) in ring.iter().enumerate() {
        let (u, v) = (
            sub(flat(*a), flat(p)),
            sub(flat(ring[(i + 1) % ring.len()]), flat(p)),
        );
        sum += libm::atan2(cross(u, v), dot(u, v));
    }
    (sum / std::f64::consts::TAU).round().abs()
}

/// The walls the road runs along all the way. A pit wall is long too, but the road does not go round it.
fn long_walls(way: &Way, chains: &[Vec<V3>]) -> Result<Walls, Fault> {
    let whole = along(&way.points, way.closed).1;
    let some = |of: &[V3], n: usize| {
        of.iter()
            .step_by((of.len() / n).max(1))
            .copied()
            .collect::<Vec<_>>()
    };
    let ring = some(&way.points, 2500);
    let mut pieces = Vec::new();
    for chain in chains {
        if along(chain, true).1 <= 0.3 * whole {
            continue;
        }
        let mean = |ring: &[V3], of: &[V3]| {
            let of = some(of, 200);
            of.iter().map(|p| winding(ring, *p)).sum::<f64>() / of.len() as f64
        };
        if mean(&some(chain, 2500), &way.points).max(if way.closed {
            mean(&ring, chain)
        } else {
            0.0
        }) > 0.15
        {
            pieces.extend((0..chain.len()).map(|i| [chain[i], chain[(i + 1) % chain.len()]]));
        }
    }
    Walls::of(pieces)
}

/// Where a line sideways comes nearer to another stretch of the road than to its own. Two stretches over the same
/// ground would give a car the wrong place on the lap, as in the inside of a hairpin.
fn own_side(way: &Way, i: usize, sign: f64, near: &HashMap<(i32, i32), Vec<u32>>) -> f64 {
    // As if hills were twice as high, so that a road below a bridge is another place.
    let high = |p: V3| [p[0], 2.0 * p[1], p[2]];
    let p = high(way.points[i]);
    let (cx, cz) = cell(flat(p));
    let mut end = f64::INFINITY;
    for x in cx - 2..=cx + 2 {
        for z in cz - 2..=cz + 2 {
            for &j in near.get(&(x, z)).into_iter().flatten() {
                let q = high(way.points[j as usize]);
                let d: V3 = std::array::from_fn(|k| p[k] - q[k]);
                let nearing = sign * (d[0] * way.right[i][0] + d[2] * way.right[i][1]);
                // Where |d + right t| < t - 1.
                if nearing < -1.0 {
                    end = end
                        .min((d.iter().map(|v| v * v).sum::<f64>() - 1.0) / (-2.0 * nearing - 2.0));
                }
            }
        }
    }
    end
}

const CELL: f64 = 80.0;

fn cell(p: V2) -> (i32, i32) {
    ((p[0] / CELL).floor() as i32, (p[1] / CELL).floor() as i32)
}

fn checkpoints(
    ground: &Ground,
    way: &Way,
    marks: Marks,
    chains: &[Vec<V3>],
    reachable: &[bool],
) -> Result<(Vec<Checkpoint>, f64), Fault> {
    let n = way.points.len();
    let walls = long_walls(way, chains)?;
    let mut near: HashMap<(i32, i32), Vec<u32>> = HashMap::new();
    way.points
        .iter()
        .enumerate()
        .for_each(|(i, p)| near.entry(cell(flat(*p))).or_default().push(i as u32));
    let how = Sideways {
        road: false,
        step: 0.5,
        limit: 75.0,
        gap: 18.0,
    };
    let reach = |sign: f64| -> Vec<f64> {
        (0..n)
            .map(|i| {
                let far = sideways(
                    ground,
                    &walls,
                    way.points[i],
                    way.right[i],
                    sign,
                    &how,
                    |g| reachable[g as usize],
                )
                .0;
                far.min(own_side(way, i, sign, &near)) + BEYOND
            })
            .collect()
    };
    let (left, right) = (reach(-1.0), reach(1.0));
    // Which places get one: as few as follow the road.
    let ends = match marks.finish {
        None => vec![0, n],
        Some(finish) => vec![0, finish, n - 1],
    };
    let point = |i: usize| way.points[i % n];
    let mut picked = vec![0];
    for part in ends.windows(2) {
        let mut i = part[0];
        while i < part[1] {
            let mut j = i + 1;
            while j < part[1] {
                let (a, b) = (point(i), point(j + 1));
                let far = distance(a, b);
                let straight = (i + 1..=j).all(|k| {
                    let t = (0..3)
                        .map(|x| (point(k)[x] - a[x]) * (b[x] - a[x]))
                        .sum::<f64>()
                        / (far * far).max(1e-9);
                    distance(point(k), std::array::from_fn(|x| a[x] + (b[x] - a[x]) * t)) <= OFF
                });
                if far > APART || !straight {
                    break;
                }
                j += 1;
            }
            picked.push(j);
            i = j;
        }
    }
    if way.closed {
        picked.pop(); // the start line again
    }
    let k = picked.len();
    let following = |a: usize| {
        if a + 1 < k {
            Some(a + 1)
        } else {
            way.closed.then_some(0)
        }
    };
    let widest = |of: &[f64]| -> Vec<f64> {
        (0..k)
            .map(|a| {
                let from = if a > 0 {
                    picked[a - 1] as isize
                } else if way.closed {
                    picked[k - 1] as isize - n as isize
                } else {
                    0
                };
                let to = if a + 1 < k {
                    picked[a + 1]
                } else {
                    picked[a] + usize::from(way.closed) * (n - picked[a])
                };
                (from..=to as isize)
                    .map(|i| of[i.rem_euclid(n as isize) as usize])
                    .fold(0.0, f64::max)
            })
            .collect()
    };
    let (mut left, mut right) = (widest(&left), widest(&right));
    let end = |a: usize, out: f64| -> V3 {
        let (p, r) = (way.points[picked[a]], way.right[picked[a]]);
        [p[0] + r[0] * out, p[1], p[2] + r[1] * out]
    };
    // No two may cross in the inside of a bend.
    let mut rounds = 0;
    loop {
        let mut crossed = None;
        for a in 0..k {
            let Some(b) = following(a) else { continue };
            let go = [
                way.ahead[picked[a]][0] + way.ahead[picked[b]][0],
                way.ahead[picked[a]][1] + way.ahead[picked[b]][1],
            ];
            for (out, sign) in [(&mut left, -1.0), (&mut right, 1.0)] {
                if dot(
                    sub(flat(end(b, sign * out[b])), flat(end(a, sign * out[a]))),
                    go,
                ) < 0.3
                {
                    out[a] *= 0.95;
                    out[b] *= 0.95;
                    crossed = Some(a);
                }
            }
        }
        let Some(a) = crossed else { break };
        rounds += 1;
        if rounds > 400 {
            return Err(Fault::at(
                "The road bends too sharply here for the game to count the way.",
                way.points[picked[a]],
            ));
        }
    }
    let on_ground = |mut p: V3| {
        if let Some(i) = ground.near(flat(p), p[1], 3.0) {
            p[1] = f64::from(ground.places[i as usize].y);
        }
        p
    };
    let mut out: Vec<Checkpoint> = (0..k)
        .map(|a| Checkpoint {
            left: on_ground(end(a, -left[a])),
            middle: way.points[picked[a]],
            right: on_ground(end(a, right[a])),
            at: 0.0,
        })
        .collect();
    if let Some(finish) = marks.finish {
        let first = picked.iter().position(|&p| p == finish).unwrap_or(0);
        out.rotate_left(first);
        let joint = k - first - 1; // the end of the run-off
        let mut at = 0.0;
        for i in 0..k {
            out[i].at = at;
            // The road's beginning follows at once, wherever it is.
            at += if i == joint {
                0.01
            } else {
                distance(out[i].middle, out[(i + 1) % k].middle)
            };
        }
        return Ok((out, at));
    }
    let mut at = 0.0;
    for i in 0..k {
        out[i].at = at;
        at += distance(out[i].middle, out[(i + 1) % k].middle);
    }
    Ok((out, at))
}

/// The triangles in halves of halves, seen from above.
struct Tree {
    /// One byte a cut: along x or z (upper 2 bits) and where, in 64ths.
    nodes: Vec<u8>,
    leaves: Vec<Vec<u16>>,
    depth: usize,
}

impl Tree {
    const WANTED: usize = 26;
    const DEEPEST: usize = 13;
    /// More than this of all leaves together does not fit into the game.
    const MOST: usize = 2_000_000;

    fn new(triangles: &[[V3; 3]], low: V3, high: V3) -> Self {
        let frames: Vec<[V3; 3]> = triangles
            .iter()
            .map(|t| {
                [
                    std::array::from_fn(|a| t[0][a].min(t[1][a]).min(t[2][a])),
                    std::array::from_fn(|a| t[0][a].max(t[1][a]).max(t[2][a])),
                    std::array::from_fn(|a| (t[0][a] + t[1][a] + t[2][a]) / 3.0),
                ]
            })
            .collect();
        let mut depth = (triangles.len() / Self::WANTED).max(2).ilog2() as usize;
        loop {
            let mut tree = Self {
                nodes: Vec::new(),
                leaves: Vec::new(),
                depth,
            };
            tree.cut(
                &frames,
                (0..triangles.len() as u32).map(|i| i as u16).collect(),
                low,
                high,
                depth,
            );
            let all: usize = tree.leaves.iter().map(Vec::len).sum();
            if all <= Self::WANTED * tree.leaves.len() || depth >= Self::DEEPEST || all > Self::MOST
            {
                return tree;
            }
            depth += 1;
        }
    }

    fn cut(&mut self, frames: &[[V3; 3]], of: Vec<u16>, low: V3, high: V3, left: usize) {
        if left == 0 {
            self.leaves.push(of);
            return;
        }
        let frame = |i: &u16| &frames[usize::from(*i)];
        let span = |a: usize| {
            let ends = of
                .iter()
                .map(frame)
                .fold((f64::INFINITY, f64::NEG_INFINITY), |(l, h), f| {
                    (l.min(f[0][a]), h.max(f[1][a]))
                });
            ends.1 - ends.0
        };
        let axis = if !of.is_empty() && span(2) >= span(0) {
            2
        } else {
            0
        };
        let mut middles: Vec<f64> = of
            .iter()
            .map(|i| frame(i)[2][axis].clamp(low[axis], high[axis]))
            .collect();
        middles.sort_unstable_by(f64::total_cmp);
        let at = if middles.is_empty() {
            (low[axis] + high[axis]) / 2.0
        } else {
            (middles[(middles.len() - 1) / 2] + middles[middles.len() / 2]) / 2.0
        };
        let part = (((at - low[axis]) / (high[axis] - low[axis]) * 64.0) as i64).clamp(0, 63) as u8;
        self.nodes.push(part | (axis as u8) << 6);
        let at = low[axis] + (high[axis] - low[axis]) * (f64::from(part) + 0.5) / 64.0;
        // A little of both sides lies in both, for the game's own sums.
        let below = of
            .iter()
            .copied()
            .filter(|i| frame(i)[0][axis] < at + 0.02)
            .collect();
        let above = of
            .iter()
            .copied()
            .filter(|i| frame(i)[1][axis] >= at - 0.02)
            .collect();
        let (mut top, mut bottom) = (high, low);
        top[axis] = at;
        bottom[axis] = at;
        self.cut(frames, below, low, top, left - 1);
        self.cut(frames, above, bottom, high, left - 1);
    }
}

/// Lists of numbers, one behind the other: first all of them in order, so that most lists are a part of those.
struct Lists {
    all: Vec<u16>,
    known: HashMap<Vec<u16>, usize>,
}

impl Lists {
    fn new(n: usize) -> Self {
        Self {
            all: (0..n).map(|i| i as u16).collect(),
            known: HashMap::new(),
        }
    }

    fn place(&mut self, list: &[u16]) -> usize {
        let Some(&first) = list.first() else { return 0 };
        if list
            .iter()
            .zip(usize::from(first)..)
            .all(|(v, i)| usize::from(*v) == i)
        {
            return usize::from(first);
        }
        if let Some(&at) = self.known.get(list) {
            return at;
        }
        let at = self.all.len();
        self.all.extend(list);
        self.known.insert(list.to_vec(), at);
        at
    }
}

/// Which triangles lie in a square of the ground.
struct Cells(HashMap<(i32, i32), Vec<u16>>);

impl Cells {
    const SIDE: f64 = 16.0;

    fn frame(low: V2, high: V2) -> impl Iterator<Item = (i32, i32)> {
        let cell = |v: f64| (v / Self::SIDE).floor() as i32;
        let z = cell(low[1])..=cell(high[1]);
        (cell(low[0])..=cell(high[0])).flat_map(move |x| z.clone().map(move |z| (x, z)))
    }

    fn new(triangles: &[[V3; 3]]) -> Self {
        let mut cells: HashMap<(i32, i32), Vec<u16>> = HashMap::new();
        for (i, t) in triangles.iter().enumerate() {
            let (low, high) = frame(t);
            Self::frame(low, high).for_each(|c| cells.entry(c).or_default().push(i as u16));
        }
        Self(cells)
    }

    fn near(&self, low: V2, high: V2, out: &mut Vec<u16>) {
        out.clear();
        out.extend(
            Self::frame(low, high)
                .filter_map(|c| self.0.get(&c))
                .flatten(),
        );
        out.sort_unstable();
        out.dedup();
    }
}

fn frame(points: &[V3]) -> (V2, V2) {
    let start = ([f64::INFINITY; 2], [f64::NEG_INFINITY; 2]);
    points.iter().fold(start, |(l, h), p| {
        (
            [l[0].min(p[0]), l[1].min(p[2])],
            [h[0].max(p[0]), h[1].max(p[2])],
        )
    })
}

/// For each triangle the stretches between two checkpoints that lie over it.
fn beside(
    triangles: &[[V3; 3]],
    cells: &Cells,
    checks: &[Checkpoint],
    open: bool,
) -> Vec<Vec<u16>> {
    const ROOM: f64 = 0.7;
    let mut out = vec![Vec::new(); triangles.len()];
    let mut near = Vec::new();
    let n = checks.len();
    for i in 0..n {
        let (a, b) = (&checks[i], &checks[(i + 1) % n]);
        // From the end of the run-off to the beginning of an open road there is no way.
        if open && b.at - a.at < 0.5 && b.at > a.at {
            continue;
        }
        let quad = [a.left, b.left, b.middle, a.middle, a.right, b.right];
        let parts = [
            [a.left, b.left, b.middle],
            [a.left, b.middle, a.middle],
            [a.middle, b.middle, b.right],
            [a.middle, b.right, a.right],
        ];
        let (low, high) = frame(&quad);
        let y = quad
            .iter()
            .fold((f64::INFINITY, f64::NEG_INFINITY), |(l, h), p| {
                (l.min(p[1]), h.max(p[1]))
            });
        cells.near(
            [low[0] - ROOM, low[1] - ROOM],
            [high[0] + ROOM, high[1] + ROOM],
            &mut near,
        );
        for &t in &near {
            let points = &triangles[usize::from(t)];
            let storey = points.iter().any(|p| p[1] > y.0 - 0.7 * 5.0)
                && points.iter().any(|p| p[1] < y.1 + 0.7 * 5.0);
            if storey && parts.iter().any(|part| meet(part, points, ROOM)) {
                out[usize::from(t)].push(i as u16);
            }
        }
    }
    out
}

/// Whether two triangles come nearer than `room`, seen from above.
fn meet(a: &[V3; 3], b: &[V3; 3], room: f64) -> bool {
    [(a, b), (b, a)].iter().all(|(of, other)| {
        (0..3).all(|k| {
            let (p, q, o) = (flat(of[k]), flat(of[(k + 1) % 3]), flat(of[(k + 2) % 3]));
            let side = sub(q, p);
            let l = length(side).max(1e-9);
            let out = |x: V2| cross(side, sub(x, p)) / l;
            let inner = if out(o) >= 0.0 { 1.0 } else { -1.0 };
            other.iter().any(|x| out(flat(*x)) * inner >= -room)
        })
    })
}

/// For each triangle the pieces of wall near it, by the number of their first corner.
fn walls_near(triangles: &[[V3; 3]], cells: &Cells, chains: &[Vec<V3>]) -> Vec<Vec<u16>> {
    let mut out = vec![Vec::new(); triangles.len()];
    let mut near = Vec::new();
    let mut number = 0usize;
    for chain in chains {
        for (i, &a) in chain.iter().enumerate() {
            let b = chain[(i + 1) % chain.len()];
            let (low, high) = frame(&[a, b]);
            let room = WALLS_WITHIN;
            cells.near(
                [low[0] - room, low[1] - room],
                [high[0] + room, high[1] + room],
                &mut near,
            );
            for &t in &near {
                let points = &triangles[usize::from(t)];
                let storey = points.iter().any(|p| p[1] > a[1].min(b[1]) - STOREY)
                    && points.iter().any(|p| p[1] < a[1].max(b[1]) + STOREY);
                if storey && from_piece(flat(a), flat(b), points) < WALLS_WITHIN {
                    out[usize::from(t)].push(number as u16);
                }
            }
            number += 1;
        }
    }
    out
}

/// How far a piece `a`..`b` is from a triangle, seen from above.
fn from_piece(a: V2, b: V2, t: &[V3; 3]) -> f64 {
    let crosses = (0..3).any(|k| {
        let (p, q) = (flat(t[k]), flat(t[(k + 1) % 3]));
        let side = |x: V2, y: V2, z: V2| cross(sub(y, x), sub(z, x));
        side(a, b, p) * side(a, b, q) < 0.0 && side(p, q, a) * side(p, q, b) < 0.0
    });
    if crosses {
        return 0.0;
    }
    let corners = t.iter().map(|p| crate::geom::to_piece(flat(*p), a, b).0);
    corners
        .chain([from_triangle(a, t), from_triangle(b, t)])
        .fold(f64::INFINITY, f64::min)
}
