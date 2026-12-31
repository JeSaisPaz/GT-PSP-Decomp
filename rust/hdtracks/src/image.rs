//! Float pictures (height x width x channels) and the operations the joiner shares:
//! numpy-like padding, FFT Gaussian blur, Pillow-like resize, block shrink and the 3x3 soften.

use std::f64::consts::PI;

#[derive(Clone)]
pub struct Arr {
    pub h: usize,
    pub w: usize,
    pub c: usize,
    pub d: Vec<f32>,
}

impl Arr {
    pub fn new(h: usize, w: usize, c: usize, fill: f32) -> Self {
        Self { h, w, c, d: vec![fill; h * w * c] }
    }

    pub fn zeros(h: usize, w: usize, c: usize) -> Self {
        Self::new(h, w, c, 0.0)
    }

    pub fn from_vec(h: usize, w: usize, c: usize, d: Vec<f32>) -> Self {
        assert_eq!(d.len(), h * w * c);
        Self { h, w, c, d }
    }

    #[inline]
    pub fn idx(&self, y: usize, x: usize, c: usize) -> usize {
        (y * self.w + x) * self.c + c
    }

    #[inline]
    pub fn at(&self, y: usize, x: usize, c: usize) -> f32 {
        self.d[self.idx(y, x, c)]
    }

    #[inline]
    pub fn set(&mut self, y: usize, x: usize, c: usize, v: f32) {
        let i = self.idx(y, x, c);
        self.d[i] = v;
    }

    pub fn channel(&self, c: usize) -> Arr {
        let mut out = Arr::new(self.h, self.w, 1, 0.0);
        for (i, p) in out.d.iter_mut().enumerate() {
            *p = self.d[i * self.c + c];
        }
        out
    }

    pub fn select_channels(&self, channels: &[usize]) -> Arr {
        let c = channels.len();
        let mut out = Arr::zeros(self.h, self.w, c);
        for y in 0..self.h {
            for x in 0..self.w {
                for (k, &ch) in channels.iter().enumerate() {
                    out.d[(y * self.w + x) * c + k] = self.d[(y * self.w + x) * self.c + ch];
                }
            }
        }
        out
    }

    pub fn concat(&self, other: &Arr) -> Arr {
        assert_eq!((self.h, self.w), (other.h, other.w));
        let c = self.c + other.c;
        let mut out = Arr::zeros(self.h, self.w, c);
        for y in 0..self.h {
            for x in 0..self.w {
                let o = (y * self.w + x) * c;
                let a = (y * self.w + x) * self.c;
                let b = (y * self.w + x) * other.c;
                out.d[o..o + self.c].copy_from_slice(&self.d[a..a + self.c]);
                out.d[o + self.c..o + c].copy_from_slice(&other.d[b..b + other.c]);
            }
        }
        out
    }

    pub fn clip(&mut self, lo: f32, hi: f32) {
        for v in &mut self.d {
            *v = v.clamp(lo, hi);
        }
    }

    pub fn add_assign(&mut self, other: &Arr) {
        assert_eq!(self.d.len(), other.d.len());
        for (a, b) in self.d.iter_mut().zip(&other.d) {
            *a += *b;
        }
    }

    pub fn scale(&mut self, k: f32) {
        for v in &mut self.d {
            *v *= k;
        }
    }

    pub fn mean(&self) -> f32 {
        if self.d.is_empty() { return 0.0; }
        (self.d.iter().map(|&v| v as f64).sum::<f64>() / self.d.len() as f64) as f32
    }

    pub fn std(&self) -> f32 {
        let n = self.d.len();
        if n == 0 { return 0.0; }
        let mean = self.d.iter().map(|&v| v as f64).sum::<f64>() / n as f64;
        let var = self.d.iter().map(|&v| {
            let d = v as f64 - mean;
            d * d
        }).sum::<f64>() / n as f64;
        var.sqrt() as f32
    }
}

