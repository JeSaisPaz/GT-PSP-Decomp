//! The store: atomic index, resuming, recipe changes, BC7 alpha and jobs.

use std::fs;
use std::path::{Path, PathBuf};
use std::sync::Arc;
use std::sync::atomic::{AtomicBool, Ordering};

use gtcore::job::{E_CANCELLED, Job};
use hdtracks::course::Texture;
use hdtracks::image::Arr;
use hdtracks::pack::Pack;
use hdtracks::recipe::Recipe;
use hdtracks::store::{self, Summary};
use hdtracks::Image;

struct Temp(PathBuf);

impl Temp {
    fn new(name: &str) -> Self {
        let dir = std::env::temp_dir().join(format!("hdtracks-store-{}-{name}", std::process::id()));
        let _ = fs::remove_dir_all(&dir);
        fs::create_dir_all(&dir).unwrap();
        Self(dir)
    }
    fn path(&self) -> &Path {
        &self.0
    }
}

impl Drop for Temp {
    fn drop(&mut self) {
        let _ = fs::remove_dir_all(&self.0);
    }
}

fn item(i: usize, alpha: u8) -> (Texture, Vec<String>) {
    let h = 8usize;
    let w = 8usize;
    let mut rgba = Vec::new();
    for y in 0..h {
        for x in 0..w {
            rgba.extend_from_slice(&[
                ((x * 31 + i * 7) % 256) as u8,
                ((y * 17 + i * 13) % 256) as u8,
                ((x * y + i * 5) % 256) as u8,
                alpha,
            ]);
        }
    }
    let key = format!("8x8-{:016x}", i + 1);
    (Texture { key, width: w as u32, height: h as u32, rgba }, vec![format!("c{:03}", i % 2), "race".into()])
}

fn smooth_pack(count: usize, options: &str) -> Pack {
    let mut pack = Pack::empty(1);
    for i in 0..count {
        let key = format!("8x8-{:016x}", i + 1);
        let line = format!("{key}\tsmooth\t2\t-\t{options}");
        pack.add_recipe(Recipe::parse(&line).unwrap());
    }
    pack
}

fn items(count: usize) -> Vec<(Texture, Vec<String>)> {
    (0..count).map(|i| item(i, 255)).collect()
}

fn gtt_files(out: &Path) -> Vec<String> {
    let mut names: Vec<String> = fs::read_dir(out.join("t"))
        .unwrap()
        .flatten()
        .map(|e| e.file_name().to_string_lossy().into_owned())
        .filter(|n| n.ends_with(".gtt"))
        .collect();
    names.sort();
    names
}

#[test]
fn stopped_it_goes_on() {
    let tmp = Temp::new("stop");
    let out = tmp.path().join("store");
    let pack = smooth_pack(10, "grain=0");
    let items = items(10);
    let cancel = Arc::new(AtomicBool::new(false));
    let flag = cancel.clone();
    let job = Job::with_cancel(cancel, move |done, _total| {
        if done >= 5 {
            flag.store(true, Ordering::Relaxed);
        }
    });
    let err = store::join_textures(&items, &pack, &out, 1, &job).unwrap_err();
    assert_eq!(err.code, E_CANCELLED);
    assert!(!out.join("index.tsv").exists(), "a stopped run writes no index");
    assert_eq!(gtt_files(&out).len(), 5, "only the five finished textures stay");
    let second = store::join_textures(&items, &pack, &out, 1, &Job::default()).unwrap();
    assert_eq!(second.made, 5, "the second run makes the other five");
    assert_eq!(second.kept, 5);
    assert!(out.join("index.tsv").is_file());
    let index = fs::read_to_string(out.join("index.tsv")).unwrap();
    assert_eq!(index.lines().count(), 11);
    assert_eq!(gtt_files(&out).len(), 10);
}

