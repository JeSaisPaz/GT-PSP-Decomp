//! GLB (binary glTF 2.0) read and write.
//!
//! Trust boundary: files come from strangers. Every size, count and offset is checked before
//! use; a malformed file returns an error, never panics, hangs or allocates without a limit.
//! Data this crate does not interpret (pictures, textures, extensions, extras, material
//! fields, node fields) is kept and written back.

use serde_json::{Map, Value};

use crate::model::{E_GLB_BUFFER, E_GLB_HEADER, E_GLB_JSON, Error, GlbKeep, Material, Model, Part, Triangle};

const MAGIC: &[u8; 4] = b"glTF";
const CHUNK_JSON: u32 = 0x4E4F534A;
const CHUNK_BIN: u32 = 0x004E4942;

const COMP_F32: u32 = 5126;
const COMP_U8: u32 = 5121;
const COMP_U16: u32 = 5123;
const COMP_U32: u32 = 5125;

fn read_u32(bytes: &[u8], at: usize) -> Option<u32> {
    let s = bytes.get(at..at.checked_add(4)?)?;
    Some(u32::from_le_bytes([s[0], s[1], s[2], s[3]]))
}

fn get_arr<'a>(v: &'a Value, key: &str) -> &'a [Value] {
    v.get(key).and_then(Value::as_array).map(Vec::as_slice).unwrap_or(&[])
}

fn get_u64(v: &Value, key: &str) -> Option<u64> {
    v.get(key)?.as_u64()
}

fn f64_finite(v: Option<&Value>, default: f32) -> f32 {
    match v.and_then(Value::as_f64) {
        Some(x) if x.is_finite() => {
            let f = x as f32;
            if f.is_finite() { f } else { default }
        }
        _ => default,
    }
}

#[derive(Debug, Clone, Copy)]
struct View {
    offset: usize,
    len: usize,
    stride: usize,
}

#[derive(Debug, Clone, Copy)]
struct Sparse {
    count: usize,
    idx_start: usize,
    idx_comp: u32,
    val_start: usize,
    val_comp: u32,
}

#[derive(Debug, Clone, Copy)]
struct Accessor {
    view: Option<usize>,
    offset: usize,
    component_type: u32,
    count: usize,
    components: usize,
    normalized: bool,
    sparse: Option<Sparse>,
}

fn component_size(ct: u32) -> Option<usize> {
    match ct {
        5120 | COMP_U8 => Some(1),
        5122 | COMP_U16 => Some(2),
        COMP_U32 | COMP_F32 => Some(4),
        _ => None,
    }
}

fn type_components(ty: &str) -> Option<usize> {
    match ty {
        "SCALAR" => Some(1),
        "VEC2" => Some(2),
        "VEC3" => Some(3),
        "VEC4" => Some(4),
        "MAT2" => Some(4),
        "MAT3" => Some(9),
        "MAT4" => Some(16),
        _ => None,
    }
}

/// Layout of one accessor inside the BIN chunk, fully bounds-checked.
fn accessor_layout(acc: &Accessor, views: &[View], bin_len: usize) -> Option<(usize, usize, usize)> {
    let view_idx = acc.view?;
    let view = *views.get(view_idx)?;
    let comp = component_size(acc.component_type)?;
    let elem = comp.checked_mul(acc.components)?;
    if view.offset.checked_add(view.len)? > bin_len {
        return None;
    }
    let stride = if view.stride > 0 { view.stride } else { elem };
    if stride < elem {
        return None;
    }
    if acc.count == 0 {
        return Some((view.offset, stride, elem));
    }
    let last = acc.count.checked_sub(1)?;
    let span = last.checked_mul(stride)?.checked_add(elem)?;
    let end = acc.offset.checked_add(span)?;
    if end > view.len {
        return None;
    }
    let start = view.offset.checked_add(acc.offset)?;
    Some((start, stride, elem))
}

/// Tight layout of one sparse or plain buffer slice.
fn tight_layout(view_idx: usize, offset: usize, count: usize, elem: usize, views: &[View], bin_len: usize) -> Option<(usize, usize)> {
    let view = *views.get(view_idx)?;
    if view.offset.checked_add(view.len)? > bin_len {
        return None;
    }
    let end = if count == 0 {
        offset.checked_add(0)?
    } else {
        offset.checked_add(count.checked_sub(1)?.checked_mul(elem)?.checked_add(elem)?)?
    };
    if end > view.len {
        return None;
    }
    Some((view.offset.checked_add(offset)?, elem))
}

fn read_scaled(comp_type: u32, raw: &[u8], normalized: bool) -> Option<f64> {
    match comp_type {
        COMP_F32 => Some(f32::from_le_bytes([raw[0], raw[1], raw[2], raw[3]]) as f64),
        COMP_U8 => {
            let v = raw[0] as f64;
            Some(if normalized { v / 255.0 } else { v })
        }
        COMP_U16 => {
            let v = u16::from_le_bytes([raw[0], raw[1]]) as f64;
            Some(if normalized { v / 65535.0 } else { v })
        }
        COMP_U32 => Some(u32::from_le_bytes([raw[0], raw[1], raw[2], raw[3]]) as f64),
        5120 => {
            let v = raw[0] as i8 as f64;
            Some(if normalized { (v / 127.0).max(-1.0) } else { v })
        }
        5122 => {
            let v = i16::from_le_bytes([raw[0], raw[1]]) as f64;
            Some(if normalized { (v / 32767.0).max(-1.0) } else { v })
        }
        _ => None,
    }
}


fn apply_sparse_f32(
    out: &mut [Vec<f32>],
    sparse: &Sparse,
    bin: &[u8],
) -> Option<()> {
    let idx_size = component_size(sparse.idx_comp)?;
    let val_comp_sz = component_size(sparse.val_comp)?;
    let want = out.first().map(|v| v.len()).unwrap_or(0);
    let val_elem = val_comp_sz.checked_mul(want)?;
    if sparse.count == 0 || out.is_empty() {
        return Some(());
    }
    if want == 0 {
        return None;
    }
    for i in 0..sparse.count {
        let ip = sparse.idx_start.checked_add(i.checked_mul(idx_size)?)?;
        let idx_raw = bin.get(ip..ip.checked_add(idx_size)?)?;
        let idx = match sparse.idx_comp {
            COMP_U8 => idx_raw[0] as usize,
            COMP_U16 => u16::from_le_bytes([idx_raw[0], idx_raw[1]]) as usize,
            COMP_U32 => u32::from_le_bytes([idx_raw[0], idx_raw[1], idx_raw[2], idx_raw[3]]) as usize,
            _ => return None,
        };
        if idx >= out.len() {
            continue;
        }
        let vp = sparse.val_start.checked_add(i.checked_mul(val_elem)?)?;
        let mut vals = Vec::with_capacity(want);
        for c in 0..want {
            let p = vp.checked_add(c.checked_mul(val_comp_sz)?)?;
            let s = bin.get(p..p.checked_add(val_comp_sz)?)?;
            vals.push(read_scaled(sparse.val_comp, s, false)? as f32);
        }
        out[idx] = vals;
    }
    Some(())
}