/// A copied padding of `n` elements on both sides of every axis, with numpy's `edge` and `wrap`.
fn pad_index(j: isize, len: usize, n: usize, wrap: bool) -> usize {
    let j = j - n as isize;
    if wrap {
        j.rem_euclid(len as isize) as usize
    } else if j < 0 {
        0
    } else if j >= len as isize {
        len - 1
    } else {
        j as usize
    }
}

// ---- FFT blur ---------------------------------------------------------------------------------

struct Plan {
    n: usize,
    rev: Vec<u32>,
    cos: Vec<f32>,
    sin: Vec<f32>,
    filter: Vec<f32>,
}

impl Plan {
    fn new(n: usize, sigma: f64) -> Self {
        let bits = n.trailing_zeros();
        let rev: Vec<u32> = (0..n as u32)
            .map(|i| i.reverse_bits() >> (32 - bits))
            .collect();
        let half = n / 2;
        let (cos, sin) = (0..half.max(1))
            .map(|k| {
                let a = -2.0 * PI * k as f64 / n as f64;
                (a.cos() as f32, a.sin() as f32)
            })
            .unzip();
        let filter: Vec<f32> = (0..n)
            .map(|k| {
                let eff = if k <= n / 2 { k as f64 } else { (n - k) as f64 };
                let f = eff / n as f64;
                (-2.0 * (PI * sigma * f).powi(2)).exp() as f32
            })
            .collect();
        Self { n, rev, cos, sin, filter }
    }

    fn transform(&self, re: &mut [f32], im: &mut [f32], inverse: bool) {
        let n = self.n;
        for i in 0..n {
            let j = self.rev[i] as usize;
            if i < j {
                re.swap(i, j);
                im.swap(i, j);
            }
        }
        let mut len = 2;
        while len <= n {
            let half = len / 2;
            let step = n / len;
            for start in (0..n).step_by(len) {
                for k in 0..half {
                    let tw = k * step;
                    let (c, s) = (self.cos[tw], self.sin[tw]);
                    let s = if inverse { -s } else { s };
                    let i = start + k;
                    let j = i + half;
                    let xr = re[j] * c - im[j] * s;
                    let xi = re[j] * s + im[j] * c;
                    re[j] = re[i] - xr;
                    im[j] = im[i] - xi;
                    re[i] += xr;
                    im[i] += xi;
                }
            }
            len <<= 1;
        }
        if inverse {
            let inv = 1.0 / n as f32;
            for i in 0..n {
                re[i] *= inv;
                im[i] *= inv;
            }
        }
    }
}

fn blur_axis(a: &Arr, axis: usize, sigma: f64, wrap: bool) -> Arr {
    let (h, w, c) = (a.h, a.w, a.c);
    let len = if axis == 0 { h } else { w };
    let pad = (3.5 * sigma).ceil() as usize + 1;
    let mut p = len + 2 * pad;
    p = p.next_power_of_two();
    let plan = Plan::new(p, sigma);
    let other = if axis == 0 { w } else { h };
    let mut out = Arr::zeros(h, w, c);
    let mut re = vec![0.0f32; p];
    let mut im = vec![0.0f32; p];
    for line in 0..other {
        let mut ch = 0;
        while ch < c {
            let has_im = ch + 1 < c;
            for j in 0..p {
                let idx = pad_index(j as isize, len, pad, wrap);
                if axis == 0 {
                    re[j] = a.at(idx, line, ch);
                    im[j] = if has_im { a.at(idx, line, ch + 1) } else { 0.0 };
                } else {
                    re[j] = a.at(line, idx, ch);
                    im[j] = if has_im { a.at(line, idx, ch + 1) } else { 0.0 };
                }
            }
            plan.transform(&mut re, &mut im, false);
            for j in 0..p {
                let f = plan.filter[j];
                re[j] *= f;
                im[j] *= f;
            }
            plan.transform(&mut re, &mut im, true);
            for i in 0..len {
                let j = pad + i;
                if axis == 0 {
                    out.set(i, line, ch, re[j]);
                    if has_im {
                        out.set(i, line, ch + 1, im[j]);
                    }
                } else {
                    out.set(line, i, ch, re[j]);
                    if has_im {
                        out.set(line, i, ch + 1, im[j]);
                    }
                }
            }
            ch += 2;
        }
    }
    out
}

