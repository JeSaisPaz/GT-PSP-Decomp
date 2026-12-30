//! The light of a sky picture: what our shaders light a track with, and the same light for the game's own cars.
//!
//! Directions are those of the road (+Y up, east +X, north -Z). The picture lies as the track file keeps it: row 0 at
//! the top, and the direction (x, y, z) at `u = atan2(x, z) / 2π + 0.5`, `v = acos(y) / π`, before the turn.

use libm::{acos, atan2, cos, fmod, pow, sin};
use std::f64::consts::{PI, TAU};

/// Latitude and longitude, twice as wide as high, linear light, row by row from the top.
#[derive(Debug, Clone, Copy)]
pub struct SkyPicture<'a> {
    pub width: usize,
    pub height: usize,
    pub light: &'a [[f32; 3]],
}

/// What the author chooses for a time of day.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct SkyChoice {
    /// Radians around +Y, +Z towards +X.
    pub turn: f32,
    /// All light of this time is multiplied by it before it is shown; above 0 to 1000. 1 suits a sky picture of a day
    /// as Poly Haven's are; a night picture of theirs is as bright as that and needs about 0.05.
    pub exposure: f32,
    /// Lamps are lit: cars mirror them, and the ground around is at least as bright as under them.
    pub lamps: bool,
}

/// Cars of mods begin to light their lamps when the game's sunlight and ambient light together are darker than this
/// (`runtime/mod/api/race_scene.cpp`, by the brightness of red, green and blue).
pub const LAMPS_ON_BELOW: f32 = 0.65;
/// Below this their lamps are fully lit (the same place).
pub const LAMPS_FULL_BELOW: f32 = 0.45;

/// Pixels of each side of one mirror ball.
pub const BALL: usize = 64;

/// The sky is shown this much darker than it lights: else it burns out white beside the ground.
const SKY_SHOWN: f32 = 0.45;
/// And cars mirror it about half as bright.
const SKY_MIRRORED: f64 = 0.5;
/// What the ground around the track throws back of the light on it.
const ALBEDO: [f64; 3] = [0.13, 0.14, 0.09];
/// A lower sun is lifted to this height of its direction (7 degrees): shadows would reach across the whole course.
const LOWEST_SUN: f64 = 0.125;
/// A spot with less than this share of the light on the ground is no sun: it would cast no shadow one could see.
const WEAKEST_SUN: f64 = 0.01;
const MOST_HEIGHT: usize = 2048;
/// The reader of the light file refuses larger numbers.
const MOST_LIGHT: f64 = 1e5;

#[derive(Debug, Clone, PartialEq)]
pub struct SkyLight {
    /// Towards the sun, a unit vector; straight up when there is none.
    pub sun: [f32; 3],
    /// What a white wall facing the sun shows of it, exposure included; black when there is no sun.
    pub sun_colour: [f32; 3],
    /// What a white wall facing `n` shows of the sky and the ground around, exposure included: the sum of these times
    /// 1, y, z, x, xy, yz, 3zz - 1, xz, xx - yy of `n`.
    pub around: [[f32; 3]; 9],
    /// What the sky's picture is multiplied by, besides the exposure, when it is shown.
    pub sky: f32,
    /// Two mirror balls of [`BALL`] x [`BALL`] pixels, RGB8, one under the other as the DDS of pack entry 6 has them:
    /// the duller one first. Black outside the circles.
    pub balls: Vec<u8>,
    pub dome: Dome,
    pub game: GameLight,
}

impl SkyLight {
    /// The file `light` beside the course's own files, as our renderer reads it (`read_track_light`).
    pub fn file(&self) -> Vec<u8> {
        let numbers = (self.sun.iter())
            .chain(&self.sun_colour)
            .chain(self.around.as_flattened())
            .chain([&self.sky]);
        let mut out = b"gtlight1".to_vec();
        out.extend(numbers.flat_map(|v| v.to_le_bytes()));
        out
    }
}

/// Colours of the game's sky dome, as they are seen (0 to 1).
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Dome {
    pub above: [f32; 3],
    pub horizon: [f32; 3],
    pub ground: [f32; 3],
}

