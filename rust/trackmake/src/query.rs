//! What the game asks its road, with its own sums: the ground below a point (`FUN_00100a04`) and the metre of the lap
//! there (`FUN_00100e08`). Files are checked with it as the game will read them.

use crate::geom::{V2, V3, flat, sub};

/// A road as the game holds it.
pub struct Query<'a> {
    bytes: &'a [u8],
    low: V3,
    high: V3,
    pub length: f64,
    pub points: Vec<V3>,
    pub triangles: Vec<[u16; 3]>,
    pub surface: Vec<u8>,
    tree: usize,
    depth: usize,
    leaves: Vec<Leaf>,
    listed: Vec<u16>,
    /// Left, middle, right and the metre.
    pub checks: Vec<([V3; 3], f64)>,
    /// Places of the grid and where the car looks, in radians from +z towards +x.
    pub grid: Vec<(V3, f64)>,
    /// Corners and how many the wall has, at its first; below zero at its last.
    pub walls: Vec<(V3, i16)>,
}

struct Leaf {
    triangles: Vec<u16>,
    checks: std::ops::Range<usize>,
}

/// The ground below a point.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Below {
    pub y: f64,
    pub leaf: usize,
    pub triangle: u16,
}

impl<'a> Query<'a> {
    /// `None` if it is no road or cut off.
    pub fn new(bytes: &'a [u8]) -> Option<Self> {
        let u16_at = |at: usize| Some(u16::from_le_bytes(bytes.get(at..at + 2)?.try_into().ok()?));
        let u32_at =
            |at: usize| Some(u32::from_le_bytes(bytes.get(at..at + 4)?.try_into().ok()?) as usize);
        let float = |at: usize| Some(f64::from(f32::from_bits(u32_at(at)? as u32)));
        let point = |at: usize| Some([float(at)?, float(at + 4)?, float(at + 8)?]);
        if bytes.get(..4)? != b"RNW4" {
            return None;
        }
        let count = |i: usize| u16_at(0x38 + 2 * i).map(usize::from);
        let part = |i: usize| u32_at(0x58 + 4 * i);
        let leaves = (0..count(9)?)
            .map(|i| {
                let at = part(9)? + 16 * i;
                let list = u32_at(at + 8)?;
                let first = usize::from(u16_at(at + 4)?);
                let triangles = (0..usize::from(u16_at(at)?))
                    .map(|k| u16_at(list + 2 * k))
                    .collect::<Option<_>>()?;
                Some(Leaf {
                    triangles,
                    checks: first..first + usize::from(u16_at(at + 2)?),
                })
            })
            .collect::<Option<_>>()?;
        Some(Self {
            bytes,
            low: point(0x20)?,
            high: point(0x2c)?,
            length: float(0x14)?,
            points: (0..count(7)?)
                .map(|i| point(part(7)? + 16 * i))
                .collect::<Option<_>>()?,
            triangles: (0..count(8)?)
                .map(|i| {
                    let at = part(8)? + 12 * i;
                    Some([u16_at(at)?, u16_at(at + 2)?, u16_at(at + 4)?])
                })
                .collect::<Option<_>>()?,
            surface: (0..count(8)?)
                .map(|i| bytes.get(part(8)? + 12 * i + 6).map(|s| s & 31))
                .collect::<Option<_>>()?,
            tree: part(10)?,
            depth: count(10)?,
            leaves,
            listed: (0..count(3)?)
                .map(|i| u16_at(part(3)? + 2 * i))
                .collect::<Option<_>>()?,
            checks: (0..count(2)?)
                .map(|i| {
                    let at = part(2)? + 40 * i;
                    Some((
                        [point(at)?, point(at + 12)?, point(at + 24)?],
                        float(at + 36)?,
                    ))
                })
                .collect::<Option<_>>()?,
            grid: (0..count(1)?)
                .map(|i| Some((point(part(1)? + 16 * i)?, float(part(1)? + 16 * i + 12)?)))
                .collect::<Option<_>>()?,
            walls: (0..count(11)?)
                .map(|i| {
                    Some((
                        point(part(11)? + 16 * i)?,
                        u16_at(part(11)? + 16 * i + 12)? as i16,
                    ))
                })
                .collect::<Option<_>>()?,
        })
    }

    pub fn leaf(&self, p: V3) -> Option<usize> {
        let (mut low, mut high) = (self.low, self.high);
        let (mut node, mut leaf) = (self.tree, 0);
        for level in (0..self.depth).rev() {
            let cut = *self.bytes.get(node)?;
            let axis = usize::from(cut >> 6);
            if axis > 2 {
                return None;
            }
            let at = low[axis] + (high[axis] - low[axis]) * (f64::from(cut & 63) + 0.5) / 64.0;
            if p[axis] < at {
                high[axis] = at;
                node += 1;
            } else {
                low[axis] = at;
                node += 1 << level;
                leaf += 1 << level;
            }
        }
        (leaf < self.leaves.len()).then_some(leaf)
    }