/// `join.blur`: Gaussian per axis by its transform, edge or wrap padding.
pub fn blur(a: &Arr, sigma: f64, wrap: &str) -> Arr {
    let y_wrap = wrap.contains('y');
    let x_wrap = wrap.contains('x');
    let after_y = blur_axis(a, 0, sigma, y_wrap);
    blur_axis(&after_y, 1, sigma, x_wrap)
}

// ---- resize ----------------------------------------------------------------------------------

#[derive(Clone, Copy)]
pub enum Filter {
    Bicubic,
    Lanczos,
}

fn filter_value(filter: Filter, x: f64) -> f64 {
    let x = x.abs();
    match filter {
        Filter::Bicubic => {
            const A: f64 = -0.5;
            if x < 1.0 {
                ((A + 2.0) * x - (A + 3.0)) * x * x + 1.0
            } else if x < 2.0 {
                ((A * x - 5.0 * A) * x + 8.0 * A) * x - 4.0 * A
            } else {
                0.0
            }
        }
        Filter::Lanczos => {
            if x == 0.0 {
                1.0
            } else if x >= 3.0 {
                0.0
            } else {
                let px = PI * x;
                (px.sin() / px) * ((px / 3.0).sin() / (px / 3.0))
            }
        }
    }
}

fn weights(in_len: usize, out_len: usize, filter: Filter) -> Vec<(usize, Vec<f32>)> {
    let support = match filter {
        Filter::Bicubic => 2.0,
        Filter::Lanczos => 3.0,
    };
    let scale = in_len as f64 / out_len as f64;
    let filterscale = scale.max(1.0);
    let support = support * filterscale;
    let mut out = Vec::with_capacity(out_len);
    for xx in 0..out_len {
        let center = (xx as f64 + 0.5) * scale;
        let xmin = (center - support + 0.5).floor().max(0.0) as usize;
        let xmax = (center + support + 0.5).floor().min(in_len as f64) as usize;
        let mut ws = Vec::with_capacity(xmax.saturating_sub(xmin));
        let mut sum = 0.0;
        for x in xmin..xmax {
            let w = filter_value(filter, (x as f64 + 0.5 - center) / filterscale);
            ws.push(w);
            sum += w;
        }
        if sum != 0.0 {
            for w in &mut ws {
                *w /= sum;
            }
        }
        out.push((xmin, ws.into_iter().map(|w| w as f32).collect()));
    }
    out
}

fn resize_axis(a: &Arr, axis: usize, out_len: usize, filter: Filter) -> Arr {
    let (h, w, c) = (a.h, a.w, a.c);
    let in_len = if axis == 0 { h } else { w };
    let ws = weights(in_len, out_len, filter);
    let (oh, ow) = if axis == 0 { (out_len, w) } else { (h, out_len) };
    let mut out = Arr::zeros(oh, ow, c);
    match axis {
        0 => {
            for ox in 0..w {
                for oy in 0..out_len {
                    let (start, ref ws) = ws[oy];
                    for ch in 0..c {
                        let mut sum = 0.0f64;
                        for (k, &wt) in ws.iter().enumerate() {
                            sum += f64::from(wt) * f64::from(a.at(start + k, ox, ch));
                        }
                        out.set(oy, ox, ch, sum as f32);
                    }
                }
            }
        }
        _ => {
            for oy in 0..h {
                for ox in 0..out_len {
                    let (start, ref ws) = ws[ox];
                    for ch in 0..c {
                        let mut sum = 0.0f64;
                        for (k, &wt) in ws.iter().enumerate() {
                            sum += f64::from(wt) * f64::from(a.at(oy, start + k, ch));
                        }
                        out.set(oy, ox, ch, sum as f32);
                    }
                }
            }
        }
    }
    out
}

