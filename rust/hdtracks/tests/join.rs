//! The joiner on made-up pictures, and against the Python trial joiner on Grand Valley when its
//! dump and materials are present.

use std::collections::BTreeMap;
use std::fs;
use std::path::PathBuf;
use std::process::Command;

use hdtracks::course::Texture;
use hdtracks::image::{Arr, blur, padded, shrink, soften};
use hdtracks::nprng::Rng;
use hdtracks::pack::Pack;
use hdtracks::recipe::Recipe;
use hdtracks::Image;

const KEY: &str = "32x32-0123456789abcdef";

fn noisy(h: usize, w: usize, colour: [f32; 3], spread: f32, seed: u64) -> Texture {
    let mut rng = Rng::from_u64(seed);
    let vals = rng.normal(h * w);
    let mut arr = Arr::zeros(h, w, 4);
    for y in 0..h {
        for x in 0..w {
            let soft = (2.0 * std::f32::consts::PI * x as f32 / w as f32).sin()
                * (2.0 * std::f32::consts::PI * y as f32 / h as f32).cos()
                * spread;
            let n = vals[y * w + x] as f32 * 4.0;
            for c in 0..3 {
                arr.set(y, x, c, ((colour[c] + soft + n) / 8.0).round() * 8.0);
            }
            arr.set(y, x, 3, 255.0);
        }
    }
    tex(&arr, KEY)
}

fn tex(arr: &Arr, key: &str) -> Texture {
    let mut rgba = Vec::new();
    for y in 0..arr.h {
        for x in 0..arr.w {
            for c in 0..arr.c {
                rgba.push(arr.at(y, x, c).clamp(0.0, 255.0).round() as u8);
            }
        }
    }
    Texture { key: key.to_string(), width: arr.w as u32, height: arr.h as u32, rgba }
}

fn arr_of(tex: &Texture) -> Arr {
    Arr::from_vec(tex.height as usize, tex.width as usize, 4, tex.rgba.iter().map(|&b| b as f32).collect())
}

fn image_of(arr: &Arr) -> Image {
    let t = tex(arr, KEY);
    Image { width: t.width, height: t.height, rgba: t.rgba }
}

fn material(size: usize, seed: u64) -> Image {
    let mut rng = Rng::from_u64(seed);
    let vals = rng.normal(size * size);
    let mut grey = Arr::zeros(size, size, 1);
    for (i, v) in vals.iter().enumerate() {
        grey.d[i] = 128.0 + 90.0 * *v as f32;
    }
    let b = blur(&grey, 1.2, "xy");
    let mut arr = Arr::zeros(size, size, 4);
    for i in 0..size * size {
        let v = b.d[i];
        for c in 0..3 {
            arr.d[i * 4 + c] = v;
        }
        arr.d[i * 4 + 3] = 255.0;
    }
    image_of(&arr)
}

fn leaves(size: usize, seed: u64) -> Image {
    let mut rng = Rng::from_u64(seed);
    let vals = rng.normal(size * size);
    let mut noise = Arr::zeros(size, size, 1);
    for (i, v) in vals.iter().enumerate() {
        noise.d[i] = *v as f32;
    }
    let mask = blur(&noise, 3.0, "xy");
    let mut img = material(size, seed);
    for i in 0..size * size {
        img.rgba[i * 4 + 3] = if mask.d[i] > -0.05 { 255 } else { 0 };
    }
    img
}

fn pack_with(svg: &str, ground: Image, leaves_img: Image) -> Pack {
    let mut pack = Pack::empty(1);
    pack.add_material("ground", 256.0, ground, vec![1]);
    pack.add_material("leaves", 256.0, leaves_img, vec![2]);
    pack.add_material("smooth", 256.0, {
        let arr = Arr::new(512, 512, 4, 128.0);
        image_of(&arr)
    }, vec![3]);
    if !svg.is_empty() {
        pack.add_drawing("sign.svg", svg.as_bytes().to_vec());
    }
    pack
}

