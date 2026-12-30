//! The game's files of a course, from the author's road.

use crate::ad;
use crate::cam::{self, Lens, Shot};
use crate::course::{RUN_OFF, RUN_UP, Sideways, Way, sideways};
use crate::drift;
use crate::geom::{V2, V3, along, distance, flat, length, right_of, sub, wide};
use crate::ground::Ground;
use crate::join;
use crate::light::{self, Light};
use crate::line::{Grip, Part, solve_part};
use crate::pack;
use crate::pieces::{self, Piece};
use crate::query::Query;
use crate::race_map;
use crate::rnw4::{self, Marks, Stand};
use crate::road::{Course, Cross, Fault, Point, Road, Surface, Wall};
use crate::scene::{self, Face, Sky};
use crate::sky::SkyLight;
use crate::spline::finer;
use serde::{Deserialize, Serialize};
use std::sync::atomic::{AtomicBool, Ordering};

/// Files made by another number are made anew.
pub const VERSION: u32 = 2;

/// A track as the maker takes it. Metres and directions are those of the course driven forward.
#[derive(Debug, Clone, Default, PartialEq, Serialize, Deserialize)]
pub struct Input {
    pub road: Road,
    pub walls: Vec<Wall>,
    pub course: Course,
    /// Where the cars start and the way they look, the first in front. Without any they stand behind the start line.
    pub grid: Vec<(Point, [f32; 3])>,
    /// The opponents' lines, or `None` for the maker's own.
    pub lines: Option<Lines>,
    /// Without any there is one every 110 metres.
    pub cameras: Vec<Camera>,
}

/// Lines through the course in the order of driving, points 1 to 10 m apart: of a ring from the start line round, of
/// an open road from its beginning to its end. One with fewer than 8 points is the maker's own.
#[derive(Debug, Clone, Default, PartialEq, Serialize, Deserialize)]
pub struct Lines {
    pub main: Vec<Point>,
    /// Where they pass another car.
    pub left: Vec<Point>,
    pub right: Vec<Point>,
}

/// A camera of replays, by metres of the course. On a ring `from > to` goes over the start line.
#[derive(Debug, Clone, Copy, PartialEq, Serialize, Deserialize)]
pub struct Camera {
    pub at: Point,
    /// `None`: it follows the car.
    pub target: Option<Point>,
    pub lens: Lens,
    pub from: f32,
    pub to: f32,
}

/// The sky and the light of a time of day: `Time::from` the light of a sky picture, or a plain day.
#[derive(Debug, Clone, PartialEq)]
pub struct Time {
    pub light: Light,
    pub sky: Sky,
    /// What cars mirror, as [`SkyLight::balls`] has it; made of the plain colours of `sky` without.
    pub balls: Option<Vec<u8>>,
    /// The light our renderer shines on the track with.
    pub file: Option<Vec<u8>>,
}

impl Time {
    pub const DAY: Self = Self {
        light: Light::DAY,
        sky: Sky::DAY,
        balls: None,
        file: None,
    };
}

impl From<&SkyLight> for Time {
    fn from(of: &SkyLight) -> Self {
        let (game, dome) = (of.game, of.dome);
        Self {
            light: Light {
                sun: game.sun,
                sunlight: game.sunlight,
                ambient: game.ambient,
                fog: game.fog,
                fog_near: game.fog_near,
                fog_far: game.fog_far,
                fog_bias: game.fog_bias,
                far: game.far,
                mirror: game.mirror,
                shadow: game.shadow,
            },
            sky: Sky {
                above: dome.above,
                horizon: dome.horizon,
                ground: dome.ground,
            },
            balls: Some(of.balls.clone()),
            file: Some(of.file()),
        }
    }
}

/// What the game's own renderer shows of the course.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Scenery {
    /// Nothing: ours draws the track.
    Ours,
    /// Road and walls in plain colours.
    Plain,
}

/// The files of a course at one time of day.
pub struct GameFiles {
    pub course: CourseFiles,
    pub lit: LitFiles,
}