fn read_vec_f32(acc: &Accessor, views: &[View], bin: &[u8], want: usize) -> Option<Vec<Vec<f32>>> {
    if acc.component_type != COMP_F32 || acc.components != want {
        return None;
    }
    let count = if acc.view.is_some() { acc.count } else { acc.count.min(8_000_000) };
    let mut out = vec![vec![0.0f32; want]; count];
    if acc.view.is_some() {
        let (start, stride, _) = accessor_layout(acc, views, bin.len())?;
        for (i, slot) in out.iter_mut().enumerate() {
            let base = start.checked_add(i.checked_mul(stride)?)?;
            for (c, x) in slot.iter_mut().enumerate() {
                let p = base.checked_add(c.checked_mul(4)?)?;
                let s = bin.get(p..p.checked_add(4)?)?;
                *x = f32::from_le_bytes([s[0], s[1], s[2], s[3]]);
            }
        }
    } else if acc.sparse.is_none() {
        return None;
    }
    if let Some(sp) = &acc.sparse {
        apply_sparse_f32(&mut out, sp, bin)?;
    }
    Some(out)
}

fn read_vec2_uv(acc: &Accessor, views: &[View], bin: &[u8]) -> Option<Vec<[f32; 2]>> {
    if acc.components != 2 {
        return None;
    }
    let comp = component_size(acc.component_type)?;
    let count = if acc.view.is_some() { acc.count } else { acc.count.min(8_000_000) };
    if acc.view.is_none() && acc.sparse.is_none() {
        return None;
    }
    let mut out = vec![[0.0f32; 2]; count];
    if let Some(view_idx) = acc.view {
        let _ = view_idx;
        let (start, stride, _) = accessor_layout(acc, views, bin.len())?;
        for (i, slot) in out.iter_mut().enumerate() {
            let base = start.checked_add(i.checked_mul(stride)?)?;
            for c in 0usize..2 {
                let p = base.checked_add(c.checked_mul(comp)?)?;
                let s = bin.get(p..p.checked_add(comp)?)?;
                slot[c] = read_scaled(acc.component_type, s, acc.normalized)? as f32;
            }
        }
    }
    if let Some(sp) = &acc.sparse {
        let idx_size = component_size(sp.idx_comp)?;
        let val_elem = component_size(sp.val_comp)?.checked_mul(2)?;
        for i in 0..sp.count {
            let ip = sp.idx_start.checked_add(i.checked_mul(idx_size)?)?;
            let raw = bin.get(ip..ip.checked_add(idx_size)?)?;
            let idx = match sp.idx_comp {
                COMP_U8 => raw[0] as usize,
                COMP_U16 => u16::from_le_bytes([raw[0], raw[1]]) as usize,
                COMP_U32 => u32::from_le_bytes([raw[0], raw[1], raw[2], raw[3]]) as usize,
                _ => return None,
            };
            if idx >= out.len() {
                continue;
            }
            let vp = sp.val_start.checked_add(i.checked_mul(val_elem)?)?;
            let cs = component_size(sp.val_comp)?;
            for c in 0usize..2 {
                let p = vp.checked_add(c.checked_mul(cs)?)?;
                let s = bin.get(p..p.checked_add(cs)?)?;
                out[idx][c] = read_scaled(sp.val_comp, s, acc.normalized)? as f32;
            }
        }
    }
    Some(out)
}

fn read_indices(acc: &Accessor, views: &[View], bin: &[u8]) -> Option<Vec<u32>> {
    if acc.components != 1 || !matches!(acc.component_type, COMP_U8 | COMP_U16 | COMP_U32) {
        return None;
    }
    let comp = component_size(acc.component_type)?;
    let count = if acc.view.is_some() { acc.count } else { acc.count.min(8_000_000) };
    if acc.view.is_none() && acc.sparse.is_none() {
        return None;
    }
    let mut out = vec![0u32; count];
    if acc.view.is_some() {
        let (start, stride, _) = accessor_layout(acc, views, bin.len())?;
        for (i, slot) in out.iter_mut().enumerate() {
            let base = start.checked_add(i.checked_mul(stride)?)?;
            let s = bin.get(base..base.checked_add(comp)?)?;
            *slot = match comp {
                1 => s[0] as u32,
                2 => u16::from_le_bytes([s[0], s[1]]) as u32,
                _ => u32::from_le_bytes([s[0], s[1], s[2], s[3]]),
            };
        }
    }
    if let Some(sp) = &acc.sparse {
        let idx_size = component_size(sp.idx_comp)?;
        let val_size = component_size(sp.val_comp)?;
        for i in 0..sp.count {
            let ip = sp.idx_start.checked_add(i.checked_mul(idx_size)?)?;
            let raw = bin.get(ip..ip.checked_add(idx_size)?)?;
            let idx = match sp.idx_comp {
                COMP_U8 => raw[0] as usize,
                COMP_U16 => u16::from_le_bytes([raw[0], raw[1]]) as usize,
                COMP_U32 => u32::from_le_bytes([raw[0], raw[1], raw[2], raw[3]]) as usize,
                _ => return None,
            };
            if idx >= out.len() {
                continue;
            }
            let vp = sp.val_start.checked_add(i.checked_mul(val_size)?)?;
            let s = bin.get(vp..vp.checked_add(val_size)?)?;
            out[idx] = match val_size {
                1 => s[0] as u32,
                2 => u16::from_le_bytes([s[0], s[1]]) as u32,
                _ => u32::from_le_bytes([s[0], s[1], s[2], s[3]]),
            };
        }
    }
    Some(out)
}

/// Local transform as row-major 4x4.
#[derive(Debug, Clone, Copy)]
struct Mat4([[f32; 4]; 4]);

impl Mat4 {
    fn identity() -> Self {
        Self([[1.0, 0.0, 0.0, 0.0], [0.0, 1.0, 0.0, 0.0], [0.0, 0.0, 1.0, 0.0], [0.0, 0.0, 0.0, 1.0]])
    }

    fn finite(self) -> bool {
        self.0.iter().all(|r| r.iter().all(|v| v.is_finite()))
    }

    fn mul(a: Mat4, b: Mat4) -> Mat4 {
        let mut r = [[0.0f32; 4]; 4];
        for i in 0..4 {
            for j in 0..4 {
                let mut sum = 0.0f64;
                for k in 0..4 {
                    sum += a.0[i][k] as f64 * b.0[k][j] as f64;
                }
                r[i][j] = sum as f32;
            }
        }
        Mat4(r)
    }

