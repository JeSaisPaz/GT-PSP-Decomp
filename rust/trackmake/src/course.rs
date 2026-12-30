//! The way of a road: found from its surface, its walls and the start line, whatever order the triangles are in.

use crate::geom::{
    V2, V3, ahead, along, between, distance, dot, flat, length, resample, right_of, smooth,
    smooth_points, sub, wide,
};
use crate::ground::{Ground, NONE, Walls};
use crate::road::{Course, Cross, Fault, Gate, Point, Road, Surface, Wall};

/// Metres of a course, start to finish.
pub const SHORTEST: f64 = 500.0;
pub const LONGEST: f64 = 30_000.0;
/// What an open road needs behind the finish, for the opponents to slow down, and before the start line, for the grid.
pub const RUN_OFF: f64 = 400.0;
pub const RUN_UP: f64 = 60.0;
/// Metres between two points of a [`Way`].
const STEP: f64 = 2.0;
/// No road is looked at farther to one side than this.
const WIDEST: f64 = 25.0;

/// The way of `road` from the start line: round to it again, or to `finish` and on to the end of the road.
pub fn find(
    road: &Road,
    walls: &[Wall],
    start: Gate,
    finish: Option<Gate>,
) -> Result<Course, Fault> {
    let ground = Ground::new(road, walls)?;
    let start = Line::new(start, "start")?;
    match finish {
        None => ring(&ground, &start),
        Some(finish) => open(&ground, &start, &Line::new(finish, "finish")?),
    }
}

fn ring(ground: &Ground, start: &Line) -> Result<Course, Fault> {
    let (from, to) = (start.place(ground, 1.5)?, start.place(ground, -1.5)?);
    let (far, came) = ground.spread(
        [(from, 0.0)],
        |a, b, l| step(ground, a, b, l, &[start]),
        f32::INFINITY,
    );
    if far[to as usize].is_infinite() {
        return Err(Fault::at(
            "The road does not come back to the start line. It ends here.",
            farthest(ground, &far),
        )
        .coded("no_ring"));
    }
    let way = Way::through(ground, &walk(ground, &came, to), true);
    let points = start.first(way.points)?;
    let whole = along(&points, true).1;
    check_length(whole)?;
    let points = resample(&points, whole / (whole / 10.0).round(), true);
    let across = crosses(ground, &points, true, |i| {
        i as f64 * whole / points.len() as f64
    });
    Ok(Course {
        open: false,
        length: whole as f32,
        across,
    })
}

fn open(ground: &Ground, start: &Line, finish: &Line) -> Result<Course, Fault> {
    let lines = [start, finish];
    let go = |from: u32| {
        ground.spread(
            [(from, 0.0)],
            |a, b, l| step(ground, a, b, l, &lines),
            f32::INFINITY,
        )
    };
    let on_road = |from: u32| {
        let paved = |i: u32| ground.is_road(i);
        ground.spread(
            [(from, 0.0)],
            |a, b, l| step(ground, a, b, l, &lines).filter(|_| paved(a) && paved(b)),
            f32::INFINITY,
        )
    };
    let (far, came) = go(start.place(ground, 1.5)?);
    let to = finish.place(ground, -1.5)?;
    if far[to as usize].is_infinite() {
        return Err(Fault::at(
            "The road does not lead to the finish line. It ends here.",
            farthest(ground, &far),
        )
        .coded("no_way_to_finish"));
    }
    let end = |from: u32| {
        let (far, came) = on_road(from);
        walk(ground, &came, last(&far))
    };
    let mut points = end(start.place(ground, -1.5)?);
    points.reverse();
    points.extend(walk(ground, &came, to));
    points.extend(end(finish.place(ground, 1.5)?));
    let way = Way::through(ground, &points, false);
    let (at, whole) = along(&way.points, false);
    let (zero, goal) = (
        start.crossed(&way.points, &at)?,
        finish.crossed(&way.points, &at)?,
    );
    check_length(goal - zero)?;
    if zero < RUN_UP {
        let text = format!(
            "The road must begin at least {RUN_UP} m before the start line, for the cars to stand on."
        );
        return Err(Fault::at(text, start.middle).coded("run_up"));
    }
    if whole - goal < RUN_OFF {
        let text = format!(
            "The road must go on for at least {RUN_OFF} m behind the finish, for the cars to slow down."
        );
        return Err(Fault::at(text, finish.middle).coded("run_off"));
    }
    // A cross lies on each line.
    let mut points = Vec::new();
    let mut at_metre = Vec::new();
    for (from, to) in [(0.0, zero), (zero, goal), (goal, whole)] {
        let n = ((to - from) / 10.0).round().max(1.0) as usize;
        for i in 0..n {
            let metre = from + (to - from) * i as f64 / n as f64;
            points.push(point_at(&way.points, &at, metre));
            at_metre.push(metre - zero);
        }
    }
    points.push(way.points[way.points.len() - 1]);
    at_metre.push(whole - zero);
    let across = crosses(ground, &points, false, |i| at_metre[i]);
    Ok(Course {
        open: true,
        length: (goal - zero) as f32,
        across,
    })
}

