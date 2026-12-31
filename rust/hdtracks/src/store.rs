//! The joined textures on the player's PC: `<out>/t/<32 hex>.gtt` and `<out>/index.tsv`.
//!
//! A `.gtt` is `GTHT`, u32 version 1, u32 width, u32 height, u32 levels, u32 CRC-32 of the
//! rest, then the BC7 blocks of every size, largest first, little endian. The file name is
//! the start of the SHA-256 over the joiner number, the key, the recipe line and the bytes
//! of its sources.

use std::collections::{BTreeMap, BTreeSet};
use std::fs;
use std::io::Write;
use std::path::Path;
use std::sync::atomic::{AtomicBool, AtomicUsize, Ordering};
use std::sync::{Mutex, PoisonError};

use gtcore::art::Vol;
use gtcore::job::{E_CANCELLED, Job};
use gtcore::{CoreError, Result};
use sha2::{Digest, Sha256};
use texture_compressor::{Effort, Format, ImageView, Settings, encode_into};

use crate::course::{self, Texture};
use crate::join::fitting_for;
use crate::pack::Pack;
use crate::recipe::Recipe;
use crate::Image;

pub const JOINER: u32 = 1;
pub const GTT_VERSION: u32 = 1;
pub const E_BUILD_DISK_FULL: &str = "E_BUILD_DISK_FULL";
pub const E_BUILD_INTERNAL: &str = "E_BUILD_INTERNAL";

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Summary {
    pub made: usize,
    pub kept: usize,
    pub bytes: u64,
}

fn io_error(path: &Path, e: std::io::Error) -> CoreError {
    let full = matches!(e.kind(), std::io::ErrorKind::StorageFull | std::io::ErrorKind::QuotaExceeded);
    let code = if full { E_BUILD_DISK_FULL } else { E_BUILD_INTERNAL };
    CoreError::new(code, format!("{}: {e}", path.display()))
}

fn bad(message: impl Into<String>) -> CoreError {
    CoreError::new(E_BUILD_INTERNAL, message)
}

/// The first 16 bytes of the SHA-256 over joiner number, key, recipe line and the source bytes.
pub fn file_hex(key: &str, recipe_line: &str, sources: &[&[u8]]) -> String {
    let mut hasher = Sha256::new();
    hasher.update(JOINER.to_le_bytes());
    hasher.update(key.as_bytes());
    hasher.update(recipe_line.as_bytes());
    for bytes in sources {
        hasher.update(bytes);
    }
    hasher.finalize()[..16].iter().map(|b| format!("{b:02x}")).collect()
}

/// The RGBA of every mip level: each half the one before, rounded down to 1x1, alpha weighted
/// as `mip_chain` in runtime/ge/hdtex.cpp does.
fn mip_chain(image: &Image) -> Vec<(u32, u32, Vec<u8>)> {
    let mut levels = Vec::new();
    let (mut w, mut h) = (image.width, image.height);
    let mut rgba = image.rgba.clone();
    loop {
        levels.push((w, h, rgba.clone()));
        if w == 1 && h == 1 {
            break;
        }
        let nw = (w / 2).max(1);
        let nh = (h / 2).max(1);
        let mut next = vec![0u8; nw as usize * nh as usize * 4];
        for y in 0..nh as usize {
            let y0 = ((2 * y) as u32).min(h - 1) as usize;
            let y1 = ((2 * y + 1) as u32).min(h - 1) as usize;
            for x in 0..nw as usize {
                let x0 = ((2 * x) as u32).min(w - 1) as usize;
                let x1 = ((2 * x + 1) as u32).min(w - 1) as usize;
                let mut alpha = 0u32;
                let mut weighted = [0u32; 3];
                let mut plain = [0u32; 3];
                for (sy, sx) in [(y0, x0), (y0, x1), (y1, x0), (y1, x1)] {
                    let p = (sy * w as usize + sx) * 4;
                    let a = u32::from(rgba[p + 3]);
                    alpha += a;
                    for c in 0..3 {
                        let v = u32::from(rgba[p + c]);
                        plain[c] += v;
                        weighted[c] += v * a;
                    }
                }
                let o = (y * nw as usize + x) * 4;
                next[o + 3] = ((alpha + 2) / 4) as u8;
                for c in 0..3 {
                    let v = if alpha != 0 { (weighted[c] + alpha / 2) / alpha } else { (plain[c] + 2) / 4 };
                    next[o + c] = v as u8;
                }
            }
        }
        w = nw;
        h = nh;
        rgba = next;
    }
    levels
}

