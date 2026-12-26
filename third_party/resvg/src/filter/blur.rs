// Copyright 2020 the Resvg Authors
// SPDX-License-Identifier: Apache-2.0 OR MIT

// The box and the IIR blur of resvg 0.45.1 (box_blur.rs, based on https://github.com/fschutt/fastblur, and
// iir_blur.rs, based on http://www.getreuer.info/home/gaussianiir, Simplified BSD License), rearranged for speed:
// only the part of the picture that has something in it is blurred, columns are taken many at a time instead of one
// by one across the whole picture, and the IIR filter does the four channels together. The arithmetic is theirs. A
// wide blur leaves no detail, so it works on a smaller copy; the result differs by a few of 255 at most.

use super::ImageRefMut;
use rgb::RGBA8;

const BOX_STEPS: usize = 5;
const IIR_STEPS: usize = 4;

/// Blurs an image with **premultiplied alpha**. A sigma of zero or less leaves that axis as it is.
pub fn apply(sigma_x: f64, sigma_y: f64, use_box_blur: bool, src: ImageRefMut) {
    let (width, height) = (src.width as usize, src.height as usize);
    let empty = RGBA8::default();
    let rows: Vec<bool> = src.data.chunks_exact(width).map(|r| r.iter().any(|p| *p != empty)).collect();
    let (Some(top), Some(bottom)) = (rows.iter().position(|r| *r), rows.iter().rposition(|r| *r)) else {
        return;
    };
    let (mut left, mut right) = (width, 0);
    for row in src.data.chunks_exact(width).skip(top).take(bottom - top + 1) {
        if let Some(first) = row[..left.min(width)].iter().position(|p| *p != empty) {
            left = first;
        }
        if let Some(last) = row.iter().rposition(|p| *p != empty) {
            right = right.max(last);
        }
    }
    // Five boxes reach not quite four sigma, and a Gaussian has nothing a byte could hold beyond that.
    let reach = |sigma: f64| if sigma > 0.0 { (sigma * 4.0).ceil() as usize + 4 } else { 0 };
    let (x0, x1) = (left.saturating_sub(reach(sigma_x)), (right + 1 + reach(sigma_x)).min(width));
    let (y0, y1) = (top.saturating_sub(reach(sigma_y)), (bottom + 1 + reach(sigma_y)).min(height));
    let (w, h) = (x1 - x0, y1 - y0);
    let mut part = Vec::with_capacity(w * h);
    for y in y0..y1 {
        part.extend_from_slice(&src.data[y * width + x0..y * width + x1]);
    }
    let shrink = ((sigma_x.min(sigma_y) / 2.0) as usize).min(8);
    if use_box_blur && shrink > 1 {
        blur_smaller(sigma_x, sigma_y, shrink, w, &mut part);
    } else if use_box_blur {
        box_blur(sigma_x, sigma_y, w, &mut part);
    } else {
        iir_blur(sigma_x, sigma_y, w, &mut part);
    }
    for (y, row) in (y0..y1).zip(part.chunks_exact(w)) {
        src.data[y * width + x0..y * width + x1].copy_from_slice(row);
    }
}

/// Blurs a copy shrunk `k` times and enlarges it again.
fn blur_smaller(sigma_x: f64, sigma_y: f64, k: usize, width: usize, data: &mut [RGBA8]) {
    let height = data.len() / width;
    let (w, h) = (width.div_ceil(k) + 1, height.div_ceil(k) + 1); // one more, clear, to enlarge from
    let mut sums = vec![[0u32; 4]; w * h];
    for (y, row) in data.chunks_exact(width).enumerate() {
        for (sum, block) in sums[y / k * w..].iter_mut().zip(row.chunks(k)) {
            for p in block {
                let p: [u8; 4] = (*p).into();
                for c in 0..4 {
                    sum[c] += p[c] as u32;
                }
            }
        }
    }
    let area = (k * k) as u32;
    let mut small: Vec<[f32; 4]> = sums.iter().map(|s| s.map(|v| v as f32 / area as f32)).collect();
    // Shrinking and enlarging blur by themselves: less is left to do.
    let own = ((k * k - 1) as f64) / 4.0;
    let left = |sigma: f64| (sigma * sigma - own).sqrt() / k as f64;
    small = gaussian(left(sigma_y), w, h, w, &small);
    small = gaussian(left(sigma_x), 1, w, w, &small);

    // Between the middles of the small pixels, in steps of 1 / 2k.
    let place = |at: usize| {
        let at = (2 * at + 1 + k) as isize - 2 * k as isize;
        (at.div_euclid(2 * k as isize), at.rem_euclid(2 * k as isize) as f32 / (2 * k) as f32)
    };
    let columns: Vec<_> = (0..width).map(place).collect();
    let mut line = vec![[0f32; 4]; w + 1]; // the clear pixel left of the picture first
    for (y, row) in data.chunks_exact_mut(width).enumerate() {
        let (above, part) = place(y);
        for x in 0..w {
            let a = if above < 0 { [0.0; 4] } else { small[above as usize * w + x] };
            let b = small[(above + 1) as usize * w + x];
            for c in 0..4 {
                line[x + 1][c] = a[c] * (1.0 - part) + b[c] * part;
            }
        }
        for (p, (before, part)) in row.iter_mut().zip(&columns) {
            let (a, b) = (line[(before + 1) as usize], line[(before + 2) as usize]);
            let mut mixed = [0u8; 4];
            for c in 0..4 {
                mixed[c] = (a[c] + (b[c] - a[c]) * part + 0.5) as u8;
            }
            *p = mixed.into();
        }
    }
}

