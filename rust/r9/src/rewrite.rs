//! Compiles a rewrite with psp-gcc (cached) and links it in memory at a fixed address.
use crate::eboot::{Eboot, LOAD, Res, c_string, read, sections, u32_at};
use sha2::{Digest, Sha256};
use std::collections::{BTreeMap, HashMap, HashSet};
use std::path::{Path, PathBuf};
use std::process::Command;
use std::sync::Mutex;

/// Where rewrites run: free game RAM, outside every EBOOT address.
pub const BASE: u32 = 0x0920_0000;
/// `PSPGCC`, else the pspdev install under the home folder.
fn pspgcc() -> String {
    std::env::var("PSPGCC").unwrap_or_else(|_| {
        format!("{}/pspdev/bin/psp-gcc", std::env::var("HOME").unwrap_or_default())
    })
}

const FLAGS: &[&str] = &[
    "-std=gnu89",
    "-O2",
    "-G0",
    "-fno-strict-aliasing",
    "-fno-delete-null-pointer-checks",
    "-fno-builtin",
    "-fno-tree-loop-distribute-patterns",
    "-mno-abicalls",
    "-fno-pic",
    "-fno-jump-tables",
];

type Hash = [u8; 32];

pub struct Compiler {
    root: PathBuf,
    cache: PathBuf,
    /// ELF addresses of functions whose original tail-calls (config/sibcall_functions.txt).
    sibcalls: HashSet<u32>,
    symbols: HashMap<String, u32>,
    /// Contents hash of headers and names of include folders, read once per run.
    hashes: Mutex<HashMap<PathBuf, Hash>>,
}

#[derive(Clone)]
pub struct Linked {
    /// Text, rodata, data and bss as loaded at `BASE`.
    pub image: Vec<u8>,
    pub text_len: usize,
    /// End of the executable segment (text and rodata).
    pub code_len: usize,
    pub entry: u32,
    pub entry_name: String,
}

impl Compiler {
    pub fn new(root: &Path, work: &Path, eboot: &Eboot) -> Res<Compiler> {
        let text = |p: PathBuf| read(p).map(|b| String::from_utf8_lossy(&b).into_owned());
        let sibcalls = text(root.join("config/sibcall_functions.txt"))?
            .lines()
            .map(|l| l.split('#').next().unwrap().trim())
            .filter(|l| !l.is_empty())
            .map(crate::hex)
            .collect::<Res<_>>()?;
        // Later entries win: decomp names, then rewrite names, then imports.
        let mut symbols = HashMap::from(
            [
                ("memcpy", 0x0037_5A88),
                ("memset", 0x0033_2018),
                ("memcmp", 0x0033_2170),
            ]
            .map(|(n, a)| (n.to_owned(), LOAD + a)),
        );
        for file in ["symmap.txt", "rewrite_syms.txt"] {
            for line in text(work.join(file))?.lines() {
                if let Some((name, addr)) = line.split_once(' ')
                    && let Ok(addr) = crate::hex(addr.trim())
                {
                    symbols.insert(name.to_owned(), addr);
                }
            }
        }
        symbols.extend(eboot.import_by_name.iter().map(|(n, &a)| (n.clone(), a)));
        let cache = work.join("objcache");
        std::fs::create_dir_all(&cache).map_err(|e| format!("{}: {e}", cache.display()))?;
        Ok(Compiler {
            root: root.to_owned(),
            cache,
            sibcalls,
            symbols,
            hashes: Mutex::default(),
        })
    }

    pub fn build(&self, source: &Path, function: &str, addr: u32, eboot: &Eboot) -> Res<Linked> {
        let object = self.compile(source, addr)?;
        link(&object, function, |name| self.resolve(name), eboot)
    }

    fn resolve(&self, name: &str) -> Option<u32> {
        self.symbols.get(name).copied().or_else(|| {
            let hex = name.get(name.len().checked_sub(9)?..)?.strip_prefix('_')?;
            Some(LOAD.wrapping_add(crate::hex(hex).ok()?))
        })
    }

    fn hash_file(&self, path: &Path) -> Option<Hash> {
        if let Some(h) = self.hashes.lock().unwrap().get(path) {
            return Some(*h);
        }
        let hash = Sha256::digest(std::fs::read(path).ok()?).into();
        self.hashes.lock().unwrap().insert(path.to_owned(), hash);
        Some(hash)
    }

