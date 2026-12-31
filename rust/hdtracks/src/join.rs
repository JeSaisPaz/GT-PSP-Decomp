//! Joining an original texture with our recipes, portraits of tools/hdtracks/join.py.

use gtcore::{CoreError, Result};

use crate::course::Texture;
use crate::image::{Arr, Filter, blur, enlarge, filled, laid, luminance, padded, resize, shrink, soften, without_dither};
use crate::nprng::Rng;
use crate::pack::Pack;
use crate::recipe::Recipe;
use crate::Image;

const MAX_SIDE: usize = 2048;

fn bad(message: impl Into<String>) -> CoreError {
    CoreError::new("E_JOIN", message)
}

fn arr_from_rgba(rgba: &[u8], w: usize, h: usize) -> Arr {
    Arr::from_vec(h, w, 4, rgba.iter().map(|&b| f32::from(b)).collect())
}

fn arr_from_image(img: &Image) -> Arr {
    arr_from_rgba(&img.rgba, img.width as usize, img.height as usize)
}

fn image_from_arr(a: &Arr) -> Image {
    let mut rgba = Vec::with_capacity(a.h * a.w * 4);
    for y in 0..a.h {
        for x in 0..a.w {
            let get = |c: usize| -> u8 {
                if c < a.c {
                    a.at(y, x, c).clamp(0.0, 255.0).round_ties_even() as u8
                } else if c == 3 {
                    255
                } else {
                    0
                }
            };
            rgba.extend_from_slice(&[get(0), get(1), get(2), get(3)]);
        }
    }
    Image { width: a.w as u32, height: a.h as u32, rgba }
}

fn rgb(a: &Arr) -> Arr {
    if a.c == 3 { Arr::from_vec(a.h, a.w, 3, a.d.clone()) } else { a.select_channels(&[0, 1, 2]) }
}

fn alpha_of(a: &Arr) -> Arr {
    a.select_channels(&[3])
}

fn crop(a: &Arr, x: usize, y: usize, w: usize, h: usize) -> Arr {
    let mut out = Arr::zeros(h, w, a.c);
    for yy in 0..h {
        for xx in 0..w {
            for c in 0..a.c {
                out.set(yy, xx, c, a.at(y + yy, x + xx, c));
            }
        }
    }
    out
}

fn block_mean(a: &Arr, h: usize, w: usize) -> Arr {
    let by = a.h / h;
    let bx = a.w / w;
    let mut out = Arr::zeros(h, w, a.c);
    for y in 0..h {
        for x in 0..w {
            for c in 0..a.c {
                let mut sum = 0.0f64;
                for dy in 0..by {
                    for dx in 0..bx {
                        sum += f64::from(a.at(y * by + dy, x * bx + dx, c));
                    }
                }
                out.set(y, x, c, (sum / (by * bx) as f64) as f32);
            }
        }
    }
    out
}

fn repeat_times(a: &Arr, times: usize) -> Arr {
    let mut out = Arr::zeros(a.h * times, a.w * times, a.c);
    for y in 0..out.h {
        for x in 0..out.w {
            for c in 0..a.c {
                out.set(y, x, c, a.at(y / times, x / times, c));
            }
        }
    }
    out
}

fn pad_bool(b: &[bool], h: usize, w: usize) -> Vec<bool> {
    let mut out = vec![false; (h + 2) * (w + 2)];
    for y in 0..h {
        for x in 0..w {
            out[(y + 1) * (w + 2) + x + 1] = b[y * w + x];
        }
    }
    out
}

/// `measure.edges`: hard changes in the picture seen as colour over cover, dilated by one.
fn edges(original: &Arr) -> Vec<bool> {
    let full = original.d.iter().skip(3).step_by(4).copied().fold(0.0f32, f32::max).max(1.0);
    let mut seen = Arr::zeros(original.h, original.w, 4);
    for i in 0..original.h * original.w {
        let cov = original.d[i * 4 + 3] / full;
        for c in 0..3 {
            seen.d[i * 4 + c] = original.d[i * 4 + c] * cov;
        }
        seen.d[i * 4 + 3] = cov * 255.0;
    }
    let p = padded(&seen, 1, "none");
    let mut hard = vec![false; original.h * original.w];
    for y in 0..original.h {
        for x in 0..original.w {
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
            let diff = (0..4).map(|c| hi[c] - lo[c]).fold(0.0f32, f32::max);
            hard[y * original.w + x] = diff > 40.0;
        }
    }
    let q = pad_bool(&hard, original.h, original.w);
    let mut out = vec![false; original.h * original.w];
    for y in 0..original.h {
        for x in 0..original.w {
            let mut any = false;
            for dy in 0..3 {
                for dx in 0..3 {
                    any |= q[(y + dy) * (original.w + 2) + x + dx];
                }
            }
            out[y * original.w + x] = any;
        }
    }
    out
}

fn contrast(original: &Arr, times: usize, wrap: &str) -> Arr {
    let b = blur(original, 1.2, wrap);
    let diff = sub(original, &b);
    let fine = luminance(&diff);
    let sq = map1(&fine, |v| (v * v).max(0.0));
    let bl = blur(&sq, 2.0, wrap);
    let root = map1(&bl, |v| v.max(0.0).sqrt());
    let mut out = enlarge(&root, times, wrap);
    out.clip(0.0, f32::MAX);
    out.clip_min(0.0);
    out
}

impl Arr {
    fn clip_min(&mut self, lo: f32) {
        for v in &mut self.d {
            if *v < lo {
                *v = lo;
            }
        }
    }
}

fn sub(a: &Arr, b: &Arr) -> Arr {
    assert_eq!(a.d.len(), b.d.len());
    Arr::from_vec(a.h, a.w, a.c, a.d.iter().zip(&b.d).map(|(x, y)| x - y).collect())
}

fn map1(a: &Arr, f: impl Fn(f32) -> f32) -> Arr {
    Arr::from_vec(a.h, a.w, a.c, a.d.iter().map(|&v| f(v)).collect())
}

fn mul_broadcast(a: &Arr, b: &Arr) -> Arr {
    assert_eq!(b.c, 1);
    let mut out = Arr::zeros(a.h, a.w, a.c);
    for y in 0..a.h {
        for x in 0..a.w {
            let k = b.at(y, x, 0);
            for c in 0..a.c {
                out.set(y, x, c, a.at(y, x, c) * k);
            }
        }
    }
    out
}