fn check_length(whole: f64) -> Result<(), Fault> {
    if (SHORTEST..=LONGEST).contains(&whole) {
        return Ok(());
    }
    Err(Fault::new(format!(
        "The course is {whole:.0} m long. It must have between 500 m and 30 km."
    ))
    .coded("course_length"))
}

fn crosses(ground: &Ground, points: &[V3], closed: bool, at: impl Fn(usize) -> f64) -> Vec<Cross> {
    let ahead = ahead(points, closed);
    let end = |p: V3, right: V2, sign: f64| -> Point {
        let (far, y) = sideways(
            ground,
            &ground.walls,
            p,
            right,
            sign,
            &Sideways::ROAD,
            |_| true,
        );
        [
            p[0] + right[0] * sign * far,
            y,
            p[2] + right[1] * sign * far,
        ]
        .map(|v| v as f32)
    };
    points
        .iter()
        .enumerate()
        .map(|(i, &p)| {
            let right = right_of(ahead[i]);
            Cross {
                at: at(i) as f32,
                left: end(p, right, -1.0),
                middle: p.map(|v| v as f32),
                right: end(p, right, 1.0),
            }
        })
        .collect()
}

/// A gate as the maker sees it.
struct Line {
    middle: V3,
    ahead: V2,
    right: V2,
    half: f64,
    name: &'static str,
}

impl Line {
    fn new(gate: Gate, name: &'static str) -> Result<Self, Fault> {
        let (left, right) = (wide(gate.left), wide(gate.right));
        let across = sub(flat(right), flat(left));
        let l = length(across);
        if !(1.0..=200.0).contains(&l) {
            return Err(Fault::new(format!(
                "The {name} line must be between 1 and 200 m long, from one side of the road to the other."
            ))
            .coded(if name == "start" { "start_width" } else { "finish_width" }));
        }
        let to_right = [across[0] / l, across[1] / l];
        Ok(Self {
            middle: between(left, right, 0.5),
            ahead: [to_right[1], -to_right[0]],
            right: to_right,
            half: l / 2.0,
            name,
        })
    }

    /// Metres ahead of the line and to the right of its middle.
    fn seen(&self, p: V3) -> (f64, f64) {
        let d = sub(flat(p), flat(self.middle));
        (dot(d, self.ahead), dot(d, self.right))
    }

    /// Whether a step from `a` to `b` crosses it.
    fn between(&self, a: V3, b: V3) -> bool {
        let ((pa, sa), (pb, sb)) = (self.seen(a), self.seen(b));
        let on = |p: V3, ahead: f64, side: f64| {
            ahead.abs() < 4.0 && side.abs() < self.half + 1.0 && (p[1] - self.middle[1]).abs() < 4.0
        };
        (pa >= 0.0) != (pb >= 0.0) && on(a, pa, sa) && on(b, pb, sb)
    }

    /// The place of the ground `ahead` metres before (or, below zero, behind) the middle of the line.
    fn place(&self, ground: &Ground, ahead: f64) -> Result<u32, Fault> {
        let mut best = (6.0, NONE);
        // A line that reaches over a pit lane has its middle anywhere: else the road nearest to it.
        let mut along = (f64::INFINITY, NONE);
        for (i, p) in ground.places.iter().enumerate() {
            let (a, side) = self.seen(p.at());
            if (a >= 0.0) != (ahead >= 0.0) || (f64::from(p.y) - self.middle[1]).abs() >= 4.0 {
                continue;
            }
            let off = length([a - ahead, side]);
            if off < best.0 {
                best = (off, i as u32);
            }
            if (a - ahead).abs() < 1.0
                && side.abs() <= self.half
                && ground.is_road(i as u32)
                && off < along.0
            {
                along = (off, i as u32);
            }
        }
        if best.1 == NONE {
            best = along;
        }
        if best.1 == NONE {
            return Err(Fault::at(
                format!("There is no road at the {} line.", self.name),
                self.middle,
            )
            .coded(if self.name == "start" {
                "no_road_at_start"
            } else {
                "no_road_at_finish"
            }));
        }
        Ok(best.1)
    }