/// What a course has once for all times of day.
pub struct CourseFiles {
    /// Of the pack, by their places in it: all but the sky.
    parts: [(usize, Vec<u8>); 3],
    pub ad: Vec<u8>,
    pub cam: Vec<u8>,
    pub cinf: Vec<u8>,
    /// `piece_gt5m/course_map_race/<label>.bin` and `.img`
    pub map_ribbon: Vec<u8>,
    pub map_picture: Vec<u8>,
    /// Metres from start to finish, and between the lowest and the highest place of the road.
    pub length: f32,
    pub climb: f32,
}

/// What it has for each of them.
pub struct LitFiles {
    /// `crs/<model>x`
    pub pack: Vec<u8>,
    pub envptr: Vec<u8>,
    /// The light of our renderer, when the time of day has one.
    pub light: Option<Vec<u8>>,
}

impl CourseFiles {
    pub fn at(&self, time: &Time) -> Result<LitFiles, Fault> {
        let dome = scene::model(&scene::dome(&time.sky));
        let [scenery, seen, road] = &self.parts;
        let parts = [
            (scenery.0, &scenery.1[..]),
            (pack::SKY, &dome),
            (pack::SKY_IN_MIRROR, &dome),
            (seen.0, &seen.1),
            (road.0, &road.1),
        ];
        let balls = match &time.balls {
            Some(pixels) => scene::pictured(pixels),
            None => scene::balls(&time.sky),
        };
        Ok(LitFiles {
            pack: pack::make(&parts, &balls)?,
            envptr: light::make(&time.light),
            light: time.file.clone(),
        })
    }
}

impl Input {
    /// The same track driven the other way: finish and start change places. Its lines are the maker's own, unless
    /// others are put in.
    pub fn reversed(&self) -> Self {
        let whole = self.course.length;
        let mut across: Vec<Cross> = (self.course.across.iter().rev())
            .map(|c| Cross {
                at: whole - c.at,
                left: c.right,
                middle: c.middle,
                right: c.left,
            })
            .collect();
        if !self.course.open
            && let Some(first) = across.pop()
        {
            across.insert(0, Cross { at: 0.0, ..first });
        }
        let cameras = (self.cameras.iter().rev())
            .map(|c| Camera {
                from: whole - c.to,
                to: whole - c.from,
                ..*c
            })
            .collect();
        Self {
            road: self.road.clone(),
            walls: self.walls.clone(),
            course: Course {
                open: self.course.open,
                length: whole,
                across,
            },
            grid: Vec::new(),
            lines: None,
            cameras,
        }
    }
}

/// Makes the files of `input` at one time of day. `stop` ends it early.
pub fn make(
    input: &Input,
    time: &Time,
    scenery: Scenery,
    stop: &AtomicBool,
) -> Result<GameFiles, Fault> {
    let course = make_course(input, scenery, stop)?;
    let lit = course.at(time)?;
    Ok(GameFiles { course, lit })
}

/// Makes the files of `input` that are the same at every time of day. `stop` ends it early.
pub fn make_course(
    input: &Input,
    scenery: Scenery,
    stop: &AtomicBool,
) -> Result<CourseFiles, Fault> {
    let go_on = || {
        if stop.load(Ordering::Relaxed) {
            Err(Fault::new("Stopped."))
        } else {
            Ok(())
        }
    };
    check(input)?;
    let road = join::mesh(&input.road);
    go_on()?;
    let ground = Ground::new(&road, &input.walls)?;
    go_on()?;
    let (way, marks) = way(&input.course)?;
    let grid = grid(input, &ground, &way, marks);
    let made = rnw4::make(&road, &ground, &input.walls, &way, marks, &grid)?;
    go_on()?;
    let query = Query::new(&made.bytes)
        .ok_or_else(|| Fault::new("The road does not come out of its own file again."))?;
    let course = Laid {
        input,
        ground: &ground,
        query: &query,
        way: &way,
        marks,
        length: made.length,
    };
    course.check_ground()?;
    let [main, left, right] = course.lines()?;
    go_on()?;

    let (low, high) =
        road.points
            .iter()
            .fold(([f32::INFINITY; 3], [f32::NEG_INFINITY; 3]), |(l, h), p| {
                (
                    std::array::from_fn(|a| f32::min(l[a], p[a])),
                    std::array::from_fn(|a| f32::max(h[a], p[a])),
                )
            });
    let faces = match scenery {
        Scenery::Ours => scene::mark(low, high),
        Scenery::Plain => plain(&road, &input.walls),
    };
    let raced = marks.start..marks.finish.unwrap_or(way.points.len() - 1) + 1;
    let map = race_map::make(&way.points[raced], way.closed);
    let heights = input
        .course
        .across
        .iter()
        .filter(|c| (0.0..=input.course.length).contains(&c.at))
        .map(|c| c.middle[1]);
    let climb =
        heights.clone().fold(f32::NEG_INFINITY, f32::max) - heights.fold(f32::INFINITY, f32::min);
    Ok(CourseFiles {
        parts: [
            (pack::SCENERY, scene::model(&faces)),
            (pack::SEEN, scene::seen(low, high)),
            (pack::ROAD, made.bytes.clone()),
        ],
        cinf: drift::make(&course.bends(&main), course.length as f32),
        ad: ad::make(&main, &left, &right),
        cam: cam::make(&course.shots(), made.length as f32),
        map_ribbon: map.ribbon,
        map_picture: map.picture,
        length: input.course.length,
        climb: climb.max(0.0),
    })
}