/// `join.detail`: what the material has up to about an original pixel, as lively as the original.
fn detail(
    original: &Arr,
    material: &Arr,
    times: usize,
    wrap: &str,
    gain: f32,
    density: f64,
    rng: &mut Rng,
    least: f32,
) -> Arr {
    let h = original.h * times;
    let w = original.w * times;
    let mat = rgb(material);
    let m = laid(&mat, density, h, w, rng, wrap);
    let m_blur = blur(&m, times as f64 * 1.1, wrap);
    let mut fine = sub(&m, &m_blur);
    let grey = luminance(&fine);
    for i in 0..fine.d.len() {
        let g = grey.d[i / 3];
        fine.d[i] = g + (fine.d[i] - g) * 0.5;
    }
    let sd = grey.std().max(1e-3);
    for v in &mut fine.d {
        *v /= sd;
        *v = 3.0 * (*v / 3.0).tanh();
    }
    let con = contrast(original, times, wrap);
    let mut factor = con;
    for v in &mut factor.d {
        *v = (*v * gain).max(least);
    }
    mul_broadcast(&fine, &factor)
}

/// `join.cheapest`: the least-cost way from the top row to the bottom, one column per row.
fn cheapest(cost: &[f32], rows: usize, cols: usize) -> Vec<usize> {
    let mut total = cost.to_vec();
    let inf = f32::INFINITY;
    for y in 1..rows {
        for x in 0..cols {
            let left = if x > 0 { total[(y - 1) * cols + x - 1] } else { inf };
            let mid = total[(y - 1) * cols + x];
            let right = if x + 1 < cols { total[(y - 1) * cols + x + 1] } else { inf };
            total[y * cols + x] += left.min(mid).min(right);
        }
    }
    let last = &total[(rows - 1) * cols..rows * cols];
    let mut x = 0usize;
    let mut best = last[0];
    for (i, &v) in last.iter().enumerate() {
        if v < best {
            best = v;
            x = i;
        }
    }
    let mut way = vec![0usize; rows];
    way[rows - 1] = x;
    for y in (0..rows - 1).rev() {
        let low = x.saturating_sub(1);
        let high = (x + 2).min(cols);
        let mut at = low;
        let mut v = total[y * cols + low];
        for i in low + 1..high {
            if total[y * cols + i] < v {
                v = total[y * cols + i];
                at = i;
            }
        }
        x = at;
        way[y] = x;
    }
    way
}

fn pieces(
    original: &Arr,
    material: &Arr,
    times: usize,
    wrap: &str,
    gain: f32,
    density: f64,
    rng: &mut Rng,
) -> Arr {
    let h = original.h;
    let w = original.w;
    let side = (((material.h as f64 / density).round() as i64) / times as i64).max(24) as usize;
    let mat = rgb(material);
    let mut big = resize(&mat, side * times, side * times, Filter::Lanczos);
    let blurred = blur(&big, times as f64 * 4.0, "xy");
    for i in 0..big.d.len() {
        big.d[i] -= blurred.d[i];
    }
    let grey = luminance(&big);
    for i in 0..big.d.len() {
        let g = grey.d[i / 3];
        big.d[i] = g + (big.d[i] - g) * 0.4;
    }
    let mut small = block_mean(&big, side, side);
    let sg = luminance(&small);
    let sd0 = sg.std().max(1e-3);
    for v in &mut big.d {
        *v /= sd0;
    }
    let mut small_l = luminance(&small);
    for v in &mut small_l.d {
        *v /= sd0;
    }
    small = small_l;
    let orig_rgb = rgb(original);
    let b4 = blur(&orig_rgb, 4.0, wrap);
    let mut wanted = luminance(&sub(&orig_rgb, &b4));
    let strength = wanted.std().max(1.0);
    for v in &mut wanted.d {
        *v /= strength;
    }
    let (step, over) = (3usize, 2usize);
    let size = step + over;
    // pad wanted lower/right only, per join.py
    let (wy, wx) = (wrap.contains('y'), wrap.contains('x'));
    let mut here = Arr::zeros(h + size, w + size, 1);
    for y in 0..h + size {
        let sy = if wy { y.rem_euclid(h) } else if y < h { y } else { h - 1 };
        for x in 0..w + size {
            let sx = if wx { x.rem_euclid(w) } else if x < w { x } else { w - 1 };
            here.set(y, x, 0, wanted.at(sy, sx, 0));
        }
    }
    let _ = here;
    // np.pad wanted with ((0,size),(0,0)) mode y, then ((0,0),(0,size)) mode x (pads to lower/right).
    let _ = here;
    let at_n = side - size;
    let mut at: Vec<(usize, usize)> = Vec::with_capacity(at_n * at_n);
    for y in 0..at_n {
        for x in 0..at_n {
            at.push((y, x));
        }
    }
    if at.len() > 12000 {
        let picks = rng.choice_without_replacement(at.len(), 12000);
        at = picks.into_iter().map(|i| at[i]).collect();
    }
    let win = size;
    let count = at.len();
    let mut have = vec![0.0f32; count * win * win];
    for (k, &(y, x)) in at.iter().enumerate() {
        for dy in 0..win {
            for dx in 0..win {
                have[k * win * win + dy * win + dx] = small.at(y + dy, x + dx, 0);
            }
        }
    }
    let have_sum: Vec<f32> = (0..count)
        .map(|k| have[k * win * win..(k + 1) * win * win].iter().map(|&v| v * v).sum())
        .collect();
    let mut out = Arr::zeros((h + size) * times, (w + size) * times, 3);
    let s = size * times;
    let o = over * times;
    for y in (0..h).step_by(step) {
        for x in (0..w).step_by(step) {
            let mut target = Vec::with_capacity(win * win);
            for dy in 0..win {
                for dx in 0..win {
                    target.push(here.at(y + dy, x + dx, 0));
                }
            }
            let mut far = vec![0.0f32; count];
            for k in 0..count {
                let mut dot = 0.0f32;
                let base = k * win * win;
                for i in 0..win * win {
                    dot += have[base + i] * target[i];
                }
                far[k] = have_sum[k] - 2.0 * dot;
            }
            let mut idx: Vec<usize> = (0..count).collect();
            idx.sort_by(|&a, &b| far[a].total_cmp(&far[b]).then(a.cmp(&b)));
            let best4 = &idx[..4];
            let pick = best4[rng.choice_scalar(4)];
            let (by, bx) = at[pick];
            let (sy, sx) = (by * times, bx * times);
            let mut take = vec![1.0f32; s * s];
            if x > 0 {
                let mut cost = vec![0.0f32; s * o];
                for yy in 0..s {
                    for xx in 0..o {
                        let mut sum = 0.0f32;
                        for c in 0..3 {
                            let n = big.at(sy + yy, sx + xx, c);
                            let old = out.at(y * times + yy, x * times + xx, c);
                            let d = n - old;
                            sum += d * d;
                        }
                        cost[yy * o + xx] = sum;
                    }
                }
                let cut = cheapest(&cost, s, o);
                for yy in 0..s {
                    let c = cut[yy] as f32;
                    for xx in 0..s {
                        let v = ((xx as f32 - c) / 3.0 + 0.5).clamp(0.0, 1.0);
                        take[yy * s + xx] = take[yy * s + xx].min(v);
                    }
                }
            }
            if y > 0 {
                let mut cost = vec![0.0f32; s * o];
                for yy in 0..s {
                    for xx in 0..o {
                        let mut sum = 0.0f32;
                        for c in 0..3 {
                            let n = big.at(sy + xx, sx + yy, c);
                            let old = out.at(y * times + xx, x * times + yy, c);
                            let d = n - old;
                            sum += d * d;
                        }
                        cost[yy * o + xx] = sum;
                    }
                }
                let cut = cheapest(&cost, s, o);
                for xx in 0..s {
                    let c = cut[xx] as f32;
                    for yy in 0..s {
                        let v = ((yy as f32 - c) / 3.0 + 0.5).clamp(0.0, 1.0);
                        take[yy * s + xx] = take[yy * s + xx].min(v);
                    }
                }
            }
            for yy in 0..s {
                for xx in 0..s {
                    let w = take[yy * s + xx];
                    for c in 0..3 {
                        let n = big.at(sy + yy, sx + xx, c);
                        let old = out.at(y * times + yy, x * times + xx, c);
                        out.set(y * times + yy, x * times + xx, c, old + (n - old) * w);
                    }
                }
            }
        }
    }
    let mut cropped = crop(&out, 0, 0, w * times, h * times);
    for (axis, name) in ['y', 'x'].into_iter().enumerate() {
        if wrap.contains(name) {
            let n = 2 * times;
            let len = if axis == 0 { cropped.h } else { cropped.w };
            let mut copy = Arr::from_vec(cropped.h, cropped.w, cropped.c, cropped.d.clone());
            for i in 0..n {
                let t = i as f32 / n as f32;
                let denom = (t * t + (1.0 - t) * (1.0 - t)).sqrt();
                match axis {
                    0 => {
                        for x in 0..cropped.w {
                            for c in 0..cropped.c {
                                let v = t * cropped.at(i, x, c)
                                    + (1.0 - t) * cropped.at(len - 1 - i, x, c);
                                copy.set(i, x, c, v / denom);
                            }
                        }
                    }
                    _ => {
                        for y in 0..cropped.h {
                            for c in 0..cropped.c {
                                let v = t * cropped.at(y, i, c)
                                    + (1.0 - t) * cropped.at(y, len - 1 - i, c);
                                copy.set(y, i, c, v / denom);
                            }
                        }
                    }
                }
            }
            cropped = copy;
        }
    }
    cropped.scale(strength * gain);
    cropped
}