    fn point(&self, p: [f32; 3]) -> [f32; 3] {
        let x = self.0[0][0] as f64 * p[0] as f64
            + self.0[0][1] as f64 * p[1] as f64
            + self.0[0][2] as f64 * p[2] as f64
            + self.0[0][3] as f64;
        let y = self.0[1][0] as f64 * p[0] as f64
            + self.0[1][1] as f64 * p[1] as f64
            + self.0[1][2] as f64 * p[2] as f64
            + self.0[1][3] as f64;
        let z = self.0[2][0] as f64 * p[0] as f64
            + self.0[2][1] as f64 * p[1] as f64
            + self.0[2][2] as f64 * p[2] as f64
            + self.0[2][3] as f64;
        [x as f32, y as f32, z as f32]
    }

    fn tangent(&self, t: [f32; 4]) -> [f32; 4] {
        let m = [
            [self.0[0][0] as f64, self.0[0][1] as f64, self.0[0][2] as f64],
            [self.0[1][0] as f64, self.0[1][1] as f64, self.0[1][2] as f64],
            [self.0[2][0] as f64, self.0[2][1] as f64, self.0[2][2] as f64],
        ];
        let v = [t[0] as f64, t[1] as f64, t[2] as f64];
        let mut out = [0.0f32; 3];
        for i in 0..3 {
            out[i] = (m[i][0] * v[0] + m[i][1] * v[1] + m[i][2] * v[2]) as f32;
        }
        let len = ((out[0] as f64).powi(2) + (out[1] as f64).powi(2) + (out[2] as f64).powi(2)).sqrt();
        if len.is_finite() && len > 1e-20 {
            for x in &mut out {
                *x = (*x as f64 / len) as f32;
            }
        } else {
            return [0.0, 0.0, 0.0, 0.0];
        }
        let det = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
            - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
            + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
        let w = if det < 0.0 { -t[3] } else { t[3] };
        [out[0], out[1], out[2], if w.is_finite() { w } else { 0.0 }]
    }

    fn normal(&self, n: [f32; 3]) -> [f32; 3] {
        // Inverse transpose of the linear part = cofactor / det. Fall back to the linear
        // part when the determinant is too small to divide by.
        let m = [
            [self.0[0][0] as f64, self.0[0][1] as f64, self.0[0][2] as f64],
            [self.0[1][0] as f64, self.0[1][1] as f64, self.0[1][2] as f64],
            [self.0[2][0] as f64, self.0[2][1] as f64, self.0[2][2] as f64],
        ];
        let c = |a: f64, b: f64, c: f64, d: f64| a * d - b * c;
        let cof = [
            [
                c(m[1][1], m[1][2], m[2][1], m[2][2]),
                -c(m[1][0], m[1][2], m[2][0], m[2][2]),
                c(m[1][0], m[1][1], m[2][0], m[2][1]),
            ],
            [
                -c(m[0][1], m[0][2], m[2][1], m[2][2]),
                c(m[0][0], m[0][2], m[2][0], m[2][2]),
                -c(m[0][0], m[0][1], m[2][0], m[2][1]),
            ],
            [
                c(m[0][1], m[0][2], m[1][1], m[1][2]),
                -c(m[0][0], m[0][2], m[1][0], m[1][2]),
                c(m[0][0], m[0][1], m[1][0], m[1][1]),
            ],
        ];
        let det = m[0][0] * cof[0][0] + m[0][1] * cof[0][1] + m[0][2] * cof[0][2];
        let nv = [n[0] as f64, n[1] as f64, n[2] as f64];
        if det.abs() > 1e-12 && det.is_finite() {
            let mut out = [0.0f32; 3];
            for i in 0..3 {
                let v = (cof[i][0] * nv[0] + cof[i][1] * nv[1] + cof[i][2] * nv[2]) / det;
                out[i] = v as f32;
            }
            out
        } else {
            let mut out = [0.0f32; 3];
            for i in 0..3 {
                out[i] = (m[i][0] * nv[0] + m[i][1] * nv[1] + m[i][2] * nv[2]) as f32;
            }
            out
        }
    }
}

fn local_matrix(node: &Value) -> Mat4 {
    if let Some(m) = node.get("matrix").and_then(Value::as_array) {
        if m.len() == 16 {
            let mut vals = [0.0f32; 16];
            let mut ok = true;
            for (i, v) in m.iter().enumerate() {
                match v.as_f64() {
                    Some(x) if x.is_finite() => vals[i] = x as f32,
                    _ => ok = false,
                }
            }
            if ok {
                // glTF is column-major: element (row, col) = m[col * 4 + row].
                let mut r = [[0.0f32; 4]; 4];
                for row in 0..4 {
                    for col in 0..4 {
                        r[row][col] = vals[col * 4 + row];
                    }
                }
                return Mat4(r);
            }
        }
    }
    let t = node
        .get("translation")
        .and_then(Value::as_array)
        .and_then(|a| {
            if a.len() == 3 {
                let v = [f64_finite(a.first(), 0.0), f64_finite(a.get(1), 0.0), f64_finite(a.get(2), 0.0)];
                Some(v)
            } else {
                None
            }
        })
        .unwrap_or([0.0; 3]);
    let q = node
        .get("rotation")
        .and_then(Value::as_array)
        .and_then(|a| {
            if a.len() == 4 {
                let v = [
                    f64_finite(a.first(), 0.0),
                    f64_finite(a.get(1), 0.0),
                    f64_finite(a.get(2), 0.0),
                    f64_finite(a.get(3), 1.0),
                ];
                Some(v)
            } else {
                None
            }
        })
        .unwrap_or([0.0, 0.0, 0.0, 1.0]);
    let s = node
        .get("scale")
        .and_then(Value::as_array)
        .and_then(|a| {
            if a.len() == 3 {
                Some([f64_finite(a.first(), 1.0), f64_finite(a.get(1), 1.0), f64_finite(a.get(2), 1.0)])
            } else {
                None
            }
        })
        .unwrap_or([1.0; 3]);

    let (x, y, z, w) = (q[0] as f32, q[1] as f32, q[2] as f32, q[3] as f32);
    let qlen = ((x as f64).powi(2) + (y as f64).powi(2) + (z as f64).powi(2) + (w as f64).powi(2)).sqrt();
    let (x, y, z, w) = if qlen > 1e-12 && qlen.is_finite() {
        ((x as f64 / qlen) as f32, (y as f64 / qlen) as f32, (z as f64 / qlen) as f32, (w as f64 / qlen) as f32)
    } else {
        (0.0, 0.0, 0.0, 1.0)
    };
    let r = [
        [
            1.0 - 2.0 * (y * y + z * z),
            2.0 * (x * y - z * w),
            2.0 * (x * z + y * w),
        ],
        [
            2.0 * (x * y + z * w),
            1.0 - 2.0 * (x * x + z * z),
            2.0 * (y * z - x * w),
        ],
        [
            2.0 * (x * z - y * w),
            2.0 * (y * z + x * w),
            1.0 - 2.0 * (x * x + y * y),
        ],
    ];
    let mut m = Mat4::identity();
    for row in 0..3 {
        for col in 0..3 {
            m.0[row][col] = r[row][col] * s[col] as f32;
        }
        m.0[row][3] = t[row] as f32;
    }
    if m.finite() { m } else { Mat4::identity() }
}