#[test]
fn a_changed_recipe_makes_one() {
    let tmp = Temp::new("changed");
    let out = tmp.path().join("store");
    let first = smooth_pack(3, "grain=0");
    let s1: Summary = store::join_textures(&items(3), &first, &out, 2, &Job::default()).unwrap();
    assert_eq!((s1.made, s1.kept), (3, 0));
    let old_files = gtt_files(&out);
    assert_eq!(old_files.len(), 3);
    // One line changed: its file name changes too.
    let mut second = smooth_pack(3, "grain=0");
    second.recipes[1] = Recipe::parse(&format!("8x8-{:016x}\tsmooth\t2\t-\tgrain=0,wrap=x", 2)).unwrap();
    let s2 = store::join_textures(&items(3), &second, &out, 2, &Job::default()).unwrap();
    assert_eq!((s2.made, s2.kept), (1, 2));
    let new_files = gtt_files(&out);
    assert_eq!(new_files.len(), 3);
    assert_eq!(new_files.iter().filter(|f| !old_files.contains(f)).count(), 1);
    let index = fs::read_to_string(out.join("index.tsv")).unwrap();
    assert_eq!(index.lines().count(), 4);
    assert_eq!(index.lines().next().unwrap(), "1\t1");
    for line in index.lines().skip(1) {
        let fields: Vec<&str> = line.split('\t').collect();
        assert_eq!(fields.len(), 3, "{line}");
        assert_eq!(fields[1].len(), 32);
        assert!(fields[1].bytes().all(|b| b.is_ascii_hexdigit() && !b.is_ascii_uppercase()));
        assert!(out.join("t").join(format!("{}.gtt", fields[1])).is_file());
    }
}

#[test]
fn a_full_disk_leaves_the_old_index() {
    let tmp = Temp::new("full");
    let out = tmp.path().join("store");
    let first = smooth_pack(2, "grain=0");
    store::join_textures(&items(2), &first, &out, 1, &Job::default()).unwrap();
    let old_index = fs::read(out.join("index.tsv")).unwrap();
    let old_files = gtt_files(&out);
    let changed = Recipe::parse(&format!("8x8-{:016x}\tsmooth\t2\t-\tgrain=0,wrap=y", 1)).unwrap();
    let sources: Vec<&[u8]> = Vec::new();
    let hex = store::file_hex(&changed.key, &changed.line, &sources);
    // A directory where the aside file goes makes every write fail, as a full disk would.
    let blocker = out.join("t").join(format!("{hex}.gtt.tmp"));
    fs::create_dir_all(&blocker).unwrap();
    let mut pack = smooth_pack(2, "grain=0");
    pack.recipes[0] = changed;
    let err = store::join_textures(&items(2), &pack, &out, 1, &Job::default()).unwrap_err();
    assert_eq!(err.code, store::E_BUILD_INTERNAL);
    assert_eq!(fs::read(out.join("index.tsv")).unwrap(), old_index);
    assert_eq!(gtt_files(&out), old_files);
    fs::remove_dir_all(&blocker).unwrap();
}

#[test]
fn one_and_twelve_jobs_give_the_same_bytes() {
    let tmp = Temp::new("jobs");
    let pack = smooth_pack(12, "grain=0");
    let items = items(12);
    let one = tmp.path().join("one");
    let twelve = tmp.path().join("twelve");
    let s1 = store::join_textures(&items, &pack, &one, 1, &Job::default()).unwrap();
    let s12 = store::join_textures(&items, &pack, &twelve, 12, &Job::default()).unwrap();
    assert_eq!(s1.made, 12);
    assert_eq!(s12.made, 12);
    assert_eq!(fs::read(one.join("index.tsv")).unwrap(), fs::read(twelve.join("index.tsv")).unwrap());
    let a = gtt_files(&one);
    let b = gtt_files(&twelve);
    assert_eq!(a, b);
    for name in a {
        assert_eq!(fs::read(one.join("t").join(&name)).unwrap(), fs::read(twelve.join("t").join(&name)).unwrap(), "{name}");
    }
}

fn decode_gtt_base(bytes: &[u8]) -> (u32, u32, Vec<[u8; 4]>) {
    assert_eq!(&bytes[..4], b"GTHT");
    let u = |at: usize| u32::from_le_bytes(bytes[at..at + 4].try_into().unwrap());
    let (version, w, h, levels, crc) = (u(4), u(8), u(12), u(16), u(20));
    assert_eq!(version, 1);
    assert_eq!(crc, crc32fast::hash(&bytes[24..]));
    assert!(levels >= 1);
    let mut expected_levels = 0;
    let (mut tw, mut th) = (w, h);
    loop {
        expected_levels += 1;
        if tw == 1 && th == 1 {
            break;
        }
        tw = (tw / 2).max(1);
        th = (th / 2).max(1);
    }
    assert_eq!(levels, expected_levels);
    let bw = w.div_ceil(4) as usize;
    let bh = h.div_ceil(4) as usize;
    let mut out = vec![[0u8; 4]; w as usize * h as usize];
    for (i, block) in bytes[24..].chunks(16).take(bw * bh).enumerate() {
        let mut pixels = [0u8; 64];
        bcdec_rs::bc7(block, &mut pixels, 16);
        let (bx, by) = (i % bw * 4, i / bw * 4);
        for (j, p) in pixels.chunks_exact(4).enumerate() {
            let (x, y) = (bx + j % 4, by + j / 4);
            if x < w as usize && y < h as usize {
                out[y * w as usize + x] = p.try_into().unwrap();
            }
        }
    }
    (w, h, out)
}