pub fn resize(a: &Arr, out_h: usize, out_w: usize, filter: Filter) -> Arr {
    if (a.h, a.w) == (out_h, out_w) {
        return Arr::from_vec(a.h, a.w, a.c, a.d.clone());
    }
    let one = if a.h != out_h { resize_axis(a, 0, out_h, filter) } else { Arr::from_vec(a.h, a.w, a.c, a.d.clone()) };
    if one.w != out_w { resize_axis(&one, 1, out_w, filter) } else { one }
}

// ---- padding, shrink, soften -----------------------------------------------------------------

/// np.pad with 1 pixel on every side (`edge` or `wrap`), for the 3x3 operations.
fn padded1(a: &Arr, wrap_y: bool, wrap_x: bool) -> Arr {
    let mut out = Arr::zeros(a.h + 2, a.w + 2, a.c);
    for y in 0..out.h {
        let sy = pad_index(y as isize, a.h, 1, wrap_y);
        for x in 0..out.w {
            let sx = pad_index(x as isize, a.w, 1, wrap_x);
            for ch in 0..a.c {
                out.set(y, x, ch, a.at(sy, sx, ch));
            }
        }
    }
    out
}

pub fn padded(a: &Arr, n: usize, wrap: &str) -> Arr {
    let (wy, wx) = (wrap.contains('y'), wrap.contains('x'));
    let mut out = Arr::zeros(a.h + 2 * n, a.w + 2 * n, a.c);
    for y in 0..out.h {
        let sy = pad_index(y as isize, a.h, n, wy);
        for x in 0..out.w {
            let sx = pad_index(x as isize, a.w, n, wx);
            for ch in 0..a.c {
                out.set(y, x, ch, a.at(sy, sx, ch));
            }
        }
    }
    out
}

/// `measure.shrink`: whole blocks averaged, colour counted by its alpha; four channels.
pub fn shrink(a: &Arr, h: usize, w: usize) -> Arr {
    let by = a.h / h;
    let bx = a.w / w;
    let mut out = Arr::zeros(h, w, 4);
    for y in 0..h {
        for x in 0..w {
            let (mut r, mut g, mut b, mut al) = (0.0f32, 0.0f32, 0.0f32, 0.0f32);
            for dy in 0..by {
                for dx in 0..bx {
                    let p = a.at(y * by + dy, x * bx + dx, 3);
                    let alpha = p.max(1e-3);
                    r += a.at(y * by + dy, x * bx + dx, 0) * alpha;
                    g += a.at(y * by + dy, x * bx + dx, 1) * alpha;
                    b += a.at(y * by + dy, x * bx + dx, 2) * alpha;
                    al += alpha;
                }
            }
            let n = (by * bx) as f32;
            let al = al / n;
            let o = y * w + x;
            // The colour stays even where the cover is nearly absent; only the alpha goes to zero.
            out.d[o * 4] = (r / n) / al;
            out.d[o * 4 + 1] = (g / n) / al;
            out.d[o * 4 + 2] = (b / n) / al;
            out.d[o * 4 + 3] = if al < 2e-3 { 0.0 } else { al };
        }
    }
    out
}

/// `measure.soften`: a 3x3 mean with edge padding.
pub fn soften(a: &Arr) -> Arr {
    let p = padded1(a, false, false);
    let mut out = Arr::zeros(a.h, a.w, a.c);
    for y in 0..a.h {
        for x in 0..a.w {
            for ch in 0..a.c {
                let mut sum = 0.0f32;
                for dy in 0..3 {
                    for dx in 0..3 {
                        sum += p.at(y + dy, x + dx, ch);
                    }
                }
                out.set(y, x, ch, sum / 9.0);
            }
        }
    }
    out
}