fn parse_accessors(json: &Value, views: &[View], bin_len: usize) -> Vec<Option<Accessor>> {
    let mut out = Vec::new();
    for a in get_arr(json, "accessors") {
        let count = a.get("count").and_then(Value::as_u64).unwrap_or(0);
        let count = usize::try_from(count).unwrap_or(usize::MAX);
        let component_type = a.get("componentType").and_then(Value::as_u64).unwrap_or(0) as u32;
        let components = a.get("type").and_then(Value::as_str).and_then(type_components).unwrap_or(0);
        let normalized = a.get("normalized").and_then(Value::as_bool).unwrap_or(false);
        let view = a.get("bufferView").and_then(Value::as_u64).map(|v| usize::try_from(v).unwrap_or(usize::MAX));
        let offset = a.get("byteOffset").and_then(Value::as_u64).unwrap_or(0) as usize;
        let comp = component_size(component_type);
        if components == 0 || comp.is_none() || view.is_some_and(|v| v >= views.len()) {
            out.push(None);
            continue;
        }
        let comp = comp.unwrap();
        let elem = match comp.checked_mul(components) {
            Some(e) => e,
            None => {
                out.push(None);
                continue;
            }
        };
        let mut sparse = None;
        if let Some(sp) = a.get("sparse").filter(|v| !v.is_null()) {
            let parsed = (|| -> Option<Sparse> {
                let s_count = usize::try_from(sp.get("count")?.as_u64()?).ok()?;
                if s_count > count {
                    return None;
                }
                let idx = sp.get("indices")?;
                let val = sp.get("values")?;
                let idx_view = usize::try_from(idx.get("bufferView")?.as_u64()?).ok()?;
                let idx_ct = idx.get("componentType")?.as_u64()? as u32;
                let idx_off = idx.get("byteOffset").and_then(Value::as_u64).unwrap_or(0) as usize;
                let val_view = usize::try_from(val.get("bufferView")?.as_u64()?).ok()?;
                let val_off = val.get("byteOffset").and_then(Value::as_u64).unwrap_or(0) as usize;
                if !matches!(idx_ct, COMP_U8 | COMP_U16 | COMP_U32) {
                    return None;
                }
                if s_count > 0 && views.get(idx_view).map(|v| v.stride).unwrap_or(0) != 0 {
                    // Sparse views are tight; reject a strided sparse buffer view.
                    return None;
                }
                let idx_sz = component_size(idx_ct)?;
                let (idx_start, _) = tight_layout(idx_view, idx_off, s_count, idx_sz, views, bin_len)?;
                let (val_start, _) = tight_layout(val_view, val_off, s_count, elem, views, bin_len)?;
                Some(Sparse { count: s_count, idx_start, idx_comp: idx_ct, val_start, val_comp: component_type })
            })();
            if parsed.is_none() {
                out.push(None);
                continue;
            }
            sparse = parsed;
        }
        let acc = Accessor { view, offset, component_type, count, components, normalized, sparse };
        if let Some(_v) = view {
            if accessor_layout(&acc, views, bin_len).is_none() {
                out.push(None);
                continue;
            }
        } else if sparse.is_none() {
            out.push(None);
            continue;
        }
        if view.is_none() && count > 8_000_000 {
            out.push(None);
            continue;
        }
        out.push(Some(acc));
    }
    out
}

struct Primitive {
    positions: Vec<[f32; 3]>,
    normals: Option<Vec<[f32; 3]>>,
    uvs: Option<Vec<[f32; 2]>>,
    uvs1: Option<Vec<[f32; 2]>>,
    uvs2: Option<Vec<[f32; 2]>>,
    tangents: Option<Vec<[f32; 4]>>,
    triangles: Vec<[u32; 3]>,
    material: Option<u32>,
    extensions: Option<Value>,
}

fn read_primitive(
    prim: &Value,
    accessors: &[Option<Accessor>],
    views: &[View],
    bin: &[u8],
    material_count: usize,
) -> Option<Primitive> {
    if prim.get("extensions").is_some_and(|e| e.get("KHR_draco_mesh_compression").is_some()) {
        return None;
    }
    let mode = get_u64(prim, "mode").unwrap_or(4);
    if mode != 4 {
        return None;
    }
    let attrs = prim.get("attributes")?.as_object()?;
    let pos_acc = attrs.get("POSITION").and_then(Value::as_u64)?;
    let pos_acc = accessors.get(pos_acc as usize)?.as_ref()?;
    let raw_pos = read_vec_f32(pos_acc, views, bin, 3)?;
    if raw_pos.is_empty() {
        return None;
    }
    let positions: Vec<[f32; 3]> = raw_pos.into_iter().map(|v| [v[0], v[1], v[2]]).collect();

    let normals = attrs
        .get("NORMAL")
        .and_then(Value::as_u64)
        .and_then(|i| accessors.get(i as usize).and_then(|a| a.as_ref()))
        .and_then(|a| read_vec_f32(a, views, bin, 3))
        .filter(|v| v.len() == positions.len())
        .map(|v| v.into_iter().map(|n| [n[0], n[1], n[2]]).collect());

    let read_uv = |key: &str| {
        attrs
            .get(key)
            .and_then(Value::as_u64)
            .and_then(|i| accessors.get(i as usize).and_then(|a| a.as_ref()))
            .and_then(|a| read_vec2_uv(a, views, bin))
            .filter(|v| v.len() == positions.len())
    };
    let uvs = read_uv("TEXCOORD_0");
    let uvs1 = read_uv("TEXCOORD_1");
    let uvs2 = read_uv("TEXCOORD_2");
    let tangents = attrs
        .get("TANGENT")
        .and_then(Value::as_u64)
        .and_then(|i| accessors.get(i as usize).and_then(|a| a.as_ref()))
        .and_then(|a| read_vec_f32(a, views, bin, 4))
        .filter(|v| v.len() == positions.len())
        .map(|v| v.into_iter().map(|t| [t[0], t[1], t[2], t[3]]).collect::<Vec<[f32; 4]>>());

    let indices: Vec<u32> = match prim.get("indices").and_then(Value::as_u64) {
        Some(i) => accessors
            .get(i as usize)
            .and_then(|a| a.as_ref())
            .and_then(|a| read_indices(a, views, bin))
            .unwrap_or_default(),
        None => (0..positions.len() as u32).collect(),
    };
    let mut triangles = Vec::new();
    for c in indices.chunks_exact(3) {
        if c.iter().all(|&i| (i as usize) < positions.len()) {
            triangles.push([c[0], c[1], c[2]]);
        }
    }
    if triangles.is_empty() {
        return None;
    }
    let material = prim
        .get("material")
        .and_then(Value::as_u64)
        .filter(|&m| (m as usize) < material_count)
        .map(|m| m as u32);
    let extensions = prim.get("extensions").filter(|e| e.as_object().is_some_and(|o| !o.is_empty())).cloned();
    Some(Primitive { positions, normals, uvs, uvs1, uvs2, tangents, triangles, material, extensions })
}

