//! Recorded machine states: registers plus the pages that differ from a shared baseline.
use crate::cpu::Regs;
use crate::eboot::{Res, read, u32_at};
use crate::mem::{IMAGE_SIZE, PAGE, RAM_BASE, RAM_SIZE, VRAM_BASE, VRAM_SIZE};
use flate2::{Decompress, FlushDecompress};
use std::path::{Path, PathBuf};

const VRAM_PAGES: u32 = VRAM_SIZE / PAGE as u32;
const RAM_PAGES: u32 = RAM_SIZE / PAGE as u32;
/// magic, address, version, 32 GPR, hi, lo, pc, fcr31, 32 FPR, 128 VFPU, 16 VFPU control,
/// thread id, thread name.
const HEADER: usize = 8 + 8 + 4 * (32 + 4 + 32 + 128 + 16 + 1) + 64;

fn inflate(data: &[u8], magic: &[u8; 8], hint: usize, name: &Path) -> Res<Vec<u8>> {
    let bad = |what: &str| format!("{}: {what}", name.display());
    let packed = data.strip_prefix(magic).ok_or_else(|| bad("wrong magic"))?;
    let mut out = Vec::with_capacity(hint);
    let mut z = Decompress::new(true);
    loop {
        let used = z.total_in() as usize;
        let status = z
            .decompress_vec(&packed[used..], &mut out, FlushDecompress::Finish)
            .map_err(|e| bad(&e.to_string()))?;
        match status {
            flate2::Status::StreamEnd => return Ok(out),
            _ if out.len() == out.capacity() => out.reserve(out.capacity()),
            _ => return Err(bad("truncated")),
        }
    }
}

/// The image all contexts of a capture directory are relative to, VRAM first.
pub fn load_baseline(dir: &Path) -> Res<Box<[u8]>> {
    let path = dir.join("_base.z");
    let raw = inflate(&read(&path)?, b"GTDBASE1", IMAGE_SIZE, &path)?;
    if raw.len() != IMAGE_SIZE {
        return Err(format!("{}: wrong size", path.display()));
    }
    // The file holds RAM first.
    Ok([&raw[RAM_SIZE as usize..], &raw[..RAM_SIZE as usize]]
        .concat()
        .into())
}

pub struct Context {
    pub regs: Regs,
    raw: Vec<u8>,
}

impl Context {
    pub fn load(path: &Path) -> Res<Context> {
        let file = read(path)?;
        let raw = inflate(&file, b"GTDCTX01", file.len() * 5, path)?;
        let count = if raw.len() < HEADER + 4 {
            u32::MAX
        } else {
            u32_at(&raw, HEADER)
        };
        if (raw.len() as u64) < (HEADER + 4) as u64 + count as u64 * (8 + PAGE as u64) {
            return Err(format!("{}: truncated", path.display()));
        }
        let word = |i: usize| u32_at(&raw, 16 + i * 4);
        let mut regs = Regs::ZERO;
        (1..32).for_each(|i| regs.set(i as u8, word(i)));
        (regs.hi, regs.lo, regs.pc, regs.fcr31) = (word(32), word(33), word(34), word(35));
        regs.fpr = std::array::from_fn(|i| word(36 + i));
        regs.vfpu = std::array::from_fn(|i| word(68 + i));
        regs.vfpu_ctrl = std::array::from_fn(|i| word(196 + i));
        Ok(Context { regs, raw })
    }

    /// (image offset, contents) of every changed page.
    pub fn pages(&self) -> impl Iterator<Item = (usize, &[u8])> {
        self.raw[HEADER + 4..]
            .as_chunks::<{ 8 + PAGE }>()
            .0
            .iter()
            .take(u32_at(&self.raw, HEADER) as usize)
            .map(|rec| {
                let (region, index) = (u32_at(rec, 0), u32_at(rec, 4));
                let page = if region == 0 {
                    VRAM_PAGES + index % RAM_PAGES
                } else {
                    index % VRAM_PAGES
                };
                (page as usize * PAGE, &rec[8..])
            })
    }
}