/// One axis of a small picture `width` wide: `n` pixels long, `step` apart.
fn gaussian(sigma: f64, step: usize, n: usize, width: usize, from: &[[f32; 4]]) -> Vec<[f32; 4]> {
    let reach = (3.5 * sigma).ceil() as usize;
    let weight = |d: usize| (-((d * d) as f64) / (2.0 * sigma * sigma)).exp();
    let all = 2.0 * (0..=reach).map(weight).sum::<f64>() - 1.0;
    let weights: Vec<f32> = (0..=reach).map(|d| (weight(d) / all) as f32).collect();
    let mut to = vec![[0f32; 4]; from.len()];
    for (i, to) in to.iter_mut().enumerate() {
        let at = if step == 1 { i % width } else { i / width };
        for (d, weight) in weights.iter().enumerate() {
            if d <= at {
                add(to, from[i - d * step], *weight);
            }
            if d > 0 && at + d < n {
                add(to, from[i + d * step], *weight);
            }
        }
    }
    to
}

fn add(to: &mut [f32; 4], from: [f32; 4], weight: f32) {
    for c in 0..4 {
        to[c] += from[c] * weight;
    }
}

fn box_blur(sigma_x: f64, sigma_y: f64, width: usize, front: &mut Vec<RGBA8>) {
    let boxes_horz = create_box_gauss(sigma_x as f32);
    let boxes_vert = create_box_gauss(sigma_y as f32);
    let mut back = front.clone();
    for (horz, vert) in boxes_horz.iter().zip(boxes_vert.iter()) {
        box_blur_vert(((vert - 1) / 2) as usize, width, front, &mut back);
        box_blur_horz(((horz - 1) / 2) as usize, width, &back, front);
    }
}

fn create_box_gauss(sigma: f32) -> [i32; BOX_STEPS] {
    if sigma > 0.0 {
        let n_float = BOX_STEPS as f32;

        // Ideal averaging filter width
        let w_ideal = (12.0 * sigma * sigma / n_float).sqrt() + 1.0;
        let mut wl = w_ideal.floor() as i32;
        if wl % 2 == 0 {
            wl -= 1;
        }

        let wu = wl + 2;

        let wl_float = wl as f32;
        let m_ideal = (12.0 * sigma * sigma
            - n_float * wl_float * wl_float
            - 4.0 * n_float * wl_float
            - 3.0 * n_float)
            / (-4.0 * wl_float - 4.0);
        let m = m_ideal.round() as usize;

        let mut sizes = [0; BOX_STEPS];
        for i in 0..BOX_STEPS {
            if i < m {
                sizes[i] = wl;
            } else {
                sizes[i] = wu;
            }
        }

        sizes
    } else {
        [1; BOX_STEPS]
    }
}