fn parse_materials(json: &Value) -> Vec<Material> {
    let mut out = Vec::new();
    for m in get_arr(json, "materials") {
        let name = m.get("name").and_then(Value::as_str).unwrap_or("").to_string();
        let pbr = m.get("pbrMetallicRoughness");
        let mut base_color = [1.0f32, 1.0, 1.0, 1.0];
        if let Some(arr) = pbr.and_then(|p| p.get("baseColorFactor")).and_then(Value::as_array) {
            for i in 0..4 {
                base_color[i] = f64_finite(arr.get(i), 1.0);
            }
        }
        let metallic = f64_finite(pbr.and_then(|p| p.get("metallicFactor")), 1.0);
        let roughness = f64_finite(pbr.and_then(|p| p.get("roughnessFactor")), 1.0);
        let mut emissive = [0.0f32; 3];
        if let Some(arr) = m.get("emissiveFactor").and_then(Value::as_array) {
            for i in 0..3 {
                emissive[i] = f64_finite(arr.get(i), 0.0);
            }
        }
        let double_sided = m.get("doubleSided").and_then(Value::as_bool).unwrap_or(false);

        // Keep every field we do not model (textures, extensions, extras, alphaMode ...).
        let mut extra = m.as_object().cloned().unwrap_or_default();
        for key in ["name", "emissiveFactor", "doubleSided"] {
            extra.remove(key);
        }
        if let Some(p) = extra.get_mut("pbrMetallicRoughness").and_then(Value::as_object_mut) {
            for key in ["baseColorFactor", "metallicFactor", "roughnessFactor"] {
                p.remove(key);
            }
            if p.is_empty() {
                extra.remove("pbrMetallicRoughness");
            }
        }
        let extra_val = if extra.is_empty() { None } else { Some(Value::Object(extra)) };
        out.push(Material { name, base_color, metallic, roughness, emissive, double_sided, extra: extra_val });
    }
    out
}

fn extract_images(json: &Value, views: &[View], bin: &[u8]) -> Result<Vec<Option<Vec<u8>>>, Error> {
    let mut out = Vec::new();
    for img in get_arr(json, "images") {
        if let Some(view_idx) = img.get("bufferView").and_then(Value::as_u64) {
            let view = views
                .get(view_idx as usize)
                .ok_or_else(|| Error::new(E_GLB_BUFFER, "an image points to a buffer view that does not exist"))?;
            let bytes = bin
                .get(view.offset..view.offset.checked_add(view.len).unwrap_or(usize::MAX))
                .ok_or_else(|| Error::new(E_GLB_BUFFER, "an image lies outside the binary chunk"))?;
            out.push(Some(bytes.to_vec()));
        } else {
            out.push(None);
        }
    }
    Ok(out)
}

/// Read a GLB file into the plain model.
pub fn read_glb(bytes: &[u8]) -> Result<Model, Error> {
    if bytes.len() < 12 {
        return Err(Error::new(E_GLB_HEADER, "the file is too short to be a GLB model"));
    }
    if &bytes[0..4] != MAGIC {
        return Err(Error::new(E_GLB_HEADER, "the file does not start with the GLB signature"));
    }
    let version = read_u32(bytes, 4).unwrap_or(0);
    if version != 2 {
        return Err(Error::new(E_GLB_HEADER, format!("GLB version {version} is not supported (only 2)")));
    }
    let total = read_u32(bytes, 8).unwrap_or(0) as usize;
    if total < 12 || total > bytes.len() {
        return Err(Error::new(E_GLB_HEADER, "the GLB length field does not match the file size"));
    }
    let mut offset = 12usize;
    let mut json_chunk: Option<&[u8]> = None;
    let mut bin_chunk: Option<&[u8]> = None;
    while offset.checked_add(8).is_some_and(|e| e <= total) {
        let len = read_u32(bytes, offset).unwrap_or(0) as usize;
        let ty = read_u32(bytes, offset + 4).unwrap_or(0);
        let start = offset + 8;
        let end = start.checked_add(len).ok_or_else(|| Error::new(E_GLB_HEADER, "a chunk length overflows"))?;
        if end > total {
            return Err(Error::new(E_GLB_HEADER, "a GLB chunk extends past the end of the file"));
        }
        let data = &bytes[start..end];
        if ty == CHUNK_JSON && json_chunk.is_none() {
            json_chunk = Some(data);
        } else if ty == CHUNK_BIN && bin_chunk.is_none() {
            bin_chunk = Some(data);
        }
        offset = end;
    }
    let json_bytes = json_chunk.ok_or_else(|| Error::new(E_GLB_JSON, "the GLB has no JSON chunk"))?;
    // JSON chunks are padded with spaces; drop trailing padding and any stray NULs.
    let mut end = json_bytes.len();
    while end > 0 && matches!(json_bytes[end - 1], b' ' | b'\0' | b'\n' | b'\r' | b'\t') {
        end -= 1;
    }
    let json: Value = serde_json::from_slice(&json_bytes[..end])
        .map_err(|e| Error::new(E_GLB_JSON, format!("the GLB JSON cannot be read: {e}")))?;
    if !json.is_object() {
        return Err(Error::new(E_GLB_JSON, "the GLB JSON is not an object"));
    }
    let bin: &[u8] = bin_chunk.unwrap_or(&[]);

    // Buffer 0 is the BIN chunk (external buffers are not part of a GLB).
    let buffers = get_arr(&json, "buffers");
    if let Some(b0) = buffers.first() {
        if b0.get("uri").and_then(Value::as_str).is_some() {
            return Err(Error::new(E_GLB_BUFFER, "external buffers are not supported"));
        }
        let declared = get_u64(b0, "byteLength").unwrap_or(0) as usize;
        if declared > bin.len() {
            return Err(Error::new(E_GLB_BUFFER, "the GLB binary chunk is shorter than its buffer says"));
        }
    }

    // Buffer views.
    let mut views = Vec::new();
    for v in get_arr(&json, "bufferViews") {
        let buffer = get_u64(v, "buffer").unwrap_or(0) as usize;
        if buffer != 0 {
            return Err(Error::new(E_GLB_BUFFER, "only the GLB's own binary buffer is supported"));
        }
        let offset = get_u64(v, "byteOffset").unwrap_or(0) as usize;
        let len = get_u64(v, "byteLength").unwrap_or(0) as usize;
        if offset.checked_add(len).is_none_or(|e| e > bin.len()) {
            return Err(Error::new(E_GLB_BUFFER, "a buffer view lies outside the binary chunk"));
        }
        let stride = get_u64(v, "byteStride").unwrap_or(0) as usize;
        views.push(View { offset, len, stride });
    }

    let accessors = parse_accessors(&json, &views, bin.len());
    let materials = parse_materials(&json);

    // Keep root data we do not regenerate.
    let mut keep_root = json.as_object().cloned().unwrap_or_default();
    for key in ["scene", "scenes", "nodes", "meshes", "accessors", "bufferViews", "buffers", "materials", "images"] {
        keep_root.remove(key);
    }
    let images = json.get("images");
    let image_bytes = if images.is_some() { extract_images(&json, &views, bin)? } else { Vec::new() };
    if let Some(imgs) = images {
        keep_root.insert("images".to_string(), imgs.clone());
    }
    let glb = GlbKeep { root: keep_root, image_bytes, material_primitive_extensions: Default::default() };

    // Nodes and scene roots.
    let nodes = get_arr(&json, "nodes");
    let has_parent = {
        let mut flags = vec![false; nodes.len()];
        for n in nodes {
            for c in get_arr(n, "children") {
                if let Some(i) = c.as_u64().map(|v| v as usize) {
                    if i < flags.len() {
                        flags[i] = true;
                    }
                }
            }
        }
        flags
    };
    let mut roots: Vec<usize> = Vec::new();
    let scenes = get_arr(&json, "scenes");
    if let Some(scene) = scenes
        .get(get_u64(&json, "scene").unwrap_or(0) as usize)
        .or_else(|| scenes.first())
    {
        for n in get_arr(scene, "nodes") {
            if let Some(i) = n.as_u64().map(|v| v as usize) {
                if i < nodes.len() {
                    roots.push(i);
                }
            }
        }
    }
    if roots.is_empty() {
        for (i, parented) in has_parent.iter().enumerate() {
            if !*parented {
                roots.push(i);
            }
        }
    }

    let mut model = Model { parts: Vec::new(), materials, glb };
    let mut path: Vec<usize> = Vec::new();
    for root in roots {
        visit_node(
            &json,
            nodes,
            root,
            Mat4::identity(),
            "",
            0,
            &mut path,
            &accessors,
            &views,
            bin,
            &mut model.parts,
            &mut model.glb.material_primitive_extensions,
        );
    }
    Ok(model)
}

