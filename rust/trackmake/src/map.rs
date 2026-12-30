//! The map of a course: its picture, and the places the game's own map in the race is made of. Seen from above, east
//! (+X) to the right and north (-Z) up. Of an open road only what is raced, from the start line to the finish.

use crate::road::Course;

/// Places of the game's map (`GTCM`) along the course.
const PLACES: usize = 255;
/// A course of 30 km cut every 10 m has about 3,000: more than this is no course.
const MOST_CUTS: usize = 16_384;
/// The largest side of a picture.
const MOST_SIDE: usize = 4096;

type V2 = [f64; 2];

fn sub(a: V2, b: V2) -> V2 {
    [a[0] - b[0], a[1] - b[1]]
}

fn length(a: V2) -> f64 {
    (a[0] * a[0] + a[1] * a[1]).sqrt()
}

fn mix(a: V2, b: V2, t: f64) -> V2 {
    [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t]
}

/// A smooth line through the middle of the road, points about 2 m apart, as (x, z); `true`: it goes on from its last
/// point to its first. Fewer than two points: there is nothing to draw.
fn way(course: &Course) -> (Vec<V2>, bool) {
    if course.across.len() > MOST_CUTS {
        return (Vec::new(), false);
    }
    // (metres from the start line, place)
    let mut cuts: Vec<(f64, V2)> = Vec::with_capacity(course.across.len());
    for c in &course.across {
        let p = [f64::from(c.middle[0]), f64::from(c.middle[2])];
        let sound = c.at.is_finite() && p.iter().all(|v| v.abs() < 1e7);
        if sound && cuts.last().is_none_or(|(_, q)| length(sub(p, *q)) > 1e-3) {
            cuts.push((f64::from(c.at), p));
        }
    }
    let closed = !course.open && cuts.len() > 2;
    if closed && length(sub(cuts[0].1, cuts[cuts.len() - 1].1)) <= 1e-3 {
        cuts.pop();
    }
    let n = cuts.len();
    if n < 2 {
        return (Vec::new(), false);
    }
    // A centripetal Catmull-Rom curve: it passes through every point and makes no loops between unevenly spaced ones.
    let at = |i: usize| cuts[i % n].1;
    let pieces = if closed { n } else { n - 1 };
    let mut dense: Vec<(f64, V2)> = Vec::new();
    for i in 0..pieces {
        let (p1, p2) = (at(i), at(i + 1));
        let mirrored = |a: V2, b: V2| [2.0 * a[0] - b[0], 2.0 * a[1] - b[1]];
        let p0 = if closed || i > 0 {
            at(i + n - 1)
        } else {
            mirrored(p1, p2)
        };
        let p3 = if closed || i + 2 < n {
            at(i + 2)
        } else {
            mirrored(p2, p1)
        };
        let knot = |a: V2, b: V2| length(sub(b, a)).sqrt().max(1e-3);
        let (d0, d1, d2) = (knot(p0, p1), knot(p1, p2), knot(p2, p3));
        let tangent = |a: V2, b: V2, c: V2, first: f64, second: f64| -> V2 {
            std::array::from_fn(|k| {
                d1 * ((b[k] - a[k]) / first - (c[k] - a[k]) / (first + second)
                    + (c[k] - b[k]) / second)
            })
        };
        let (m1, m2) = (tangent(p0, p1, p2, d0, d1), tangent(p1, p2, p3, d1, d2));
        let (from, to) = (cuts[i].0, cuts[(i + 1) % n].0);
        let steps = ((length(sub(p2, p1)) / 2.0).ceil() as usize).clamp(1, 16);
        for s in 0..steps {
            let t = s as f64 / steps as f64;
            let (t2, t3) = (t * t, t * t * t);
            let p = std::array::from_fn(|k| {
                (2.0 * t3 - 3.0 * t2 + 1.0) * p1[k]
                    + (t3 - 2.0 * t2 + t) * m1[k]
                    + (-2.0 * t3 + 3.0 * t2) * p2[k]
                    + (t3 - t2) * m2[k]
            });
            dense.push((from + (to - from) * t, p));
        }
    }
    if !closed {
        dense.push(cuts[n - 1]);
    }
    let whole = f64::from(course.length);
    let raced = if course.open && whole > 0.0 && whole.is_finite() {
        // What lies before the start line and behind the finish is left out; both ends lie on their lines.
        let mut raced = Vec::new();
        for pair in dense.windows(2) {
            let [(a, p), (b, q)] = [pair[0], pair[1]];
            if b <= a || b <= 0.0 || a >= whole {
                continue;
            }
            if raced.is_empty() {
                raced.push(mix(p, q, ((0.0 - a) / (b - a)).clamp(0.0, 1.0)));
            }
            raced.push(mix(p, q, ((whole - a) / (b - a)).clamp(0.0, 1.0)));
        }
        raced
    } else {
        dense.into_iter().map(|(_, p)| p).collect()
    };
    if raced.len() < 2 {
        return (Vec::new(), false);
    }
    (raced, closed)
}

