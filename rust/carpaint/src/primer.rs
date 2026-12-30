//! What the paint of a game's car is without its colour. The game has a picture of the body for each colour the car is
//! sold in: what is the same in all of them, such as lamps, seals and chrome, is not paint, and what changes with them is.

use carmesh::Model;
use image::{Rgba, RgbaImage};

/// The alpha of a primer that takes the paint's colour as it is; the shine on the car's own can be stronger.
pub(crate) const WHOLE: f32 = 128.0;
/// Of 255: less is the rounding of a palette.
const LEAST: f32 = 6.0;

/// Of its picture in the model: another program that writes the model leaves it out, and its place is another one's.
pub(crate) const NAME: &str = "primer";

type Rgb = [f32; 3];

/// For each picture of `looks`, one car's paint surfaces with their picture in every colour, the picture to paint on:
/// red, green and blue are what stays, alpha is how much of the paint's colour comes on top ([`WHOLE`]).
/// Nothing for a car whose colours do not tell.
pub(crate) fn primers(looks: &[Vec<RgbaImage>]) -> Option<Vec<RgbaImage>> {
    let colours = looks.iter().map(Vec::len).max().filter(|n| *n > 1)?;
    let dot = |look: &[RgbaImage], colour: usize, at: usize| -> Rgb {
        let picture = look.get(colour).unwrap_or(&look[0]);
        [0, 1, 2].map(|i| f32::from(picture.as_raw()[at * 4 + i]))
    };
    let dots = |look: &[RgbaImage], at: usize| -> Vec<Rgb> { (0..colours).map(|colour| dot(look, colour, at)).collect() };
    let places = || looks.iter().flat_map(|look| (0..(look[0].width() * look[0].height()) as usize).map(move |at| (look, at)));

    // The colours themselves: the middle of what changes most.
    let mut changes: Vec<f32> = places().map(|(look, at)| change(&dots(look, at))).filter(|change| *change > LEAST).collect();
    if changes.is_empty() {
        return None;
    }
    let near_most = changes.len() * 19 / 20;
    let most = *changes.select_nth_unstable_by(near_most, f32::total_cmp).1;
    let pure: Vec<Vec<Rgb>> = places().map(|(look, at)| dots(look, at)).filter(|dots| change(dots) >= 0.7 * most).collect();
    let paint: Vec<Rgb> = (0..colours)
        .map(|colour| {
            [0, 1, 2].map(|i| {
                let mut values: Vec<f32> = pure.iter().map(|dots| dots[colour][i]).collect();
                let middle = values.len() / 2;
                *values.select_nth_unstable_by(middle, f32::total_cmp).1
            })
        })
        .collect();
    let paint_middle = mean(&paint);
    let spread: f32 = paint.iter().map(|p| square(sub(*p, paint_middle))).sum();
    if spread < LEAST * LEAST * colours as f32 {
        return None;
    }

    let primer = |look: &Vec<RgbaImage>| {
        RgbaImage::from_fn(look[0].width(), look[0].height(), |x, y| {
            let dots = dots(look, (y * look[0].width() + x) as usize);
            let middle = mean(&dots);
            let changes = change(&dots);
            // A dot is something of its own and a share of the paint's colour; the share is what follows the colours.
            let share = dots.iter().zip(&paint).map(|(d, p)| dot3(sub(*d, middle), sub(*p, paint_middle))).sum::<f32>() / spread;
            let share = share.clamp(0.0, 1.9);
            let rest = [0, 1, 2].map(|i| (middle[i] - share * paint_middle[i]).max(0.0));
            let missed: f32 = dots.iter().zip(&paint).map(|(d, p)| square(sub(sub(*d, middle), scaled(sub(*p, paint_middle), share)))).sum();
            let follows = 1.0 - missed / (changes * changes * colours as f32).max(1.0);
            // A second colour, such as a stripe the car has in some: paint too, as light or dark as it is.
            let light = |c: Rgb| dot3(c, [0.3, 0.59, 0.11]);
            let shade = (light(middle) / light(paint_middle).max(1.0)).clamp(0.2, 1.2);
            let second = 1.0 - step(0.3, 0.7, follows);
            let (rest, share) = (rest.map(|v| v * (1.0 - second)), share * (1.0 - second) + shade * second);
            // And what does not change is as it was.
            let is_paint = step(0.5 * LEAST, 1.5 * LEAST, changes);
            let own = dot(look, 0, (y * look[0].width() + x) as usize);
            let rest = [0, 1, 2].map(|i| (own[i] * (1.0 - is_paint) + rest[i] * is_paint).round() as u8);
            Rgba([rest[0], rest[1], rest[2], (share * is_paint * WHOLE).round().min(255.0) as u8])
        })
    };
    Some(looks.iter().map(primer).collect())
}

