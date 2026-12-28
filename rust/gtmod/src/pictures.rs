//! The pictures of a mod. An SVG in `pictures/` becomes a PNG beside it when the author builds the
//! mod: the player's game reads PNG only and never sees the SVG.

use std::collections::BTreeSet;
use std::fs;
use std::path::Path;

use gtcore::picture::{self, FOLDER, MAX_PICTURES};

use crate::json::{Diagnostic, E_PICTURE};

/// The game's screen at four times its size: sharp on a 1080p monitor, in one file of a usual size.
const BOX: (f32, f32) = (1920.0, 1088.0);

fn diagnostic(file: &str, why: impl std::fmt::Display) -> Diagnostic {
    Diagnostic::simple(E_PICTURE, format!("{file}: {why}")).with_file(file, None, None)
}

/// The names of the files in `pictures/` that end in `ending`, without it.
fn names(mod_root: &Path, ending: &str) -> BTreeSet<String> {
    let files = fs::read_dir(mod_root.join(FOLDER)).into_iter().flatten().flatten();
    files.filter_map(|f| f.file_name().to_string_lossy().strip_suffix(ending).map(str::to_string)).collect()
}

fn draw(svg: &[u8]) -> Result<Vec<u8>, String> {
    let tree = hdart::parse(svg)?;
    let (width, height) = (tree.size().width(), tree.size().height());
    let scale = (BOX.0 / width).min(BOX.1 / height);
    let side = |n: f32| ((n * scale).round() as u32).max(1);
    let (width, height) = (side(width), side(height));
    let mut pixels = vec![0; width as usize * height as usize * 4];
    hdart::draw(&tree, width, height, &mut pixels).ok_or("it cannot be drawn")?;
    if pixels.iter().all(|&p| p == 0) {
        return Err("it draws nothing: text and linked or embedded images are left out".to_string());
    }
    picture::encode(&pixels, width, height)
}

/// Writes `pictures/<name>.png` for every `pictures/<name>.svg` of the mod.
pub fn build(mod_root: &Path) -> Vec<Diagnostic> {
    let mut diagnostics = Vec::new();
    for name in names(mod_root, ".svg") {
        let source = format!("{FOLDER}{name}.svg");
        let target = mod_root.join(format!("{FOLDER}{name}.png"));
        if fs::read(&target).is_ok_and(|old| !picture::made_from_svg(&old)) {
            diagnostics.push(diagnostic(&source, "there is also a PNG of this name that was not made from it; rename one"));
            continue;
        }
        let made = fs::read(mod_root.join(&source)).map_err(|e| e.to_string()).and_then(|svg| draw(&svg));
        if let Err(why) = made.and_then(|png| fs::write(&target, png).map_err(|e| e.to_string())) {
            diagnostics.push(diagnostic(&source, why));
        }
    }
    diagnostics.extend(check(mod_root));
    diagnostics
}

/// What the game would skip.
pub fn check(mod_root: &Path) -> Vec<Diagnostic> {
    let mut diagnostics = Vec::new();
    let pictures = names(mod_root, ".png");
    if pictures.len() > MAX_PICTURES {
        diagnostics.push(diagnostic(FOLDER, format!("it holds more than {MAX_PICTURES} pictures")));
    }
    let mut all = 0;
    for name in &pictures {
        let file = format!("{FOLDER}{name}.png");
        let bytes = fs::read(mod_root.join(&file)).map_err(|e| e.to_string());
        all += bytes.as_ref().map_or(0, Vec::len);
        if let Err(why) = bytes.and_then(|bytes| picture::check(name, &bytes)) {
            diagnostics.push(diagnostic(&file, why));
        }
    }
    if all > picture::MAX_TOTAL_BYTES {
        diagnostics.push(diagnostic(FOLDER, format!("its pictures are larger than {} MiB together", picture::MAX_TOTAL_BYTES >> 20)));
    }
    for name in names(mod_root, ".svg").difference(&pictures) {
        diagnostics.push(diagnostic(&format!("{FOLDER}{name}.svg"), "it has no PNG yet: run `gtmod build`"));
    }
    diagnostics
}