fn with_alpha(original: &Arr, colour: &Arr, times: usize, wrap: &str) -> Arr {
    let alpha = alpha_of(original);
    let mut min = f32::INFINITY;
    let mut max = f32::NEG_INFINITY;
    for &v in &alpha.d {
        min = min.min(v);
        max = max.max(v);
    }
    let big = if min == max {
        Arr::new(colour.h, colour.w, 1, alpha.d[0])
    } else {
        let mut b = enlarge(&alpha, times, wrap);
        for v in &mut b.d {
            *v = v.clamp(min, max);
        }
        b
    };
    colour.concat(&big)
}

fn pulled_back(original: &Arr, new: &mut Arr, wrap: &str, weight: Option<&Arr>, own: f32) -> Arr {
    let h = original.h;
    let w = original.w;
    let times = new.h / h;
    let w3 = match weight {
        Some(wt) => Arr::from_vec(wt.h, wt.w, wt.c, wt.d.clone()),
        None => Arr::new(h, w, 1, 1.0),
    };
    let orig_rgb = rgb(original);
    for _ in 0..3 {
        let sh = shrink(new, h, w);
        let diff = sub(&orig_rgb, &rgb(&sh));
        let scaled = mul_broadcast(&diff, &w3);
        let off = soften(&scaled);
        let denom = soften(&w3);
        let mut off = off;
        for i in 0..off.d.len() {
            let d = denom.d[i / off.c].max(0.12);
            off.d[i] /= d;
        }
        let big = enlarge(&off, times, wrap);
        for y in 0..new.h {
            for x in 0..new.w {
                for c in 0..3 {
                    let v = (new.at(y, x, c) + big.at(y, x, c)).clamp(0.0, 255.0);
                    new.set(y, x, c, v);
                }
            }
        }
    }
    if own != 0.0 {
        let sh = shrink(new, h, w);
        let diff = sub(&orig_rgb, &rgb(&sh));
        let mut wown = Arr::zeros(h, w, 1);
        for i in 0..w3.d.len() {
            wown.d[i] = (w3.d[i] - 0.02).clamp(0.0, 1.0);
        }
        let scaled = mul_broadcast(&diff, &wown);
        let big = enlarge(&scaled, times, wrap);
        for y in 0..new.h {
            for x in 0..new.w {
                for c in 0..3 {
                    let v = (new.at(y, x, c) + own * big.at(y, x, c)).clamp(0.0, 255.0);
                    new.set(y, x, c, v);
                }
            }
        }
    }
    new.clone()
}

fn smooth_kind(original: &Arr, times: usize, wrap: &str, grain: f32, rng: &mut Rng) -> Arr {
    let clean = without_dither(&rgb(original), wrap, 16.0);
    let mut new = enlarge(&clean, times, wrap);
    if grain != 0.0 {
        let n = new.h * new.w;
        let vals = rng.normal(n);
        let mut noise = Arr::zeros(new.h, new.w, 1);
        for (i, &v) in vals.iter().enumerate() {
            noise.d[i] = v as f32;
        }
        let g = blur(&noise, 0.7, wrap);
        for i in 0..new.h * new.w {
            let add = g.d[i] * 2.5 * grain;
            for c in 0..3 {
                new.d[i * 3 + c] += add;
            }
        }
    }
    let mut orig_clean = clean.concat(&alpha_of(original));
    let with = with_alpha(original, &new, times, wrap);
    let _ = &mut orig_clean;
    pulled_back(&orig_clean, &mut with.clone(), wrap, None, 0.0)
}