/// 255 places (x, z) evenly along the course, the first at the start line: on a ring the last stands one step before it,
/// on an open road at the finish. Empty when the course has no way.
pub fn points(course: &Course) -> Vec<[f32; 2]> {
    let (mut line, closed) = way(course);
    if closed {
        line.push(line[0]);
    }
    let whole: f64 = line.windows(2).map(|p| length(sub(p[1], p[0]))).sum();
    if whole <= 0.0 || whole.is_nan() {
        return Vec::new();
    }
    let step = whole / if closed { PLACES } else { PLACES - 1 } as f64;
    let (mut piece, mut behind) = (0, 0.0);
    (0..PLACES)
        .map(|i| {
            let along = step * i as f64;
            let mut long = length(sub(line[piece + 1], line[piece]));
            while behind + long < along && piece + 2 < line.len() {
                behind += long;
                piece += 1;
                long = length(sub(line[piece + 1], line[piece]));
            }
            let t = if long > 0.0 {
                ((along - behind) / long).clamp(0.0, 1.0)
            } else {
                0.0
            };
            mix(line[piece], line[piece + 1], t).map(|v| v as f32)
        })
        .collect()
}

const WHITE: [f64; 3] = [250.0, 250.0, 250.0];
const EDGE: [f64; 3] = [16.0, 16.0, 16.0];
const RED: [f64; 3] = [240.0, 48.0, 48.0];

/// Straight alpha: `colour` with `cover` of the pixel over what is there.
fn paint(pixel: &mut [u8], colour: [f64; 3], cover: f64) {
    let under = f64::from(pixel[3]) / 255.0 * (1.0 - cover);
    let alpha = cover + under;
    if alpha <= 0.0 {
        return;
    }
    for i in 0..3 {
        pixel[i] = ((colour[i] * cover + f64::from(pixel[i]) * under) / alpha + 0.5) as u8;
    }
    pixel[3] = (alpha * 255.0 + 0.5) as u8;
}

/// The pixels from `middle` at most `reach` away in each direction.
fn square(middle: V2, reach: V2, width: usize, height: usize) -> impl Iterator<Item = (usize, V2)> {
    let span = |axis: usize, end: usize| {
        let low = (middle[axis] - reach[axis]).floor().max(0.0) as usize;
        let high = (middle[axis] + reach[axis]).ceil().max(0.0) as usize;
        low..high.saturating_add(1).min(end)
    };
    let across = span(0, width);
    span(1, height).flat_map(move |y| {
        across
            .clone()
            .map(move |x| (y * width + x, [x as f64 + 0.5, y as f64 + 0.5]))
    })
}