/// Numbered `*.bin` files of a directory, in capture order.
pub fn list(dir: &Path) -> Vec<PathBuf> {
    let mut files: Vec<(u32, PathBuf)> = std::fs::read_dir(dir)
        .into_iter()
        .flatten()
        .flatten()
        .map(|e| e.path())
        .filter(|p| p.extension().is_some_and(|e| e == "bin"))
        .map(|p| {
            (
                p.file_stem()
                    .and_then(|s| s.to_str()?.parse().ok())
                    .unwrap_or(u32::MAX),
                p,
            )
        })
        .collect();
    files.sort();
    files.into_iter().map(|(_, p)| p).collect()
}

pub struct Rng(pub u64);

impl Rng {
    fn next(&mut self) -> u64 {
        self.0 = self.0.wrapping_add(0x9e37_79b9_7f4a_7c15);
        let mut z = self.0;
        z = (z ^ z >> 30).wrapping_mul(0xbf58_476d_1ce4_e5b9);
        z = (z ^ z >> 27).wrapping_mul(0x94d0_49bb_1331_11eb);
        z ^ z >> 31
    }
    pub fn below(&mut self, n: usize) -> usize {
        (self.next() % n as u64) as usize
    }
}

const BOUNDARY: [u32; 26] = [
    0,
    1,
    2,
    3,
    7,
    15,
    31,
    32,
    33,
    63,
    64,
    127,
    128,
    255,
    256,
    511,
    512,
    1023,
    1024,
    2047,
    2048,
    4095,
    4096,
    0x7FFF_FFFF,
    0x8000_0000,
    0xFFFF_FFFF,
];

/// Mutates one or two scalar arguments, or up to four bytes behind a pointer argument.
/// Returns the changed (image offset, byte)s. The sequence is fixed per function and index:
/// results must stay comparable between harness versions.
pub fn fuzz(regs: &mut Regs, function: u32, index: u32) -> Vec<(usize, u8)> {
    let mut rng =
        Rng((function as u64) << 32 ^ (index as u64 + 1).wrapping_mul(0x9e37_79b9_7f4a_7c15));
    if rng.0 == 0 {
        rng.0 = 1;
    }
    let region = |v: u32| {
        let c = v & 0x1FFF_FFFF;
        if c.wrapping_sub(RAM_BASE) < RAM_SIZE {
            Some(((c - RAM_BASE + VRAM_SIZE) as usize, IMAGE_SIZE))
        } else if c.wrapping_sub(VRAM_BASE) < VRAM_SIZE {
            Some(((c - VRAM_BASE) as usize, VRAM_SIZE as usize))
        } else {
            None
        }
    };
    let next_arg = |r: u8| 4 + (r - 3) % 4;
    let mode = rng.next() % 4;
    if mode != 2 {
        let first = 4 + rng.below(4) as u8;
        let scalar = std::iter::successors(Some(first), |&r| Some(next_arg(r)))
            .take(4)
            .find(|&r| region(regs.get(r)).is_none());
        if let Some(r) = scalar {
            match mode {
                1 => regs.set(r, (rng.next() >> 8) as u32 & 0xFFFF),
                0 => regs.set(r, BOUNDARY[rng.below(26)]),
                _ => {
                    regs.set(r, BOUNDARY[rng.below(26)]);
                    let second = 4 + rng.below(4) as u8;
                    if region(regs.get(second)).is_none() {
                        regs.set(second, BOUNDARY[rng.below(26)]);
                    }
                }
            }
            return Vec::new();
        }
    }
    let mut r = 4 + rng.below(4) as u8;
    for _ in 0..4 {
        if let Some((at, end)) = region(regs.get(r)) {
            let limit = 64.min(PAGE - at % PAGE).min(end - at);
            let count = 1 + rng.below(4);
            return (0..count.min(limit))
                .map(|_| (at + rng.below(limit), rng.next() as u8))
                .collect();
        }
        r = next_arg(r);
    }
    let value = rng.next() as u32;
    if region(regs.get(4)).is_none() {
        regs.set(4, value & 0xFF);
    }
    Vec::new()
}