fn surface_kind(
    original: &Arr,
    material: &Arr,
    times: usize,
    wrap: &str,
    gain: f32,
    density: f64,
    rng: &mut Rng,
    way: &str,
    least: f32,
    dither: f32,
    own: f32,
) -> Arr {
    let orig_rgb = rgb(original);
    let clean = without_dither(&orig_rgb, wrap, dither);
    let mut gain = gain;
    let mut least = least;
    let mut new = if way == "pieces" {
        let blurred = blur(&clean, 1.4, wrap);
        let mut base = enlarge(&blurred, times, wrap);
        let pc = pieces(&orig_rgb, material, times, wrap, gain, density, rng);
        base.add_assign(&pc);
        gain *= 0.3;
        least *= 0.3;
        base
    } else {
        enlarge(&blur(&clean, 0.5, wrap), times, wrap)
    };
    let det = detail(&orig_rgb, material, times, wrap, gain, density, rng, least);
    new.add_assign(&det);
    let alpha = with_alpha(original, &new, times, wrap);
    pulled_back(&clean.concat(&alpha_of(original)), &mut alpha.clone(), wrap, None, own)
}

fn bands(
    original: &Arr,
    parts: &[(String, f32)],
    times: usize,
    wrap: &str,
    rng: &mut Rng,
    pack: &Pack,
    gain: f32,
    size: f32,
    least: f32,
    dither: f32,
    own: f32,
    way: &str,
) -> Result<Arr> {
    let h = original.h * times;
    let w = original.w * times;
    let n = h * w;
    let vals = rng.normal(n);
    let mut ragged = Arr::zeros(h, w, 1);
    for (i, &v) in vals.iter().enumerate() {
        ragged.d[i] = v as f32;
    }
    ragged = blur(&ragged, times as f64 * 0.35, wrap);
    let vals2 = rng.normal(n);
    let mut ragged2 = Arr::zeros(h, w, 1);
    for (i, &v) in vals2.iter().enumerate() {
        ragged2.d[i] = v as f32;
    }
    let b2 = blur(&ragged2, times as f64 * 1.2, wrap);
    for i in 0..n {
        ragged.d[i] += 2.0 * b2.d[i] * (1.2 / 0.35);
    }
    let sd = ragged.std().max(1e-6);
    for v in &mut ragged.d {
        *v /= sd;
    }
    let mut out: Option<Arr> = None;
    let mut left = 0.0f32;
    for (name, end) in parts {
        let mat_img = &pack.material(name).ok_or_else(|| bad(format!("no material {name}")))?.picture;
        let mat = arr_from_image(mat_img);
        let metre = pack.material(name).unwrap().metre;
        let density = metre / (f64::from(size) * times as f64);
        let one = surface_kind(original, &mat, times, wrap, gain, density, rng, way, least, dither, own);
        out = Some(match out {
            None => one,
            Some(mut prev) => {
                for y in 0..h {
                    for x in 0..w {
                        let across = (x as f32 + 0.5) / times as f32;
                        let take = ((across - left + 0.8 * ragged.at(y, x, 0)) * times as f32 * 0.3 + 0.5)
                            .clamp(0.0, 1.0);
                        for c in 0..prev.c {
                            let a = prev.at(y, x, c);
                            let b = one.at(y, x, c);
                            prev.set(y, x, c, a + (b - a) * take);
                        }
                    }
                }
                prev
            }
        });
        left = *end;
    }
    Ok(out.unwrap())
}

fn cutout_kind(
    original: &Arr,
    material: &Arr,
    times: usize,
    wrap: &str,
    gain: f32,
    density: f64,
    rng: &mut Rng,
    least: f32,
    dither: f32,
    own: f32,
    way: &str,
    rough: f32,
) -> Arr {
    let full = original.d.iter().skip(3).step_by(4).copied().fold(0.0f32, f32::max).max(1.0);
    let mut cover = alpha_of(original);
    for v in &mut cover.d {
        *v /= full;
    }
    let colour = filled(original, wrap);
    let clean = without_dither(&colour, wrap, dither);
    let state = *rng;
    let mut new = if way == "pieces" {
        let blurred = blur(&clean, 0.9, wrap);
        let mut base = enlarge(&blurred, times, wrap);
        let pc = pieces(&colour, material, times, wrap, gain, density, rng);
        base.add_assign(&pc);
        let det = detail(&colour, material, times, wrap, 0.3 * gain, density, rng, 0.3 * least);
        base.add_assign(&det);
        base
    } else {
        let blurred = blur(&clean, 0.4, wrap);
        let mut base = enlarge(&blurred, times, wrap);
        let det = detail(&colour, material, times, wrap, gain, density, rng, least);
        base.add_assign(&det);
        base
    };
    *rng = state;
    let (h, w) = (new.h, new.w);
    let leaf = laid(material, density, h, w, rng, wrap);
    let mut lum = luminance(&leaf);
    for i in 0..lum.d.len() {
        lum.d[i] *= leaf.d[i * leaf.c + 3] / 255.0;
    }
    let b1 = blur(&lum, times as f64 * 0.06, wrap);
    let b2 = blur(&lum, times as f64 * 1.2, wrap);
    let holes = sub(&b1, &b2);
    // double argsort, stable: rank by (value, original index)
    let npx = h * w;
    let mut order_idx: Vec<usize> = (0..npx).collect();
    order_idx.sort_by(|&a, &b| holes.d[a].total_cmp(&holes.d[b]).then(a.cmp(&b)));
    let mut order = Arr::zeros(h, w, 1);
    for (rank, &idx) in order_idx.iter().enumerate() {
        order.d[idx] = rank as f32 / npx as f32;
    }
    let mut field = enlarge(&cover, times, wrap);
    let mut alpha = Arr::zeros(h, w, 1);
    for _ in 0..4 {
        let mut near = Arr::zeros(h, w, 1);
        for i in 0..npx {
            near.d[i] = (1.25 - (field.d[i] - 0.5).abs() * 2.0).clamp(0.0, 1.0);
        }
        for i in 0..npx {
            let v = (field.d[i] - 0.5 + (order.d[i] - 0.5) * rough * near.d[i]) * times as f32 * 0.5 + 0.5;
            alpha.d[i] = v.clamp(0.0, 1.0);
        }
        let down = block_mean(&alpha, original.h, original.w);
        let diff = sub(&cover, &down);
        let off = soften(&diff);
        let big = enlarge(&off, times, wrap);
        for i in 0..npx {
            field.d[i] += big.d[i];
        }
    }
    for v in &mut new.d {
        *v = v.clamp(0.0, 255.0);
    }
    let mut alpha_full = Arr::from_vec(h, w, 1, alpha.d.iter().map(|&v| v * full).collect());
    let mut new4 = new.concat(&alpha_full);
    let mut out = pulled_back(&clean.concat(&alpha_of(original)), &mut new4, wrap, Some(&cover), own);
    let under_rgb = rgb(original);
    let len = h * w;
    for y in 0..h {
        for x in 0..w {
            let i = y * w + x;
            if alpha.d[i] == 0.0 && cover.at(y / times, x / times, 0) == 0.0 {
                for c in 0..3 {
                    out.d[i * 4 + c] = under_rgb.at(y / times, x / times, c);
                }
            }
        }
    }
    let _ = len;
    let _ = &mut alpha_full;
    out
}