fn recipe(kind: &str, times: u32, source: &str, options: &str) -> Recipe {
    let line = format!("{KEY}\t{kind}\t{times}\t{source}\t{options}");
    Recipe::parse(&line).unwrap()
}

fn make(tex: &Texture, pack: &Pack, kind: &str, times: u32, source: &str, options: &str) -> Image {
    let r = recipe(kind, times, source, options);
    hdtracks::join::texture(tex, &r, pack).unwrap()
}

fn arr_of_image(img: &Image) -> Arr {
    Arr::from_vec(img.height as usize, img.width as usize, 4, img.rgba.iter().map(|&b| b as f32).collect())
}

/// `measure.compare`.
fn compare(original: &Texture, new: &Image, skip_edges: bool) -> (f32, f32, bool) {
    let orig = arr_of(original);
    let newa = arr_of_image(new);
    let h = orig.h;
    let w = orig.w;
    let small = shrink(&newa, h, w);
    let seen = |a: &Arr| -> Arr {
        let full = a.d.iter().skip(3).step_by(4).copied().fold(0.0f32, f32::max).max(1.0);
        let mut out = Arr::zeros(h, w, 4);
        for i in 0..h * w {
            let cov = a.d[i * 4 + 3] / full;
            for c in 0..3 {
                out.d[i * 4 + c] = a.d[i * 4 + c] * cov;
            }
            out.d[i * 4 + 3] = cov * 255.0;
        }
        out
    };
    let a = soften(&seen(&orig));
    let b = soften(&seen(&small));
    let edges = if skip_edges {
        // edges of the original: a drawing may differ there (measure.edges)
        let s = seen(&orig);
        let p = padded(&s, 1, "none");
        let mut hard = vec![false; h * w];
        for y in 0..h {
            for x in 0..w {
                let mut lo = [f32::INFINITY; 4];
                let mut hi = [f32::NEG_INFINITY; 4];
                for dy in 0..3 {
                    for dx in 0..3 {
                        for c in 0..4 {
                            let v = p.at(y + dy, x + dx, c);
                            lo[c] = lo[c].min(v);
                            hi[c] = hi[c].max(v);
                        }
                    }
                }
                hard[y * w + x] = (0..4).map(|c| hi[c] - lo[c]).fold(0.0f32, f32::max) > 40.0;
            }
        }
        let q = padded(&Arr::from_vec(h, w, 1, hard.iter().map(|&b| if b { 1.0 } else { 0.0 }).collect()), 1, "none");
        (0..h * w)
            .map(|i| {
                let (y, x) = (i / w, i % w);
                (0..3).any(|dy| (0..3).any(|dx| q.at(y + dy, x + dx, 0) > 0.0))
            })
            .collect::<Vec<bool>>()
    } else {
        vec![false; h * w]
    };
    let mut vals = Vec::new();
    let mut sum = [0.0f64; 4];
    let mut n = 0usize;
    for i in 0..h * w {
        if skip_edges && edges[i] {
            continue;
        }
        let mut m = [0.0f32; 4];
        for c in 0..4 {
            let d = (a.d[i * 4 + c] - b.d[i * 4 + c]).abs();
            sum[c] += f64::from(d);
            m[c] = d;
        }
        vals.push(m.iter().copied().fold(0.0f32, f32::max));
        n += 1;
    }
    let mean = (0..4).map(|c| (sum[c] / n.max(1) as f64) as f32).fold(0.0f32, f32::max);
    vals.sort_by(|x, y| x.total_cmp(y));
    let p99 = vals[((vals.len() as f32 * 0.99).ceil() as usize).min(vals.len() - 1)];
    (mean, p99, mean <= 4.0 && p99 <= 16.0)
}

const SVG: &str = r##"<svg xmlns="http://www.w3.org/2000/svg" width="64" height="32"><rect width="64" height="32" fill="#eee"/><circle cx="20" cy="16" r="10" fill="#c00"/></svg>"##;