/// What no course of [`crate::course::find`] can be.
fn check(input: &Input) -> Result<(), Fault> {
    let course = &input.course;
    let points = course
        .across
        .iter()
        .flat_map(|c| [c.left, c.middle, c.right]);
    let lines = input
        .lines
        .iter()
        .flat_map(|l| [&l.main, &l.left, &l.right])
        .flatten()
        .copied();
    let others = input
        .cameras
        .iter()
        .map(|c| c.at)
        .chain(input.grid.iter().map(|g| g.0));
    let sound = points
        .chain(lines)
        .chain(others)
        .flatten()
        .all(|v| v.is_finite() && f64::from(v.abs()) <= crate::ground::REACH);
    let rising = course
        .across
        .windows(2)
        .all(|w| w[0].at < w[1].at && distance(wide(w[0].middle), wide(w[1].middle)) > 0.5);
    let whole = course.length;
    if !sound || !rising || course.across.len() < 8 || !(400.0..=31_000.0).contains(&whole) {
        return Err(Fault::new(
            "The way of the road is damaged. Work it out again.",
        ));
    }
    let (first, last) = (
        course.across[0].at,
        course.across[course.across.len() - 1].at,
    );
    let right = if course.open {
        first <= 1.0 - RUN_UP as f32 && last >= whole + RUN_OFF as f32 - 1.0 && last < 40_000.0
    } else {
        first == 0.0 && last < whole
    };
    if !right {
        return Err(Fault::new(format!(
            "An open road needs {RUN_UP} m of road before the start line and {RUN_OFF} m behind the finish; driven the other way it is the reverse."
        )));
    }
    Ok(())
}

/// The way in steps of 2 metres, with a place on the start line and one on the finish.
fn way(course: &Course) -> Result<(Way, Marks), Fault> {
    let middle: Vec<V3> = course.across.iter().map(|c| wide(c.middle)).collect();
    if !course.open {
        return Ok((
            Way::new(finer(middle, 2.0, true), true),
            Marks {
                start: 0,
                finish: None,
            },
        ));
    }
    let points = finer(middle, 2.0, false);
    let place = |metre: f32| {
        let i = course.across.iter().position(|c| c.at >= metre - 0.01)?;
        let at = wide(course.across[i].middle);
        (0..points.len())
            .min_by(|&a, &b| distance(points[a], at).total_cmp(&distance(points[b], at)))
    };
    match (place(0.0), place(course.length)) {
        (Some(start), Some(finish)) if start < finish => Ok((
            Way::new(points, false),
            Marks {
                start,
                finish: Some(finish),
            },
        )),
        _ => Err(Fault::new(
            "The way of the road is damaged. Work it out again.",
        )),
    }
}