fn masked_std(a: &Arr, mask: &[bool]) -> f32 {
    let mut vals = Vec::new();
    for i in 0..a.h * a.w {
        if mask[i] {
            vals.push(a.d[i]);
        }
    }
    let n = vals.len();
    let arr = Arr::from_vec(1, n, 1, vals);
    if n == 0 { 0.0 } else { arr.std() }
}

fn mask_mean(a: &Arr, mask: &[bool]) -> f32 {
    let mut sum = 0.0f64;
    let mut n = 0usize;
    for i in 0..a.h * a.w {
        if mask[i] {
            sum += f64::from(a.d[i]);
            n += 1;
        }
    }
    if n == 0 { 0.0 } else { (sum / n as f64) as f32 }
}

fn mask_channel_mean(a: &Arr, mask: &[bool]) -> [f32; 3] {
    let mut sum = [0.0f64; 3];
    let mut n = 0usize;
    for i in 0..a.h * a.w {
        if mask[i] {
            for c in 0..3 {
                sum[c] += f64::from(a.d[i * a.c + c]);
            }
            n += 1;
        }
    }
    let n = n.max(1) as f64;
    [0, 1, 2].map(|c| (sum[c] / n) as f32)
}

fn interp(x: f32, xp: &[f32], fp: &[f32]) -> f32 {
    if x <= xp[0] {
        return fp[0];
    }
    if x >= *xp.last().unwrap() {
        return *fp.last().unwrap();
    }
    let mut lo = 0usize;
    let mut hi = xp.len();
    while lo + 1 < hi {
        let mid = (lo + hi) / 2;
        if xp[mid] <= x { lo = mid; } else { hi = mid; }
    }
    let x0 = xp[lo];
    let x1 = xp[lo + 1];
    if x1 == x0 {
        fp[lo + 1]
    } else {
        fp[lo] + (x - x0) / (x1 - x0) * (fp[lo + 1] - fp[lo])
    }
}

fn model_kind(
    original: &Arr,
    picture: &Image,
    times: usize,
    wrap: &str,
    hold: f32,
    own: f32,
    colours: &str,
    reach: f32,
) -> Result<Arr> {
    let h = original.h;
    let w = original.w;
    let pic = arr_from_image(picture);
    let mut new = resize(&pic, h * times, w * times, Filter::Lanczos);
    for v in &mut new.d {
        *v = v.clamp(0.0, 255.0).round();
    }
    let full = original.d.iter().skip(3).step_by(4).copied().fold(0.0f32, f32::max).max(1.0);
    let was: Vec<bool> = (0..h * w)
        .map(|i| original.d[i * 4 + 3] > full / 2.0)
        .collect();
    let now = shrink(&new, h, w);
    let both: Vec<bool> = (0..h * w)
        .map(|i| was[i] && now.d[i * 4 + 3] > 140.0)
        .collect();
    let clean = filled(original, wrap);
    let grey = luminance(&clean);
    let seen = luminance(&filled(&now, wrap));
    let cover = Arr::from_vec(h, w, 1, both.iter().map(|&b| if b { 1.0 } else { 0.0 }).collect());
    let spread = |a: &Arr| -> f32 {
        let scaled = mul_broadcast(a, &cover);
        let num = blur(&scaled, 0.8, wrap);
        let den = blur(&cover, 0.8, wrap);
        let mut ratio = Arr::zeros(h, w, 1);
        for i in 0..h * w {
            ratio.d[i] = num.d[i] / den.d[i].max(0.2);
        }
        masked_std(&ratio, &both)
    };
    let slope = (spread(&grey) / spread(&seen).max(1.0)).clamp(0.5, 1.3);
    let fine = luminance(&new);
    let mapped_mean = mask_mean(&grey, &was);
    let seen_mean = mask_mean(&seen, &both);
    let mut mapped = Arr::zeros(new.h, new.w, 1);
    for i in 0..mapped.d.len() {
        mapped.d[i] = mapped_mean + (fine.d[i] - seen_mean) * slope;
    }
    // quantile levels of the original's greys
    let mut grey_was: Vec<(f32, usize)> = Vec::new();
    for i in 0..h * w {
        if was[i] {
            grey_was.push((grey.d[i], i));
        }
    }
    grey_was.sort_by(|a, b| a.0.total_cmp(&b.0).then(a.1.cmp(&b.1)));
    let n = grey_was.len();
    let chunks = 8usize.min(n.max(1));
    let mut level = Vec::with_capacity(chunks);
    let mut fp = [Vec::new(), Vec::new(), Vec::new()];
    let mut start = 0usize;
    for step in 0..8 {
        let size = n / 8 + if step < n % 8 { 1 } else { 0 };
        if size == 0 {
            continue;
        }
        let end = start + size;
        let mut sum = 0.0f64;
        let mut sumc = [0.0f64; 3];
        for k in start..end {
            let (g, orig_idx) = grey_was[k];
            sum += f64::from(g);
            for c in 0..3 {
                sumc[c] += f64::from(clean.d[orig_idx * 3 + c] - g);
            }
        }
        let lvl = (sum / size as f64) as f32;
        level.push(lvl);
        for c in 0..3 {
            fp[c].push((sumc[c] / size as f64) as f32);
        }
        start = end;
    }
    let _ = grey_was;
    let mut colour = Arr::zeros(new.h, new.w, 3);
    if !level.is_empty() {
        for i in 0..mapped.d.len() {
            let x = mapped.d[i];
            for c in 0..3 {
                colour.d[i * 3 + c] = interp(x, &level, &fp[c]);
            }
        }
    }
    let mut own_colour = Arr::zeros(new.h, new.w, 3);
    for i in 0..mapped.d.len() {
        for c in 0..3 {
            own_colour.d[i * 3 + c] = (new.d[i * 4 + c] - fine.d[i]) * slope;
        }
    }
    if colours == "flat" {
        let alpha_orig = alpha_of(original);
        let mask01 = map1(&alpha_orig, |v| if v > 0.0 { 1.0 } else { 0.0 });
        let bnum = blur(&alpha_orig, 1.0, wrap);
        let bden = blur(&mask01, 1.0, wrap);
        let mut depth = Arr::zeros(h, w, 1);
        for i in 0..h * w {
            depth.d[i] = bnum.d[i] / bden.d[i].max(0.05);
        }
        let new_alpha = alpha_of(&new);
        let scaled = map1(&new_alpha, |v| v / 255.0);
        let mut alpha = mul_broadcast(&blur(&scaled, times as f64 * 0.3, wrap), &enlarge(&depth, times, wrap));
        let orig_mean = alpha_orig.mean();
        let alpha_mean = alpha.mean();
        let k = (orig_mean / alpha_mean.max(1e-3)).min(1.0);
        for v in &mut alpha.d {
            *v = (*v * k).clamp(0.0, full);
        }
        let mut base = enlarge(&clean, times, wrap);
        base.clip(0.0, 255.0);
        return Ok(base.concat(&alpha));
    }
    let mut rgb_out = Arr::zeros(new.h, new.w, 3);
    let own_mean = {
        let mask: Vec<bool> = (0..new.h * new.w).map(|i| fine.d[i] > 8.0).collect();
        mask_channel_mean(&own_colour, &mask)
    };
    for i in 0..new.h * new.w {
        for c in 0..3 {
            let extra = if colours == "own" {
                own_colour.d[i * 3 + c]
            } else {
                colour.d[i * 3 + c] + 0.35 * (own_colour.d[i * 3 + c] - own_mean[c])
            };
            rgb_out.d[i * 3 + c] = mapped.d[i] + extra;
        }
    }
    let clipped_rgb = Arr::from_vec(rgb_out.h, rgb_out.w, 3, rgb_out.d.iter().map(|v| v.clamp(0.0, 255.0)).collect());
    let small = block_mean(&clipped_rgb, h, w);
    // off = blur((clean - small)*cover, 2.5) / max(blur(cover, 2.5), 0.15)
    let mut diff = sub(&clean, &small);
    diff = mul_broadcast(&diff, &cover);
    let num = blur(&diff, 2.5, wrap);
    let den = blur(&cover, 2.5, wrap);
    let mut off = Arr::zeros(h, w, 3);
    for i in 0..h * w {
        let d = den.d[i].max(0.15);
        for c in 0..3 {
            off.d[i * 3 + c] = num.d[i * 3 + c] / d;
        }
    }
    let big_off = enlarge(&off, times, wrap);
    for i in 0..rgb_out.d.len() {
        rgb_out.d[i] += hold * big_off.d[i];
    }
    if own != 0.0 {
        let mut diff2 = sub(&sub(&clean, &small), &off);
        diff2 = mul_broadcast(&diff2, &cover);
        let big = enlarge(&diff2, times, wrap);
        for i in 0..rgb_out.d.len() {
            rgb_out.d[i] += own * big.d[i];
        }
    }
    let was_arr = Arr::from_vec(h, w, 1, was.iter().map(|&b| if b { 1.0 } else { 0.0 }).collect());
    let near = enlarge(&blur(&was_arr, f64::from(reach), wrap), times, wrap);
    let new_alpha = alpha_of(&new);
    let mut alpha = Arr::zeros(new.h, new.w, 1);
    for i in 0..new.h * new.w {
        let base = new_alpha.d[i] / 255.0;
        let k = if colours == "own" {
            1.0
        } else {
            ((near.d[i] - 0.04) * 12.0).clamp(0.0, 1.0)
        };
        alpha.d[i] = base * k;
    }
    let mut solid_rgb = Arr::from_vec(rgb_out.h, rgb_out.w, 3, rgb_out.d.iter().map(|v| v.clamp(0.0, 255.0)).collect());
    let alpha255 = map1(&alpha, |v| v * 255.0);
    let solid = solid_rgb.concat(&alpha255);
    let fill_solid = filled(&solid, wrap);
    let mut final_rgb = Arr::zeros(solid.h, solid.w, 3);
    for i in 0..solid.h * solid.w {
        let use_fill = alpha.d[i] < 0.5;
        for c in 0..3 {
            let v = if use_fill { fill_solid.d[i * 3 + c] } else { solid_rgb.d[i * 3 + c] };
            final_rgb.d[i * 3 + c] = v;
        }
    }
    let final_alpha = map1(&alpha, |v| v * full);
    let _ = &mut solid_rgb;
    Ok(final_rgb.concat(&final_alpha))
}