fn setup() -> (Pack, Texture, Texture) {
    let svg_tex = {
        let tree = hdart::parse(SVG.as_bytes()).unwrap();
        let mut buf = vec![0u8; 64 * 32 * 4];
        hdart::draw(&tree, 64, 32, &mut buf).unwrap();
        for p in buf.chunks_exact_mut(4) {
            let a = p[3];
            if a == 0 {
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
            } else if a < 255 {
                for c in 0..3 {
                    p[c] = ((p[c] as u32 * 255 + a as u32 / 2) / a as u32).min(255) as u8;
                }
            }
        }
        Texture { key: KEY.to_string(), width: 64, height: 32, rgba: buf }
    };
    let tree = {
        let mut t = noisy(64, 64, [96.0, 110.0, 60.0], 18.0, 1);
        let h = 64usize;
        let w = 64usize;
        for y in 0..h {
            for x in 0..w {
                if (x as isize - 32).pow(2) + (y as isize - 32).pow(2) > 24 * 24 {
                    let i = (y * w + x) * 4;
                    t.rgba[i] = 70;
                    t.rgba[i + 1] = 80;
                    t.rgba[i + 2] = 30;
                    t.rgba[i + 3] = 0;
                }
            }
        }
        t
    };
    (pack_with(SVG, material(1024, 2), leaves(1024, 3)), svg_tex, tree)
}

#[test]
fn numpy_rng_matches() {
    let mut rng = Rng::from_key("128x128-84095a6b5567785f");
    let ints: Vec<u64> = rng.integers(100, 5);
    assert_eq!(ints, vec![22, 87, 83, 83, 47]);
    let norm = rng.normal(3);
    for (a, b) in norm.iter().zip([0.17740170635775435, 2.308824983587572, 0.4064677347814211]) {
        assert!((a - b).abs() < 1e-12, "{a} vs {b}");
    }
    let mut rng = Rng::from_key("128x128-84095a6b5567785f");
    assert_eq!(rng.choice_scalar(4), 0);
    let mut rng = Rng::from_key("128x128-84095a6b5567785f");
    assert_eq!(rng.choice_without_replacement(5000, 10), vec![4358, 4330, 1071, 3668, 1132, 4822, 3806, 2349, 4146, 4168]);
}

#[test]
fn shrunk_it_is_the_original() {
    let (pack, svg_tex, tree) = setup();
    let ground = noisy(32, 32, [96.0, 110.0, 60.0], 18.0, 1);
    for way in ["detail", "pieces"] {
        let new = make(&ground, &pack, "surface", 8, "ground", &format!("way={way}"));
        let (m, p, ok) = compare(&ground, &new, false);
        assert!(ok, "{way}: {m} {p}");
    }
    let new = make(&ground, &pack, "smooth", 8, "-", "");
    let (m, p, ok) = compare(&ground, &new, false);
    assert!(ok, "smooth: {m} {p}");
    let new = make(&svg_tex, &pack, "draw", 8, "sign.svg", "");
    let (m, p, ok) = compare(&svg_tex, &new, true);
    assert!(ok, "draw: {m} {p}");
    let new = make(&tree, &pack, "cutout", 8, "leaves", "");
    let (m, p, ok) = compare(&tree, &new, false);
    assert!(ok, "cutout: {m} {p}");
}