#[allow(clippy::too_many_arguments)]
fn visit_node(
    json: &Value,
    nodes: &[Value],
    index: usize,
    parent: Mat4,
    inherited: &str,
    depth: usize,
    path: &mut Vec<usize>,
    accessors: &[Option<Accessor>],
    views: &[View],
    bin: &[u8],
    parts: &mut Vec<Part>,
    prim_ext: &mut std::collections::BTreeMap<u32, Value>,
) {
    if depth > 128 || index >= nodes.len() || path.contains(&index) {
        return;
    }
    let node = &nodes[index];
    path.push(index);
    let own_name = node.get("name").and_then(Value::as_str).unwrap_or("");
    let name = if own_name.is_empty() { inherited.to_string() } else { own_name.to_string() };
    let world = Mat4::mul(parent, local_matrix(node));

    if let Some(mesh_idx) = node.get("mesh").and_then(Value::as_u64).map(|v| v as usize) {
        if let Some(mesh) = get_arr(json, "meshes").get(mesh_idx) {
            let mut prims: Vec<Primitive> = Vec::new();
            for prim in get_arr(mesh, "primitives") {
                if let Some(p) = read_primitive(prim, accessors, views, bin, parts_material_count(json)) {
                    if let (Some(m), Some(e)) = (p.material, &p.extensions) {
                        prim_ext.entry(m).or_insert_with(|| e.clone());
                    }
                    prims.push(p);
                }
            }
            if !prims.is_empty() {
                let part_name = if !name.is_empty() {
                    name.clone()
                } else if let Some(mn) = mesh.get("name").and_then(Value::as_str).filter(|s| !s.is_empty()) {
                    mn.to_string()
                } else {
                    format!("part_{index}")
                };
                let mut part = Part { name: part_name, ..Part::default() };
                let all_normals = prims.iter().all(|p| p.normals.is_some());
                let any_uvs = prims.iter().any(|p| p.uvs.is_some());
                let any_uvs1 = prims.iter().any(|p| p.uvs1.is_some());
                let any_uvs2 = prims.iter().any(|p| p.uvs2.is_some());
                let any_tangents = prims.iter().any(|p| p.tangents.is_some());
                if all_normals {
                    part.normals = Vec::new();
                }
                if any_uvs {
                    part.uvs = Vec::new();
                }
                if any_uvs1 {
                    part.uvs1 = Vec::new();
                }
                if any_uvs2 {
                    part.uvs2 = Vec::new();
                }
                if any_tangents {
                    part.tangents = Vec::new();
                }
                for p in &prims {
                    let base = part.positions.len() as u32;
                    for pos in &p.positions {
                        part.positions.push(world.point(*pos));
                    }
                    if let (true, Some(ns)) = (all_normals, &p.normals) {
                        for n in ns {
                            part.normals.push(world.normal(*n));
                        }
                    }
                    if any_uvs {
                        // One without a picture takes the places of the others' pictures from none.
                        if let Some(uvs) = &p.uvs {
                            part.uvs.extend_from_slice(uvs);
                        } else {
                            part.uvs.resize(part.uvs.len() + p.positions.len(), [0.0, 0.0]);
                        }
                    }
                    if any_uvs1 {
                        if let Some(uvs) = &p.uvs1 {
                            part.uvs1.extend_from_slice(uvs);
                        } else {
                            part.uvs1.resize(part.uvs1.len() + p.positions.len(), [0.0, 0.0]);
                        }
                    }
                    if any_uvs2 {
                        if let Some(uvs) = &p.uvs2 {
                            part.uvs2.extend_from_slice(uvs);
                        } else {
                            part.uvs2.resize(part.uvs2.len() + p.positions.len(), [0.0, 0.0]);
                        }
                    }
                    if any_tangents {
                        if let Some(ts) = &p.tangents {
                            for t in ts {
                                part.tangents.push(world.tangent(*t));
                            }
                        } else {
                            part.tangents.resize(part.tangents.len() + p.positions.len(), [0.0; 4]);
                        }
                    }
                    for t in &p.triangles {
                        part.triangles.push(Triangle {
                            v: [t[0] + base, t[1] + base, t[2] + base],
                            material: p.material,
                        });
                    }
                }
                // Unknown node fields we keep (extras, extensions ...), without what we bake.
                let mut extra = node.as_object().cloned().unwrap_or_default();
                for key in ["name", "mesh", "children", "matrix", "translation", "rotation", "scale"] {
                    extra.remove(key);
                }
                if !extra.is_empty() {
                    part.extra = Some(Value::Object(extra));
                }
                parts.push(part);
            }
        }
    }

    for child in get_arr(node, "children") {
        if let Some(ci) = child.as_u64().map(|v| v as usize) {
            visit_node(json, nodes, ci, world, &name, depth + 1, path, accessors, views, bin, parts, prim_ext);
        }
    }
    path.pop();
}

fn parts_material_count(json: &Value) -> usize {
    get_arr(json, "materials").len()
}

// ----------------------------- writing -----------------------------