pub fn enlarge(a: &Arr, times: usize, wrap: &str) -> Arr {
    let n = 4usize;
    let p = padded(a, n, wrap);
    let big = resize(&p, p.h * times, p.w * times, Filter::Bicubic);
    let mut out = Arr::zeros(a.h * times, a.w * times, a.c);
    for y in 0..out.h {
        for x in 0..out.w {
            for ch in 0..a.c {
                out.set(y, x, ch, big.at(y + n * times, x + n * times, ch));
            }
        }
    }
    out
}

/// `without_dither`: each pixel with its neighbours of nearly the same colour, three times.
pub fn without_dither(a: &Arr, wrap: &str, step: f32) -> Arr {
    let mut cur = Arr::from_vec(a.h, a.w, a.c, a.d.clone());
    let (wy, wx) = (wrap.contains('y'), wrap.contains('x'));
    let inv = 1.0 / (6.0 * step * step);
    for _ in 0..3 {
        let p = padded1(&cur, wy, wx);
        let mut next = Arr::zeros(cur.h, cur.w, cur.c);
        for y in 0..cur.h {
            for x in 0..cur.w {
                let mut total = [0.0f32; 4];
                let mut weight = 0.0f32;
                for dy in 0..3 {
                    for dx in 0..3 {
                        let dist = ((dy as i32 - 1).abs() + (dx as i32 - 1).abs()) as usize;
                        let m = match dist {
                            0 | 1 => 1.0f32,
                            _ => 0.5f32,
                        };
                        let mut diff = 0.0f32;
                        for ch in 0..cur.c {
                            let d = p.at(y + dy, x + dx, ch) - cur.at(y, x, ch);
                            diff += d * d;
                        }
                        let w = (-diff * inv).exp() * m;
                        for ch in 0..cur.c {
                            total[ch] += p.at(y + dy, x + dx, ch) * w;
                        }
                        weight += w;
                    }
                }
                for ch in 0..cur.c {
                    next.set(y, x, ch, total[ch] / weight);
                }
            }
        }
        cur = next;
    }
    cur
}

/// The colours of what covers, carried on into what is clear. `a` is RGBA; returns RGB.
pub fn filled(a: &Arr, wrap: &str) -> Arr {
    let max_alpha = a.d.iter().skip(3).step_by(4).copied().fold(0.0f32, f32::max).max(1.0);
    let mut out = a.select_channels(&[0, 1, 2]);
    let mut cover = Arr::zeros(a.h, a.w, 1);
    for y in 0..a.h {
        for x in 0..a.w {
            cover.set(y, x, 0, a.at(y, x, 3) / max_alpha);
        }
    }
    let mut colour = Arr::zeros(a.h, a.w, 3);
    for i in 0..a.h * a.w {
        let cov = cover.d[i];
        for ch in 0..3 {
            colour.d[i * 3 + ch] = out.d[i * 3 + ch] * cov;
        }
    }
    let mut have = vec![false; a.h * a.w];
    for i in 0..have.len() {
        have[i] = cover.d[i] > 0.5;
    }
    for sigma in [1.0, 2.0, 4.0, 8.0, 16.0] {
        let c = blur(&colour, sigma, wrap);
        let w = blur(&cover, sigma, wrap);
        for y in 0..a.h {
            for x in 0..a.w {
                let i = y * a.w + x;
                let ww = w.d[i];
                if !have[i] && ww > 0.05 {
                    let denom = ww.max(1e-4);
                    for ch in 0..3 {
                        out.d[i * 3 + ch] = c.d[i * 3 + ch] / denom;
                    }
                    have[i] = true;
                }
            }
        }
    }
    out
}