fn encode_level(rgba: &[u8], w: u32, h: u32) -> Result<Vec<u8>> {
    let blocks = 16 * w.div_ceil(4) as usize * h.div_ceil(4) as usize;
    let mut out = vec![0u8; blocks];
    let image = ImageView::rgba8(rgba, w, h, w as usize * 4).map_err(|e| bad(format!("bc7: {e}")))?;
    let settings = Settings::new(Format::Bc7, Effort::Balanced);
    encode_into(image, &settings, &mut out).map_err(|e| bad(format!("bc7: {e}")))?;
    // texture-compressor's 6-bit alpha modes can move constant alpha by one; a block of one
    // alpha (other than opaque, which its mode 6 keeps exactly) is written in mode 5, whose
    // alpha endpoints are eight bits.
    let bw = w.div_ceil(4) as usize;
    for by in 0..h.div_ceil(4) as usize {
        for bx in 0..bw {
            let mut px = [[0u8; 4]; 16];
            for py in 0..4usize {
                let y = (by * 4 + py).min(h as usize - 1);
                for px_x in 0..4usize {
                    let x = (bx * 4 + px_x).min(w as usize - 1);
                    let p = (y * w as usize + x) * 4;
                    px[py * 4 + px_x].copy_from_slice(&rgba[p..p + 4]);
                }
            }
            let a0 = px[0][3];
            if a0 != 255 && px.iter().all(|p| p[3] == a0) {
                let block = encode_mode5(&px, a0);
                let at = (by * bw + bx) * 16;
                out[at..at + 16].copy_from_slice(&block);
            }
        }
    }
    Ok(out)
}

#[inline]
fn mode5_expand(q: u32) -> u32 {
    (q << 1) | (q >> 6)
}

fn mode5_q(value: u8) -> u32 {
    let target = i32::from(value);
    let mut best = 0u32;
    let mut err = i32::MAX;
    for q in 0..128u32 {
        let e = (mode5_expand(q) as i32 - target).abs();
        if e < err {
            err = e;
            best = q;
        }
    }
    best
}

fn put_bits(bits: &mut u128, at: &mut usize, value: u32, width: u32) {
    *bits |= u128::from(value) << *at;
    *at += width as usize;
}

/// BC7 mode 5 with one constant alpha: colour endpoints 7 bits, alpha endpoints 8 bits,
/// 2-bit selectors. The first selector of each stream is its anchor and is below two.
fn encode_mode5(px: &[[u8; 4]; 16], alpha: u8) -> [u8; 16] {
    const W2: [u32; 4] = [0, 21, 43, 64];
    let mut lo = [255u8; 3];
    let mut hi = [0u8; 3];
    for p in px {
        for c in 0..3 {
            lo[c] = lo[c].min(p[c]);
            hi[c] = hi[c].max(p[c]);
        }
    }
    let mut q0: [u32; 3] = std::array::from_fn(|c| mode5_q(lo[c]));
    let mut q1: [u32; 3] = std::array::from_fn(|c| mode5_q(hi[c]));
    let mut sel = [0u32; 16];
    for (i, p) in px.iter().enumerate() {
        let mut best = 0u32;
        let mut err = i32::MAX;
        for (s, &wt) in W2.iter().enumerate() {
            let mut e = 0i32;
            for c in 0..3 {
                let a = mode5_expand(q0[c]) as i32;
                let b = mode5_expand(q1[c]) as i32;
                let v = ((64 - wt) * a as u32 + wt * b as u32 + 32) >> 6;
                let d = v as i32 - i32::from(p[c]);
                e += d * d;
            }
            if e < err {
                err = e;
                best = s as u32;
            }
        }
        sel[i] = best;
    }
    if sel[0] >= 2 {
        std::mem::swap(&mut q0, &mut q1);
        for s in &mut sel {
            *s = 3 - *s;
        }
    }
    let mut bits = 0u128;
    let mut at = 0usize;
    put_bits(&mut bits, &mut at, 1 << 5, 6);
    put_bits(&mut bits, &mut at, 0, 2);
    for c in 0..3 {
        put_bits(&mut bits, &mut at, q0[c], 7);
        put_bits(&mut bits, &mut at, q1[c], 7);
    }
    put_bits(&mut bits, &mut at, u32::from(alpha), 8);
    put_bits(&mut bits, &mut at, u32::from(alpha), 8);
    for (i, &s) in sel.iter().enumerate() {
        put_bits(&mut bits, &mut at, s, if i == 0 { 1 } else { 2 });
    }
    for i in 0..16 {
        put_bits(&mut bits, &mut at, 0, if i == 0 { 1 } else { 2 });
    }
    bits.to_le_bytes()
}

