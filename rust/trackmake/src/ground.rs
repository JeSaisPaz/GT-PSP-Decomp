//! The ground as places one metre apart, storeys kept apart, with the walls that stand between them. It does not
//! matter to it whether triangles share their corners, lie twice or leave small gaps.

use crate::geom::{V2, V3, cross, facing_up, flat, sub, wide};
use crate::road::{Fault, Road, Surface, Wall};
use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap};
use std::hash::{BuildHasherDefault, Hasher};

/// The ground may not be larger, in square metres of all the triangles' frames together. The Nordschleife has 2 million.
const LARGEST: f64 = 40e6;
const MOST_PLACES: usize = 8_000_000;
/// Metres, as in a track file.
pub const REACH: f64 = 50_000.0;
/// From one place to the next, with the length of the way. The other way round follows 8 places later.
const STEPS: [(i32, i32, f32); 8] = [
    (1, 0, 1.0),
    (0, 1, 1.0),
    (1, 1, std::f32::consts::SQRT_2),
    (1, -1, std::f32::consts::SQRT_2),
    (2, 1, 2.236_068),
    (1, 2, 2.236_068),
    (2, -1, 2.236_068),
    (1, -2, 2.236_068),
];
pub const NONE: u32 = u32::MAX;
/// Beyond this, in metres, it does not matter how far the edge of the road is.
const CLEAR: f32 = 8.0;

/// One place of the ground, at whole metres.
#[derive(Debug, Clone, Copy)]
pub struct Place {
    pub x: i32,
    pub z: i32,
    pub y: f32,
    pub triangle: u32,
}

impl Place {
    pub fn at(&self) -> V3 {
        [f64::from(self.x), f64::from(self.y), f64::from(self.z)]
    }
}

pub struct Ground {
    /// All facing up, none without a size.
    pub triangles: Vec<[V3; 3]>,
    pub surface: Vec<Surface>,
    /// By x, then z, then from the top down.
    pub places: Vec<Place>,
    /// Where each x begins in `places`.
    rows: Vec<u32>,
    first_x: i32,
    /// Neighbours by [`STEPS`], and again the other way round; [`NONE`] where there is none or a wall between.
    next: Vec<[u32; 16]>,
    /// Metres to the edge of the road, up to [`CLEAR`].
    pub clear: Vec<f32>,
    pub walls: Walls,
}

impl Ground {
    pub fn new(road: &Road, walls: &[Wall]) -> Result<Self, Fault> {
        let mut triangles = Vec::with_capacity(road.triangles.len());
        let mut surface = Vec::with_capacity(road.triangles.len());
        let mut size = 0.0;
        for t in &road.triangles {
            let corner = |i: usize| road.points.get(t.corners[i] as usize).copied().map(wide);
            let (Some(a), Some(b), Some(c)) = (corner(0), corner(1), corner(2)) else {
                return Err(
                    Fault::new("The road names a corner that is not there.").coded("no_corner")
                );
            };
            if [a, b, c]
                .iter()
                .flatten()
                .any(|v| !v.is_finite() || v.abs() > REACH)
            {
                return Err(
                    Fault::new("The road reaches more than 50 km from the middle.")
                        .coded("road_far"),
                );
            }
            let up = facing_up(&[a, b, c]);
            if up.abs() < 1e-4 {
                continue;
            }
            let span = |axis: usize| {
                a[axis].max(b[axis]).max(c[axis]) - a[axis].min(b[axis]).min(c[axis]) + 1.0
            };
            size += span(0) * span(2);
            triangles.push(if up > 0.0 { [a, b, c] } else { [a, c, b] });
            surface.push(t.surface);
        }
        if triangles.is_empty() {
            return Err(Fault::new("There is no road.").coded("no_ground"));
        }
        if size > LARGEST {
            return Err(too_large());
        }
        let mut places = Vec::new();
        for (i, t) in triangles.iter().enumerate() {
            fill(t, i as u32, &mut places);
            if places.len() > MOST_PLACES {
                return Err(too_large());
            }
        }
        if places.is_empty() {
            return Err(Fault::new("The road is smaller than a metre.").coded("road_small"));
        }
        places.sort_unstable_by(|a, b| {
            (a.x, a.z)
                .cmp(&(b.x, b.z))
                .then(b.y.total_cmp(&a.y))
                .then(a.triangle.cmp(&b.triangle))
        });
        // Of two that lie together the upper stays.
        let mut last: Option<Place> = None;
        places.retain(|p| {
            let double = last.is_some_and(|l| (l.x, l.z) == (p.x, p.z) && l.y - p.y < 0.6);
            last = Some(*p);
            !double
        });
        let first_x = places[0].x;
        let mut rows = vec![0; (places[places.len() - 1].x - first_x) as usize + 2];
        for p in &places {
            rows[(p.x - first_x) as usize + 1] += 1;
        }
        for i in 1..rows.len() {
            rows[i] += rows[i - 1];
        }
        let walls = Walls::new(walls)?;
        let mut ground = Self {
            triangles,
            surface,
            places,
            rows,
            first_x,
            next: Vec::new(),
            clear: Vec::new(),
            walls,
        };
        ground.join();
        ground.measure();
        Ok(ground)
    }