    /// The metre at which a way crosses the line: of all crossings the one nearest to its middle.
    fn crossed(&self, points: &[V3], at: &[f64]) -> Result<f64, Fault> {
        let mut best = (f64::INFINITY, 0.0);
        for (i, w) in points.windows(2).enumerate() {
            let (a, b) = (self.seen(w[0]).0, self.seen(w[1]).0);
            if a < 0.0 && b >= 0.0 {
                let t = a / (a - b);
                let off = distance(between(w[0], w[1], t), self.middle);
                if off < best.0 {
                    best = (off, at[i] + (at[i + 1] - at[i]) * t);
                }
            }
        }
        if best.0 > self.half + 10.0 {
            return Err(Fault::at(
                format!(
                    "The road does not cross the {} line in the direction of driving.",
                    self.name
                ),
                self.middle,
            )
            .coded(if self.name == "start" {
                "start_not_crossed"
            } else {
                "finish_not_crossed"
            }));
        }
        Ok(best.1)
    }

    /// A ring cut open at the line, so that it begins on it.
    fn first(&self, mut ring: Vec<V3>) -> Result<Vec<V3>, Fault> {
        ring.push(ring[0]);
        let (at, whole) = along(&ring, false);
        let zero = self.crossed(&ring, &at)?;
        let first = point_at(&ring, &at, zero);
        ring.pop();
        let next = at.partition_point(|a| *a <= zero) % ring.len();
        let mut out = vec![first];
        out.extend((0..ring.len()).map(|i| ring[(next + i) % ring.len()]));
        // The last may lie on the first.
        while out.len() > 2 && distance(out[out.len() - 1], first) < whole * 1e-9 + 1e-6 {
            out.pop();
        }
        Ok(out)
    }
}

fn point_at(points: &[V3], at: &[f64], metre: f64) -> V3 {
    let i = at
        .partition_point(|a| *a <= metre)
        .clamp(1, points.len() - 1)
        - 1;
    let piece = at[i + 1] - at[i];
    between(
        points[i],
        points[i + 1],
        if piece > 0.0 {
            ((metre - at[i]) / piece).clamp(0.0, 1.0)
        } else {
            0.0
        },
    )
}

/// What it costs to go on: least in the middle of the road, much beside it, so that the way follows the road.
fn step(ground: &Ground, a: u32, b: u32, l: f32, lines: &[&Line]) -> Option<f32> {
    let weight = |i: u32| match ground.surface_at(i) {
        Surface::Tarmac | Surface::Dirt => {
            let near = 1.0 - ground.clear[i as usize] / 8.0;
            1.0 + 4.0 * near * near
        }
        Surface::Kerb => 8.0,
        Surface::Grass | Surface::Gravel => 30.0,
    };
    let (p, q) = (
        ground.places[a as usize].at(),
        ground.places[b as usize].at(),
    );
    if lines.iter().any(|line| line.between(p, q)) {
        return None;
    }
    Some(l * (weight(a) + weight(b)) / 2.0)
}

fn walk(ground: &Ground, came: &[u32], to: u32) -> Vec<V3> {
    let mut way = Vec::new();
    let mut i = to;
    while i != NONE {
        way.push(ground.places[i as usize].at());
        i = came[i as usize];
    }
    way.reverse();
    way
}

fn last(far: &[f32]) -> u32 {
    let reached = far.iter().enumerate().filter(|(_, d)| d.is_finite());
    reached
        .max_by(|a, b| a.1.total_cmp(b.1))
        .map_or(0, |(i, _)| i as u32)
}

fn farthest(ground: &Ground, far: &[f32]) -> V3 {
    ground.places[last(far) as usize].at()
}

/// How [`sideways`] goes.
pub struct Sideways {
    /// Only on the road, not over grass and gravel.
    pub road: bool,
    pub step: f64,
    pub limit: f64,
    /// As much of a gap, or of other ground, is stepped over.
    pub gap: f64,
}