    /// Names in an include folder: a new header can shadow the one a cached object used.
    fn hash_folder(&self, path: &Path) -> Hash {
        if let Some(h) = self.hashes.lock().unwrap().get(path) {
            return *h;
        }
        let entries = std::fs::read_dir(path)
            .into_iter()
            .flatten()
            .flatten()
            .map(|e| e.file_name().into_encoded_bytes());
        let mut names: Vec<Vec<u8>> = entries.filter(|n| n.ends_with(b".h")).collect();
        names.sort_unstable();
        let hash = Sha256::digest(names.join(&b'\n')).into();
        self.hashes.lock().unwrap().insert(path.to_owned(), hash);
        hash
    }

    /// The object file, from the cache when the source, every header it read and the flags are
    /// unchanged. An entry is `<key>.d` (header list with hashes) and `<object hash>.o`.
    fn compile(&self, source: &Path, addr: u32) -> Res<Vec<u8>> {
        let path = self.root.join(source);
        let text = read(&path)?;
        let folder = path
            .parent()
            .unwrap()
            .canonicalize()
            .map_err(|e| e.to_string())?;
        let include = self.root.join("rewrite/include");
        let has = |tag: &[u8]| memchr::memmem::find(&text, tag).is_some();
        let mut flags = FLAGS.to_vec();
        // 16-byte frames like the EBOOT's (callees use lv.q/sv.q on stack locals); a file whose
        // layout must reproduce stale stack bytes opts out with `gt-stack8: <why>`.
        if !has(b"gt-stack8:") {
            flags.push("-mpreferred-stack-boundary=4");
        }
        // Calls keep a frame like the EBOOT's `jal` sites, so callees run at the original's stack
        // positions, except where the original itself tail-calls.
        if !self.sibcalls.contains(&addr) {
            flags.push("-fno-optimize-sibling-calls");
        }

        let mut key = Sha256::new();
        // Paths are part of the key: `__FILE__` and quoted includes depend on them.
        key.update(source.as_os_str().as_encoded_bytes());
        key.update(flags.join(" "));
        key.update(self.hash_folder(&folder));
        key.update(self.hash_folder(&include));
        key.update(&text);
        let key: String = key
            .finalize()
            .iter()
            .take(16)
            .map(|b| format!("{b:02x}"))
            .collect();
        let entry = self.cache.join(&key[..2]);
        let (deps_path, object_path) = (
            entry.join(format!("{key}.d")),
            entry.join(format!("{key}.o")),
        );
        if let Ok(deps) = std::fs::read_to_string(&deps_path)
            && deps.lines().all(|l| {
                l.split_once(' ').is_some_and(|(h, p)| {
                    self.hash_file(&self.root.join(p))
                        .is_some_and(|now| hex_hash(&now) == h)
                })
            })
            && let Ok(object) = std::fs::read(&object_path)
        {
            return Ok(object);
        }

        std::fs::create_dir_all(&entry).map_err(|e| e.to_string())?;
        let tmp = entry.join(format!(
            "{key}.{}.{:?}",
            std::process::id(),
            std::thread::current().id()
        ));
        let (tmp_o, tmp_d) = (tmp.with_extension("o"), tmp.with_extension("d"));
        let out = Command::new(pspgcc())
            .current_dir(&self.root)
            .args(&flags)
            .arg("-pipe")
            .arg("-I")
            .arg(&folder)
            .arg("-I")
            .arg(&include)
            .arg("-MD")
            .arg("-MF")
            .arg(&tmp_d)
            .arg("-c")
            .arg(source)
            .arg("-o")
            .arg(&tmp_o)
            .output()
            .map_err(|e| format!("psp-gcc: {e}"))?;
        if !out.status.success() {
            let _ = std::fs::remove_file(&tmp_d);
            return Err(format!(
                "psp-gcc failed: {}",
                String::from_utf8_lossy(&out.stderr).trim()
            ));
        }
        let object = read(&tmp_o)?;
        let rule = String::from_utf8(read(&tmp_d)?)
            .map_err(|e| e.to_string())?
            .replace("\\\n", " ");
        let headers = rule.split_once(": ").map_or("", |r| r.1).split_whitespace();
        let mut deps = String::new();
        for path in headers {
            // Relative to the worktree, so worktrees share entries for identical trees.
            let path = Path::new(path);
            let hash = self
                .hash_file(&self.root.join(path))
                .ok_or_else(|| format!("{}: vanished", path.display()))?;
            let path = path.strip_prefix(&self.root).unwrap_or(path);
            deps += &format!("{} {}\n", hex_hash(&hash), path.display());
        }
        std::fs::write(&tmp_d, deps).map_err(|e| e.to_string())?;
        // Object first: a readable .d means the .o is complete.
        std::fs::rename(&tmp_o, &object_path)
            .and_then(|()| std::fs::rename(&tmp_d, &deps_path))
            .map_err(|e| e.to_string())?;
        Ok(object)
    }
}