fn svg_draw(bytes: &[u8], w: usize, h: usize) -> Result<Arr> {
    let tree = hdart::parse(bytes).map_err(bad)?;
    let mut buf = vec![0u8; w * h * 4];
    hdart::draw(&tree, w as u32, h as u32, &mut buf).ok_or_else(|| bad("the drawing cannot be drawn"))?;
    for p in buf.chunks_exact_mut(4) {
        let a = p[3];
        if a == 0 {
            p[0] = 0;
            p[1] = 0;
            p[2] = 0;
        } else if a < 255 {
            for c in 0..3 {
                p[c] = ((u32::from(p[c]) * 255 + u32::from(a) / 2) / u32::from(a)).min(255) as u8;
            }
        }
    }
    Ok(arr_from_rgba(&buf, w, h))
}

fn without_paint(bytes: &[u8], w: usize, h: usize) -> Result<Arr> {
    let text = std::str::from_utf8(bytes).map_err(|e| bad(format!("svg: {e}")))?;
    let start = text.find("<g id=\"paint\"").ok_or_else(|| bad("the drawing has no group \"paint\""))?;
    let close = text[start..].find("</g>").map(|i| start + i + 4).ok_or_else(|| bad("the paint group is not closed"))?;
    let bare = format!("{}{}", &text[..start], &text[close..]);
    svg_draw(bare.as_bytes(), w, h)
}

fn quantile(vals: &mut [f32], q: f32) -> f32 {
    vals.sort_by(|a, b| a.total_cmp(b));
    if vals.is_empty() {
        return 0.0;
    }
    let pos = q * (vals.len() - 1) as f32;
    let lo = pos.floor() as usize;
    let hi = pos.ceil() as usize;
    if lo == hi { vals[lo] } else { vals[lo] + (vals[hi] - vals[lo]) * (pos - lo as f32) }
}

