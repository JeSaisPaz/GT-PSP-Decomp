//! The light worked out of made-up skies. East is +X.

use std::f32::consts::{FRAC_PI_2, PI};
use trackmake::sky::{
    BALL, LAMPS_FULL_BELOW, LAMPS_ON_BELOW, SkyChoice, SkyLight, SkyPicture, light,
};

const W: usize = 256;
const H: usize = 128;

const DAY: SkyChoice = SkyChoice {
    turn: 0.0,
    exposure: 1.0,
    lamps: false,
};

/// The direction of a pixel's middle, as the track file lays a sky out.
fn direction(x: usize, y: usize) -> [f32; 3] {
    let a = ((x as f32 + 0.5) / W as f32 - 0.5) * 2.0 * PI;
    let v = (y as f32 + 0.5) / H as f32 * PI;
    [v.sin() * a.sin(), v.cos(), v.sin() * a.cos()]
}

fn picture(colour: impl Fn(usize, usize) -> [f32; 3]) -> Vec<[f32; 3]> {
    (0..W * H).map(|i| colour(i % W, i / W)).collect()
}

fn of(pixels: &[[f32; 3]], choice: SkyChoice) -> SkyLight {
    let sky = SkyPicture {
        width: W,
        height: H,
        light: pixels,
    };
    light(&sky, &choice).unwrap()
}

/// A blue sky with a warm sun 40 degrees up towards `towards`, a column of the picture.
fn spot(towards: usize) -> Vec<[f32; 3]> {
    picture(|x, y| {
        let from = (x + W - towards) % W;
        if (from <= 1 || from == W - 1) && (35..=37).contains(&y) {
            [400.0, 320.0, 200.0]
        } else {
            [0.2, 0.3, 0.5]
        }
    })
}

/// The column that looks towards +X, between two pixels, and the one that looks towards +Z.
const EAST: usize = 3 * W / 4;
const SOUTH: usize = W / 2;

/// What a white wall facing `n` shows of the light from all sides.
fn facing(l: &SkyLight, [x, y, z]: [f32; 3]) -> [f32; 3] {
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
    std::array::from_fn(|c| (0..9).map(|i| l.around[i][c] * shapes[i]).sum())
}

fn close(a: &[f32], b: &[f32], part: f32, least: f32) {
    for (a, b) in a.iter().zip(b) {
        assert!((a - b).abs() <= part * b.abs() + least, "{a} is not {b}");
    }
}

#[test]
fn a_spot_in_the_east_is_a_sun_in_the_east() {
    let l = of(&spot(EAST), DAY);
    let [x, y, z] = l.sun;
    assert!(x > 0.7 && y > 0.6 && z.abs() < 0.05, "{:?}", l.sun);
    assert!((x * x + y * y + z * z - 1.0).abs() < 1e-4);
    assert!(l.sun_colour[0] > l.sun_colour[2] && l.sun_colour[2] > 0.1);
    assert_eq!(l.game.sun, l.sun);
    // A wall facing the sun is brighter in the game, and warmer than what the sky alone gives.
    let lit: [f32; 3] = std::array::from_fn(|c| l.game.ambient[c] + l.game.sunlight[c]);
    assert!(lit[0] / l.game.ambient[0] > lit[2] / l.game.ambient[2]);
}

#[test]
fn an_even_grey_sky_has_no_sun_and_no_side() {
    let l = of(&picture(|_, _| [0.5; 3]), DAY);
    assert_eq!(l.sun_colour, [0.0; 3]);
    close(&facing(&l, [0.0, 1.0, 0.0]), &[0.5; 3], 0.01, 0.0);
    let east = facing(&l, [1.0, 0.0, 0.0]);
    for i in 0..16 {
        let a = i as f32 / 16.0 * 2.0 * PI;
        close(&facing(&l, [a.sin(), 0.0, a.cos()]), &east, 0.01, 0.0);
    }
    // A wall sees half sky, half ground; the ground throws little back.
    assert!(east[0] > 0.25 && east[0] < 0.32, "{east:?}");
    close(&l.game.sunlight, &[0.01; 3], 0.01, 0.0);
    assert!(l.sun[1] > 0.99);
}

