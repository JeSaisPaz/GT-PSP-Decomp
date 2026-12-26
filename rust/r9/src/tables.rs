//! What a call compares: argument/return masks and import prototypes (work/diff/*.txt).
use crate::cpu::STACK_WINDOW;
use crate::eboot::{Res, read};
use crate::mem::Mem;
use std::collections::{HashMap, HashSet};
use std::path::Path;

/// Stack addresses are layout: anything in the function's window is only "a frame pointer".
pub fn in_frame(v: u32, entry_sp: u32) -> bool {
    entry_sp >= STACK_WINDOW && (entry_sp - STACK_WINDOW..entry_sp).contains(&v)
}

#[derive(Clone, Copy, PartialEq, Debug)]
pub enum ArgKind {
    Value,
    /// Padding register before a 64-bit pair.
    Ignore,
    CString,
    Struct(u32),
    Unknown,
}

#[derive(Clone, PartialEq, Debug)]
pub enum Pointee {
    Bytes(Vec<u8>),
    Unreadable,
}

impl Pointee {
    /// What an import reads through a pointer into the frame, copied at the call.
    pub fn capture(kind: ArgKind, addr: u32, mem: &Mem) -> Option<Pointee> {
        let bytes = match kind {
            ArgKind::Value | ArgKind::Ignore => return None,
            ArgKind::Unknown => None,
            ArgKind::CString => (1..=2048).find_map(|len| {
                let s = mem.slice(addr, len)?;
                (s.last() == Some(&0)).then(|| s.to_vec())
            }),
            ArgKind::Struct(size @ 1..=4096) => mem.slice(addr, size).map(<[u8]>::to_vec),
            ArgKind::Struct(_) => None,
        };
        Some(bytes.map_or(Pointee::Unreadable, Pointee::Bytes))
    }
}

#[derive(Clone, Debug)]
pub struct Call {
    pub target: u32,
    /// a0-a3, t0-t3, f12-f19.
    pub args: [u32; 16],
    /// Import arguments that point into the frame.
    pub pointees: Option<Box<[Option<Pointee>; 4]>>,
}

impl Call {
    pub fn pointee(&self, i: usize) -> Option<&Pointee> {
        self.pointees.as_ref()?[i].as_ref()
    }
}

#[derive(Default)]
pub struct Tables {
    argument_masks: HashMap<u32, u32>,
    return_masks: HashMap<u32, u32>,
    thunks: HashMap<u32, u32>,
    pub tail_stubs: HashSet<u32>,
    imports: HashMap<u32, Vec<ArgKind>>,
}

impl Tables {
    pub fn load(dir: &Path) -> Res<Tables> {
        let rows = |name: &str| -> Res<Vec<Vec<String>>> {
            let text =
                String::from_utf8(read(dir.join(name))?).map_err(|e| format!("{name}: {e}"))?;
            let lines = text
                .lines()
                .filter(|l| !l.starts_with('#') && !l.trim().is_empty());
            Ok(lines
                .map(|l| l.split_whitespace().map(str::to_owned).collect())
                .collect())
        };
        let pairs = |name: &str| -> Res<HashMap<u32, u32>> {
            rows(name)?
                .iter()
                .map(|r| {
                    Ok((
                        crate::hex(&r[0])?,
                        crate::hex(r.get(1).ok_or_else(|| format!("{name}: short row"))?)?,
                    ))
                })
                .collect()
        };
        let mut imports = HashMap::new();
        for row in rows("import_args.txt")? {
            let kind = |t: &String| match t.as_str() {
                "v" => ArgKind::Value,
                "-" => ArgKind::Ignore,
                "c" => ArgKind::CString,
                t => t
                    .strip_prefix("s:")
                    .and_then(|n| n.parse().ok())
                    .map_or(ArgKind::Unknown, ArgKind::Struct),
            };
            let count: usize = row
                .get(1)
                .and_then(|n| n.parse().ok())
                .ok_or("import_args.txt: bad argument count")?;
            let mut kinds: Vec<ArgKind> = row[2..].iter().take(4).map(kind).collect();
            kinds.resize(count.min(4), ArgKind::Unknown);
            imports.insert(crate::hex(&row[0])?, kinds);
        }
        Ok(Tables {
            argument_masks: pairs("argmask.txt")?,
            return_masks: pairs("retmask.txt")?,
            thunks: pairs("thunks.txt")?,
            tail_stubs: rows("tail_stubs.txt")?
                .iter()
                .map(|r| crate::hex(&r[0]))
                .collect::<Res<_>>()?,
            imports,
        })
    }

    pub fn canonical(&self, mut target: u32) -> u32 {
        for _ in 0..8 {
            match self.thunks.get(&target) {
                Some(&next) if next != target => target = next,
                _ => break,
            }
        }
        target
    }

    pub fn import_args(&self, target: u32) -> Option<&[ArgKind]> {
        self.imports.get(&self.canonical(target)).map(Vec::as_slice)
    }

    fn mask(&self, masks: &HashMap<u32, u32>, target: u32, unknown: u32) -> u32 {
        *masks
            .get(&target)
            .or_else(|| masks.get(&self.canonical(target)))
            .unwrap_or(&unknown)
    }

    /// Registers of `Call::args` the callee can read.
    pub fn argument_mask(&self, target: u32) -> u32 {
        self.mask(&self.argument_masks, target, 0xFFFF)
    }

    pub fn known_argument_mask(&self, target: u32) -> Option<u32> {
        let masks = &self.argument_masks;
        let mask = masks
            .get(&target)
            .or_else(|| masks.get(&self.canonical(target)));
        mask.copied()
    }

    /// Return registers callers can read: bit 0 v0, 1 v1, 2 f0.
    pub fn return_mask(&self, target: u32) -> u32 {
        self.mask(&self.return_masks, target, 7)
    }
}

#[cfg(test)]
impl Tables {
    pub fn with_import(stub: u32, kinds: &[ArgKind]) -> Tables {
        Tables {
            imports: HashMap::from([(stub, kinds.to_vec())]),
            ..Tables::default()
        }
    }
    pub fn with_argument_mask(target: u32, mask: u32) -> Tables {
        Tables {
            argument_masks: HashMap::from([(target, mask)]),
            ..Tables::default()
        }
    }
}