fn num(v: f32) -> Value {
    match serde_json::Number::from_f64(v as f64) {
        Some(n) => Value::Number(n),
        None => Value::Number(serde_json::Number::from(0)),
    }
}

struct Writer {
    bin: Vec<u8>,
    views: Vec<Value>,
    accessors: Vec<Value>,
}

impl Writer {
    fn new() -> Self {
        Self { bin: Vec::new(), views: Vec::new(), accessors: Vec::new() }
    }

    fn add_view(&mut self, data: &[u8], target: u32) -> usize {
        while self.bin.len() % 4 != 0 {
            self.bin.push(0);
        }
        let offset = self.bin.len();
        self.bin.extend_from_slice(data);
        let idx = self.views.len();
        self.views.push(serde_json::json!({
            "buffer": 0,
            "byteOffset": offset,
            "byteLength": data.len(),
            "target": target,
        }));
        idx
    }

    fn add_accessor(
        &mut self,
        data: &[u8],
        target: u32,
        component_type: u32,
        count: usize,
        ty: &str,
        min_max: Option<([f32; 3], [f32; 3])>,
    ) -> usize {
        let view = self.add_view(data, target);
        let mut acc = Map::new();
        acc.insert("bufferView".to_string(), Value::from(view as u64));
        acc.insert("componentType".to_string(), Value::from(component_type as u64));
        acc.insert("count".to_string(), Value::from(count as u64));
        acc.insert("type".to_string(), Value::from(ty));
        if let Some((min, max)) = min_max {
            acc.insert("min".to_string(), Value::Array(min.iter().map(|v| num(*v)).collect()));
            acc.insert("max".to_string(), Value::Array(max.iter().map(|v| num(*v)).collect()));
        }
        let idx = self.accessors.len();
        self.accessors.push(Value::Object(acc));
        idx
    }

    fn add_image(&mut self, bytes: &[u8]) -> usize {
        while self.bin.len() % 4 != 0 {
            self.bin.push(0);
        }
        let offset = self.bin.len();
        self.bin.extend_from_slice(bytes);
        let idx = self.views.len();
        self.views.push(serde_json::json!({
            "buffer": 0,
            "byteOffset": offset,
            "byteLength": bytes.len(),
        }));
        idx
    }
}

fn f32_bytes(vals: &[[f32; 3]]) -> Vec<u8> {
    let mut out = Vec::with_capacity(vals.len() * 12);
    for v in vals {
        for x in v {
            out.extend_from_slice(&x.to_le_bytes());
        }
    }
    out
}

fn uv_bytes(vals: &[[f32; 2]]) -> Vec<u8> {
    let mut out = Vec::with_capacity(vals.len() * 8);
    for v in vals {
        for x in v {
            out.extend_from_slice(&x.to_le_bytes());
        }
    }
    out
}

fn tangent_bytes(vals: &[[f32; 4]]) -> Vec<u8> {
    let mut out = Vec::with_capacity(vals.len() * 16);
    for v in vals {
        for x in v {
            out.extend_from_slice(&x.to_le_bytes());
        }
    }
    out
}

fn u32_bytes(vals: &[u32]) -> Vec<u8> {
    let mut out = Vec::with_capacity(vals.len() * 4);
    for v in vals {
        out.extend_from_slice(&v.to_le_bytes());
    }
    out
}

fn material_json(m: &Material) -> Value {
    let mut obj = match &m.extra {
        Some(Value::Object(o)) => o.clone(),
        _ => Map::new(),
    };
    if !m.name.is_empty() {
        obj.insert("name".to_string(), Value::from(m.name.clone()));
    }
    let mut pbr = obj
        .remove("pbrMetallicRoughness")
        .and_then(|v| v.as_object().cloned())
        .unwrap_or_default();
    pbr.insert("baseColorFactor".to_string(), Value::Array(m.base_color.iter().map(|v| num(*v)).collect()));
    pbr.insert("metallicFactor".to_string(), num(m.metallic));
    pbr.insert("roughnessFactor".to_string(), num(m.roughness));
    obj.insert("pbrMetallicRoughness".to_string(), Value::Object(pbr));
    obj.insert("emissiveFactor".to_string(), Value::Array(m.emissive.iter().map(|v| num(*v)).collect()));
    if m.double_sided {
        obj.insert("doubleSided".to_string(), Value::Bool(true));
    } else {
        obj.remove("doubleSided");
    }
    Value::Object(obj)
}