#[test]
fn a_dark_sky_lights_the_lamps_of_mods_cars() {
    let stars = picture(|x, y| {
        if x % 37 == 0 && y % 11 == 0 {
            [0.3; 3]
        } else {
            [0.01, 0.012, 0.02]
        }
    });
    let night = of(&stars, SkyChoice { lamps: true, ..DAY });
    let sum: f32 = (0..3)
        .map(|c| [0.2126, 0.7152, 0.0722][c] * (night.game.sunlight[c] + night.game.ambient[c]))
        .sum();
    assert!(sum <= LAMPS_FULL_BELOW, "{sum}");
    assert_eq!(night.game.night(), 1.0);
    assert!(night.game.fog_far < 2000.0 && night.game.mirror < 0.5);
    // The same sky as bright as day: the lamps of cars stay off, and the fog is far.
    let grey = of(&picture(|_, _| [0.8; 3]), DAY);
    let sum = grey.game.sunlight[0] + grey.game.ambient[0];
    assert!(
        sum >= LAMPS_ON_BELOW && grey.game.night() == 0.0 && grey.game.fog_far == 2600.0,
        "{sum}"
    );
    // A bright picture shown dark is a night too.
    let dimmed = of(
        &picture(|_, _| [0.8; 3]),
        SkyChoice {
            exposure: 0.04,
            ..DAY
        },
    );
    assert_eq!(dimmed.game.night(), 1.0);
    // Cars mirror lamps only where lamps are lit.
    let unlit = of(&stars, DAY);
    let white = |l: &SkyLight| l.balls.chunks(3).filter(|p| p[0] > 200).count();
    assert_eq!(white(&unlit), 0);
    assert!(white(&night) > 20);
}

#[test]
fn balls_are_two_the_duller_first_on_black() {
    let l = of(&picture(|_, _| [0.5; 3]), DAY);
    assert_eq!(l.balls.len(), 2 * BALL * BALL * 3);
    let (dull, bright) = l.balls.split_at(l.balls.len() / 2);
    assert_eq!(&dull[..3], &[0; 3]);
    // Its middle looks back at the sky, its bottom at the road.
    let pixel = |b: &[u8], x: usize, y: usize| b[(y * BALL + x) * 3];
    assert!(pixel(bright, 32, 16) > pixel(dull, 32, 16));
    assert!(pixel(dull, 32, 16) > pixel(dull, 32, 60));
}

#[test]
fn a_quarter_turn_turns_everything() {
    let turned = SkyChoice {
        turn: FRAC_PI_2,
        ..DAY
    };
    let a = of(&spot(SOUTH), turned);
    let b = of(&spot(EAST), DAY);
    assert!(b.sun[0] > 0.7, "{:?}", b.sun);
    close(&a.sun, &b.sun, 0.0, 1e-4);
    close(&a.sun_colour, &b.sun_colour, 1e-3, 1e-5);
    close(a.around.as_flattened(), b.around.as_flattened(), 1e-3, 1e-4);
    close(&a.game.ambient, &b.game.ambient, 1e-3, 1e-5);
    close(&a.game.fog, &b.game.fog, 1e-3, 1e-5);
    // Half a degree of rounding may move a pixel of a ball at the edge of a picture's pixel.
    let other = (a.balls.iter().zip(&b.balls))
        .filter(|(a, b)| a.abs_diff(**b) > 3)
        .count();
    assert!(other < a.balls.len() / 100, "{other}");
    // And not the same as unturned.
    assert!(of(&spot(SOUTH), DAY).sun[2] > 0.7);
}

/// The same made-up sky as `work/lanes/tracks/sky/ref.py`, which puts env.py's arithmetic on it; the fog there by our
/// renderer's curve.
#[test]
fn the_numbers_are_those_of_the_trial() {
    let pixels = picture(|x, y| {
        let (dx, dy) = (x.abs_diff(160), y.abs_diff(30));
        if dx == 0 && dy == 0 {
            [400.0, 350.0, 280.0]
        } else if dx <= 1 && dy <= 1 {
            [300.0, 262.0, 210.0]
        } else if y < H / 2 {
            let (x, y) = (x as f32 / W as f32, y as f32 / H as f32);
            [0.20 + 0.30 * y, 0.35 + 0.10 * x, 0.60 - 0.20 * y]
        } else {
            [0.5, 0.4, 0.3]
        }
    });
    let l = of(
        &pixels,
        SkyChoice {
            exposure: 1.31,
            ..DAY
        },
    );
    let sun = [0.48713, 0.73265, 0.47532];
    assert_eq!(sun, direction(160, 30).map(|v| (v * 1e5).round() / 1e5));
    close(&l.sun, &sun, 0.01, 0.001);
    close(&l.sun_colour, &[0.47818, 0.41745, 0.33417], 0.01, 0.0);
    let around = [
        [0.23886, 0.31993, 0.39531],
        [0.13327, 0.20381, 0.31736],
        [0.0, 0.0, 0.0],
        [0.0, 0.01637, 0.0],
        [0.0, 0.01303, 0.0],
        [0.0, 0.0, 0.0],
        [0.00326, 0.0, -0.00217],
        [0.0, -0.00652, 0.0],
        [0.00977, -0.00001, -0.00653],
    ];
    close(l.around.as_flattened(), around.as_flattened(), 0.01, 0.0002);
    close(&l.game.ambient, &[0.62752, 0.74533, 0.86215], 0.01, 0.0);
    close(&l.game.sunlight, &[0.29475, 0.22753, 0.16281], 0.01, 0.0);
    close(&l.game.fog, &[0.48428, 0.51844, 0.57594], 0.01, 0.0);
}