/// A `.gtt` file from a joined picture.
pub fn encode_gtt(image: &Image) -> Result<Vec<u8>> {
    let levels = mip_chain(image);
    let mut body = Vec::new();
    for (w, h, rgba) in &levels {
        body.extend_from_slice(&encode_level(rgba, *w, *h)?);
    }
    let crc = crc32fast::hash(&body);
    let mut out = Vec::with_capacity(24 + body.len());
    out.extend_from_slice(b"GTHT");
    for value in [GTT_VERSION, image.width, image.height, levels.len() as u32, crc] {
        out.extend_from_slice(&value.to_le_bytes());
    }
    out.extend_from_slice(&body);
    Ok(out)
}

/// Whether `bytes` is a whole `.gtt` of version 1 for a picture of `width` x `height`, with a
/// good CRC and all its levels down to 1x1.
pub fn gtt_is_whole(bytes: &[u8], width: u32, height: u32) -> bool {
    if bytes.len() < 24 || &bytes[..4] != b"GTHT" {
        return false;
    }
    let u = |at: usize| u32::from_le_bytes(bytes[at..at + 4].try_into().unwrap());
    if (u(4), u(8), u(12)) != (GTT_VERSION, width, height) || width == 0 || height == 0 {
        return false;
    }
    let levels = u(16);
    let (mut w, mut h) = (width, height);
    let mut count = 0u32;
    let mut len = 24usize;
    loop {
        len += 16 * (w.div_ceil(4) as usize) * (h.div_ceil(4) as usize);
        count += 1;
        if w == 1 && h == 1 {
            break;
        }
        w = (w / 2).max(1);
        h = (h / 2).max(1);
        if count > 32 {
            return false;
        }
    }
    levels == count && len == bytes.len() && crc32fast::hash(&bytes[24..]) == u(20)
}

struct Entry {
    key: String,
    hex: String,
    files: Vec<String>,
    recipe: Recipe,
    /// Output dimensions expected for this entry (after fitting and strip splitting).
    width: u32,
    height: u32,
}

fn strip_keys(recipe: &Recipe) -> Vec<&str> {
    recipe.option("strip").map_or_else(Vec::new, |s| s.split('+').filter(|k| !k.is_empty()).collect())
}

fn make_entries(textures: &BTreeMap<String, (&Texture, Vec<String>)>, pack: &Pack) -> Result<Vec<Entry>> {
    let mut entries = Vec::new();
    let mut done: BTreeSet<String> = BTreeSet::new();
    for recipe in &pack.recipes {
        if !textures.contains_key(&recipe.key) || recipe.kind == "keep" || done.contains(&recipe.key) {
            continue;
        }
        if let Some(_strip) = recipe.option("strip") {
            let keys = strip_keys(recipe);
            if !keys.is_empty() && keys.iter().all(|k| textures.contains_key(*k)) {
                let anchor = pack.recipe(keys[0]).unwrap_or(recipe);
                let whole_w: u32 = keys.iter().map(|k| textures.get(*k).unwrap().0.width).sum();
                let whole_h = textures.get(keys[0]).unwrap().0.height;
                let times = fitting_for(whole_w as usize, whole_h as usize, anchor.times as usize, keys.len());
                let out_w = whole_w * times as u32;
                let out_h = whole_h * times as u32;
                let piece_w = out_w / keys.len() as u32;
                for key in &keys {
                    let r = pack.recipe(key).unwrap_or(anchor);
                    let sources = pack.source_bytes(r)?;
                    let hex = file_hex(key, &r.line, &sources);
                    let files = textures.get(*key).unwrap().1.clone();
                    entries.push(Entry {
                        key: (*key).to_string(),
                        hex,
                        files,
                        recipe: r.clone(),
                        width: piece_w,
                        height: out_h,
                    });
                    done.insert((*key).to_string());
                }
                continue;
            }
        }
        let (tex, files) = textures.get(&recipe.key).unwrap();
        let times = fitting_for(tex.width as usize, tex.height as usize, recipe.times as usize, 1);
        let sources = pack.source_bytes(recipe)?;
        let hex = file_hex(&recipe.key, &recipe.line, &sources);
        entries.push(Entry {
            key: recipe.key.clone(),
            hex,
            files: files.clone(),
            recipe: recipe.clone(),
            width: tex.width * times as u32,
            height: tex.height * times as u32,
        });
        done.insert(recipe.key.clone());
    }
    entries.sort_by(|a, b| a.key.cmp(&b.key));
    Ok(entries)
}