impl Sideways {
    const ROAD: Self = Self {
        road: true,
        step: 0.25,
        limit: WIDEST,
        gap: 1.0,
    };
}

/// How far the ground goes from `p` to the right (`sign` 1) or left (-1) up to a wall, and its height there.
pub fn sideways(
    ground: &Ground,
    walls: &Walls,
    p: V3,
    right: V2,
    sign: f64,
    how: &Sideways,
    on: impl Fn(u32) -> bool,
) -> (f64, f64) {
    let mut y = p[1];
    let mut far = 0.0;
    let mut missing = 0.0;
    let mut before = flat(p);
    for k in 1..=(how.limit / how.step) as usize {
        let out = k as f64 * how.step;
        let q = [p[0] + right[0] * sign * out, p[2] + right[1] * sign * out];
        if walls.between(before, q, y) {
            break;
        }
        match ground
            .near(q, y, 1.2)
            .filter(|&i| (!how.road || ground.is_road(i)) && on(i))
        {
            Some(i) => {
                (far, missing) = (out, 0.0);
                y = f64::from(ground.places[i as usize].y);
            }
            None => {
                missing += how.step;
                if missing >= how.gap {
                    break;
                }
            }
        }
        before = q;
    }
    (far, y)
}

/// The middle of the road, a point every 2 metres.
pub struct Way {
    pub points: Vec<V3>,
    pub ahead: Vec<V2>,
    pub right: Vec<V2>,
    pub closed: bool,
}

impl Way {
    pub fn new(points: Vec<V3>, closed: bool) -> Self {
        let ahead = ahead(&smooth_points(&points, 2.0, closed), closed);
        let right = ahead.iter().copied().map(right_of).collect();
        Self {
            points,
            ahead,
            right,
            closed,
        }
    }

    /// Pulls a rough way into the middle of the road.
    fn through(ground: &Ground, rough: &[V3], closed: bool) -> Self {
        let mut points = resample(&smooth_points(rough, 1.5, closed), STEP, closed);
        for _ in 0..8 {
            points = resample(&smooth_points(&points, 2.5, closed), STEP, closed);
            on_ground(ground, &mut points);
            let way = Self::new(points, closed);
            let shift: Vec<f64> = (0..way.points.len())
                .map(|i| {
                    let far = |sign| {
                        sideways(
                            ground,
                            &ground.walls,
                            way.points[i],
                            way.right[i],
                            sign,
                            &Sideways::ROAD,
                            |_| true,
                        )
                        .0
                    };
                    (far(1.0) - far(-1.0)) / 2.0
                })
                .collect();
            let shift = smooth(&shift, 3.0, closed);
            points = way.points;
            for ((p, right), shift) in points.iter_mut().zip(&way.right).zip(shift) {
                p[0] += right[0] * shift * 0.6;
                p[2] += right[1] * shift * 0.6;
            }
        }
        points = resample(&smooth_points(&points, 2.0, closed), STEP, closed);
        on_ground(ground, &mut points);
        if !closed {
            // Smoothing draws the ends in: they go on to the end of the road.
            to_end(ground, &mut points);
            points.reverse();
            to_end(ground, &mut points);
            points.reverse();
        }
        let heights = smooth(
            &points.iter().map(|p| p[1]).collect::<Vec<_>>(),
            2.0,
            closed,
        );
        points.iter_mut().zip(heights).for_each(|(p, y)| p[1] = y);
        Self::new(points, closed)
    }
}

fn to_end(ground: &Ground, points: &mut Vec<V3>) {
    let n = points.len();
    let way = sub(flat(points[n - 1]), flat(points[n - 1 - 5.min(n - 1)]));
    let l = length(way).max(1e-9);
    for _ in 0..30 {
        let last = points[points.len() - 1];
        let to = [last[0] + way[0] / l * STEP, last[2] + way[1] / l * STEP];
        let Some(i) = ground.near(to, last[1], 1.5).filter(|&i| ground.is_road(i)) else {
            break;
        };
        if ground.walls.between(flat(last), to, last[1]) {
            break;
        }
        points.push([to[0], f64::from(ground.places[i as usize].y), to[1]]);
    }
}

fn on_ground(ground: &Ground, points: &mut [V3]) {
    for p in points {
        if let Some(i) = ground.near(flat(*p), p[1], 3.0) {
            p[1] = f64::from(ground.places[i as usize].y);
        }
    }
}