/// The course as a picture of `width` x `height` pixels, RGBA8 with a clear ground: a white line with a dark edge, a
/// red mark at the start and, of an open road, a chequered one at the finish. As large as fits with a margin, the same
/// scale both ways. A course without a way gives a clear picture; no picture at all (empty) for a side of 0 or above
/// 4096.
pub fn draw(course: &Course, width: usize, height: usize) -> Vec<u8> {
    if !(1..=MOST_SIDE).contains(&width) || !(1..=MOST_SIDE).contains(&height) {
        return Vec::new();
    }
    let mut pixels = vec![0; width * height * 4];
    let (mut line, closed) = way(course);
    if line.is_empty() {
        return pixels;
    }
    let side = width.min(height) as f64;
    // Half the widths of the white line and of its edge, and half the length of a mark.
    let core = (side / 100.0).max(0.9);
    let edge = core * 2.2;
    let mark = edge * 2.0;
    let margin = mark + 1.0 + side / 32.0;
    let low: V2 = std::array::from_fn(|a| line.iter().map(|p| p[a]).fold(f64::INFINITY, f64::min));
    let high: V2 =
        std::array::from_fn(|a| line.iter().map(|p| p[a]).fold(f64::NEG_INFINITY, f64::max));
    let size = [width as f64, height as f64];
    let fit = |a: usize| (size[a] - 2.0 * margin) / (high[a] - low[a]).max(1e-9);
    let scale = fit(0).min(fit(1));
    if scale <= 0.0 || scale.is_nan() {
        return pixels;
    }
    for p in &mut line {
        *p = std::array::from_fn(|a| size[a] / 2.0 + (p[a] - (low[a] + high[a]) / 2.0) * scale);
    }
    if closed {
        line.push(line[0]);
    }

    let mut near = vec![f32::INFINITY; width * height];
    // A real course is a few times round the picture: one that zigzags without end is cut off.
    let mut ink = 64.0 * (width + height) as f64;
    for pair in line.windows(2) {
        let (a, b) = (pair[0], pair[1]);
        let go = sub(b, a);
        let long = length(go);
        ink -= long + 1.0;
        if ink < 0.0 {
            break;
        }
        let reach = std::array::from_fn(|k| go[k].abs() / 2.0 + edge + 1.0);
        for (i, at) in square(mix(a, b, 0.5), reach, width, height) {
            let from = sub(at, a);
            let t = if long > 0.0 {
                ((from[0] * go[0] + from[1] * go[1]) / (long * long)).clamp(0.0, 1.0)
            } else {
                0.0
            };
            near[i] = near[i].min(length(sub(at, mix(a, b, t))) as f32);
        }
    }
    for (pixel, d) in pixels.as_chunks_mut::<4>().0.iter_mut().zip(&near) {
        let d = f64::from(*d);
        let white = (core + 0.5 - d).clamp(0.0, 1.0);
        let colour = std::array::from_fn(|i| EDGE[i] + (WHITE[i] - EDGE[i]) * white);
        paint(pixel, colour, (edge + 0.5 - d).clamp(0.0, 1.0));
    }

    // A mark across the line at `at`, which runs towards `to`.
    let mut across = |at: V2, to: V2, chequered: bool| {
        let go = sub(to, at);
        let long = length(go);
        if long <= 0.0 {
            return;
        }
        let go = [go[0] / long, go[1] / long];
        let thick = (edge * if chequered { 0.8 } else { 0.5 }).max(1.0);
        for (i, p) in square(at, [mark + thick, mark + thick], width, height) {
            let from = sub(p, at);
            let along = from[0] * go[0] + from[1] * go[1];
            let side = from[1] * go[0] - from[0] * go[1];
            let cover = (mark + 0.5 - side.abs()).clamp(0.0, 1.0)
                * (thick + 0.5 - along.abs()).clamp(0.0, 1.0);
            let dark = ((side / thick).floor() + (along / thick).floor()) as i64 & 1 == 0;
            let colour = match (chequered, dark) {
                (false, _) => RED,
                (true, true) => EDGE,
                (true, false) => WHITE,
            };
            paint(&mut pixels[i * 4..][..4], colour, cover);
        }
    };
    // The direction of the line at its ends, over a few pixels so that one short piece does not turn the mark.
    let beside = |mut points: std::slice::Iter<V2>, at: V2| {
        (points.find(|p| length(sub(**p, at)) >= core)).copied()
    };
    if let Some(next) = beside(line.iter(), line[0]) {
        across(line[0], next, false);
    }
    if course.open {
        let end = line[line.len() - 1];
        let mut back = line.iter().rev();
        if let Some(before) = back.find(|p| length(sub(**p, end)) >= core) {
            across(end, *before, true);
        }
    }
    pixels
}