fn join_entry(
    entry: &Entry,
    textures: &BTreeMap<String, (&Texture, Vec<String>)>,
    pack: &Pack,
) -> Result<Image> {
    let strip = strip_keys(&entry.recipe);
    if strip.len() > 1 && strip.iter().all(|k| textures.contains_key(*k)) {
        let anchor = pack.recipe(strip[0]).unwrap_or(&entry.recipe);
        let parts: Vec<&Texture> = strip.iter().map(|k| textures.get(*k).unwrap().0).collect();
        let height = parts[0].height;
        let width: u32 = parts.iter().map(|t| t.width).sum();
        let mut rgba = Vec::with_capacity(width as usize * height as usize * 4);
        for y in 0..height as usize {
            for t in &parts {
                let row = &t.rgba[y * t.width as usize * 4..(y + 1) * t.width as usize * 4];
                rgba.extend_from_slice(row);
            }
        }
        let whole = Texture { key: strip[0].to_string(), width, height, rgba };
        let joined = crate::join::texture(&whole, anchor, pack)?;
        let at = strip.iter().position(|k| *k == entry.key).ok_or_else(|| bad("strip key missing"))?;
        let piece_w = joined.width as usize / strip.len();
        let mut piece = Vec::with_capacity(piece_w * joined.height as usize * 4);
        for y in 0..joined.height as usize {
            let start = (y * joined.width as usize + at * piece_w) * 4;
            piece.extend_from_slice(&joined.rgba[start..start + piece_w * 4]);
        }
        Ok(Image { width: piece_w as u32, height: joined.height, rgba: piece })
    } else {
        let (tex, _) = textures.get(&entry.key).ok_or_else(|| bad(format!("{}: texture is missing", entry.key)))?;
        crate::join::texture(tex, &entry.recipe, pack)
    }
}