/// Every value of `.envptr` that depends on the time of day. Colours are what the game multiplies with.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct GameLight {
    /// `lights.0.position`: towards the sun, a unit vector.
    pub sun: [f32; 3],
    /// `lights.0.diffuse` and `lights.0.specular`.
    pub sunlight: [f32; 3],
    /// `lights.0.ambient`.
    pub ambient: [f32; 3],
    /// `fog.RGBA`, the sky just above the horizon.
    pub fog: [f32; 3],
    /// `fog.near`, metres.
    pub fog_near: f32,
    /// `fog.far`, metres.
    pub fog_far: f32,
    /// `fog.bias`.
    pub fog_bias: f32,
    /// `etc.far`: how far one sees at all, metres.
    pub far: f32,
    /// `etc.envmapRate`: how much cars mirror.
    pub mirror: f32,
    /// `shadow.RGBA` without its alpha: what a car's shadow darkens towards.
    pub shadow: [f32; 3],
}

impl GameLight {
    /// How far cars of mods have their lamps on in this light, 0 to 1, as the host reckons it.
    pub fn night(&self) -> f32 {
        let all: [f32; 3] = std::array::from_fn(|c| self.sunlight[c] + self.ambient[c]);
        ((LAMPS_ON_BELOW - brightness(all.map(f64::from)) as f32)
            / (LAMPS_ON_BELOW - LAMPS_FULL_BELOW))
            .clamp(0.0, 1.0)
    }
}

type Rgb = [f64; 3];

fn brightness(c: Rgb) -> f64 {
    0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2]
}

fn add(sum: &mut Rgb, c: Rgb, weight: f64) {
    for i in 0..3 {
        sum[i] += c[i] * weight;
    }
}

fn single(c: Rgb) -> [f32; 3] {
    c.map(|v| v.clamp(-MOST_LIGHT, MOST_LIGHT) as f32)
}

/// Linear light as our renderer shows it (`shown` in `shaders/gpu_track.glsl`): as it is up to about half of white,
/// then ever slower.
fn shown(v: f64) -> f64 {
    const EVEN: f64 = 0.55;
    let over = (v - EVEN).max(0.0) / (1.0 - EVEN);
    pow(
        (v.min(EVEN) + (1.0 - EVEN) * over / (1.0 + over)).max(0.0),
        1.0 / 2.2,
    )
}

/// The picture with the directions of its pixels, turned.
struct Sphere<'a> {
    width: usize,
    height: usize,
    light: &'a [[f32; 3]],
    /// (x, z) of each column's direction, seen from above.
    columns: Vec<[f64; 2]>,
}

impl Sphere<'_> {
    /// Sine and cosine of the row's angle from straight up.
    fn row(&self, y: usize) -> (f64, f64) {
        let v = (y as f64 + 0.5) / self.height as f64 * PI;
        (sin(v), cos(v))
    }

    /// The part of the whole sphere one pixel of a row is.
    fn part(&self, sine: f64) -> f64 {
        sine * (PI / self.height as f64) * (TAU / self.width as f64)
    }

    /// Calls `f` with the colour, the direction and the part of the sphere of every pixel of the rows.
    fn each(&self, rows: std::ops::Range<usize>, mut f: impl FnMut(Rgb, [f64; 3], f64)) {
        for y in rows {
            let (sine, cosine) = self.row(y);
            let part = self.part(sine);
            let row = &self.light[y * self.width..][..self.width];
            for (c, [x, z]) in row.iter().zip(&self.columns) {
                f(c.map(f64::from), [sine * x, cosine, sine * z], part);
            }
        }
    }

    fn mean(&self, rows: std::ops::Range<usize>, most: impl Fn(Rgb, [f64; 3]) -> Rgb) -> Rgb {
        let (mut sum, mut all) = ([0.0; 3], 0.0);
        self.each(rows, |c, d, part| {
            add(&mut sum, most(c, d), part);
            all += part;
        });
        sum.map(|v| v / all)
    }
}

struct Sun {
    to: [f64; 3],
    /// Its light on a surface that faces it.
    light: Rgb,
    /// The disc, and what was around it: the sky keeps no more than that there.
    inside: f64,
    around: Rgb,
}