    pub fn is_road(&self, place: u32) -> bool {
        self.surface_at(place).is_road()
    }

    pub fn surface_at(&self, place: u32) -> Surface {
        self.surface[self.places[place as usize].triangle as usize]
    }

    /// The place at whole metres `x`, `z` whose height is nearest to `y`, if one is within `within`.
    pub fn find(&self, x: i32, z: i32, y: f32, within: f32) -> Option<u32> {
        let row = x
            .checked_sub(self.first_x)
            .and_then(|r| usize::try_from(r).ok())
            .filter(|r| r + 1 < self.rows.len())?;
        let (from, to) = (self.rows[row] as usize, self.rows[row + 1] as usize);
        let start = from + self.places[from..to].partition_point(|p| p.z < z);
        let mut best = None;
        let mut nearest = within;
        for (i, p) in self.places[start..to]
            .iter()
            .enumerate()
            .take_while(|(_, p)| p.z == z)
        {
            let d = (p.y - y).abs();
            if d < nearest {
                (best, nearest) = (Some((start + i) as u32), d);
            }
        }
        best
    }

    /// The same for a place between whole metres.
    pub fn near(&self, p: V2, y: f64, within: f64) -> Option<u32> {
        self.find(
            p[0].round() as i32,
            p[1].round() as i32,
            y as f32,
            within as f32,
        )
    }

    pub fn neighbours(&self, place: u32) -> impl Iterator<Item = (u32, f32)> + '_ {
        self.next[place as usize]
            .iter()
            .enumerate()
            .filter(|(_, n)| **n != NONE)
            .map(|(i, n)| (*n, STEPS[i % 8].2))
    }

    fn join(&mut self) {
        let mut next = vec![[NONE; 16]; self.places.len()];
        for i in 0..self.places.len() {
            let p = self.places[i];
            for (k, (dx, dz, l)) in STEPS.iter().enumerate() {
                let Some(j) = self.find(p.x + dx, p.z + dz, p.y, 0.45 * l + 0.1) else {
                    continue;
                };
                let q = self.places[j as usize];
                if next[j as usize][k + 8] != NONE
                    || self
                        .walls
                        .between(flat(p.at()), flat(q.at()), f64::from(p.y + q.y) / 2.0)
                {
                    continue;
                }
                next[i][k] = j;
                next[j as usize][k + 8] = i as u32;
            }
        }
        self.next = next;
    }

    fn measure(&mut self) {
        let n = self.places.len();
        let road: Vec<bool> = (0..n as u32).map(|i| self.is_road(i)).collect();
        let edge = (0..n as u32).filter(|&i| {
            road[i as usize]
                && self
                    .neighbours(i)
                    .filter(|(j, l)| *l == 1.0 && road[*j as usize])
                    .count()
                    < 4
        });
        let far = self
            .spread(
                edge.map(|i| (i, 0.0)),
                |_, to, l| road[to as usize].then_some(l),
                CLEAR,
            )
            .0;
        self.clear = far
            .iter()
            .zip(&road)
            .map(|(d, road)| if *road { d.min(CLEAR) } else { 0.0 })
            .collect();
    }

    /// The shortest ways from `starts` to everywhere: for each place how far it is and where one comes from. `cost`
    /// gives what a step costs, or `None` where there is no going. It ends at `limit`.
    pub fn spread(
        &self,
        starts: impl IntoIterator<Item = (u32, f32)>,
        cost: impl Fn(u32, u32, f32) -> Option<f32>,
        limit: f32,
    ) -> (Vec<f32>, Vec<u32>) {
        let mut far = vec![f32::INFINITY; self.places.len()];
        let mut from = vec![NONE; self.places.len()];
        let mut heap = BinaryHeap::new();
        for (i, d) in starts {
            far[i as usize] = d;
            heap.push(Reverse((d.to_bits(), i)));
        }
        while let Some(Reverse((bits, i))) = heap.pop() {
            let d = f32::from_bits(bits);
            if d > far[i as usize] {
                continue;
            }
            for (j, l) in self.neighbours(i) {
                let Some(c) = cost(i, j, l) else { continue };
                let to = d + c;
                if to < far[j as usize] && to <= limit {
                    far[j as usize] = to;
                    from[j as usize] = i;
                    heap.push(Reverse((to.to_bits(), j)));
                }
            }
        }
        (far, from)
    }

    /// The ground a car can get to from the place nearest to `p` without going through a wall.
    pub fn reachable(&self, p: V3) -> Vec<bool> {
        let far = |q: &Place| {
            let q = q.at();
            (q[0] - p[0]).abs() + (q[2] - p[2]).abs() + 3.0 * (q[1] - p[1]).abs()
        };
        let start = (0..self.places.len())
            .min_by(|&a, &b| far(&self.places[a]).total_cmp(&far(&self.places[b])));
        let mut seen = vec![false; self.places.len()];
        let mut stack: Vec<u32> = start.map(|s| s as u32).into_iter().collect();
        stack.iter().for_each(|&s| seen[s as usize] = true);
        while let Some(i) = stack.pop() {
            for (j, _) in self.neighbours(i) {
                if !std::mem::replace(&mut seen[j as usize], true) {
                    stack.push(j);
                }
            }
        }
        seen
    }
}

