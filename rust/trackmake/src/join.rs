//! Puts an author's mesh together: corners that all but meet become one, double faces go, and where the corner of one
//! triangle lies on the side of another, that one is cut there. Without it cars fall through the gaps.

use crate::geom::{V2, V3, distance, facing_up, flat, length, sub, to_piece, wide};
use crate::road::{Point, Road, Surface, Triangle, Wall};
use std::collections::{BTreeSet, HashMap, HashSet};

/// Corners nearer to each other than this, in metres, are one.
const JOIN: f64 = 0.03;

/// `road` as one piece as far as it is one. Triangles without a size are left out.
pub fn mesh(road: &Road) -> Road {
    let places: Vec<V3> = road.points.iter().copied().map(wide).collect();
    let (points, one) = weld(&places, JOIN);
    let mut seen = HashSet::new();
    let mut faces: Vec<([u32; 3], Surface)> = Vec::new();
    for t in &road.triangles {
        let Some(c) = t
            .corners
            .iter()
            .map(|&c| one.get(c as usize).copied())
            .collect::<Option<Vec<u32>>>()
        else {
            continue;
        };
        let mut key = [c[0], c[1], c[2]];
        key.sort_unstable();
        if key[0] != key[1] && key[1] != key[2] && seen.insert(key) {
            faces.push(([c[0], c[1], c[2]], t.surface));
        }
    }
    // A cut may leave a side that has another corner on it.
    for _ in 0..6 {
        if !cut(&points, &mut faces) {
            break;
        }
    }
    let mut number = vec![u32::MAX; points.len()];
    let mut out = Road::default();
    for (c, surface) in faces {
        let mut t = c.map(|c| points[c as usize]);
        let up = facing_up(&t);
        if up.abs() < 1e-4 {
            continue;
        }
        let mut c = c;
        if up < 0.0 {
            c.swap(1, 2);
            t.swap(1, 2);
        }
        let corners = std::array::from_fn(|i| {
            let n = &mut number[c[i] as usize];
            if *n == u32::MAX {
                *n = out.points.len() as u32;
                out.points.push(t[i].map(|v| v as f32));
            }
            *n
        });
        out.triangles.push(Triangle { corners, surface });
    }
    out
}

/// Groups points nearer than `near`: the middle of each group, and for each point its group. Groups are numbered as
/// they first appear.
fn weld(points: &[V3], near: f64) -> (Vec<V3>, Vec<u32>) {
    let cell = |p: V3| p.map(|v| (v / near).floor().clamp(-1e12, 1e12) as i64);
    let mut parent: Vec<u32> = (0..points.len() as u32).collect();
    fn root(parent: &mut [u32], mut i: u32) -> u32 {
        while parent[i as usize] != i {
            parent[i as usize] = parent[parent[i as usize] as usize];
            i = parent[i as usize];
        }
        i
    }
    let mut cells: HashMap<[i64; 3], Vec<u32>> = HashMap::with_capacity(points.len());
    for (i, &p) in points.iter().enumerate() {
        let c = cell(p);
        for d in 0..27 {
            let other = [c[0] + d % 3 - 1, c[1] + d / 3 % 3 - 1, c[2] + d / 9 - 1];
            for &j in cells.get(&other).into_iter().flatten() {
                if distance(points[j as usize], p) <= near {
                    let (a, b) = (root(&mut parent, i as u32), root(&mut parent, j));
                    parent[a.max(b) as usize] = a.min(b);
                }
            }
        }
        // Of points at one place the first stands for all: a corner a thousand triangles share must not cost a million.
        let list = cells.entry(c).or_default();
        match list.iter().copied().find(|&j| points[j as usize] == p) {
            Some(j) => {
                let (a, b) = (root(&mut parent, i as u32), root(&mut parent, j));
                parent[a.max(b) as usize] = a.min(b);
            }
            None => list.push(i as u32),
        }
    }
    let mut group = vec![u32::MAX; points.len()];
    let mut sums: Vec<(V3, f64)> = Vec::new();
    let mut of = Vec::with_capacity(points.len());
    for (i, p) in points.iter().enumerate() {
        let r = root(&mut parent, i as u32) as usize;
        if group[r] == u32::MAX {
            group[r] = sums.len() as u32;
            sums.push(([0.0; 3], 0.0));
        }
        let (sum, n) = &mut sums[group[r] as usize];
        sum.iter_mut().zip(p).for_each(|(s, v)| *s += v);
        *n += 1.0;
        of.push(group[r]);
    }
    (
        sums.into_iter()
            .map(|(sum, n)| sum.map(|s| s / n))
            .collect(),
        of,
    )
}