fn grid(input: &Input, ground: &Ground, way: &Way, marks: Marks) -> Vec<Stand> {
    const PLACES: usize = 6;
    let mut out: Vec<Stand> = (input.grid.iter())
        .take(PLACES)
        .filter_map(|(at, ahead)| {
            let ahead = [f64::from(ahead[0]), f64::from(ahead[2])];
            let l = length(ahead);
            (l > 1e-6).then(|| Stand {
                at: wide(*at),
                ahead: [ahead[0] / l, ahead[1] / l],
            })
        })
        .collect();
    let n = way.points.len();
    let taken = out
        .last()
        .map_or(0.0, |s| distance(s.at, way.points[marks.start]) - 2.0);
    for i in 0..PLACES - out.len() {
        let back = taken + 10.0 + 8.0 * i as f64;
        let steps = (back / 2.0).round() as usize;
        let p = if way.closed {
            (marks.start + n - steps % n) % n
        } else {
            marks.start.saturating_sub(steps)
        };
        let far = |sign| {
            let road = Sideways {
                road: true,
                step: 0.25,
                limit: 6.0,
                gap: 1.0,
            };
            sideways(
                ground,
                &ground.walls,
                way.points[p],
                way.right[p],
                sign,
                &road,
                |_| true,
            )
            .0
        };
        let side = if i % 2 == 0 { -1.0 } else { 1.0 };
        let out_by = (far(side) - 1.6).clamp(0.0, 3.0) * side;
        let mut at = way.points[p];
        at[0] += way.right[p][0] * out_by;
        at[2] += way.right[p][1] * out_by;
        out.push(Stand {
            at,
            ahead: way.ahead[p],
        });
    }
    for s in &mut out {
        if let Some(i) = ground.near(flat(s.at), s.at[1], 3.0) {
            s.at[1] = f64::from(ground.places[i as usize].y);
        }
    }
    out
}

/// A course with its road made.
struct Laid<'a> {
    input: &'a Input,
    ground: &'a Ground,
    query: &'a Query<'a>,
    way: &'a Way,
    marks: Marks,
    /// The whole ring of the game.
    length: f64,
}

/// Behind a finish the game lets opponents drive on at 80 km/h. So many metres before the end of the road they slow
/// down to so many metres a second, in steps, or they would run into its end.
const SLOWING: [(f64, f64); 3] = [(180.0, 12.0), (120.0, 5.0), (80.0, 2.0)];
/// There the line swings from side to side, so many metres to a side: the game knows a speed for bends only.
const SWING: f64 = 12.0;

