//! Tests with other values in the globals and object fields a function reads. A capture often holds 0 or 1 there,
//! which a wrong multiplication, conversion or comparison survives.
use crate::cpu::{Read, Regs};
use crate::mem::{Mem, PAGE, RAM_BASE, RAM_SIZE, VRAM_BASE, VRAM_SIZE, offset};
use std::collections::BTreeMap;

/// Integers are changed one at a time: any of them may be a count or an index.
const MAX_INTEGERS: usize = 24;
const FLOATS: [f32; 3] = [0.5, 2.0, -1.0];

/// New contents of variables: (address, size, value).
#[derive(Clone, Debug, PartialEq)]
pub struct Variant(pub Vec<(u32, u32, u32)>);

impl Variant {
    pub fn label(&self) -> String {
        let shown = self.0.iter().take(3);
        let mut out: Vec<String> = shown
            .map(|(a, _, v)| format!("0x{a:08x}=0x{v:x}"))
            .collect();
        if self.0.len() > 3 {
            out.push(format!("and {} more", self.0.len() - 3));
        }
        out.join(" ")
    }

    /// Writes the values into the start image; returns what puts the old ones back.
    pub fn apply(&self, mem: &mut Mem) -> Variant {
        let old = self
            .0
            .iter()
            .map(|&(a, size, _)| (a, size, value(mem, a, size)))
            .collect();
        for &(a, size, v) in &self.0 {
            let at = offset(a, size).expect("the original read it");
            mem.set_base(at, &v.to_le_bytes()[..size as usize]);
        }
        Variant(old)
    }

    /// The same change word by word.
    pub fn split(&self) -> impl Iterator<Item = Variant> + '_ {
        self.0.iter().map(|&change| Variant(vec![change]))
    }
}

fn value(mem: &Mem, address: u32, size: u32) -> u32 {
    let mut bytes = [0; 4];
    bytes[..size as usize].copy_from_slice(mem.slice(address, size).expect("the original read it"));
    u32::from_le_bytes(bytes)
}

fn is_pointer(v: u32) -> bool {
    let v = v & 0x1FFF_FFFF;
    v.wrapping_sub(RAM_BASE) < RAM_SIZE || v.wrapping_sub(VRAM_BASE) < VRAM_SIZE
}

/// An integer load of what is plainly a float (copies go through integer registers).
fn looks_float(v: u32) -> bool {
    (1e-4..1e7).contains(&f32::from_bits(v).abs())
}

/// The first variants change every float at once, each word to something else than its neighbour (a product must not
/// pass for a sum), the rest one integer each. A null word may be a pointer: it also becomes one to zeros in the page
/// `blank`.
pub fn variants(reads: &BTreeMap<u32, Read>, mem: &Mem, blank: Option<u32>) -> Vec<Variant> {
    let (mut floats, mut integers) = (Vec::new(), Vec::new());
    for (&a, read) in reads {
        let v = value(mem, a, read.size);
        if read.float || read.size == 4 && looks_float(v) {
            floats.push((a, f32::from_bits(v)));
        } else if read.size < 4 || !is_pointer(v) {
            integers.push((a, read.size, v));
        }
    }
    let mut out = Vec::new();
    if !floats.is_empty() {
        for round in 0..FLOATS.len() + 1 {
            let new = |(i, &(a, old)): (usize, &(u32, f32))| {
                let near = if old.is_finite() {
                    old * 1.25 + 0.125
                } else {
                    0.125
                };
                let v = FLOATS
                    .get((i + round) % (FLOATS.len() + 1))
                    .copied()
                    .unwrap_or(near);
                (a, 4, v.to_bits())
            };
            out.push(Variant(floats.iter().enumerate().map(new).collect()));
        }
    }
    for (i, &(a, size, old)) in integers.iter().take(MAX_INTEGERS).enumerate() {
        let mask = u32::MAX >> (32 - 8 * size);
        for v in [
            old.wrapping_add(1) & mask,
            if old == 1 { 3 } else { 2 },
            mask,
        ] {
            if v != old {
                out.push(Variant(vec![(a, size, v)]));
            }
        }
        if let (0, 4, Some(page)) = (old, size, blank) {
            out.push(Variant(vec![(a, size, page + 0x80 * i as u32)]));
        }
    }
    out
}

/// Number of mantissa variants requested by the `R9_FLOAT_PERTURB` flag (0 = off).
pub fn perturb_count() -> usize {
    std::env::var("R9_FLOAT_PERTURB")
        .ok()
        .and_then(|v| v.parse::<usize>().ok())
        .unwrap_or(0)
}

fn splitmix64(mut x: u64) -> u64 {
    x = x.wrapping_add(0x9e37_79b9_7f4a_7c15);
    x = (x ^ (x >> 30)).wrapping_mul(0xbf58_476d_1ce4_e5b9);
    x = (x ^ (x >> 27)).wrapping_mul(0x94d0_49bb_1331_11eb);
    x ^ (x >> 31)
}