fn hex_hash(h: &Hash) -> String {
    h.iter().map(|b| format!("{b:02x}")).collect()
}

struct Symbol {
    name: String,
    value: u32,
    size: u32,
    binding: u8,
    section: u16,
}

const SHN_UNDEF: u16 = 0;
const SHN_COMMON: u16 = 0xFFF2;
const SHF_ALLOC: u32 = 2;
const SHT_NOBITS: u32 = 8;
const SHT_REL: u32 = 9;

fn align(at: u32, to: u32) -> u32 {
    at.next_multiple_of(to)
}

fn link(
    object: &[u8],
    function: &str,
    resolve: impl Fn(&str) -> Option<u32>,
    eboot: &Eboot,
) -> Res<Linked> {
    let secs = sections(object);
    let symtab = secs
        .iter()
        .find(|s| s.kind == 2)
        .ok_or("rewrite object has no symbols")?;
    let strings = secs[symtab.link].offset;
    let symbols: Vec<Symbol> = (symtab.offset..symtab.offset + symtab.size)
        .step_by(16)
        .map(|p| Symbol {
            name: c_string(object, strings + u32_at(object, p) as usize),
            value: u32_at(object, p + 4),
            size: u32_at(object, p + 8),
            binding: object[p + 12] >> 4,
            section: u16::from_le_bytes([object[p + 14], object[p + 15]]),
        })
        .collect();

    // Output order: text, rodata, data, bss. Everything else is metadata.
    let class = |name: &str| {
        let is = |p: &str| name == p || name.strip_prefix(p).is_some_and(|r| r.starts_with('.'));
        [".text", ".rodata", ".data", ".bss"]
            .iter()
            .position(|p| is(p))
            .or(is(".sdata").then_some(2))
            .or(is(".sbss").then_some(3))
    };
    let mut address: Vec<Option<u32>> = vec![None; secs.len()];
    let mut at = BASE;
    let mut ends = [BASE; 4];
    let mut rodata = 0;
    for (output, end) in ends.iter_mut().enumerate() {
        let mut members: Vec<usize> = (0..secs.len())
            .filter(|&i| secs[i].flags & SHF_ALLOC != 0 && class(&secs[i].name) == Some(output))
            .collect();
        members.sort_by_key(|&i| secs[i].name.matches('.').count() > 1); // plain name first
        at = align(
            at,
            members.iter().map(|&i| secs[i].align).max().unwrap_or(1),
        );
        if output == 1 {
            rodata = at;
        }
        for i in members {
            at = align(at, secs[i].align);
            address[i] = Some(at);
            at += secs[i].size as u32;
        }
        *end = at;
    }
    let mut common = BTreeMap::new();
    for (i, s) in symbols
        .iter()
        .enumerate()
        .filter(|(_, s)| s.section == SHN_COMMON)
    {
        at = align(at, s.value.max(1)); // st_value is the alignment
        common.insert(i, at);
        at += s.size;
    }

    let mut missing = Vec::new();
    let mut value = Vec::with_capacity(symbols.len());
    for (i, s) in symbols.iter().enumerate() {
        value.push(match s.section {
            SHN_UNDEF if s.name.is_empty() => 0,
            SHN_UNDEF => resolve(&s.name).unwrap_or_else(|| {
                missing.push(s.name.as_str());
                0
            }),
            SHN_COMMON => common[&i],
            n => address.get(n as usize).copied().flatten().unwrap_or(0) + s.value,
        });
    }
    if !missing.is_empty() {
        missing.sort_unstable();
        return Err(format!("unresolved symbols: {missing:?}"));
    }

    let mut image = vec![0u8; (at - BASE) as usize];
    for (s, a) in secs.iter().zip(&address) {
        if let Some(a) = a
            && s.kind != SHT_NOBITS
        {
            let to = (a - BASE) as usize;
            image[to..to + s.size].copy_from_slice(&object[s.offset..s.offset + s.size]);
        }
    }
    let mut data_refs = Vec::new();
    for rel in secs.iter().filter(|s| s.kind == SHT_REL) {
        let Some(section) = address[rel.info] else {
            continue;
        };
        let rels: Vec<Rel> = (rel.offset..rel.offset + rel.size)
            .step_by(8)
            .map(|p| (u32_at(object, p), u32_at(object, p + 4)))
            .map(|(offset, info)| Rel {
                at: (section - BASE + offset) as usize,
                kind: info & 0xFF,
                symbol: (info >> 8) as usize,
            })
            .collect();
        relocate(&mut image, &rels, &value)?;
        if secs[rel.info].name == ".text" {
            data_refs = rels;
        }
    }
    data_refs.retain(|r| {
        // Float constants (.rodata.cst*) are values the original builds in registers, not data
        // it points at.
        secs.get(symbols[r.symbol].section as usize)
            .is_some_and(|s| class(&s.name) == Some(1) && !s.name.starts_with(".rodata.cst"))
    });
    let rodata = (rodata - BASE) as usize..(ends[1] - BASE) as usize;
    redirect_data(&mut image, &data_refs, rodata, eboot)?;

    let entry = (0..symbols.len())
        .filter(|&i| {
            symbols[i].binding == 1
                && secs
                    .get(symbols[i].section as usize)
                    .is_some_and(|s| class(&s.name) == Some(0))
        })
        // The function is named after its file; some files name it otherwise.
        .min_by_key(|&i| (symbols[i].name != function, &symbols[i].name))
        .ok_or("rewrite object has no text symbol")?;
    Ok(Linked {
        image,
        text_len: (ends[0] - BASE) as usize,
        code_len: (ends[1] - BASE) as usize,
        entry: value[entry],
        entry_name: symbols[entry].name.clone(),
    })
}