#[inline]
pub fn luminance_px(a: &Arr, y: usize, x: usize) -> f32 {
    a.at(y, x, 0) * 0.3 + a.at(y, x, 1) * 0.6 + a.at(y, x, 2) * 0.1
}

pub fn luminance(a: &Arr) -> Arr {
    let mut out = Arr::zeros(a.h, a.w, 1);
    for y in 0..a.h {
        for x in 0..a.w {
            out.set(y, x, 0, luminance_px(a, y, x));
        }
    }
    out
}

/// `join.laid`: h x w of the material, `density` of its pixels for one of ours.
pub fn laid(material: &Arr, density: f64, h: usize, w: usize, rng: &mut crate::nprng::Rng, wrap: &str) -> Arr {
    let side = ((material.h as f64 / density).round() as i64).max(8) as usize;
    let mut m = if side != material.h {
        let filter = if density > 1.0 { Filter::Lanczos } else { Filter::Bicubic };
        resize(material, side, side, filter)
    } else {
        Arr::from_vec(material.h, material.w, material.c, material.d.clone())
    };
    let c = m.c;
    let picks = rng.integers(side as u64, 2);
    let (y0, x0) = (picks[0] as usize, picks[1] as usize);
    let fy = if wrap.contains('y') { h / 4 } else { 0 };
    let fx = if wrap.contains('x') { w / 4 } else { 0 };
    let mut tiled = Arr::zeros(h + fy, w + fx, c);
    for y in 0..tiled.h {
        let sy = (y0 + y) % side;
        for x in 0..tiled.w {
            let sx = (x0 + x) % side;
            for ch in 0..c {
                tiled.set(y, x, ch, m.at(sy, sx, ch));
            }
        }
    }
    let mut middle = vec![0.0f32; c];
    for ch in 0..c {
        let mut sum = 0.0f64;
        for y in 0..tiled.h {
            for x in 0..tiled.w {
                sum += f64::from(tiled.at(y, x, ch));
            }
        }
        middle[ch] = (sum / (tiled.h * tiled.w) as f64) as f32;
    }
    m = tiled;
    if fy > 0 {
        let f = fy;
        let n = h;
        let mut head = Arr::zeros(f, m.w, c);
        for y in 0..f {
            let t = y as f32 / f as f32;
            for x in 0..m.w {
                for ch in 0..c {
                    let v = t * (m.at(y, x, ch) - middle[ch]) + (1.0 - t) * (m.at(n + y, x, ch) - middle[ch]);
                    head.set(y, x, ch, middle[ch] + v / (t * t + (1.0 - t) * (1.0 - t)).sqrt());
                }
            }
        }
        let mut next = Arr::zeros(h, m.w, c);
        for y in 0..f {
            for x in 0..m.w {
                for ch in 0..c {
                    next.set(y, x, ch, head.at(y, x, ch));
                }
            }
        }
        for y in f..h {
            for x in 0..m.w {
                for ch in 0..c {
                    next.set(y, x, ch, m.at(y, x, ch));
                }
            }
        }
        m = next;
    }
    if fx > 0 {
        let f = fx;
        let n = w;
        let mut head = Arr::zeros(m.h, f, c);
        for x in 0..f {
            let t = x as f32 / f as f32;
            for y in 0..m.h {
                for ch in 0..c {
                    let v = t * (m.at(y, x, ch) - middle[ch]) + (1.0 - t) * (m.at(y, n + x, ch) - middle[ch]);
                    head.set(y, x, ch, middle[ch] + v / (t * t + (1.0 - t) * (1.0 - t)).sqrt());
                }
            }
        }
        let mut next = Arr::zeros(m.h, w, c);
        for y in 0..m.h {
            for x in 0..fx {
                for ch in 0..c {
                    next.set(y, x, ch, head.at(y, x, ch));
                }
            }
            for x in fx..w {
                for ch in 0..c {
                    next.set(y, x, ch, m.at(y, x, ch));
                }
            }
        }
        m = next;
    }
    m
}