impl Laid<'_> {
    /// The road under its own middle, asked as the game asks: is there ground, and only one place on the lap?
    fn check_ground(&self) -> Result<(), Fault> {
        for (i, &middle) in self.way.points.iter().enumerate() {
            // Cars drive over a gap of half a metre.
            let ahead = self.way.ahead[i];
            let ground = [0.0, 0.6, -0.6].into_iter().find_map(|d| {
                let p = [
                    middle[0] + ahead[0] * d,
                    middle[1],
                    middle[2] + ahead[1] * d,
                ];
                Some((p, self.query.below([p[0], p[1] + 1.0, p[2]])?))
            });
            let Some((p, below)) = ground else {
                return Err(Fault::at("There is a hole in the road.", middle));
            };
            if p[1] - below.y > 1.0 {
                return Err(Fault::at("There is a step in the road.", p));
            }
            let own = rnw4::metre_of(self.way, self.marks, i, self.length);
            let twice = self
                .query
                .stretches([p[0], below.y, p[2]], below.leaf)
                .iter()
                .any(|(high, metre)| {
                    let off = (metre - own).rem_euclid(self.length);
                    *high < 5.0 && off.min(self.length - off) > 40.0
                });
            if twice {
                return Err(Fault::at(
                    "Two stretches of the road lie so close together here that the game cannot tell them apart. Put a wall between them.",
                    p,
                ));
            }
        }
        for s in &self.query.grid {
            let p = s.0;
            if self
                .query
                .below([p[0], p[1] + 0.5, p[2]])
                .is_none_or(|b| p[1] - b.y > 0.5)
            {
                return Err(Fault::at(
                    "A place of the starting grid does not stand on the road.",
                    p,
                ));
            }
        }
        Ok(())
    }

    /// The opponents' main line and those they pass on, as the game takes them.
    fn lines(&self) -> Result<[Vec<Piece>; 3], Fault> {
        let course = &self.input.course;
        let through = |of: fn(&Lines) -> &Vec<Point>, part: Part| -> Vec<V3> {
            let given = self
                .input
                .lines
                .as_ref()
                .map(of)
                .filter(|line| line.len() >= 8);
            let places: Vec<V3> = match given {
                Some(line) => line.iter().copied().map(wide).collect(),
                None => solve_part(course, &[], &Grip::default(), part)
                    .iter()
                    .map(|p| wide(p.place))
                    .collect(),
            };
            finer(places, 2.0, !course.open)
        };
        let main = self
            .line(through(|l| &l.main, Part::Whole))
            .map_err(|p| Fault::at("The racing line leaves the road here.", p))?;
        // A passing line the game would throw away is of no use; the main line is.
        let pass = |line: Vec<V3>| self.line(line).unwrap_or_else(|_| main.clone());
        let (left, right) = (
            pass(through(|l| &l.left, Part::Left)),
            pass(through(|l| &l.right, Part::Right)),
        );
        Ok([main, left, right])
    }

    /// Pieces of a line in the order of the game's metres. `Err`: the place where the game would lose it.
    fn line(&self, line: Vec<V3>) -> Result<Vec<Piece>, V3> {
        // The first point lies a little behind the start line, or the finish. The game looks for it from high above:
        // below a bridge it would be found on that, so it may lie farther on.
        let mut lost = Err([0.0; 3]);
        for first in [5.0, 30.0, 60.0, 100.0] {
            lost = self.line_from(line.clone(), first);
            if lost.is_ok() {
                break;
            }
        }
        lost
    }

    fn line_from(&self, mut line: Vec<V3>, first: f64) -> Result<Vec<Piece>, V3> {
        if self.way.closed {
            let first = along(&line, true).0.partition_point(|a| *a < first);
            let n = line.len();
            line.rotate_left(first % n);
        }
        let mut knots = Vec::new();
        loop {
            let pieces = if self.way.closed {
                pieces::cut(&line, true, &knots, first + 11.0)
            } else {
                self.open_line(line.clone(), first, &knots)
            };
            let Err(lost) = self.follow(&pieces) else {
                return Ok(pieces);
            };
            // Looked for from too high up, a point below a bridge is found on it. The nearer the point before it, the
            // closer the game looks: one more goes there.
            let near = nearest(&line, lost);
            let more = (1..)
                .map(|k| near.saturating_sub(7 * k))
                .find(|k| !knots.contains(k));
            match more {
                Some(k) if k > 0 && knots.len() < 24 => knots.push(k),
                _ => return Err(lost),
            }
        }
    }

    fn open_line(&self, mut line: Vec<V3>, begin: f64, more: &[usize]) -> Vec<Piece> {
        let finish = nearest(&line, self.way.points[self.marks.finish.unwrap_or(0)]);
        let (at, whole) = along(&line, false);
        let slow_from = at.partition_point(|a| *a < whole - SLOWING[0].0);
        let (last, first) = (
            at.partition_point(|a| *a < whole - 2.0),
            at.partition_point(|a| *a < 4.0),
        );
        let go = crate::geom::ahead(&line, false);
        for i in slow_from..line.len() {
            let to = at[i] - at[slow_from];
            let swing = 1.2 * (to / SWING).min(1.0) * libm::sin(to * std::f64::consts::PI / SWING);
            let right = right_of(go[i]);
            line[i][0] += right[0] * swing;
            line[i][2] += right[1] * swing;
        }
        let behind = (at.partition_point(|a| *a < at[finish] + begin)).max(finish + 1);
        let line = &line[first..=last];
        let mut knots = vec![behind - first];
        knots.extend(
            more.iter()
                .filter(|k| (first..last).contains(k))
                .map(|k| k - first),
        );
        let swings = ((whole - at[slow_from.min(at.len() - 1)]) / SWING) as usize;
        knots.extend((0..=swings).map(|k| {
            let metre = at[slow_from.min(at.len() - 1)] + k as f64 * SWING;
            at.partition_point(|a| *a < metre).min(last) - first
        }));
        let mut pieces = pieces::cut(line, false, &knots, 4.0);
        let place = |p: V2| {
            (0..line.len())
                .min_by(|&a, &b| {
                    length(sub(flat(line[a]), p)).total_cmp(&length(sub(flat(line[b]), p)))
                })
                .unwrap_or(0)
                + first
        };
        let mut zero = 0;
        for (i, piece) in pieces.iter_mut().enumerate() {
            let begins = place(piece.at);
            if begins <= behind {
                zero = i;
            }
            if begins + 1 >= slow_from {
                let left = whole - at[begins];
                let step = SLOWING.iter().rev().find(|s| left <= s.0);
                pieces::slow(piece, step.unwrap_or(&SLOWING[0]).1);
            }
        }
        // The game's lap begins behind the finish.
        pieces.rotate_left(zero);
        pieces
    }

    /// The metres of a line, read as the game does when it loads it: each point by its height above the last one's ground, its metre
    /// of the lap larger than the last one's.
    fn follow(&self, pieces: &[Piece]) -> Result<Vec<f64>, V3> {
        let mut y = 1000.0;
        let mut last: Option<(V2, f64)> = None;
        let mut metres = Vec::with_capacity(pieces.len());
        for p in pieces {
            // The game adds 2 m more where it knew the ground, or not: both must find the same.
            let from = last.map_or(1000.0, |(q, _)| y + 0.1 * length(sub(p.at, q)) + 1.0);
            let more = from + 2.5;
            let at = |high: f64| self.query.below([p.at[0], high, p.at[1]]);
            let lost = [p.at[0], if last.is_some() { y } else { 0.0 }, p.at[1]];
            let below = at(from).or_else(|| at(from + 100.0)).ok_or(lost)?;
            if at(more).is_none_or(|b| b.y != below.y) {
                return Err(lost);
            }
            let metre = self
                .query
                .metre([p.at[0], below.y, p.at[1]], below.leaf)
                .ok_or(lost)?;
            if last.is_some_and(|(_, before)| metre <= before) {
                return Err(lost);
            }
            y = below.y;
            last = Some((p.at, metre));
            metres.push(metre);
        }
        Ok(metres)
    }

    /// The sections of the drift trial: the three sharpest bends with room for a run-up to the first.
    fn bends(&self, main: &[Piece]) -> Vec<[f32; 2]> {
        let Ok(metres) = self.follow(main) else {
            return Vec::new();
        };
        // An open road is driven from its start on.
        let begin = match self.way.closed {
            true => 5.0,
            false => self.length - self.input.course.length as f64 + drift::ROOM,
        };
        let mut sharp: Vec<(&Piece, f64)> = main
            .iter()
            .zip(metres)
            .filter(|(p, _)| p.radius != 0.0 && (p.speed == 0 || p.speed == pieces::PASSED))
            .collect();
        sharp.sort_by(|a, b| a.0.radius.abs().total_cmp(&b.0.radius.abs()));
        let mut out: Vec<[f32; 2]> = Vec::new();
        for (_, at) in sharp {
            let (from, to) = (
                (at - 70.0).max(begin) as f32,
                (at + 90.0).min(self.length - 5.0) as f32,
            );
            if out.len() < 3 && to - from > 60.0 && out.iter().all(|[a, b]| to < *a || from > *b) {
                out.push([from, to]);
            }
        }
        out.sort_by(|a, b| a[0].total_cmp(&b[0]));
        out
    }

    fn shots(&self) -> Vec<Shot> {
        // The game counts an open road from its finish.
        let zero = if self.way.closed {
            0.0
        } else {
            self.input.course.length
        };
        let whole = self.length as f32;
        let mut out = Vec::new();
        for c in &self.input.cameras {
            let shot = |from: f32, to: f32| Shot {
                at: c.at,
                target: c.target,
                lens: c.lens,
                from,
                to,
            };
            let (from, to) = (
                (c.from - zero).rem_euclid(whole),
                (c.to - zero).rem_euclid(whole),
            );
            if from < to {
                out.push(shot(from, to));
            } else {
                out.push(shot(from, whole));
                out.push(shot(0.0, to));
            }
        }
        if out.is_empty() {
            return self.own_shots();
        }
        // One after the other without a gap, from metre 0 to the end.
        out.retain(|s| s.to - s.from > 1.0);
        out.sort_by(|a, b| a.from.total_cmp(&b.from));
        for i in 0..out.len() {
            out[i].to = out
                .get(i + 1)
                .map_or(whole, |n| n.from.max(out[i].from + 1.0));
        }
        if let Some(first) = out.first_mut() {
            first.from = 0.0;
        }
        out
    }

    /// A camera every 110 metres beside the road, in turn left and right.
    fn own_shots(&self) -> Vec<Shot> {
        let n = self.way.points.len();
        let count = (self.length / 110.0).max(1.0) as usize;
        let first = self.marks.finish.unwrap_or(self.marks.start);
        (0..count)
            .map(|i| {
                let part = |k: f64| self.length * k / count as f64;
                let place = (first + (part(i as f64 + 0.5) / 2.0) as usize) % n;
                let (p, right) = (self.way.points[place], self.way.right[place]);
                let side = if i % 2 == 0 { -1.0 } else { 1.0 };
                let any = Sideways {
                    road: false,
                    step: 0.5,
                    limit: 14.0,
                    gap: 1.0,
                };
                let (far, y) = sideways(
                    self.ground,
                    &self.ground.walls,
                    p,
                    right,
                    side,
                    &any,
                    |_| true,
                );
                let out = (far - 1.3).max(3.0) * side;
                Shot {
                    at: [
                        p[0] + right[0] * out,
                        y.max(p[1]) + [2.0, 4.5, 7.0][i % 3],
                        p[2] + right[1] * out,
                    ]
                    .map(|v| v as f32),
                    target: None,
                    lens: Lens::Metres([9.0, 14.0, 7.0, 20.0][i % 4]),
                    from: part(i as f64) as f32,
                    to: part(i as f64 + 1.0) as f32,
                }
            })
            .collect()
    }
}