impl Sun {
    fn covers(&self, d: [f64; 3]) -> bool {
        d[0] * self.to[0] + d[1] * self.to[1] + d[2] * self.to[2] > self.inside
    }
}

/// The brightest spot above the horizon, over what is around it.
fn sun(sky: &Sphere) -> Option<Sun> {
    let (mut most, mut at, mut ground) = (-1.0, [0.0, 1.0, 0.0], 0.0);
    sky.each(0..sky.height / 2, |c, d, part| {
        let b = brightness(c);
        ground += b * d[1].max(0.0) * part;
        if b > most {
            (most, at) = (b, d);
        }
    });
    // 4 degrees around it, and the ring to 6; wider where the picture is too coarse for that.
    let radius = (4.0 * PI / 180.0).max(2.5 * PI / sky.height as f64);
    let (inside, outside) = (cos(radius), cos((1.5 * radius).min(PI)));
    let near = |d: [f64; 3]| d[0] * at[0] + d[1] * at[1] + d[2] * at[2];
    let row = (acos(at[1].clamp(-1.0, 1.0)) / PI * sky.height as f64) as usize;
    let reach = (1.5 * radius / PI * sky.height as f64) as usize + 1;
    let rows = row.saturating_sub(reach)..(row + reach + 1).min(sky.height);

    let (mut around, mut ring) = ([0.0; 3], 0u32);
    sky.each(rows.clone(), |c, d, _| {
        if near(d) > outside && near(d) < inside {
            add(&mut around, c, 1.0);
            ring += 1;
        }
    });
    if ring == 0 {
        return None;
    }
    let around = around.map(|v| v / f64::from(ring));
    let (mut light, mut middle) = ([0.0; 3], [0.0; 3]);
    sky.each(rows, |c, d, part| {
        if near(d) > inside {
            let over: Rgb = std::array::from_fn(|i| (c[i] - around[i]).max(0.0));
            add(&mut light, over, part);
            add(&mut middle, d, brightness(over) * part);
        }
    });
    let length = (middle.iter().map(|v| v * v).sum::<f64>()).sqrt();
    if !(brightness(light) > WEAKEST_SUN * ground && length > 0.0) {
        return None;
    }
    Some(Sun {
        to: middle.map(|v| v / length),
        light,
        inside,
        around,
    })
}