    /// The highest ground at or below `p`.
    pub fn below(&self, p: V3) -> Option<Below> {
        let leaf = self.leaf(p)?;
        let mut best: Option<Below> = None;
        for &triangle in &self.leaves[leaf].triangles {
            let [a, b, c] = self
                .triangles
                .get(usize::from(triangle))?
                .map(|c| self.points.get(usize::from(c)).copied().unwrap_or_default());
            let whole = turned(sub(flat(b), flat(a)), sub(flat(c), flat(a)));
            if whole <= 0.0 {
                continue;
            }
            let at = sub(flat(p), flat(a));
            let (u, v) = (
                turned(at, sub(flat(c), flat(a))) / whole,
                turned(sub(flat(b), flat(a)), at) / whole,
            );
            let y = a[1] + u * (b[1] - a[1]) + v * (c[1] - a[1]);
            if u >= -1e-6
                && v >= -1e-6
                && u + v <= 1.0 + 1e-6
                && y <= p[1]
                && best.is_none_or(|l| y > l.y)
            {
                best = Some(Below { y, leaf, triangle });
            }
        }
        best
    }

    /// Every stretch of the road that holds `p`, looked up from `leaf`: how far its height is from that of `p`, and
    /// the metre of the lap there.
    pub fn stretches(&self, p: V3, leaf: usize) -> Vec<(f64, f64)> {
        let mut out = Vec::new();
        for &i in self
            .leaves
            .get(leaf)
            .and_then(|l| self.listed.get(l.checks.clone()))
            .unwrap_or_default()
        {
            let i = usize::from(i);
            let Some((a, at)) = self.checks.get(i) else {
                continue;
            };
            let (b, to) = &self.checks[(i + 1) % self.checks.len()];
            let to = if to < at { to + self.length } else { *to };
            if let Some((t, y)) = (0..2).find_map(|k| within(p, a[k], b[k], a[k + 1], b[k + 1])) {
                out.push((
                    (p[1] - y).abs(),
                    (at + (to - at) * t).rem_euclid(self.length),
                ));
            }
        }
        out
    }

    /// The metre of the lap at `p`: of all stretches that hold it the one nearest in height.
    pub fn metre(&self, p: V3, leaf: usize) -> Option<f64> {
        self.stretches(p, leaf)
            .into_iter()
            .min_by(|a, b| a.0.total_cmp(&b.0))
            .map(|s| s.1)
    }
}

fn turned(a: V2, b: V2) -> f64 {
    a[1] * b[0] - a[0] * b[1]
}

/// `FUN_00101594`: whether `p` lies between two checkpoints, on the half from `a..b` (the left ends) to `c..d`; how
/// far on from the first to the second it is, 0 to 1, and the height there.
fn within(p: V3, a: V3, b: V3, c: V3, d: V3) -> Option<(f64, f64)> {
    let (x, z) = (p[0] - a[0], p[2] - a[2]);
    let (ex, ez) = (c[0] - a[0], c[2] - a[2]);
    let across = ex * z - ez * x;
    if across > 0.0 {
        return None;
    }
    let (ax, az) = (b[0] - a[0], b[2] - a[2]);
    let side = z * ax - x * az;
    let (mut fx, mut fz) = (d[0] - c[0], d[2] - c[2]);
    let (gx, gz) = (d[0] - b[0], d[2] - b[2]);
    if side < 0.0
        || (p[2] - c[2]) * fx - (p[0] - c[0]) * fz > 0.0
        || gx * (p[2] - b[2]) - gz * (p[0] - b[0]) < 0.0
    {
        return None;
    }
    fx -= ax;
    fz -= az;
    let k = z * fx - x * fz;
    let (t, w) = if ex == 0.0 && ez == 0.0 {
        (-side / k, k / (az * fx - ax * fz))
    } else {
        let m = ex * az - ez * ax;
        let s = k + m;
        let root = s * s + (ez * fx - ex * fz) * side * 4.0;
        if root < 0.0 {
            return None;
        }
        let root = root.sqrt();
        (
            if (m - k) - root != 0.0 {
                2.0 * across / ((m - k) - root)
            } else {
                0.0
            },
            if s != root {
                side * -2.0 / (s - root)
            } else {
                0.0
            },
        )
    };
    let y =
        (1.0 - t) * (1.0 - w) * a[1] + t * (1.0 - w) * b[1] + (1.0 - t) * w * c[1] + t * w * d[1];
    Some((t, y))
}