#[test]
fn constant_alpha_is_exact_after_bc7() {
    for alpha in [0u8, 127, 128, 254, 255] {
        let (w, h) = (32u32, 16u32);
        let mut rgba = Vec::new();
        for y in 0..h {
            for x in 0..w {
                rgba.extend_from_slice(&[
                    (x * 7) as u8,
                    (y * 13) as u8,
                    ((x * 3 + y * 5) % 256) as u8,
                    alpha,
                ]);
            }
        }
        let bytes = store::encode_gtt(&Image { width: w, height: h, rgba }).unwrap();
        let (dw, dh, pixels) = decode_gtt_base(&bytes);
        assert_eq!((dw, dh), (w, h));
        for (i, p) in pixels.iter().enumerate() {
            assert_eq!(p[3], alpha, "constant alpha {alpha} changed at pixel {i} to {}", p[3]);
        }
    }
}

#[test]
fn a_cutout_keeps_its_alpha_test() {
    // A round tree, a leafy material, joined then BC7: alpha far from 128 does not cross it.
    let h = 32usize;
    let w = 32usize;
    let mut orig = Arr::zeros(h, w, 4);
    for y in 0..h {
        for x in 0..w {
            let inside = (x as isize - 16).pow(2) + (y as isize - 16).pow(2) <= 11 * 11;
            for c in 0..3 {
                orig.set(y, x, c, ((x * 7 + y * 5 + c * 40) % 256) as f32);
            }
            orig.set(y, x, 3, if inside { 255.0 } else { 0.0 });
        }
    }
    let mut rgba = Vec::new();
    for y in 0..h {
        for x in 0..w {
            for c in 0..4 {
                rgba.push(orig.at(y, x, c) as u8);
            }
        }
    }
    let tex = Texture { key: "32x32-0123456789abcdef".into(), width: w as u32, height: h as u32, rgba };
    let mut leaves = Arr::zeros(128, 128, 4);
    for y in 0..128 {
        for x in 0..128 {
            let v = (((x * 13 + y * 7) % 200) + 30) as f32;
            for c in 0..3 {
                leaves.set(y, x, c, v);
            }
            leaves.set(y, x, 3, if (x / 4 + y / 4) % 3 == 0 { 0.0 } else { 255.0 });
        }
    }
    let mut lrgba = Vec::new();
    for y in 0..128 {
        for x in 0..128 {
            for c in 0..4 {
                lrgba.push(leaves.at(y, x, c) as u8);
            }
        }
    }
    let mut pack = Pack::empty(1);
    pack.add_material("leaves", 1.0, Image { width: 128, height: 128, rgba: lrgba }, vec![1, 2, 3]);
    pack.add_recipe(Recipe::parse("32x32-0123456789abcdef\tcutout\t4\tleaves\tsize=16").unwrap());
    let joined = hdtracks::join::texture(&tex, pack.recipe("32x32-0123456789abcdef").unwrap(), &pack).unwrap();
    let bytes = store::encode_gtt(&joined).unwrap();
    let (dw, dh, decoded) = decode_gtt_base(&bytes);
    assert_eq!((dw, dh), (joined.width, joined.height));
    let mut checked = 0usize;
    for i in 0..joined.width as usize * joined.height as usize {
        let a = joined.rgba[i * 4 + 3] as i32;
        if (a - 128).abs() > 8 {
            let b = decoded[i][3] as i32;
            assert_eq!(a > 128, b > 128, "pixel {i}: alpha {a} became {b}");
            checked += 1;
        }
    }
    assert!(checked > 100, "{checked}");
}