fn nearest(line: &[V3], p: V3) -> usize {
    (0..line.len())
        .min_by(|&a, &b| distance(line[a], p).total_cmp(&distance(line[b], p)))
        .unwrap_or(0)
}

/// Road and walls in the colours of their kinds, light and dark in turn so that one sees the speed.
fn plain(road: &Road, walls: &[Wall]) -> Vec<Face> {
    let turn = |p: [f32; 3], side: f32| {
        ((p[0] / side).floor() + (p[2] / side).floor()).rem_euclid(2.0) * 0.04
    };
    let mut faces: Vec<Face> = (road.triangles.iter())
        .map(|t| {
            let at = t.corners.map(|c| road.points[c as usize]);
            let middle = std::array::from_fn(|a| (at[0][a] + at[1][a] + at[2][a]) / 3.0);
            let base = match t.surface {
                Surface::Tarmac => [0.30, 0.29, 0.29],
                Surface::Kerb => [0.72, 0.19, 0.19],
                Surface::Grass => [0.23, 0.48, 0.21],
                Surface::Gravel => [0.72, 0.66, 0.52],
                Surface::Dirt => [0.53, 0.35, 0.18],
            };
            (at, [scene::colour(base.map(|v| v + turn(middle, 9.0))); 3])
        })
        .collect();
    for wall in walls {
        let n = wall.points.len();
        for i in 0..if wall.closed { n } else { n.saturating_sub(1) } {
            let (a, b) = (wall.points[i], wall.points[(i + 1) % n]);
            let up = |p: Point| [p[0], p[1] + 1.1, p[2]];
            let shade = turn(std::array::from_fn(|k| (a[k] + b[k]) / 2.0), 6.0) > 0.02;
            let colour = [scene::colour(if shade { [0.80, 0.16, 0.16] } else { [0.9; 3] }); 3];
            let quad = [[a, b, up(a)], [up(a), b, up(b)]];
            faces.extend(
                quad.into_iter()
                    .flat_map(|q| [(q, colour), ([q[0], q[2], q[1]], colour)]),
            );
        }
    }
    faces
}