#[test]
fn a_repeating_side_repeats() {
    let (pack, _, _) = setup();
    let ground = noisy(32, 32, [96.0, 110.0, 60.0], 18.0, 1);
    for way in ["detail", "pieces"] {
        let new = make(&ground, &pack, "surface", 8, "ground", &format!("way={way},wrap=xy"));
        let a = arr_of_image(&new);
        for transposed in [false, true] {
            let mut max_step = 0.0f32;
            let (h, w) = (a.h, a.w);
            for y in 0..h {
                let mut last: Option<[f32; 3]> = None;
                for x in 0..w {
                    let x2 = if transposed { y } else { x };
                    let y2 = if transposed { x } else { y };
                    let p = [a.at(y2, x2, 0), a.at(y2, x2, 1), a.at(y2, x2, 2)];
                    if let Some(l) = last {
                        max_step = max_step.max((0..3).map(|c| (p[c] - l[c]).abs()).sum::<f32>() / 3.0);
                    }
                    last = Some(p);
                }
            }
            let mut seam = 0.0f32;
            for y in 0..h {
                let x1 = if transposed { y } else { 0 };
                let y1 = if transposed { 0 } else { y };
                let x2 = if transposed { y } else { w - 1 };
                let y2 = if transposed { w - 1 } else { y };
                seam += (0..3).map(|c| (a.at(y1, x1, c) - a.at(y2, x2, c)).abs()).sum::<f32>() / 3.0;
            }
            seam /= h as f32;
            assert!(seam <= max_step + 1e-5, "{way} {transposed}: {seam} > {max_step}");
        }
    }
}

#[test]
fn parts_do_not_bleed() {
    let (pack, _, _) = setup();
    let mut sheet = Arr::zeros(32, 64, 4);
    for y in 0..32 {
        for x in 0..64 {
            let (r, b) = if x < 32 { (200.0, 0.0) } else { (0.0, 200.0) };
            sheet.set(y, x, 0, r);
            sheet.set(y, x, 2, b);
            sheet.set(y, x, 3, 255.0);
        }
    }
    let t = tex(&sheet, KEY);
    let new = make(&t, &pack, "smooth", 8, "-", "parts=0.0.32.32+32.0.32.32,wrap=none");
    let a = arr_of_image(&new);
    let mut max_blue = 0.0f32;
    for y in 0..a.h {
        for x in 0..31 * 8 {
            max_blue = max_blue.max(a.at(y, x, 2));
        }
    }
    let mut max_red = 0.0f32;
    for y in 0..a.h {
        for x in 33 * 8..a.w {
            max_red = max_red.max(a.at(y, x, 0));
        }
    }
    assert!(max_blue < 12.0 && max_red < 12.0, "{max_blue} {max_red}");
}

#[test]
fn opaque_alpha_128_stays_128() {
    let (pack, _, _) = setup();
    let mut ground = noisy(32, 32, [96.0, 110.0, 60.0], 18.0, 1);
    for p in ground.rgba.chunks_exact_mut(4) {
        p[3] = 128;
    }
    for (kind, source) in [("smooth", "-"), ("surface", "ground")] {
        let new = make(&ground, &pack, kind, 8, source, "");
        let a = arr_of_image(&new);
        assert!(a.d.iter().skip(3).step_by(4).all(|&v| v == 128.0), "{kind}");
    }
}

#[test]
fn clear_pixels_keep_their_colour() {
    let (pack, _, tree) = setup();
    let new = make(&tree, &pack, "cutout", 8, "leaves", "");
    let i = (4 * new.width as usize + 4) * 4;
    assert_eq!(&new.rgba[i..i + 4], &[70, 80, 30, 0]);
}

#[test]
fn a_cutout_keeps_its_outline() {
    let (pack, _, tree) = setup();
    let new = make(&tree, &pack, "cutout", 8, "leaves", "");
    let cover_new = new.rgba.chunks_exact(4).filter(|p| p[3] > 127).count() as f64 / (new.rgba.len() / 4) as f64;
    let cover_old = tree.rgba.chunks_exact(4).filter(|p| p[3] > 127).count() as f64 / (tree.rgba.len() / 4) as f64;
    assert!((cover_new - cover_old).abs() < 0.03, "{cover_new} vs {cover_old}");
}