fn draw_kind(
    original: &Arr,
    svg: &[u8],
    times: usize,
    wrap: &str,
    over: Option<(&Arr, f64)>,
    gain: f32,
    rng: &mut Rng,
    least: f32,
    own: f32,
    wear: f32,
    full_opt: f32,
) -> Result<Arr> {
    let h = original.h;
    let w = original.w;
    let mut new = svg_draw(svg, w * times, h * times)?;
    if wear != 0.0 {
        let (over_mat, density) = over.ok_or_else(|| bad("wear needs an over material"))?;
        let state = *rng;
        let laid_over = laid(&rgb(over_mat), density, h * times, w * times, rng, wrap);
        let rough = luminance(&laid_over);
        *rng = state;
        let b1 = blur(&rough, 0.8, wrap);
        let b2 = blur(&rough, times as f64 * 1.5, wrap);
        let mut r = sub(&b1, &b2);
        let sd = r.std().max(1e-3);
        for v in &mut r.d {
            *v /= sd;
        }
        let mut fixed = Rng::from_u64(3);
        let vals = fixed.normal(r.d.len());
        let mut noise = Arr::zeros(r.h, r.w, 1);
        for (i, &v) in vals.iter().enumerate() {
            noise.d[i] = v as f32;
        }
        let patch = blur(&noise, times as f64 * 0.8, wrap);
        let psd = patch.std().max(1e-3);
        for i in 0..r.d.len() {
            r.d[i] += 1.2 * patch.d[i] / psd;
        }
        let bare = without_paint(svg, w * times, h * times)?;
        let mut paint = Arr::zeros(r.h, r.w, 1);
        for i in 0..r.h * r.w {
            let mut maxd = 0.0f32;
            for c in 0..4 {
                maxd = maxd.max((new.d[i * 4 + c] - bare.d[i * 4 + c]).abs());
            }
            paint.d[i] = if maxd > 8.0 { 1.0 } else { 0.0 };
        }
        let pb = blur(&paint, times as f64 * 0.18, wrap);
        for i in 0..r.d.len() {
            let edge = (1.0 - 2.0 * (pb.d[i] - 0.5).abs()).clamp(0.0, 1.0);
            r.d[i] += 2.2 * edge;
        }
        let mut sample: Vec<f32> = (0..r.d.len()).filter(|&i| paint.d[i] > 0.0).map(|i| r.d[i]).collect();
        let limit = quantile(&mut sample, 1.0 - wear);
        for i in 0..r.d.len() {
            let gone = ((r.d[i] - limit) * 1.6 + 0.5).clamp(0.0, 1.0) * 0.85;
            for c in 0..4 {
                new.d[i * 4 + c] += (bare.d[i * 4 + c] - new.d[i * 4 + c]) * gone;
            }
        }
    }
    let full = if full_opt != 0.0 {
        full_opt
    } else {
        original.d.iter().skip(3).step_by(4).copied().fold(0.0f32, f32::max)
    };
    for i in 0..new.h * new.w {
        new.d[i * 4 + 3] *= full / 255.0;
    }
    let small = shrink(&new, h, w);
    let hard = edges(&small);
    let mut xtx = [[0.0f64; 4]; 4];
    let mut xty = [[0.0f64; 3]; 4];
    let mut count = 0usize;
    for y in 0..h {
        for x in 0..w {
            let i = y * w + x;
            if !hard[i] && small.d[i * 4 + 3] > full / 2.0 {
                let row = [
                    f64::from(small.d[i * 4]),
                    f64::from(small.d[i * 4 + 1]),
                    f64::from(small.d[i * 4 + 2]),
                    32.0,
                ];
                for r in 0..4 {
                    for c in 0..4 {
                        xtx[r][c] += row[r] * row[c];
                    }
                    for c in 0..3 {
                        xty[r][c] += row[r] * f64::from(original.d[i * 4 + c]);
                    }
                }
                count += 1;
            }
        }
    }
    if count > 12 {
        for r in 0..4 {
            xtx[r][r] += 1600.0;
        }
        for c in 0..3 {
            xty[c][c] += 1600.0;
        }
        let fit = solve4(xtx, xty);
        for y in 0..new.h {
            for x in 0..new.w {
                let row = [
                    f64::from(new.at(y, x, 0)),
                    f64::from(new.at(y, x, 1)),
                    f64::from(new.at(y, x, 2)),
                    32.0,
                ];
                for c in 0..3 {
                    let mut v = 0.0;
                    for r in 0..4 {
                        v += row[r] * fit[r][c];
                    }
                    new.set(y, x, c, v.clamp(0.0, 255.0) as f32);
                }
            }
        }
    }
    if let Some((over_mat, density)) = over {
        let orig_rgb = rgb(original);
        let blurred = blur(&orig_rgb, 2.0, wrap);
        let mut mixed = Arr::zeros(h, w, 3);
        for y in 0..h {
            for x in 0..w {
                let i = y * w + x;
                for c in 0..3 {
                    mixed.set(y, x, c, if hard[i] { blurred.at(y, x, c) } else { orig_rgb.at(y, x, c) });
                }
            }
        }
        let det = detail(&mixed, over_mat, times, wrap, gain, density, rng, least);
        for i in 0..new.h * new.w {
            for c in 0..3 {
                new.d[i * 4 + c] += det.d[i * 3 + c];
            }
        }
    }
    let mut weight = Arr::zeros(h, w, 1);
    let full_alpha = original.d.iter().skip(3).step_by(4).copied().fold(0.0f32, f32::max);
    let mut any_clear = false;
    for y in 0..h {
        for x in 0..w {
            let i = y * w + x;
            let clear = original.d[i * 4 + 3] < 0.07 * if full_opt != 0.0 { full_opt } else { full_alpha };
            any_clear |= clear;
            weight.d[i] = if clear {
                0.0
            } else if hard[i] {
                0.02
            } else {
                1.0
            };
        }
    }
    let mut out = pulled_back(original, &mut new, wrap, Some(&weight), own);
    if any_clear {
        let fill = filled(&out, wrap);
        for y in 0..out.h {
            for x in 0..out.w {
                let i = y * out.w + x;
                if out.d[i * 4 + 3] < full / 2.0 {
                    for c in 0..3 {
                        out.d[i * 4 + c] = fill.d[i * 3 + c];
                    }
                }
            }
        }
    }
    Ok(out)
}

/// Gaussian elimination for the 4x4 normal equations of the draw colour fit.
fn solve4(mut a: [[f64; 4]; 4], b: [[f64; 3]; 4]) -> [[f64; 3]; 4] {
    let mut rhs = b;
    for col in 0..4 {
        let mut pivot = col;
        for r in col + 1..4 {
            if a[r][col].abs() > a[pivot][col].abs() {
                pivot = r;
            }
        }
        a.swap(col, pivot);
        rhs.swap(col, pivot);
        let p = a[col][col];
        for r in col + 1..4 {
            let f = a[r][col] / p;
            for c in col..4 {
                a[r][c] -= f * a[col][c];
            }
            for c in 0..3 {
                rhs[r][c] -= f * rhs[col][c];
            }
        }
    }
    let mut out = [[0.0f64; 3]; 4];
    for col in (0..4).rev() {
        for c in 0..3 {
            let mut v = rhs[col][c];
            for k in col + 1..4 {
                v -= a[col][k] * out[k][c];
            }
            out[col][c] = v / a[col][col];
        }
    }
    out
}