/// Every pixel becomes the mean of the `radius` pixels above and below it; there is nothing beyond the edges.
fn box_blur_vert(radius: usize, width: usize, from: &[RGBA8], to: &mut [RGBA8]) {
    let height = from.len() / width;
    let mean = 1.0 / (radius + radius + 1) as f32;
    let row = |y: usize| rgb::bytemuck::cast_slice::<RGBA8, u8>(&from[y * width..(y + 1) * width]);
    let mut sums = vec![0i32; width * 4];
    for y in 0..radius.min(height) {
        for (sum, p) in sums.iter_mut().zip(row(y)) {
            *sum += *p as i32;
        }
    }
    for (y, out) in to.chunks_exact_mut(width).enumerate() {
        if y + radius < height {
            for (sum, p) in sums.iter_mut().zip(row(y + radius)) {
                *sum += *p as i32;
            }
        }
        if y > radius {
            for (sum, p) in sums.iter_mut().zip(row(y - radius - 1)) {
                *sum -= *p as i32;
            }
        }
        for (p, sum) in rgb::bytemuck::cast_slice_mut::<RGBA8, u8>(out).iter_mut().zip(&sums) {
            *p = round(*sum as f32 * mean) as i32 as u8;
        }
    }
}

fn box_blur_horz(radius: usize, width: usize, from: &[RGBA8], to: &mut [RGBA8]) {
    let mean = 1.0 / (radius + radius + 1) as f32;
    let empty = RGBA8::default();
    for (from, to) in from.chunks_exact(width).zip(to.chunks_exact_mut(width)) {
        let mut sums = [0i32; 4];
        let mut change = |enters: RGBA8, leaves: RGBA8| {
            let (e, l): ([u8; 4], [u8; 4]) = (enters.into(), leaves.into());
            for c in 0..4 {
                sums[c] += e[c] as i32 - l[c] as i32;
            }
            sums.map(|sum| round(sum as f32 * mean) as i32 as u8)
        };
        for x in 0..radius.min(width) {
            change(from[x], empty);
        }
        for x in 0..width {
            let enters = if x + radius < width { from[x + radius] } else { empty };
            let leaves = if x > radius { from[x - radius - 1] } else { empty };
            to[x] = change(enters, leaves).into();
        }
    }
}

/// Fast rounding for x <= 2^23.
///
/// Source: https://stackoverflow.com/a/42386149/585725
#[inline]
fn round(mut x: f32) -> f32 {
    x += 12582912.0;
    x -= 12582912.0;
    x
}

fn iir_blur(sigma_x: f64, sigma_y: f64, width: usize, data: &mut [RGBA8]) {
    let mut buf: Vec<[f64; 4]> =
        data.iter().map(|p| <[u8; 4]>::from(*p).map(|v| v as f64 / 255.0)).collect();
    let add = |to: &mut [f64; 4], from: [f64; 4], dnu: f64| {
        for c in 0..4 {
            to[c] += dnu * from[c];
        }
    };

    let (lambda_x, dnu_x) = if sigma_x > 0.0 { gen_coefficients(sigma_x) } else { (1.0, 1.0) };
    if sigma_x > 0.0 {
        for row in buf.chunks_exact_mut(width) {
            for _ in 0..IIR_STEPS {
                for x in 1..width {
                    let before = row[x - 1];
                    add(&mut row[x], before, dnu_x);
                }
                for x in (1..width).rev() {
                    let after = row[x];
                    add(&mut row[x - 1], after, dnu_x);
                }
            }
        }
    }

    let (lambda_y, dnu_y) = if sigma_y > 0.0 { gen_coefficients(sigma_y) } else { (1.0, 1.0) };
    if sigma_y > 0.0 {
        const COLUMNS: usize = 16;
        let height = buf.len() / width;
        for x in (0..width).step_by(COLUMNS) {
            let n = COLUMNS.min(width - x);
            for _ in 0..IIR_STEPS {
                for y in 1..height {
                    let (above, row) = buf.split_at_mut(y * width);
                    for (to, from) in row[x..x + n].iter_mut().zip(&above[(y - 1) * width + x..]) {
                        add(to, *from, dnu_y);
                    }
                }
                for y in (1..height).rev() {
                    let (above, row) = buf.split_at_mut(y * width);
                    for (to, from) in above[(y - 1) * width + x..][..n].iter_mut().zip(&row[x..]) {
                        add(to, *from, dnu_y);
                    }
                }
            }
        }
    }

    let post_scale =
        ((dnu_x * dnu_y).sqrt() / (lambda_x * lambda_y).sqrt()).powi(2 * IIR_STEPS as i32);
    for (p, v) in data.iter_mut().zip(&buf) {
        *p = v.map(|v| (v * post_scale * 255.0) as u8).into();
    }
}

fn gen_coefficients(sigma: f64) -> (f64, f64) {
    let lambda = (sigma * sigma) / (2.0 * IIR_STEPS as f64);
    let dnu = (1.0 + 2.0 * lambda - (1.0 + 4.0 * lambda).sqrt()) / (2.0 * lambda);
    (lambda, dnu)
}