pub fn light(sky: &SkyPicture, choice: &SkyChoice) -> Result<SkyLight, &'static str> {
    let SkyPicture {
        width,
        height,
        light,
    } = *sky;
    if !(2..=MOST_HEIGHT).contains(&height) || width != 2 * height || light.len() != width * height
    {
        return Err(
            "A sky is twice as wide as high, at most 4096 x 2048, with one colour a pixel.",
        );
    }
    if !light
        .as_flattened()
        .iter()
        .all(|v| v.is_finite() && *v >= 0.0)
    {
        return Err("The sky has a colour that is not a number, or below zero.");
    }
    if !(choice.exposure > 0.0 && choice.exposure <= 1000.0) {
        return Err("The exposure goes from above 0 to 1000.");
    }
    if !choice.turn.is_finite() {
        return Err("The turn of the sky is not a number.");
    }
    let exposure = f64::from(choice.exposure);
    let turn = fmod(f64::from(choice.turn), TAU);
    let sphere = Sphere {
        width,
        height,
        light,
        columns: (0..width)
            .map(|x| {
                let a = ((x as f64 + 0.5) / width as f64 - 0.5) * TAU + turn;
                [sin(a), cos(a)]
            })
            .collect(),
    };
    let sun = sun(&sphere);
    // The sky without the sun's disc.
    let bare = |c: Rgb, d: [f64; 3]| match &sun {
        Some(s) if s.covers(d) => std::array::from_fn(|i| c[i].min(s.around[i])),
        _ => c,
    };

    // The nine numbers of the light from all sides, and what of it falls on flat ground.
    let mut sums = [[0.0; 3]; 9];
    let mut falls = [0.0; 3];
    let gather = |sums: &mut [Rgb; 9], c: Rgb, [x, y, z]: [f64; 3], part: f64| {
        let shapes = [
            1.0,
            y,
            z,
            x,
            x * y,
            y * z,
            3.0 * z * z - 1.0,
            x * z,
            x * x - y * y,
        ];
        for (sum, shape) in sums.iter_mut().zip(shapes) {
            add(sum, c, shape * part);
        }
    };
    // Rows 0 up to here look up.
    let upper = height / 2;
    sphere.each(0..upper, |c, d, part| {
        let c = bare(c, d);
        gather(&mut sums, c, d, part);
        add(&mut falls, c, d[1].max(0.0) * part);
    });
    let (to, direct) = match &sun {
        Some(s) => (s.to, s.light),
        None => ([0.0, 1.0, 0.0], [0.0; 3]),
    };
    // Below the horizon is ground, whatever the picture has there: the track's own stands in its place.
    let ground: Rgb =
        std::array::from_fn(|i| ALBEDO[i] * (falls[i] + direct[i] * to[1].max(0.0)) / PI);
    sphere.each(upper..height, |_, d, part| {
        gather(&mut sums, ground, d, part)
    });
    // Each shape's constant twice, and the share of its order that a wall gathers: 1, 2/3, 1/4.
    let constants: [(f64, f64); 9] = [
        (0.282095, 1.0),
        (0.488603, 2.0 / 3.0),
        (0.488603, 2.0 / 3.0),
        (0.488603, 2.0 / 3.0),
        (1.092548, 0.25),
        (1.092548, 0.25),
        (0.315392, 0.25),
        (1.092548, 0.25),
        (0.546274, 0.25),
    ];
    let around: [Rgb; 9] = std::array::from_fn(|i| {
        let (constant, share) = constants[i];
        sums[i].map(|v| v * constant * constant * share * exposure)
    });

    // The sun, lifted if it is very low.
    let to = if sun.is_some() && to[1] < LOWEST_SUN {
        let flat = (to[0] * to[0] + to[2] * to[2]).sqrt();
        let k = (1.0 - LOWEST_SUN * LOWEST_SUN).sqrt() / flat.max(1e-9);
        [to[0] * k, LOWEST_SUN, to[2] * k]
    } else {
        to
    };
    let sun_colour: Rgb = direct.map(|v| v * exposure / PI);

    // The game shows a white wall as (ambient + sunlight) ^ 2.2: the same light goes in backwards.
    let lit: Rgb = falls.map(|v| v * exposure / PI);
    let ambient: Rgb = lit.map(|v| pow(v, 1.0 / 2.2));
    let sunlight: Rgb =
        std::array::from_fn(|i| (pow(lit[i] + sun_colour[i], 1.0 / 2.2) - ambient[i]).max(0.01));

    let seen = |c: Rgb| single(c.map(|v| shown(v * exposure * f64::from(SKY_SHOWN))));
    let horizon_row = height * 47 / 100;
    let horizon = seen(sphere.mean(horizon_row..upper.max(horizon_row + 1), bare));
    let dome = Dome {
        above: seen(sphere.mean(0..(height / 4).max(1), bare)),
        horizon,
        ground: single(ground.map(|v| shown(v * exposure))),
    };

    let mut game = GameLight {
        sun: single(if sun.is_some() {
            to
        } else {
            let l = (0.3f64 * 0.3 * 2.0 + 0.9 * 0.9).sqrt();
            [0.3 / l, 0.9 / l, 0.3 / l]
        }),
        sunlight: single(sunlight),
        ambient: single(ambient),
        fog: horizon,
        fog_near: 0.0,
        fog_far: 0.0,
        fog_bias: 0.0,
        far: 3000.0,
        mirror: 0.0,
        // With the shadow's 0.85 of alpha: black under a high sun, lighter the less of the light is the sun's.
        shadow: std::array::from_fn(|i| (0.2 * ambient[i] - 0.07 * sunlight[i]).max(0.0) as f32),
    };
    let night = game.night();
    game.fog_near = 60.0 - 40.0 * night;
    game.fog_far = 2600.0 - 1100.0 * night;
    // Haze shows sooner under a high sun.
    let high = if sun.is_some() { to[1] / 0.6 } else { 0.0 };
    game.fog_bias = 0.25 + 0.2 * high.clamp(0.0, 1.0) as f32;
    let all: Rgb = std::array::from_fn(|i| sunlight[i] + ambient[i]);
    game.mirror = brightness(all).clamp(0.35, 1.0) as f32;

    // What lies on flat ground around a car: by day the sky and the sun, under lamps their light.
    let mut floor: Rgb = std::array::from_fn(|i| lit[i] + sun_colour[i] * to[1].max(0.0));
    if choice.lamps {
        floor = std::array::from_fn(|i| floor[i].max([0.5, 0.43, 0.33][i]));
    }
    Ok(SkyLight {
        sun: single(to),
        sun_colour: single(sun_colour),
        around: around.map(single),
        sky: SKY_SHOWN,
        balls: balls(&sphere, turn, exposure * SKY_MIRRORED, floor, choice.lamps),
        dome,
        game,
    })
}