/// Write the model as a GLB. Deterministic: same model gives the same bytes.
pub fn write_glb(model: &Model) -> Vec<u8> {
    let mut w = Writer::new();
    let mut nodes: Vec<Value> = Vec::new();
    let mut meshes: Vec<Value> = Vec::new();

    for part in &model.parts {
        if part.positions.is_empty() || part.triangles.is_empty() {
            continue;
        }
        let has_normals = part.normals.len() == part.positions.len();
        let has_uvs = part.uvs.len() == part.positions.len();
        let has_uvs1 = part.uvs1.len() == part.positions.len();
        let has_uvs2 = part.uvs2.len() == part.positions.len();
        let has_tangents = part.tangents.len() == part.positions.len();
        let mat_count = model.materials.len();

        // Group valid triangles by material, preserving first-seen order.
        let mut groups: Vec<(Option<u32>, Vec<[u32; 3]>)> = Vec::new();
        for t in &part.triangles {
            if t.v.iter().any(|&i| (i as usize) >= part.positions.len()) {
                continue;
            }
            let mat = t.material.filter(|&m| (m as usize) < mat_count);
            if let Some(g) = groups.iter_mut().find(|g| g.0 == mat) {
                g.1.push(t.v);
            } else {
                groups.push((mat, vec![t.v]));
            }
        }
        if groups.is_empty() {
            continue;
        }
        let mut primitives: Vec<Value> = Vec::new();
        for (mat, tris) in &groups {
            let mut remap = vec![u32::MAX; part.positions.len()];
            let mut positions: Vec<[f32; 3]> = Vec::new();
            let mut normals: Vec<[f32; 3]> = Vec::new();
            let mut uvs: Vec<[f32; 2]> = Vec::new();
            let mut uvs1: Vec<[f32; 2]> = Vec::new();
            let mut uvs2: Vec<[f32; 2]> = Vec::new();
            let mut tangents: Vec<[f32; 4]> = Vec::new();
            let mut indices: Vec<u32> = Vec::with_capacity(tris.len() * 3);
            for t in tris {
                for &old in t {
                    let slot = &mut remap[old as usize];
                    if *slot == u32::MAX {
                        let new = positions.len() as u32;
                        *slot = new;
                        positions.push(part.positions[old as usize]);
                        if has_normals {
                            normals.push(part.normals[old as usize]);
                        }
                        if has_uvs {
                            uvs.push(part.uvs[old as usize]);
                        }
                        if has_uvs1 {
                            uvs1.push(part.uvs1[old as usize]);
                        }
                        if has_uvs2 {
                            uvs2.push(part.uvs2[old as usize]);
                        }
                        if has_tangents {
                            tangents.push(part.tangents[old as usize]);
                        }
                    }
                    indices.push(*slot);
                }
            }
            let mut min = [f32::INFINITY; 3];
            let mut max = [f32::NEG_INFINITY; 3];
            for p in &positions {
                for a in 0..3 {
                    if p[a].is_finite() {
                        min[a] = min[a].min(p[a]);
                        max[a] = max[a].max(p[a]);
                    }
                }
            }
            for a in 0..3 {
                if !min[a].is_finite() || !max[a].is_finite() {
                    min[a] = 0.0;
                    max[a] = 0.0;
                }
            }
            let pos_acc = w.add_accessor(
                &f32_bytes(&positions),
                34962,
                COMP_F32,
                positions.len(),
                "VEC3",
                Some((min, max)),
            );
            let mut attrs = Map::new();
            attrs.insert("POSITION".to_string(), Value::from(pos_acc as u64));
            if has_normals {
                let n_acc = w.add_accessor(&f32_bytes(&normals), 34962, COMP_F32, normals.len(), "VEC3", None);
                attrs.insert("NORMAL".to_string(), Value::from(n_acc as u64));
            }
            if has_uvs {
                let uv_acc = w.add_accessor(&uv_bytes(&uvs), 34962, COMP_F32, uvs.len(), "VEC2", None);
                attrs.insert("TEXCOORD_0".to_string(), Value::from(uv_acc as u64));
            }
            if has_uvs1 {
                let uv_acc = w.add_accessor(&uv_bytes(&uvs1), 34962, COMP_F32, uvs1.len(), "VEC2", None);
                attrs.insert("TEXCOORD_1".to_string(), Value::from(uv_acc as u64));
            }
            if has_uvs2 {
                let uv_acc = w.add_accessor(&uv_bytes(&uvs2), 34962, COMP_F32, uvs2.len(), "VEC2", None);
                attrs.insert("TEXCOORD_2".to_string(), Value::from(uv_acc as u64));
            }
            if has_tangents {
                let t_acc = w.add_accessor(&tangent_bytes(&tangents), 34962, COMP_F32, tangents.len(), "VEC4", None);
                attrs.insert("TANGENT".to_string(), Value::from(t_acc as u64));
            }
            let idx_acc = w.add_accessor(&u32_bytes(&indices), 34963, COMP_U32, indices.len(), "SCALAR", None);
            let mut prim = Map::new();
            prim.insert("attributes".to_string(), Value::Object(attrs));
            prim.insert("indices".to_string(), Value::from(idx_acc as u64));
            if let Some(m) = mat {
                prim.insert("material".to_string(), Value::from(*m as u64));
                if let Some(ext) = model.glb.material_primitive_extensions.get(m) {
                    prim.insert("extensions".to_string(), ext.clone());
                }
            }
            primitives.push(Value::Object(prim));
        }
        let mesh_idx = meshes.len();
        let mut mesh = Map::new();
        if !part.name.is_empty() {
            mesh.insert("name".to_string(), Value::from(part.name.clone()));
        }
        mesh.insert("primitives".to_string(), Value::Array(primitives));
        meshes.push(Value::Object(mesh));

        let mut node = match &part.extra {
            Some(Value::Object(o)) => o.clone(),
            _ => Map::new(),
        };
        node.insert("name".to_string(), Value::from(part.name.clone()));
        node.insert("mesh".to_string(), Value::from(mesh_idx as u64));
        nodes.push(Value::Object(node));
    }

    // Images embedded in the binary chunk get fresh buffer views.
    let images_val = model.glb.root.get("images").cloned();
    if let Some(Value::Array(images)) = images_val {
        let mut out = Vec::with_capacity(images.len());
        for (i, img) in images.into_iter().enumerate() {
            let mut img = img;
            if let Some(bytes) = model.glb.image_bytes.get(i).and_then(|b| b.as_ref()) {
                if let Some(obj) = img.as_object_mut() {
                    let view = w.add_image(bytes);
                    obj.insert("bufferView".to_string(), Value::from(view as u64));
                    obj.remove("uri");
                }
            }
            out.push(img);
        }
        // Written below into the root after the views exist.
        let root_images = Value::Array(out);
        write_root(model, &mut w, nodes, meshes, Some(root_images))
    } else {
        write_root(model, &mut w, nodes, meshes, None)
    }
}

fn write_root(
    model: &Model,
    w: &mut Writer,
    nodes: Vec<Value>,
    meshes: Vec<Value>,
    images: Option<Value>,
) -> Vec<u8> {
    let mut root = model.glb.root.clone();
    for key in [
        "scene",
        "scenes",
        "nodes",
        "meshes",
        "accessors",
        "bufferViews",
        "buffers",
        "materials",
        "images",
    ] {
        root.remove(key);
    }
    if root.get("asset").is_none() {
        root.insert(
            "asset".to_string(),
            serde_json::json!({"version": "2.0", "generator": "GT Beyond Studio mesh"}),
        );
    }
    let node_indices: Vec<Value> = (0..nodes.len()).map(|i| Value::from(i as u64)).collect();
    root.insert("scene".to_string(), Value::from(0u64));
    root.insert("scenes".to_string(), Value::Array(vec![serde_json::json!({"nodes": node_indices})]));
    root.insert("nodes".to_string(), Value::Array(nodes));
    root.insert("meshes".to_string(), Value::Array(meshes));
    if !model.materials.is_empty() {
        root.insert("materials".to_string(), Value::Array(model.materials.iter().map(material_json).collect()));
    }
    root.insert("accessors".to_string(), Value::Array(w.accessors.clone()));
    root.insert("bufferViews".to_string(), Value::Array(w.views.clone()));
    if let Some(imgs) = images {
        root.insert("images".to_string(), imgs);
    }

    let mut bin = w.bin.clone();
    while bin.len() % 4 != 0 {
        bin.push(0);
    }
    root.insert("buffers".to_string(), serde_json::json!([{"byteLength": bin.len()}]));
    // Serialize with the final buffer length (images were added to the views above).
    let mut json = serde_json::to_vec(&Value::Object(root)).unwrap_or_else(|_| b"{}".to_vec());
    while json.len() % 4 != 0 {
        json.push(b' ');
    }

    let mut out = Vec::with_capacity(12 + 8 + json.len() + 8 + bin.len());
    out.extend_from_slice(MAGIC);
    out.extend_from_slice(&2u32.to_le_bytes());
    let total = 12 + 8 + json.len() + 8 + bin.len();
    out.extend_from_slice(&(total as u32).to_le_bytes());
    out.extend_from_slice(&(json.len() as u32).to_le_bytes());
    out.extend_from_slice(&CHUNK_JSON.to_le_bytes());
    out.extend_from_slice(&json);
    out.extend_from_slice(&(bin.len() as u32).to_le_bytes());
    out.extend_from_slice(&CHUNK_BIN.to_le_bytes());
    out.extend_from_slice(&bin);
    out
}