/// Cuts every triangle with a corner of another on one of its open sides, once. `false`: there was none.
fn cut(points: &[V3], faces: &mut Vec<([u32; 3], Surface)>) -> bool {
    let mut uses: HashMap<(u32, u32), u32> = HashMap::with_capacity(faces.len() * 2);
    let side = |c: &[u32; 3], k: usize| (c[k].min(c[(k + 1) % 3]), c[k].max(c[(k + 1) % 3]));
    for (c, _) in faces.iter() {
        (0..3).for_each(|k| *uses.entry(side(c, k)).or_default() += 1);
    }
    let open: BTreeSet<u32> = uses
        .iter()
        .filter(|(_, n)| **n == 1)
        .flat_map(|((a, b), _)| [*a, *b])
        .collect();
    const CELL: f64 = 8.0;
    let cell = |v: f64| (v / CELL).floor() as i32;
    let mut cells: HashMap<(i32, i32), Vec<u32>> = HashMap::new();
    for &v in &open {
        let p = points[v as usize];
        cells.entry((cell(p[0]), cell(p[2]))).or_default().push(v);
    }
    let mut out = Vec::with_capacity(faces.len());
    let mut any = false;
    'faces: for (c, surface) in faces.iter() {
        for k in 0..3 {
            if uses[&side(c, k)] != 1 {
                continue;
            }
            let (a, b, o) = (c[k], c[(k + 1) % 3], c[(k + 2) % 3]);
            let (p, q) = (points[a as usize], points[b as usize]);
            let whole = distance(p, q);
            let span =
                |axis: usize| cell(p[axis].min(q[axis]) - JOIN)..=cell(p[axis].max(q[axis]) + JOIN);
            let mut best = (JOIN, u32::MAX);
            // A side of kilometres is not looked along cell by cell.
            if span(0).count() * span(2).count() > 10_000 {
                continue;
            }
            for x in span(0) {
                for z in span(2) {
                    for &v in cells.get(&(x, z)).into_iter().flatten() {
                        let m = points[v as usize];
                        let t = (0..3).map(|i| (m[i] - p[i]) * (q[i] - p[i])).sum::<f64>()
                            / (whole * whole);
                        if v == a
                            || v == b
                            || v == o
                            || t * whole <= JOIN
                            || (1.0 - t) * whole <= JOIN
                        {
                            continue;
                        }
                        let off = distance(m, std::array::from_fn(|i| p[i] + (q[i] - p[i]) * t));
                        if off < best.0 {
                            best = (off, v);
                        }
                    }
                }
            }
            if best.1 != u32::MAX {
                out.push(([a, best.1, o], *surface));
                out.push(([best.1, b, o], *surface));
                any = true;
                continue 'faces;
            }
        }
        out.push((*c, *surface));
    }
    *faces = out;
    any
}