/// Join the textures of `items` with the recipes of `pack` into the store at `out`.
pub fn join_textures(
    items: &[(Texture, Vec<String>)],
    pack: &Pack,
    out: &Path,
    jobs: usize,
    job: &Job,
) -> Result<Summary> {
    let mut map: BTreeMap<String, (&Texture, Vec<String>)> = BTreeMap::new();
    for (tex, files) in items {
        map.insert(tex.key.clone(), (tex, files.clone()));
    }
    let entries = make_entries(&map, pack)?;
    let tdir = out.join("t");
    fs::create_dir_all(&tdir).map_err(|e| io_error(&tdir, e))?;
    let total = entries.len();

    // What is already whole is kept; a stopped or damaged one is made again.
    let mut missing: Vec<usize> = Vec::new();
    let mut kept = 0usize;
    for (i, entry) in entries.iter().enumerate() {
        let path = tdir.join(format!("{}.gtt", entry.hex));
        let good = fs::read(&path).is_ok_and(|bytes| gtt_is_whole(&bytes, entry.width, entry.height));
        if good {
            kept += 1;
        } else {
            missing.push(i);
        }
    }
    job.report(kept as u64, total as u64);

    if !missing.is_empty() {
        let next = AtomicUsize::new(0);
        let done = AtomicUsize::new(kept);
        let cancelled = AtomicBool::new(false);
        let error: Mutex<Option<CoreError>> = Mutex::new(None);
        let workers = jobs.clamp(1, missing.len());
        std::thread::scope(|scope| {
            for _ in 0..workers {
                scope.spawn(|| loop {
                    if error.lock().unwrap_or_else(PoisonError::into_inner).is_some() || cancelled.load(Ordering::Relaxed) {
                        break;
                    }
                    if job.check().is_err() {
                        cancelled.store(true, Ordering::Relaxed);
                        break;
                    }
                    let at = next.fetch_add(1, Ordering::Relaxed);
                    let Some(&index) = missing.get(at) else { break };
                    let entry = &entries[index];
                    let outcome = (|| -> Result<()> {
                        let joined = join_entry(entry, &map, pack)?;
                        if job.check().is_err() {
                            return Err(CoreError::new(E_CANCELLED, "cancelled"));
                        }
                        let bytes = encode_gtt(&joined)?;
                        let path = tdir.join(format!("{}.gtt", entry.hex));
                        let tmp = tdir.join(format!("{}.gtt.tmp", entry.hex));
                        let write = (|| -> std::io::Result<()> {
                            let mut file = fs::File::create(&tmp)?;
                            file.write_all(&bytes)?;
                            file.sync_all()?;
                            fs::rename(&tmp, &path)?;
                            Ok(())
                        })();
                        if let Err(e) = write {
                            let _ = fs::remove_file(&tmp);
                            return Err(io_error(&path, e));
                        }
                        Ok(())
                    })();
                    match outcome {
                        Ok(()) => {
                            let now = done.fetch_add(1, Ordering::Relaxed) + 1;
                            job.report(now as u64, total as u64);
                        }
                        Err(e) if e.code == E_CANCELLED => {
                            cancelled.store(true, Ordering::Relaxed);
                            break;
                        }
                        Err(e) => {
                            error.lock().unwrap_or_else(PoisonError::into_inner).get_or_insert(e);
                            break;
                        }
                    }
                });
            }
        });
        if let Some(e) = error.into_inner().unwrap_or_else(PoisonError::into_inner) {
            return Err(e);
        }
        if cancelled.load(Ordering::Relaxed) {
            return Err(CoreError::new(E_CANCELLED, "cancelled"));
        }
    }

    // Replace the index last, atomically; only then remove files no line names.
    let mut text = format!("1\t{}\n", pack.version);
    let mut wanted: BTreeSet<String> = BTreeSet::new();
    for entry in &entries {
        text.push_str(&entry.key);
        text.push('\t');
        text.push_str(&entry.hex);
        text.push('\t');
        text.push_str(&entry.files.join(","));
        text.push('\n');
        wanted.insert(format!("{}.gtt", entry.hex));
    }
    let index = out.join("index.tsv");
    let tmp_index = out.join("index.tsv.tmp");
    let write_index = (|| -> std::io::Result<()> {
        let mut file = fs::File::create(&tmp_index)?;
        file.write_all(text.as_bytes())?;
        file.sync_all()?;
        fs::rename(&tmp_index, &index)
    })();
    if let Err(e) = write_index {
        let _ = fs::remove_file(&tmp_index);
        return Err(io_error(&index, e));
    }
    if let Ok(rd) = fs::read_dir(&tdir) {
        for entry in rd.flatten() {
            let name = entry.file_name().to_string_lossy().into_owned();
            let stale = name.ends_with(".tmp") || (name.ends_with(".gtt") && !wanted.contains(&name));
            if stale {
                let _ = fs::remove_file(entry.path());
            }
        }
    }
    let mut bytes = 0u64;
    for entry in &entries {
        let path = tdir.join(format!("{}.gtt", entry.hex));
        bytes += fs::metadata(&path).map(|m| m.len()).unwrap_or(0);
    }
    Ok(Summary { made: missing.len(), kept, bytes })
}

/// Gather the textures of all shown courses and the race's common file, and join what has a recipe.
pub fn join_all(vol: &mut Vol, pack: &Pack, out: &Path, jobs: usize, job: &Job) -> Result<Summary> {
    let courses = course::shown(vol)?;
    let mut uses: BTreeMap<String, BTreeSet<String>> = BTreeMap::new();
    let mut textures: BTreeMap<String, Texture> = BTreeMap::new();
    for course in &courses {
        job.check()?;
        let entry = format!("crs/{}x", course.file);
        let bytes = vol.read(&entry).map_err(|e| bad(format!("{entry}: {}", e.message)))?;
        for tex in course::textures(&bytes).map_err(|e| bad(format!("{entry}: {}", e.message)))? {
            if pack.recipe(&tex.key).is_none() {
                continue;
            }
            uses.entry(tex.key.clone()).or_default().insert(course.file.clone());
            textures.entry(tex.key.clone()).or_insert(tex);
        }
    }
    if let Ok(bytes) = vol.read("crs/race.txs") {
        for tex in course::textures(&bytes).map_err(|e| bad(format!("crs/race.txs: {}", e.message)))? {
            if pack.recipe(&tex.key).is_none() {
                continue;
            }
            uses.entry(tex.key.clone()).or_default().insert("race".to_string());
            textures.entry(tex.key.clone()).or_insert(tex);
        }
    }
    let mut items: Vec<(Texture, Vec<String>)> = Vec::new();
    for (key, tex) in textures {
        let files = uses.remove(&key).unwrap_or_default().into_iter().collect();
        items.push((tex, files));
    }
    join_textures(&items, pack, out, jobs, job)
}