fn too_large() -> Fault {
    Fault::new("The ground is too large: all its triangles together may cover 8 square kilometres.")
        .coded("ground_large")
}

/// The places on a triangle that faces up.
fn fill(t: &[V3; 3], triangle: u32, out: &mut Vec<Place>) {
    let [a, b, c] = t;
    let whole = facing_up(t);
    let low = |axis: usize| a[axis].min(b[axis]).min(c[axis]).floor() as i32;
    let high = |axis: usize| a[axis].max(b[axis]).max(c[axis]).ceil() as i32;
    for x in low(0)..=high(0) {
        for z in low(2)..=high(2) {
            let p = [f64::from(x), f64::from(z)];
            let u = -cross(sub(p, flat(*a)), sub(flat(*c), flat(*a))) / whole;
            let v = -cross(sub(flat(*b), flat(*a)), sub(p, flat(*a))) / whole;
            if u >= -1e-6 && v >= -1e-6 && u + v <= 1.000_001 {
                let y = a[1] + u * (b[1] - a[1]) + v * (c[1] - a[1]);
                out.push(Place {
                    x,
                    z,
                    y: y as f32,
                    triangle,
                });
            }
        }
    }
}

/// Pieces of wall, found by where they stand.
#[derive(Default)]
pub struct Walls {
    pub pieces: Vec<[V3; 2]>,
    cells: HashMap<(i32, i32), Vec<u32>, BuildHasherDefault<CellHasher>>,
}

const CELL: f64 = 8.0;

impl Walls {
    pub fn new(walls: &[Wall]) -> Result<Self, Fault> {
        let mut pieces = Vec::new();
        for wall in walls {
            if wall
                .points
                .iter()
                .flatten()
                .any(|v| !v.is_finite() || f64::from(v.abs()) > REACH)
            {
                return Err(
                    Fault::new("A wall reaches more than 50 km from the middle.").coded("wall_far"),
                );
            }
            let points: Vec<V3> = wall.points.iter().copied().map(wide).collect();
            pieces.extend(points.windows(2).map(|w| [w[0], w[1]]));
            if wall.closed && points.len() > 2 {
                pieces.push([points[points.len() - 1], points[0]]);
            }
        }
        Self::of(pieces)
    }

    pub fn of(pieces: Vec<[V3; 2]>) -> Result<Self, Fault> {
        let frame = |p: &[V3; 2]| {
            let cell = |v: f64| (v / CELL).floor() as i32;
            let span = |axis: usize| {
                (
                    cell(p[0][axis].min(p[1][axis])),
                    cell(p[0][axis].max(p[1][axis])),
                )
            };
            (span(0), span(2))
        };
        let mut cells: HashMap<(i32, i32), Vec<u32>, _> = HashMap::default();
        let mut count = 0u64;
        for (i, piece) in pieces.iter().enumerate() {
            let ((x0, x1), (z0, z1)) = frame(piece);
            count += u64::from((x1 - x0 + 1) as u32) * u64::from((z1 - z0 + 1) as u32);
            if count > 4_000_000 {
                return Err(Fault::at(
                    "The walls are too long. Cut long pieces of wall into shorter ones.",
                    piece[0],
                )
                .coded("walls_long"));
            }
            for x in x0..=x1 {
                for z in z0..=z1 {
                    cells.entry((x, z)).or_default().push(i as u32);
                }
            }
        }
        Ok(Self { pieces, cells })
    }

    /// The pieces near a frame, each once, in their order.
    pub fn near(&self, low: V2, high: V2, out: &mut Vec<u32>) {
        out.clear();
        let cell = |v: f64| (v / CELL).floor() as i32;
        for x in cell(low[0])..=cell(high[0]) {
            for z in cell(low[1])..=cell(high[1]) {
                out.extend(self.cells.get(&(x, z)).into_iter().flatten());
            }
        }
        out.sort_unstable();
        out.dedup();
    }