/// The largest side after joining; `pieces` is 1 except for a panoramic strip.
pub fn fitting_for(h: usize, w: usize, mut times: usize, pieces: usize) -> usize {
    while (h as f64).max(w as f64 / pieces as f64) * times as f64 > MAX_SIDE as f64 {
        times /= 2;
        if times == 0 {
            return 1;
        }
    }
    times
}

fn fitting(h: usize, w: usize, times: usize, pieces: usize) -> usize {
    fitting_for(h, w, times, pieces)
}

/// Join `original` with one recipe. The result has the original's aspect ratio, `times`
/// larger (reduced so no side exceeds 2048).
pub fn texture(original: &Texture, recipe: &Recipe, pack: &Pack) -> Result<Image> {
    if recipe.kind == "keep" {
        return Ok(Image { width: original.width, height: original.height, rgba: original.rgba.clone() });
    }
    let orig = arr_from_rgba(&original.rgba, original.width as usize, original.height as usize);
    if let Some(parts) = recipe.option("parts") {
        let times = fitting(orig.h, orig.w, recipe.times as usize, 1);
        let mut out: Option<Arr> = None;
        let mut rest = recipe.options.clone();
        rest.remove("parts");
        for (n, part) in parts.split('+').enumerate() {
            let nums: Vec<usize> = part.split('.').filter_map(|v| v.parse().ok()).collect();
            if nums.len() != 4 {
                return Err(bad(format!("{}: bad part {part:?}", recipe.key)));
            }
            let (x, y, w, h) = (nums[0], nums[1], nums[2], nums[3]);
            let sub = crop(&orig, x, y, w, h);
            let sub_tex = Texture {
                key: recipe.key.clone(),
                width: w as u32,
                height: h as u32,
                rgba: image_from_arr(&sub).rgba,
            };
            let sub_recipe = Recipe {
                key: format!("{}{n}", recipe.key),
                kind: recipe.kind.clone(),
                times: times as u32,
                source: recipe.source.clone(),
                options: rest.clone(),
                line: recipe.line.clone(),
            };
            let one = texture(&sub_tex, &sub_recipe, pack)?;
            let one_arr = arr_from_rgba(&one.rgba, one.width as usize, one.height as usize);
            let out_now = out.get_or_insert_with(|| {
                let mut base = repeat_times(&orig, times);
                base.clip(0.0, 255.0);
                base
            });
            for yy in 0..one_arr.h {
                for xx in 0..one_arr.w {
                    for c in 0..out_now.c {
                        out_now.set(y * times + yy, x * times + xx, c, one_arr.at(yy, xx, c));
                    }
                }
            }
        }
        return Ok(image_from_arr(&out.ok_or_else(|| bad(format!("{}: no part", recipe.key)))?));
    }
    let strip_count = recipe.option("strip").map_or(1, |s| s.matches('+').count() + 1);
    let times = fitting(orig.h, orig.w, recipe.times as usize, strip_count);
    let wrap_default = recipe.option("wrap").unwrap_or("xy").to_string();
    let rng = &mut Rng::from_key(&recipe.key);
    let a = &orig;
    let gain = recipe.number("gain", 1.0);
    let size_opt = recipe.number("size", 32.0);
    let new = match recipe.kind.as_str() {
        "smooth" => smooth_kind(a, times, &wrap_default, recipe.number("grain", 1.0), rng),
        "surface" => {
            let way = recipe.option("way").unwrap_or("detail");
            let least = recipe.number("least", 1.0);
            let dither = recipe.number("dither", 6.0);
            let own = recipe.number("own", 0.8);
            if recipe.source.contains('+') {
                let mut parts = Vec::new();
                for part in recipe.source.split('+') {
                    let (name, end) = part.split_once(':').ok_or_else(|| bad(format!("{}: bad band {part:?}", recipe.key)))?;
                    parts.push((name.to_string(), end.parse::<f32>().map_err(|_| bad(format!("{}: bad band end", recipe.key)))?));
                }
                bands(a, &parts, times, &wrap_default, rng, pack, gain, size_opt, least, dither, own, way)?
            } else {
                let mat = pack.material(&recipe.source).ok_or_else(|| bad(format!("{}: no material {}", recipe.key, recipe.source)))?;
                let arr = arr_from_image(&mat.picture);
                let density = mat.metre / (f64::from(size_opt) * times as f64);
                surface_kind(a, &arr, times, &wrap_default, gain, density, rng, way, least, dither, own)
            }
        }
        "cutout" => {
            let wrap = recipe.option("wrap").unwrap_or("none");
            let mat = pack.material(&recipe.source).ok_or_else(|| bad(format!("{}: no material {}", recipe.key, recipe.source)))?;
            let arr = arr_from_image(&mat.picture);
            let density = mat.metre / (f64::from(size_opt) * times as f64);
            cutout_kind(
                a,
                &arr,
                times,
                wrap,
                gain,
                density,
                rng,
                recipe.number("least", 1.0),
                recipe.number("dither", 6.0),
                recipe.number("own", 0.45),
                recipe.option("way").unwrap_or("detail"),
                recipe.number("rough", 1.3),
            )
        }
        "model" => {
            let wrap = recipe.option("wrap").unwrap_or("none");
            let mat = pack.material(&recipe.source).ok_or_else(|| bad(format!("{}: no material {}", recipe.key, recipe.source)))?;
            model_kind(
                a,
                &mat.picture,
                times,
                wrap,
                recipe.number("hold", 0.85),
                recipe.number("own", 0.0),
                recipe.option("colours").unwrap_or(""),
                recipe.number("reach", 1.0),
            )?
        }
        "draw" => {
            let svg = pack.drawing(&recipe.source).ok_or_else(|| bad(format!("{}: no drawing {}", recipe.key, recipe.source)))?;
            let over = match recipe.option("over") {
                Some(name) => {
                    let mat = pack.material(name).ok_or_else(|| bad(format!("{}: no material {name}", recipe.key)))?;
                    let density = mat.metre / (f64::from(size_opt) * times as f64);
                    Some((arr_from_image(&mat.picture), density))
                }
                None => None,
            };
            let own = recipe.number("own", if over.is_some() { 0.8 } else { 0.0 });
            draw_kind(
                a,
                svg,
                times,
                &wrap_default,
                over.as_ref().map(|(m, d)| (m, *d)),
                gain,
                rng,
                recipe.number("least", 1.0),
                own,
                recipe.number("wear", 0.0),
                recipe.number("full", 0.0),
            )?
        }
        other => return Err(bad(format!("{}: no kind {other}", recipe.key))),
    };
    Ok(image_from_arr(&new))
}