#[test]
fn a_low_sun_is_lifted() {
    let pixels = picture(|x, y| {
        if x.abs_diff(EAST) <= 1 && y == 63 {
            [900.0; 3]
        } else {
            [0.3; 3]
        }
    });
    let l = of(&pixels, DAY);
    assert!(l.sun_colour[0] > 0.0);
    assert!((l.sun[1] - 0.125).abs() < 1e-5, "{:?}", l.sun);
}

#[test]
fn the_light_file_is_what_the_renderer_reads() {
    let l = of(&spot(EAST), DAY);
    let file = l.file();
    assert_eq!(&file[..8], b"gtlight1");
    let read: Vec<f32> = file[8..]
        .as_chunks::<4>()
        .0
        .iter()
        .map(|b| f32::from_le_bytes(*b))
        .collect();
    assert_eq!(read.len(), 34);
    assert_eq!(read[..3], l.sun);
    assert_eq!(read[3..6], l.sun_colour);
    assert_eq!(read[6..33], *l.around.as_flattened());
    assert_eq!(read[33], l.sky);
}

#[test]
fn what_is_not_a_sky_is_refused() {
    let good = picture(|_, _| [0.5; 3]);
    let tried = |width, height, pixels: &[[f32; 3]], choice| {
        let sky = SkyPicture {
            width,
            height,
            light: pixels,
        };
        light(&sky, &choice).err()
    };
    assert_eq!(tried(W, H, &good, DAY), None);
    for (width, height, many) in [
        (W, H, W * H - 1),
        (W, H / 2, W * H / 2),
        (0, 0, 0),
        (2, 1, 2),
        (8192, 4096, 0),
        (usize::MAX, usize::MAX / 2, 0),
    ] {
        assert!(
            tried(width, height, &good[..many], DAY).is_some(),
            "{width}x{height}"
        );
    }
    for wrong in [f32::NAN, f32::INFINITY, -0.1] {
        let mut pixels = good.clone();
        pixels[W * H - 1][1] = wrong;
        assert!(tried(W, H, &pixels, DAY).is_some(), "{wrong}");
        let turn = SkyChoice { turn: wrong, ..DAY };
        let exposure = SkyChoice {
            exposure: wrong,
            ..DAY
        };
        assert!(wrong == -0.1 || tried(W, H, &good, turn).is_some());
        assert!(tried(W, H, &good, exposure).is_some(), "{wrong}");
    }
    for exposure in [0.0, 1001.0] {
        assert!(tried(W, H, &good, SkyChoice { exposure, ..DAY }).is_some());
    }
    // The smallest and the fiercest skies give numbers the renderer takes.
    for (width, height, colour) in [(4, 2, 0.0), (4, 2, f32::MAX), (64, 32, f32::MAX)] {
        let mut pixels = vec![[colour; 3]; width * height];
        pixels[1] = [0.0; 3];
        let sky = SkyPicture {
            width,
            height,
            light: &pixels,
        };
        let l = light(
            &sky,
            &SkyChoice {
                exposure: 1000.0,
                lamps: true,
                turn: 1e9,
            },
        )
        .unwrap();
        for b in l.file()[8..].as_chunks::<4>().0 {
            assert!(f32::from_le_bytes(*b).abs() < 1e6);
        }
        let game = [l.game.sunlight, l.game.ambient, l.game.fog, l.game.shadow];
        assert!(game.as_flattened().iter().all(|v| v.is_finite()));
    }
}
