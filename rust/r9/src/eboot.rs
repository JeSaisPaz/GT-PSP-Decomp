//! The original executable: relocated code, function extents, imports and data lookup.
use crate::cpu::Unit;
use crate::decode::{K, Op, decode_all};
use crate::hle::Import;
use memchr::memmem;
use serde::Deserialize;
use std::collections::{BTreeMap, HashMap};
use std::ops::Range;
use std::path::Path;

pub const LOAD: u32 = 0x0880_4000;

pub type Res<T> = Result<T, String>;

pub fn read(path: impl AsRef<Path>) -> Res<Vec<u8>> {
    let path = path.as_ref();
    std::fs::read(path).map_err(|e| format!("{}: {e}", path.display()))
}

pub fn u32_at(data: &[u8], at: usize) -> u32 {
    u32::from_le_bytes(data[at..at + 4].try_into().unwrap())
}

pub fn u16_at(data: &[u8], at: usize) -> u16 {
    u16::from_le_bytes(data[at..at + 2].try_into().unwrap())
}

pub struct Section {
    pub name: String,
    pub kind: u32,
    pub flags: u32,
    pub address: u32,
    pub offset: usize,
    pub size: usize,
    pub link: usize,
    pub info: usize,
    pub align: u32,
}

pub fn sections(elf: &[u8]) -> Vec<Section> {
    let (table, entry, count, names) = (
        u32_at(elf, 0x20) as usize,
        u16_at(elf, 0x2E) as usize,
        u16_at(elf, 0x30) as usize,
        u16_at(elf, 0x32) as usize,
    );
    let word = |i: usize, field: usize| u32_at(elf, table + i * entry + field * 4);
    let strings = word(names, 4) as usize;
    (0..count)
        .map(|i| Section {
            name: c_string(elf, strings + word(i, 0) as usize),
            kind: word(i, 1),
            flags: word(i, 2),
            address: word(i, 3),
            offset: word(i, 4) as usize,
            size: word(i, 5) as usize,
            link: word(i, 6) as usize,
            info: word(i, 7) as usize,
            align: word(i, 8).max(1),
        })
        .collect()
}

pub fn c_string(data: &[u8], at: usize) -> String {
    let end = memchr::memchr(0, &data[at..]).map_or(data.len(), |n| at + n);
    String::from_utf8_lossy(&data[at..end]).into_owned()
}

struct Segment {
    offset: usize,
    vaddr: u32,
    file_size: usize,
}

pub struct Eboot {
    file: Vec<u8>,
    segments: Vec<Segment>,
    pub code: Unit,
    /// Relocated code words, as the game runs them.
    words: Vec<u32>,
    pub imports: Vec<Import>,
    pub import_by_name: HashMap<String, u32>,
    /// ELF address -> size.
    functions: BTreeMap<u32, u32>,
    /// Runtime addresses stored in relocated data words (jump tables, vtables), sorted.
    code_pointers: Vec<u32>,
    /// Where the game keeps its variables (.data, .bss and their like).
    variables: Vec<Range<u32>>,
}

#[derive(Deserialize)]
struct ImportRow {
    lib: String,
    nid: u32,
    name: String,
    stub_ram: u32,
}

#[derive(Deserialize)]
struct FunctionRow {
    addr: String,
    size: u32,
}

const PSP_REL: u32 = 0x7000_00A0;