struct Rel {
    /// Offset in the linked image.
    at: usize,
    kind: u32,
    symbol: usize,
}

const R_32: u32 = 2;
const R_26: u32 = 4;
const R_HI16: u32 = 5;
const R_LO16: u32 = 6;

fn put(image: &mut [u8], at: usize, word: u32) {
    image[at..at + 4].copy_from_slice(&word.to_le_bytes());
}

fn relocate(image: &mut [u8], rels: &[Rel], value: &[u32]) -> Res<()> {
    let words: Vec<u32> = rels.iter().map(|r| u32_at(image, r.at)).collect();
    let low = |w: u32| w as u16 as i16 as u32;
    for (i, r) in rels.iter().enumerate() {
        let (op, to) = (words[i], value[r.symbol]);
        let new = match r.kind {
            R_32 => op.wrapping_add(to),
            R_26 => op & 0xFC00_0000 | (op & 0x03FF_FFFF).wrapping_add(to >> 2) & 0x03FF_FFFF,
            R_HI16 => {
                let pair = (i + 1..rels.len())
                    .find(|&j| rels[j].kind == R_LO16 && rels[j].symbol == r.symbol);
                let addend = (op << 16).wrapping_add(low(words[pair.ok_or("HI16 without LO16")?]));
                op & 0xFFFF_0000 | addend.wrapping_add(to).wrapping_add(0x8000) >> 16
            }
            R_LO16 => op & 0xFFFF_0000 | op.wrapping_add(to) & 0xFFFF,
            kind => return Err(format!("rewrite object uses relocation type {kind}")),
        };
        put(image, r.at, new);
    }
    Ok(())
}