    /// Whether a short way from `a` to `b` at height `y` goes through a wall of the same storey.
    pub fn between(&self, a: V2, b: V2, y: f64) -> bool {
        let cell = |v: f64| (v / CELL).floor() as i32;
        let hit = |i: &u32| {
            let [p, q] = self.pieces[*i as usize];
            let (d1, d2) = (
                cross(sub(flat(q), flat(p)), sub(a, flat(p))),
                cross(sub(flat(q), flat(p)), sub(b, flat(p))),
            );
            let (d3, d4) = (
                cross(sub(b, a), sub(flat(p), a)),
                cross(sub(b, a), sub(flat(q), a)),
            );
            if d1 * d2 > 0.0 || d3 * d4 > 0.0 {
                return false;
            }
            let t = if d3 == d4 { 0.5 } else { d3 / (d3 - d4) };
            (p[1] + (q[1] - p[1]) * t - y).abs() < 3.0
        };
        (cell(a[0].min(b[0]))..=cell(a[0].max(b[0]))).any(|x| {
            (cell(a[1].min(b[1]))..=cell(a[1].max(b[1])))
                .any(|z| self.cells.get(&(x, z)).is_some_and(|l| l.iter().any(hit)))
        })
    }
}

#[derive(Default)]
struct CellHasher(u64);

impl Hasher for CellHasher {
    fn finish(&self) -> u64 {
        self.0 ^ (self.0 >> 32)
    }

    fn write(&mut self, bytes: &[u8]) {
        bytes.iter().for_each(|b| self.write_i32(i32::from(*b)));
    }

    fn write_i32(&mut self, value: i32) {
        self.0 =
            (self.0.rotate_left(5) ^ u64::from(value as u32)).wrapping_mul(0x517c_c1b7_2722_0a95);
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::road::Triangle;

    /// Squares of 10 m, given as loose triangles: (x, z, height).
    fn squares(of: &[(f32, f32, f32)]) -> Road {
        let mut road = Road::default();
        for &(x, z, y) in of {
            let n = road.points.len() as u32;
            road.points.extend([
                [x, y, z],
                [x + 10.0, y, z],
                [x, y, z + 10.0],
                [x + 10.0, y, z + 10.0],
            ]);
            // The second is upside down.
            road.triangles
                .extend(
                    [[n, n + 2, n + 1], [n + 1, n + 2, n + 3]].map(|corners| Triangle {
                        corners,
                        surface: Surface::Tarmac,
                    }),
                );
        }
        road
    }

    #[test]
    fn storeys_stay_apart_and_double_ground_is_one() {
        let g = Ground::new(
            &squares(&[(0.0, 0.0, 0.0), (0.0, 0.0, 6.0), (0.0, 0.0, 0.1)]),
            &[],
        )
        .unwrap();
        assert_eq!(g.places.len(), 2 * 11 * 11);
        assert_eq!(g.places[g.find(3, 3, 0.0, 1.0).unwrap() as usize].y, 0.1);
        assert_eq!(
            g.reachable([3.0, 0.0, 3.0]).iter().filter(|r| **r).count(),
            121
        );
    }

    #[test]
    fn a_wall_parts_the_ground_of_its_storey_only() {
        let wall = |y| Wall {
            points: vec![[5.5, y, -1.0], [5.5, y, 11.0]],
            closed: false,
        };
        let road = squares(&[(0.0, 0.0, 0.0)]);
        let reached = |walls: &[Wall]| {
            Ground::new(&road, walls)
                .unwrap()
                .reachable([0.0; 3])
                .iter()
                .filter(|r| **r)
                .count()
        };
        assert_eq!(reached(&[wall(0.0)]), 66);
        assert_eq!(reached(&[wall(8.0)]), 121);
    }

    #[test]
    fn what_no_ground_can_be_is_refused() {
        let huge = Road {
            points: vec![[0.0; 3], [0.0, 0.0, 40_000.0], [40_000.0, 0.0, 0.0]],
            triangles: vec![Triangle {
                corners: [0, 1, 2],
                surface: Surface::Tarmac,
            }],
        };
        assert!(Ground::new(&huge, &[]).is_err());
        assert!(Ground::new(&Road::default(), &[]).is_err());
        let mut broken = squares(&[(0.0, 0.0, 0.0)]);
        broken.points[1][0] = f32::NAN;
        assert!(Ground::new(&broken, &[]).is_err());
        broken.triangles[0].corners[0] = 99;
        assert!(Ground::new(&broken, &[]).is_err());
    }
}