#[test]
fn worn_paint_shows_the_ground() {
    let (pack, _, _) = setup();
    let sign = r##"<svg xmlns="http://www.w3.org/2000/svg" width="32" height="32"><rect width="32" height="32" fill="#444"/><g id="paint"><rect width="16" height="32" fill="#eee"/></g></svg>"##;
    let tree = hdart::parse(sign.as_bytes()).unwrap();
    let mut buf = vec![0u8; 32 * 32 * 4];
    hdart::draw(&tree, 32, 32, &mut buf).unwrap();
    let line = Texture { key: KEY.to_string(), width: 32, height: 32, rgba: buf };
    let mut pack = pack;
    pack.add_drawing("line.svg", sign.as_bytes().to_vec());
    let new = make(&line, &pack, "draw", 8, "line.svg", "over=ground,gain=0,least=0.01,own=0,wear=0.2");
    let a = arr_of_image(&new);
    let mut gone = 0usize;
    let mut total = 0usize;
    for y in 0..a.h {
        for x in 16..112 {
            total += 1;
            if a.at(y, x, 0) < 150.0 {
                gone += 1;
            }
        }
    }
    let frac = gone as f64 / total as f64;
    assert!(frac > 0.02 && frac < 0.3, "{frac}");
    let mut right_max = 0.0f32;
    for y in 0..a.h {
        for x in 144..a.w {
            right_max = right_max.max(a.at(y, x, 0));
        }
    }
    assert!(right_max < 110.0, "{right_max}");
}

#[test]
fn same_name_same_picture() {
    let (pack, _, _) = setup();
    let ground = noisy(32, 32, [96.0, 110.0, 60.0], 18.0, 1);
    for way in ["detail", "pieces"] {
        let a = make(&ground, &pack, "surface", 8, "ground", &format!("way={way}"));
        let b = make(&ground, &pack, "surface", 8, "ground", &format!("way={way}"));
        assert_eq!(a.rgba, b.rgba, "{way}");
    }
}

#[test]
fn dither_does_not_come_back() {
    let (pack, _, _) = setup();
    let mut checker = Arr::zeros(32, 32, 4);
    for y in 0..32 {
        for x in 0..32 {
            let v = if (x + y) % 2 == 0 { 100.0 } else { 116.0 };
            for c in 0..3 {
                checker.set(y, x, c, v);
            }
            checker.set(y, x, 3, 255.0);
        }
    }
    let t = tex(&checker, KEY);
    let new = make(&t, &pack, "smooth", 8, "-", "grain=0");
    let a = arr_of_image(&new);
    let mut lo = f32::INFINITY;
    let mut hi = f32::NEG_INFINITY;
    for y in 0..a.h {
        for x in 0..a.w {
            let v = a.at(y, x, 0);
            lo = lo.min(v);
            hi = hi.max(v);
        }
    }
    assert!(hi - lo <= 6.0, "{lo} {hi}");
}