/// Points references to the rewrite's own literals at the EBOOT's copy of the same bytes, so
/// addresses passed to callees or stored compare equal. `rels` are the text relocations against
/// literals, in object order.
fn redirect_data(
    image: &mut [u8],
    rels: &[Rel],
    rodata: std::ops::Range<usize>,
    eboot: &Eboot,
) -> Res<()> {
    if image.len() > 0x1_0000 {
        return Err("rewrite larger than 64 KiB".into());
    }
    // BASE has no low half, so a LO16 alone names its address.
    let target = |image: &[u8], lo: &Rel| u32_at(image, lo.at) & 0xFFFF;
    // The literal each HI16 is for: the assembler puts its LO16 next in the object.
    let his: Vec<(&Rel, u32)> = (0..rels.len())
        .filter(|&i| rels[i].kind == R_HI16)
        .filter_map(|i| {
            let is_pair = |r: &&Rel| r.kind == R_LO16 && r.symbol == rels[i].symbol;
            Some((&rels[i], target(image, rels[i..].iter().find(is_pair)?)))
        })
        .collect();
    let mut moved: HashMap<u32, Option<u32>> = HashMap::new();
    let mut locate = |image: &[u8], literal: u32| {
        *moved.entry(literal).or_insert_with(|| {
            let at = literal as usize;
            if !rodata.contains(&at) {
                return None;
            }
            let blob = &image[at..rodata.end.min(at + 256)];
            let end = memchr::memchr(0, blob)
                .filter(|z| (3..=64).contains(z))
                .map_or(blob.len(), |z| z + 1);
            eboot.find_data(&blob[..end])
        })
    };
    let mut patches = Vec::new();
    for &(hi, literal) in &his {
        if let Some(new) = locate(image, literal) {
            patches.push((hi.at, new.wrapping_add(0x8000) >> 16));
        }
    }
    for lo in rels.iter().filter(|r| r.kind == R_LO16) {
        // One HI16 can serve several fields of a literal: all move with the one it names.
        let register = u32_at(image, lo.at) >> 21 & 31;
        let own = target(image, lo);
        let literal = his
            .iter()
            .filter(|(hi, _)| hi.symbol == lo.symbol && hi.at < lo.at)
            .filter(|(hi, _)| u32_at(image, hi.at) >> 16 & 31 == register)
            .max_by_key(|(hi, _)| hi.at)
            .map_or(own, |h| h.1);
        if let Some(new) = locate(image, literal) {
            patches.push((lo.at, new.wrapping_add(own).wrapping_sub(literal) & 0xFFFF));
        }
    }
    for (at, half) in patches {
        let op = u32_at(image, at);
        put(image, at, op & 0xFFFF_0000 | half);
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    /// Links `lui v0; addiu v0,v0` and `lui v0; addiu v0,v0; addiu v1,v0,+4` style references to a
    /// literal and returns the addresses the low halves form.
    fn redirected(literal: &[u8], eboot_data: &[u8]) -> [u32; 2] {
        let mut image = vec![0u8; 16];
        put(&mut image, 0, 0x3C02_0920); // lui v0, %hi(BASE + 16)
        put(&mut image, 4, 0x2443_0010); // addiu v1, v0, %lo(BASE + 16)
        put(&mut image, 8, 0x8C44_0014); // lw a0, %lo(BASE + 20)(v0)
        image.extend(literal);
        let rels = [(0, R_HI16), (4, R_LO16), (8, R_LO16)].map(|(at, kind)| Rel {
            at,
            kind,
            symbol: 1,
        });
        let end = image.len();
        redirect_data(&mut image, &rels, 16..end, &Eboot::with_data(eboot_data)).unwrap();
        let low = |at| u32_at(&image, at) as u16 as i16 as u32;
        let hi = u32_at(&image, 0) << 16;
        [hi.wrapping_add(low(4)), hi.wrapping_add(low(8))]
    }

    #[test]
    fn literals_move_to_the_eboot_copy_of_the_same_bytes() {
        let own = [BASE + 16, BASE + 20];
        let at = |a: u32| [LOAD + a, LOAD + a + 4];
        assert_eq!(redirected(b"disc0:\0", b"xxdisc0:\0"), at(2));
        // A changed string stays the rewrite's, and so does one with two candidates.
        assert_eq!(redirected(b"disc1:\0", b"xxdisc0:\0"), own);
        assert_eq!(redirected(b"disc0:\0", b"disc0:\0disc0:\0"), own);
        // Low halves are signed: past 0x8000 the high half rounds up.
        let mut far = vec![0u8; 0x9000];
        far.extend(b"disc0:\0");
        assert_eq!(redirected(b"disc0:\0", &far), at(0x9000));
        // Tables without a NUL match by their longest unique prefix.
        let table = redirected(&[1, 2, 3, 4, 5, 6], &[1, 2, 3, 4, 9, 1, 2, 3, 4, 5, 7]);
        assert_eq!(table, at(5));
    }
}