/// Walls from the faces of a mesh. Each standing face gives the piece of ground it stands on; pieces that meet are
/// walked as one wall. What lies flat (the top of a wall) is left out.
pub fn walls(faces: &[[Point; 3]]) -> Vec<Wall> {
    let mut ends: Vec<V3> = Vec::new();
    for f in faces {
        let t = f.map(wide);
        if t.iter().flatten().any(|v| !v.is_finite()) || lies_flat(&t) {
            continue;
        }
        let long = |k: usize| length(sub(flat(t[(k + 1) % 3]), flat(t[k])));
        let k = (0..3)
            .max_by(|&a, &b| long(a).total_cmp(&long(b)))
            .unwrap_or(0);
        if long(k) > JOIN {
            ends.extend([t[k], t[(k + 1) % 3]]);
        }
    }
    let (points, of) = corners(&ends);
    let mut next: Vec<BTreeSet<u32>> = vec![BTreeSet::new(); points.len()];
    for pair in of.chunks(2) {
        if let [a, b] = *pair
            && a != b
        {
            next[a as usize].insert(b);
            next[b as usize].insert(a);
        }
    }
    let ends_first = (0..points.len())
        .filter(|&i| next[i].len() == 1)
        .collect::<Vec<_>>();
    let mut out = Vec::new();
    for start in ends_first.into_iter().chain(0..points.len()) {
        while !next[start].is_empty() {
            let mut way = vec![start as u32];
            let mut closed = false;
            loop {
                let here = way[way.len() - 1] as usize;
                let before = way.len().checked_sub(2).map(|i| way[i]);
                let Some(to) = straight_on(&points, &next[here], here, before) else {
                    break;
                };
                next[here].remove(&to);
                next[to as usize].remove(&(here as u32));
                if to == start as u32 {
                    closed = true;
                    break;
                }
                way.push(to);
            }
            let points = way
                .iter()
                .map(|&i| points[i as usize].map(|v| v as f32))
                .collect();
            out.push(Wall { points, closed });
        }
    }
    out
}

/// Where three pieces meet, one goes on as straight as it can.
fn straight_on(
    points: &[V3],
    next: &BTreeSet<u32>,
    here: usize,
    before: Option<u32>,
) -> Option<u32> {
    let way = |a: usize, b: usize| {
        let d = sub(flat(points[b]), flat(points[a]));
        let l = length(d).max(1e-9);
        [d[0] / l, d[1] / l]
    };
    let Some(before) = before else {
        return next.first().copied();
    };
    let came = way(before as usize, here);
    let straight = |i: u32| {
        let d: V2 = way(here, i as usize);
        d[0] * came[0] + d[1] * came[1]
    };
    next.iter()
        .copied()
        .reduce(|a, b| if straight(b) > straight(a) { b } else { a })
}

fn lies_flat(t: &[V3; 3]) -> bool {
    let d = |i: usize, a: usize| t[i][a] - t[0][a];
    let n = [
        d(1, 1) * d(2, 2) - d(1, 2) * d(2, 1),
        d(1, 2) * d(2, 0) - d(1, 0) * d(2, 2),
        d(1, 0) * d(2, 1) - d(1, 1) * d(2, 0),
    ];
    n[1].abs() > 0.7 * distance(n, [0.0; 3])
}

/// The corners of walls: ends above each other are one, unless a storey lies between them. A corner is as low as the
/// lowest of them.
fn corners(ends: &[V3]) -> (Vec<V3>, Vec<u32>) {
    let ground: Vec<V3> = ends.iter().map(|p| [p[0], 0.0, p[2]]).collect();
    let (_, column) = weld(&ground, JOIN);
    let mut order: Vec<u32> = (0..ends.len() as u32).collect();
    order.sort_by(|&a, &b| ends[a as usize][1].total_cmp(&ends[b as usize][1]));
    let mut of = vec![0; ends.len()];
    let mut points: Vec<V3> = Vec::new();
    // The storey each column has got to: its corner and how high that reaches.
    let mut top: HashMap<u32, (u32, f64)> = HashMap::new();
    for i in order {
        let p = ends[i as usize];
        let storey = top
            .entry(column[i as usize])
            .or_insert((u32::MAX, f64::NEG_INFINITY));
        if p[1] - storey.1 > 1.6 {
            storey.0 = points.len() as u32;
            points.push(p);
        }
        storey.1 = p[1];
        of[i as usize] = storey.0;
    }
    (points, of)
}

/// How far a point is from a triangle seen from above, 0 inside.
pub(crate) fn from_triangle(p: V2, t: &[V3; 3]) -> f64 {
    let side =
        |k: usize| crate::geom::cross(sub(flat(t[(k + 1) % 3]), flat(t[k])), sub(p, flat(t[k])));
    if (0..3).all(|k| side(k) >= 0.0) || (0..3).all(|k| side(k) <= 0.0) {
        return 0.0;
    }
    (0..3)
        .map(|k| to_piece(p, flat(t[k]), flat(t[(k + 1) % 3])).0)
        .fold(f64::INFINITY, f64::min)
}