/// Keep exact constants and patterns that are not ordinary finite floats (0, 1, 0.5, NaN/inf,
/// subnormals, pointers, integer-like bit patterns). Scale by powers of two stays exact too.
fn keep_float(bits: u32) -> bool {
    let exp = (bits >> 23) & 0xff;
    if (bits & 0x7fff_ffff) == 0 {
        return false; // exact zero has no mantissa: tests need a normal value to open zero-gated branches
    }
    if exp == 0 || exp == 0xff {
        return true;
    }
    let f = f32::from_bits(bits);
    if f.abs() == 0.0 || f.abs() == 1.0 || f.abs() == 0.5 {
        return true;
    }
    if is_pointer(bits) || bits <= 0x0100_0000 {
        return true;
    }
    false
}

fn perturb_mantissa(bits: u32, rng: &mut u64) -> u32 {
    let mut out = bits;
    for _ in 0..8 {
        *rng = splitmix64(*rng);
        let mant = (*rng as u32 & 0x007f_ffff).max(1);
        if (bits & 0x7fff_ffff) == 0 {
            // zero: keep sign, choose an ordinary exponent so products do not underflow to zero
            *rng = splitmix64(*rng);
            let exp = 118 + (*rng as u32 % 17);
            out = (bits & 0x8000_0000) | (exp << 23) | mant;
        } else {
            out = (bits & 0xff80_0000) | mant;
        }
        if out != bits {
            break;
        }
    }
    out
}

/// A variant that changes float fields in memory and float scalar registers together.
pub struct FloatVariant {
    pub mem: Vec<(u32, u32, u32)>,
    pub regs: Vec<(u8, u32)>,
}

/// Perturb the mantissa of every eligible float read and every scalar FPR, keeping sign and
/// exponent. `n` variants are generated deterministically from `seed`.
pub fn float_variants(
    reads: &BTreeMap<u32, Read>,
    mem: &Mem,
    regs: &Regs,
    seed: u64,
    n: usize,
) -> Vec<FloatVariant> {
    let mut fields = Vec::new();
    for (&a, read) in reads {
        let v = value(mem, a, read.size);
        if read.size == 4 && (read.float || looks_float(v)) && !keep_float(v) {
            fields.push((a, v));
        }
    }
    let mut fprs = Vec::new();
    for (r, &bits) in regs.fpr.iter().enumerate() {
        if !keep_float(bits) {
            fprs.push((r as u8, bits));
        }
    }
    if fields.is_empty() && fprs.is_empty() {
        return Vec::new();
    }
    let mut out = Vec::with_capacity(n);
    for i in 0..n {
        let mut rng = splitmix64(seed ^ (i as u64).wrapping_mul(0xd1b5_4a32_d192_ed03));
        let mut mem = Vec::with_capacity(fields.len());
        for &(a, old) in &fields {
            let new = perturb_mantissa(old, &mut rng);
            if new != old {
                mem.push((a, 4, new));
            }
        }
        let mut rv = Vec::with_capacity(fprs.len());
        for &(r, old) in &fprs {
            let new = perturb_mantissa(old, &mut rng);
            if new != old {
                rv.push((r, new));
            }
        }
        if !mem.is_empty() || !rv.is_empty() {
            out.push(FloatVariant { mem, regs: rv });
        }
    }
    out
}

/// A page of zeros in the upper half of RAM, away from the stack and from `code`.
pub fn blank_page(mem: &Mem, sp: u32, code: std::ops::Range<u32>) -> Option<u32> {
    const NEAR_STACK: u32 = 1 << 20;
    (RAM_BASE + RAM_SIZE / 2..RAM_BASE + RAM_SIZE)
        .step_by(PAGE)
        .filter(|a| a.abs_diff(sp) > NEAR_STACK && !code.contains(a))
        .find(|&a| {
            mem.slice(a, PAGE as u32)
                .is_some_and(|b| b.iter().all(|&x| x == 0))
        })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn floats_change_together_integers_alone_pointers_never() {
        let mut mem = Mem::default();
        let base = 0x08D0_0000;
        let words = [0u32, 0x3F80_0000, 5, 0x0900_0000];
        for (i, w) in words.iter().enumerate() {
            mem.set_base(offset(base, 4).unwrap() + 4 * i, &w.to_le_bytes());
        }
        let read = |size, float| Read { size, float };
        let reads = BTreeMap::from([
            (base, read(4, true)),
            (base + 4, read(4, false)), // 1.0 loaded with lw
            (base + 8, read(1, false)),
            (base + 12, read(4, false)),
        ]);
        let all = variants(&reads, &mem, None);
        let f = |v: f32| v.to_bits();
        assert_eq!(all[0].0, [(base, 4, f(0.5)), (base + 4, 4, f(2.0))]);
        assert_eq!(all[2].0, [(base, 4, f(-1.0)), (base + 4, 4, f(1.375))]);
        assert_eq!(
            all[4..],
            [6, 2, 0xFF].map(|v| Variant(vec![(base + 8, 1, v)]))
        );

        // The null word, had it been loaded as an integer, is the only one that turns into a pointer.
        let null = BTreeMap::from([(base, read(4, false)), (base + 8, read(4, false))]);
        let page = blank_page(&mem, 0, 0..0).unwrap();
        let pointers = variants(&null, &mem, Some(page));
        let to_page = pointers.iter().filter(|v| v.0[0].2 == page).count();
        assert_eq!((to_page, pointers.len()), (1, 7));

        let old = all[4].apply(&mut mem);
        assert_eq!(value(&mem, base + 8, 4), 6);
        old.apply(&mut mem);
        assert_eq!(value(&mem, base + 8, 4), 5);
    }
}