/// What the game's cars and the mods' mirror: a ball seen from the camera, twice, duller and brighter.
fn balls(sky: &Sphere, turn: f64, exposure: f64, floor: Rgb, lamps: bool) -> Vec<u8> {
    // A smaller picture first, or the ball would see only every few pixels of a large one.
    let wide = sky.width.min(256);
    let high = wide / 2;
    let mut small = Vec::with_capacity(wide * high);
    for j in 0..high {
        for i in 0..wide {
            let across = i * sky.width / wide..(i + 1) * sky.width / wide;
            let down = j * sky.height / high..(j + 1) * sky.height / high;
            let many = (across.len() * down.len()) as f64;
            let mut sum = [0.0; 3];
            for y in down {
                for c in &sky.light[y * sky.width..][across.clone()] {
                    add(&mut sum, c.map(f64::from), 1.0);
                }
            }
            small.push(sum.map(|v| v / many));
        }
    }
    let spots: [[f64; 3]; 7] = std::array::from_fn(|q| {
        let a = (-60.0 + 20.0 * q as f64) * PI / 180.0;
        let e = (17.0 + 5.0 * (q % 2) as f64) * PI / 180.0;
        let side = if q % 2 == 1 { -1.0 } else { 1.0 };
        [sin(a) * cos(e), sin(e), side * (cos(a) * cos(e)).abs()]
    });
    // `None`: outside the ball.
    let ball: Vec<Option<Rgb>> = (0..BALL * BALL)
        .map(|p| {
            let at = |p: usize| (p as f64 + 0.5) / BALL as f64 * 2.0 - 1.0;
            let (x, y) = (at(p % BALL), -at(p / BALL));
            let r = x * x + y * y;
            if r > 1.0 {
                return None;
            }
            let z = (1.0 - r).sqrt();
            // Which way a look straight on goes off the ball.
            let way = [2.0 * z * x, 2.0 * z * y, 2.0 * z * z - 1.0];
            if lamps
                && spots
                    .iter()
                    .any(|s| way[0] * s[0] + way[1] * s[1] + way[2] * s[2] > 0.992)
            {
                return Some([3.0, 2.6, 2.0]);
            }
            if way[1] < 0.0 {
                // Grass at the sides, road below.
                let ground = if way[0].abs() > way[1].abs() * 2.2 {
                    [0.06, 0.08, 0.03]
                } else {
                    [0.07, 0.07, 0.075]
                };
                return Some(std::array::from_fn(|i| ground[i] * floor[i]));
            }
            let u = (atan2(-way[0], -way[2]) - turn) / TAU + 0.5;
            let i = (u * wide as f64).floor().rem_euclid(wide as f64) as usize;
            let j = (acos(way[1].clamp(-1.0, 1.0)) / PI * high as f64) as usize;
            Some(small[j.min(high - 1) * wide + i.min(wide - 1)].map(|v| v * exposure))
        })
        .collect();
    let mut out = Vec::with_capacity(2 * BALL * BALL * 3);
    for bright in [0.8, 1.15] {
        for pixel in &ball {
            let c = pixel.map_or([0.0; 3], |c| c.map(|v| shown(v * bright)));
            out.extend(c.map(|v| (v * 255.0 + 0.5) as u8));
        }
    }
    out
}