impl Eboot {
    pub fn load(root: &Path) -> Res<Eboot> {
        let file = read(root.join("build/EBOOT.dec.BIN"))?;
        let (table, entry, count) = (
            u32_at(&file, 0x1C) as usize,
            u16_at(&file, 0x2A) as usize,
            u16_at(&file, 0x2C) as usize,
        );
        let segments: Vec<Segment> = (0..count)
            .map(|i| table + i * entry)
            .map(|p| Segment {
                offset: u32_at(&file, p + 4) as usize,
                vaddr: u32_at(&file, p + 8),
                // Only PT_LOAD has contents to look up; relocations still count every segment.
                file_size: if u32_at(&file, p) == 1 {
                    u32_at(&file, p + 16) as usize
                } else {
                    0
                },
            })
            .collect();
        let code_end = sections(&file)
            .iter()
            .filter(|s| s.name == ".sceStub.text")
            .map(|s| s.offset + s.size)
            .next();
        let code_end = code_end.ok_or("EBOOT has no .sceStub.text")? - segments[0].offset;

        const WRITABLE: u32 = 1;
        let mut variables: Vec<Range<u32>> = Vec::new();
        for s in sections(&file).iter().filter(|s| s.flags & WRITABLE != 0) {
            let start = LOAD + s.address;
            variables.push(start..start + s.size as u32);
        }
        let (words, code_pointers) = relocate(&file, &segments, code_end)?;
        let mut ops = decode_all(words.iter().copied(), LOAD);
        let rows: Vec<ImportRow> =
            serde_json::from_slice(&read(root.join("tools/trace/imports.json"))?)
                .map_err(|e| e.to_string())?;
        let mut imports = Vec::new();
        let mut import_by_name = HashMap::new();
        for row in rows {
            let slot = (row.stub_ram - LOAD) as usize / 4;
            ops[slot] = Op {
                k: K::Import,
                a: 0,
                b: 0,
                c: 0,
                imm: imports.len() as u32,
            };
            imports.push(Import::new(&row.lib, row.nid, &row.name));
            import_by_name.insert(row.name, row.stub_ram);
        }
        let mut functions = BTreeMap::new();
        let text = read(root.join("decomp/functions.jsonl"))?;
        for line in text.split(|&b| b == b'\n').filter(|l| !l.is_empty()) {
            let row: FunctionRow =
                serde_json::from_slice(line).map_err(|e| format!("functions.jsonl: {e}"))?;
            functions.insert(crate::hex(&row.addr)?, row.size);
        }
        let len = ops.len();
        Ok(Eboot {
            file,
            segments,
            code: Unit {
                side: None,
                base: LOAD,
                len,
                ops,
                labels: Vec::new(),
            },
            words,
            imports,
            import_by_name,
            functions,
            code_pointers,
            variables,
        })
    }

    /// Whether the game may have written the word itself: one of its globals.
    pub fn is_global(&self, address: u32) -> bool {
        self.variables.iter().any(|r| r.contains(&address))
    }

    /// Code and constants: a rewrite may hold their values itself.
    pub fn is_constant(&self, address: u32) -> bool {
        let end = self.variables.iter().map(|r| r.end).max().unwrap_or(LOAD);
        address < end && !self.is_global(address)
    }

    /// Size of the function at an ELF address; an entry inside a function gets what is left up
    /// to the next one.
    pub fn function_size(&self, addr: u32) -> Res<u32> {
        match self.functions.range(addr..).next() {
            Some((&a, &size)) if a == addr => Ok(size),
            Some((&next, _)) => Ok(next - addr),
            None => Err(format!("size not found for 0x{addr:08x}")),
        }
    }

    pub fn words_at(&self, runtime: u32, count: usize) -> Res<&[u32]> {
        let at = (runtime.wrapping_sub(LOAD) / 4) as usize;
        self.words
            .get(at..at + count)
            .ok_or_else(|| format!("0x{runtime:08x} is not EBOOT code"))
    }

    /// Code addresses stored in relocated data that fall inside a function (its switch cases).
    pub fn pointers_into(&self, lo: u32, hi: u32) -> &[u32] {
        let at = |v| self.code_pointers.partition_point(|&p| p < v);
        &self.code_pointers[at(lo)..at(hi)]
    }

    /// An entry that is exactly `j T; nop` is a call of T.
    pub fn follow_jump_thunks(&self, mut target: u32) -> u32 {
        for _ in 0..4 {
            let at = ((target & 0x1FFF_FFFF).wrapping_sub(LOAD) >> 2) as usize;
            let Some(&[jump, 0]) = self.words.get(at..at + 2) else {
                break;
            };
            if jump >> 26 != 2 {
                break;
            }
            target = target.wrapping_add(4) & 0xF000_0000 | (jump & 0x03FF_FFFF) << 2;
        }
        target
    }

    /// Runtime address of the only place the image holds `blob`: the whole string when it has a
    /// NUL, else the longest prefix (4 to 256 bytes) found anywhere.
    pub fn find_data(&self, blob: &[u8]) -> Option<u32> {
        let whole = blob.contains(&0);
        if blob.is_empty() || !whole && blob.len() < 4 {
            return None;
        }
        let needle = if whole { blob } else { &blob[..4] };
        let (mut best, mut found) = (0, None);
        for seg in &self.segments {
            let data = &self.file[seg.offset..seg.offset + seg.file_size];
            // find_iter skips overlapping matches; restart after each hit instead.
            let finder = memmem::Finder::new(needle);
            let mut from = 0;
            while let Some(n) = finder.find(&data[from..]) {
                let at = from + n;
                from = at + 1;
                let len = blob
                    .iter()
                    .zip(&data[at..])
                    .take(256)
                    .take_while(|(a, b)| a == b)
                    .count();
                if whole && found.is_some() {
                    return None;
                } else if !whole && len == best {
                    found = Some(None);
                } else if len > best {
                    best = len;
                    found = Some(Some(LOAD + seg.vaddr + at as u32));
                }
            }
        }
        found.flatten()
    }
}