#[test]
fn thin_bars_keep_their_colour() {
    let (pack, _, _) = setup();
    let mut svg = String::from(r##"<svg xmlns="http://www.w3.org/2000/svg" width="32" height="32">"##);
    for x in (2..32).step_by(6) {
        svg.push_str(&format!(r##"<rect x="{x}" width="1" height="32" fill="#404040"/>"##));
    }
    svg.push_str("</svg>");
    let tree = hdart::parse(svg.as_bytes()).unwrap();
    let mut buf = vec![0u8; 32 * 32 * 4];
    hdart::draw(&tree, 32, 32, &mut buf).unwrap();
    for p in buf.chunks_exact_mut(4) {
        let a = p[3];
        if a == 0 {
            p[0] = 230;
            p[1] = 230;
            p[2] = 230;
        } else if a < 255 {
            for c in 0..3 {
                p[c] = ((p[c] as u32 * 255 + a as u32 / 2) / a as u32).min(255) as u8;
            }
        }
    }
    let fence = Texture { key: KEY.to_string(), width: 32, height: 32, rgba: buf };
    let mut pack = pack;
    pack.add_drawing("fence.svg", svg.as_bytes().to_vec());
    let new = make(&fence, &pack, "draw", 8, "fence.svg", "wrap=none");
    let mut solid_max = 0u8;
    let mut clear_max = 0u8;
    for p in new.rgba.chunks_exact(4) {
        if p[3] > 200 {
            solid_max = solid_max.max(p[0]);
        } else if p[3] == 0 {
            clear_max = clear_max.max(p[0]);
        }
    }
    assert!(solid_max < 80 && clear_max < 80, "{solid_max} {clear_max}");
}

#[test]
fn pure_white_has_no_holes() {
    let (pack, _, _) = setup();
    let mut white = Arr::new(32, 32, 4, 255.0);
    for y in 0..8 {
        for x in 0..32 {
            let v = ((x * 7 + y * 13) % 30 + 100) as f32;
            for c in 0..3 {
                white.set(y, x, c, v);
            }
        }
    }
    let t = tex(&white, KEY);
    let new = make(&t, &pack, "surface", 8, "ground", "wrap=none");
    let a = arr_of_image(&new);
    let mut mn = f32::INFINITY;
    for y in 160..a.h {
        for x in 0..a.w {
            mn = mn.min(a.at(y, x, 0));
        }
    }
    assert!(mn > 225.0, "{mn}");
}

#[test]
fn bands_lie_side_by_side() {
    let (pack, _, _) = setup();
    let ground = noisy(32, 32, [96.0, 110.0, 60.0], 18.0, 1);
    let new = make(&ground, &pack, "surface", 8, "ground:16+smooth:32", "own=0,least=8");
    let a = arr_of_image(&new);
    let lively = |x0: usize, x1: usize| -> f32 {
        let mut sum = 0.0f32;
        for y in 0..a.h {
            let mut last = a.at(y, x0, 0);
            for x in x0 + 1..x1 {
                let v = a.at(y, x, 0);
                sum += (v - last).abs();
                last = v;
            }
        }
        sum / (a.h * (x1 - x0 - 1)) as f32
    };
    let first = lively(16, 100);
    let second = lively(156, 240);
    assert!(first > 2.0 * second, "{first} {second}");
}

#[test]
fn a_shadow_gets_no_darker() {
    let mut pack = pack_with(SVG, material(64, 2), leaves(64, 3));
    let mut tree = Arr::zeros(32, 32, 4);
    for y in 4..28 {
        for x in 6..26 {
            tree.set(y, x, 3, 70.0);
        }
    }
    let t = tex(&tree, KEY);
    let mut pic = Image { width: 32, height: 32, rgba: vec![0; 32 * 32 * 4] };
    for y in 0..32 {
        for x in 0..32 {
            let v = if y >= 4 && y < 28 && x >= 6 && x < 26 { 255 } else { 0 };
            let i = (y * 32 + x) * 4;
            pic.rgba[i] = v;
            pic.rgba[i + 1] = v;
            pic.rgba[i + 2] = v;
            pic.rgba[i + 3] = 255;
        }
    }
    // resized to 256x256, as the Python test's model picture
    let arr = Arr::from_vec(32, 32, 4, pic.rgba.iter().map(|&b| b as f32).collect());
    let resized = hdtracks::image::resize(&arr, 256, 256, hdtracks::image::Filter::Bicubic);
    let pic2 = image_of(&resized);
    pack.add_material("tree", 1.0, pic2, vec![4]);
    let new = make(&t, &pack, "model", 8, "tree", "colours=flat");
    let old_mean = tree.d.iter().skip(3).step_by(4).sum::<f32>() / 1024.0;
    let a = arr_of_image(&new);
    let new_mean = a.d.iter().skip(3).step_by(4).sum::<f32>() / (a.h * a.w) as f32;
    let new_max = a.d.iter().skip(3).step_by(4).copied().fold(0.0f32, f32::max);
    assert!((new_mean - old_mean).abs() < 2.0, "{new_mean} vs {old_mean}");
    assert!(new_max <= 72.0, "{new_max}");
}

#[test]
fn wide_256_asked_16_gives_2048() {
    let (pack, _, _) = setup();
    let ground = noisy(64, 256, [96.0, 110.0, 60.0], 18.0, 1);
    let new = make(&ground, &pack, "smooth", 16, "-", "");
    assert_eq!((new.width, new.height), (2048, 512));
}

// ---- Grand Valley against the Python trial joiner -------------------------------------------------

fn root() -> PathBuf {
    PathBuf::from(env!("CARGO_MANIFEST_DIR")).join("../..")
}

#[test]
#[ignore = "slow: all of Grand Valley against the Python trial joiner; run with --release --ignored"]
fn same_as_the_trial() {
    let root = root();
    let dump = root.join("work/hdtracks/gv/dump");
    let library = root.join("work/hdtracks/library/library.tsv");
    if !dump.is_dir() || !library.is_file() {
        eprintln!("same_as_the_trial: the Grand Valley dump or library is absent; skipped");
        return;
    }
    let pack = Pack::from_dir(&root.join("assets/hdtracks"), &root.join("work/hdtracks/library")).unwrap();
    let tmp = std::env::temp_dir().join("hdtracks-trial-compare");
    let _ = fs::remove_dir_all(&tmp);
    fs::create_dir_all(&tmp).unwrap();
    let mut strip_done: BTreeMap<String, Vec<hdtracks::Image>> = BTreeMap::new();
    let mut keys_done: Vec<String> = Vec::new();
    for r in &pack.recipes {
        if !dump.join(format!("{}.png", r.key)).is_file() {
            continue;
        }
        if r.kind == "keep" {
            continue;
        }
        if let Some(strip) = r.option("strip") {
            if strip_done.contains_key(strip) {
                let keys: Vec<&str> = strip.split('+').collect();
                let at = keys.iter().position(|k| *k == r.key).unwrap();
                fs::write(tmp.join(format!("{}.raw", r.key)), &strip_done[strip][at].rgba).unwrap();
                keys_done.push(r.key.clone());
                continue;
            }
            let keys: Vec<&str> = strip.split('+').collect();
            let mut parts = Vec::new();
            for k in &keys {
                let bytes = fs::read(dump.join(format!("{k}.png"))).unwrap();
                let img = hdtracks::pack::decode_png(&bytes).unwrap();
                parts.push(Texture { key: k.to_string(), width: img.width, height: img.height, rgba: img.rgba });
            }
            let height = parts[0].height;
            let width: u32 = parts.iter().map(|t| t.width).sum();
            let mut rgba = Vec::new();
            for y in 0..height as usize {
                for t in &parts {
                    let start = y * t.width as usize * 4;
                    rgba.extend_from_slice(&t.rgba[start..start + t.width as usize * 4]);
                }
            }
            let whole = Texture { key: keys[0].to_string(), width, height, rgba };
            let anchor = pack.recipe(keys[0]).unwrap();
            let joined = hdtracks::join::texture(&whole, anchor, &pack).unwrap();
            let piece_w = joined.width as usize / keys.len();
            let mut pieces = Vec::new();
            let mut by_key = BTreeMap::new();
            for (at, k) in keys.iter().enumerate() {
                let mut piece = Vec::new();
                for y in 0..joined.height as usize {
                    let start = (y * joined.width as usize + at * piece_w) * 4;
                    piece.extend_from_slice(&joined.rgba[start..start + piece_w * 4]);
                }
                let img = hdtracks::Image { width: piece_w as u32, height: joined.height, rgba: piece };
                by_key.insert(k.to_string(), img);
                pieces.push(());
            }
            let mut vec_imgs = Vec::new();
            for k in &keys {
                vec_imgs.push(by_key[*k].clone());
            }
            strip_done.insert(strip.to_string(), vec_imgs);
            let at = keys.iter().position(|k| *k == r.key).unwrap();
            fs::write(tmp.join(format!("{}.raw", r.key)), &strip_done[strip][at].rgba).unwrap();
            keys_done.push(r.key.clone());
            continue;
        }
        let bytes = fs::read(dump.join(format!("{}.png", r.key))).unwrap();
        let img = hdtracks::pack::decode_png(&bytes).unwrap();
        let tex = Texture { key: r.key.clone(), width: img.width, height: img.height, rgba: img.rgba };
        let out = hdtracks::join::texture(&tex, r, &pack).unwrap();
        fs::write(tmp.join(format!("{}.raw", r.key)), &out.rgba).unwrap();
        keys_done.push(r.key.clone());
    }
    let script = r#"
import sys, os, numpy as np
from pathlib import Path
from PIL import Image
ROOT=Path(sys.argv[3])
sys.path.insert(0,str(ROOT/'tools/hdtracks'))
import join
tmp=Path(sys.argv[1]); keys=sys.argv[2].split(',')
lib={}
for line in (ROOT/'work/hdtracks/library/library.tsv').read_text().splitlines():
    n,f,m=line.split('\t'); lib[n]=(np.asarray(Image.open(ROOT/'work/hdtracks/library'/f).convert('RGBA')),float(m))
for kind in ('trees','people'):
    for file in (ROOT/'work/hdtracks'/kind).glob('*.png'):
        lib[f'{kind}/{file.stem}']=(np.asarray(Image.open(file).convert('RGBA')),1.0)
recipes=[join.Recipe.read(l) for l in (ROOT/'assets/hdtracks/recipes.tsv').read_text().splitlines() if l.strip()]
by_key={r.key:r for r in recipes}
strips={}
total=0.0; count=0; worst=(0.0,None)
for key in keys:
    r=by_key[key]
    if r.kind=='draw': r.source=ROOT/'assets/hdtracks/drawings'/r.source
    if 'strip' in r.options:
        ks=r.options['strip'].split('+')
        if ks[0] not in strips:
            whole=np.concatenate([np.asarray(Image.open(ROOT/'work/hdtracks/gv/dump'/f'{k}.png').convert('RGBA')) for k in ks],1)
            strips[ks[0]]=np.split(join.texture(whole,r,lib),len(ks),1)
        out=strips[ks[0]][ks.index(key)]
    else:
        a=np.asarray(Image.open(ROOT/'work/hdtracks/gv/dump'/f'{key}.png').convert('RGBA'))
        out=join.texture(a,r,lib)
    ru=np.fromfile(tmp/f'{key}.raw',dtype=np.uint8)
    if ru.size != out.size:
        print('SIZE',key,ru.size,out.size); sys.exit(1)
    d=np.abs(ru.astype(np.int16)-out.ravel().astype(np.int16))
    mean=float(d.mean())
    total+=float(d.sum()); count+=d.size
    if mean>worst[0]: worst=(mean,key)
    print(f'{key} mean {mean:.4f} max {int(d.max())}', flush=True)
print(f'OVERALL {total/count:.5f} worst {worst[0]:.5f} {worst[1]}')
"#;
    let keys = keys_done.join(",");
    let python = root.join("../.venv/bin/python");
    let python = if python.is_file() { python } else { PathBuf::from(std::env::var("HDTRACKS_PYTHON").unwrap_or_else(|_| "python3".into())) };
    let out = Command::new(python)
        .arg("-c")
        .arg(script)
        .arg(&tmp)
        .arg(&keys)
        .arg(&root)
        .output()
        .unwrap();
    eprintln!("{}", String::from_utf8_lossy(&out.stderr));
    let text = String::from_utf8_lossy(&out.stdout);
    for line in text.lines().filter(|l| l.starts_with("OVERALL") || l.starts_with("SIZE")) {
        eprintln!("{line}");
    }
    assert!(out.status.success(), "python trial joiner failed");
    let overall = text
        .lines()
        .find_map(|l| l.strip_prefix("OVERALL "))
        .and_then(|rest| rest.split_whitespace().next())
        .and_then(|v| v.parse::<f64>().ok())
        .expect("no OVERALL line");
    let _ = fs::remove_dir_all(&tmp);
    assert!(overall <= 1.0, "mean difference to the Python trial joiner is {overall} of 255");
}