/// What the paint of a car really looks like among `dots`: `swatch`, the colour the game shows for it, is only near it.
pub(crate) fn paint_among(dots: &[Rgba<u8>], swatch: [u8; 3]) -> [u8; 3] {
    let of = swatch.map(f32::from);
    let strong = |of: [f32; 3]| 1.0 - of.into_iter().fold(f32::MAX, f32::min) / of.into_iter().fold(1.0, f32::max);
    let is_paint = |is: &[f32; 3]| is_like(*is, of, 0.4) && strong(*is) >= 0.6 * strong(of);
    let mut paint: Vec<[f32; 3]> = dots.iter().map(|dot| [0, 1, 2].map(|i| f32::from(dot[i]))).filter(is_paint).collect();
    paint.sort_by(|a, b| dot3(*a, *a).total_cmp(&dot3(*b, *b)));
    // Most of a car is of the lighter ones; the darker ones are its folds and gaps.
    let lighter = &paint[paint.len() / 2..];
    if lighter.is_empty() {
        return swatch;
    }
    [0, 1, 2].map(|i| (lighter.iter().map(|dot| dot[i]).sum::<f32>() / lighter.len() as f32).round() as u8)
}

/// Whether `is` is the colour `of`, lighter or darker. `far`: how far it may lie beside it, as a part of itself.
fn is_like(is: [f32; 3], of: [f32; 3], far: f32) -> bool {
    let share = dot3(is, of) / dot3(of, of).max(1.0);
    let missed = sub(is, scaled(of, share));
    share >= 0.2 && dot3(missed, missed).sqrt() <= far * dot3(is, is).sqrt()
}

/// The primer of one dot when only the colour of the car is known: the dots of that colour, lighter or darker, are paint.
pub(crate) fn alike(dot: Rgba<u8>, colour: [u8; 3]) -> Rgba<u8> {
    let (is, of) = ([0, 1, 2].map(|i| f32::from(dot[i])), colour.map(f32::from));
    if !is_like(is, of, 0.25) {
        return Rgba([dot[0], dot[1], dot[2], 0]);
    }
    let share = dot3(is, of) / dot3(of, of).max(1.0);
    Rgba([0, 0, 0, (share * WHOLE).round().min(255.0) as u8])
}

/// The dot of `primer` in the colour `paint`.
pub(crate) fn coloured(primer: [u8; 4], paint: [u8; 3]) -> [u8; 3] {
    let share = f32::from(primer[3]) / WHOLE;
    [0, 1, 2].map(|i| (f32::from(primer[i]) + share * f32::from(paint[i])).round().min(255.0) as u8)
}

/// Puts `primers` into `model`, by the names of their materials.
pub(crate) fn keep(model: &mut Model, primers: &[(String, RgbaImage)]) {
    for (name, primer) in primers {
        let Some(material) = model.materials.iter().position(|material| material.name == *name) else { continue };
        let mut png = std::io::Cursor::new(Vec::new());
        if primer.write_to(&mut png, image::ImageFormat::Png).is_err() {
            continue;
        }
        let list = |root: &mut serde_json::Map<String, serde_json::Value>, name: &str, value| {
            let all = root.entry(name).or_insert_with(|| serde_json::json!([])).as_array_mut();
            all.map_or(0, |all| {
                all.push(value);
                all.len() - 1
            })
        };
        let root = &mut model.glb.root;
        let image = list(root, "images", serde_json::json!({ "mimeType": "image/png", "name": NAME }));
        let texture = list(root, "textures", serde_json::json!({ "source": image }));
        model.glb.image_bytes.resize(image, None);
        model.glb.image_bytes.push(Some(png.into_inner()));
        if let Some(extra) = &mut model.materials[material].extra {
            extra["extras"]["primer"] = serde_json::json!(texture);
        }
    }
}

fn mean(all: &[Rgb]) -> Rgb {
    [0, 1, 2].map(|i| all.iter().map(|c| c[i]).sum::<f32>() / all.len() as f32)
}

/// How far the colours lie from their middle.
fn change(all: &[Rgb]) -> f32 {
    let middle = mean(all);
    (all.iter().map(|c| square(sub(*c, middle))).sum::<f32>() / all.len() as f32).sqrt()
}

fn sub(a: Rgb, b: Rgb) -> Rgb {
    [0, 1, 2].map(|i| a[i] - b[i])
}

fn scaled(a: Rgb, by: f32) -> Rgb {
    a.map(|v| v * by)
}

fn dot3(a: Rgb, b: Rgb) -> f32 {
    a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
}

fn square(a: Rgb) -> f32 {
    dot3(a, a)
}

fn step(from: f32, to: f32, at: f32) -> f32 {
    let t = ((at - from) / (to - from)).clamp(0.0, 1.0);
    t * t * (3.0 - 2.0 * t)
}