/// Applies the PRX relocations to the code, and collects relocated words that point into it.
fn relocate(file: &[u8], segments: &[Segment], code_end: usize) -> Res<(Vec<u32>, Vec<u32>)> {
    let code_segment = &segments[0];
    if code_segment.vaddr != 0 {
        return Err("EBOOT code segment is not at 0".into());
    }
    let original: Vec<u32> = (0..code_end / 4)
        .map(|i| u32_at(file, code_segment.offset + i * 4))
        .collect();
    let mut words = original.clone();
    let mut pointers = Vec::new();
    for section in sections(file).iter().filter(|s| s.kind == PSP_REL) {
        let rels: Vec<(u32, u32)> = (0..section.size / 8)
            .map(|i| section.offset + i * 8)
            .map(|p| (u32_at(file, p), u32_at(file, p + 4)))
            .collect();
        for (i, &(offset, info)) in rels.iter().enumerate() {
            let (kind, patched, target) = (info & 0xF, info >> 8 & 0xFF, info >> 16 & 0xFF);
            let (Some(patched_segment), Some(target_segment)) = (
                segments.get(patched as usize),
                segments.get(target as usize),
            ) else {
                return Err(format!("bad relocation in {}", section.name));
            };
            let to = LOAD + target_segment.vaddr;
            if kind == 2 && offset as usize + 4 <= patched_segment.file_size {
                let value = u32_at(file, patched_segment.offset + offset as usize).wrapping_add(to);
                if value & 3 == 0 && (value.wrapping_sub(LOAD) as usize) < code_end {
                    pointers.push(value);
                }
            }
            let at = offset as usize / 4;
            if patched != 0 || at >= words.len() {
                continue;
            }
            let op = original[at];
            words[at] = match kind {
                2 => op.wrapping_add(to),
                4 => op & 0xFC00_0000 | (op & 0x03FF_FFFF).wrapping_add(to >> 2) & 0x03FF_FFFF,
                5 => {
                    let low = rels[i + 1..]
                        .iter()
                        .find(|r| r.1 & 0xF == 6 && r.1 >> 8 == info >> 8);
                    let &(low, _) = low.ok_or("HI16 relocation without LO16")?;
                    let value = (op << 16)
                        .wrapping_add(
                            u32_at(file, code_segment.offset + low as usize) as u16 as i16 as u32,
                        )
                        .wrapping_add(to);
                    op & 0xFFFF_0000 | value.wrapping_add(0x8000) >> 16
                }
                6 => op & 0xFFFF_0000 | op.wrapping_add(to) & 0xFFFF,
                _ => return Err(format!("relocation type {kind} in {}", section.name)),
            };
        }
    }
    pointers.sort_unstable();
    pointers.dedup();
    Ok((words, pointers))
}

#[cfg(test)]
impl Eboot {
    /// Code words at `LOAD`; the listed word indices are import stubs.
    pub fn for_test(words: &[u32], imports: &[(usize, Import)]) -> Eboot {
        let mut ops = decode_all(words.iter().copied(), LOAD);
        for (n, &(at, _)) in imports.iter().enumerate() {
            ops[at] = Op {
                k: K::Import,
                a: 0,
                b: 0,
                c: 0,
                imm: n as u32,
            };
        }
        Eboot {
            file: Vec::new(),
            segments: Vec::new(),
            code: Unit {
                side: None,
                base: LOAD,
                len: ops.len(),
                ops,
                labels: Vec::new(),
            },
            words: words.to_vec(),
            imports: imports.iter().map(|i| i.1).collect(),
            import_by_name: HashMap::new(),
            functions: BTreeMap::new(),
            code_pointers: Vec::new(),
            variables: Vec::new(),
        }
    }

    /// An image whose only segment holds `data` at ELF address 0.
    pub fn with_data(data: &[u8]) -> Eboot {
        let segments = vec![Segment {
            offset: 0,
            vaddr: 0,
            file_size: data.len(),
        }];
        Eboot {
            file: data.to_vec(),
            segments,
            ..Eboot::for_test(&[], &[])
        }
    }
}
