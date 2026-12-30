//! The pictures of a mod. An SVG in `pictures/` becomes a PNG beside it when the author builds the
//! mod: the player's game reads PNG only and never sees the SVG. And `gtmod pictures`, with which an
//! author gets the game's own pictures and their names, to replace them in `pictures/replace/`.

use std::collections::BTreeSet;
use std::fs;
use std::path::Path;
use std::process::Command;

use gtcore::picture::{self, FOLDER, MAX_PICTURES, REPLACE_FOLDER};

use crate::json::{Diagnostic, E_PICTURE, E_USAGE, to_json};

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

/// The list the game writes into its dump folder (`runtime/ge/texture.cpp`).
const LIST: &str = "pictures.tsv";

/// `gtmod pictures <out> [--launcher <gtlauncher>] [-- <arguments for it>]`: plays the game through the launcher and
/// has it write every picture it draws into `<out>`.
pub fn run(args: &[String]) -> (String, i32) {
    let answer = |ok: bool, folder: &str, pictures: usize, message: Option<String>, code: i32| {
        let diagnostics: Vec<Diagnostic> = message.into_iter().map(|m| Diagnostic::simple(if code == 2 { E_USAGE } else { E_PICTURE }, m)).collect();
        let response = serde_json::json!({"ok": ok, "command": "pictures", "folder": folder, "pictures": pictures, "diagnostics": diagnostics});
        (to_json(&response), code)
    };
    let usage = || answer(false, "", 0, Some("usage: gtmod pictures <out> [--launcher <gtlauncher>] [-- <its arguments>]".into()), 2);
    let (mut out, mut launcher, mut rest) = (None, "gtlauncher".to_string(), Vec::new());
    let mut words = args.iter();
    while let Some(word) = words.next() {
        match word.as_str() {
            "--json" => {}
            "--launcher" => match words.next() {
                Some(path) => launcher = path.clone(),
                None => return usage(),
            },
            "--" => rest.extend(words.by_ref().cloned()),
            path if out.is_none() && !path.starts_with('-') => out = Some(path.to_string()),
            _ => return usage(),
        }
    }
    let Some(out) = out else { return usage() };
    // The game runs elsewhere: it needs the whole path.
    let folder = fs::create_dir_all(&out).and_then(|()| std::path::absolute(&out));
    let folder = match folder {
        Ok(folder) => folder,
        Err(e) => return answer(false, &out, 0, Some(format!("{out}: {e}")), 1),
    };
    let shown = folder.display().to_string();
    let played = Command::new(&launcher).args(&rest).arg("--launch").env("GT_HD_DUMP", &folder).output();
    let count = fs::read_to_string(folder.join(LIST)).map_or(0, |list| list.lines().count());
    match played {
        Err(e) => answer(false, &shown, count, Some(format!("{launcher} cannot be started: {e}; name it with --launcher")), 1),
        Ok(done) if !done.status.success() => {
            let why = String::from_utf8_lossy(&done.stderr);
            answer(false, &shown, count, Some(format!("the game did not run: {}", why.trim())), 1)
        }
        Ok(_) if count == 0 => answer(false, &shown, 0, Some("the game wrote no picture".into()), 1),
        Ok(_) => answer(true, &shown, count, None, 0),
    }
}

/// The pictures and models the cars of `groups` name that are not there or that the game would not show, and other mods' cars they
/// are like without saying so in the manifest.
pub fn check_cars(mod_root: &Path, manifest: &gtcore::Manifest, groups: &[crate::json::PatchGroup]) -> Vec<Diagnostic> {
    let groups: Vec<_> = groups.iter().filter_map(|group| serde_json::to_value(group).ok()).collect();
    let all = |named: fn(&serde_json::Value) -> BTreeSet<String>| groups.iter().flat_map(named).collect::<BTreeSet<_>>();
    let read = |file: &str| {
        // A patch file may be written by hand: nothing outside the mod is read.
        let inside = Path::new(file).components().all(|c| matches!(c, std::path::Component::Normal(_)));
        if inside { fs::read(mod_root.join(file)).map_err(|e| e.to_string()) } else { Err("it is outside the mod".into()) }
    };
    let mut diagnostics = Vec::new();
    for file in all(gtcore::table_patch::car_pictures) {
        let checked = match gtcore::livery::made(&file) {
            Some(livery) => gtcore::livery::check_made(livery, |file| read(file).ok()),
            None => read(&file).and_then(|bytes| picture::check_file(&bytes)),
        };
        if let Err(why) = checked {
            diagnostics.push(diagnostic(&file, why));
        }
    }
    for like in all(gtcore::table_patch::likes_of_mods) {
        diagnostics.extend(gtcore::table_patch::check_like(&like, manifest).err().map(|why| diagnostic("mod.toml", why)));
    }
    for file in all(gtcore::table_patch::car_models) {
        if let Err(why) = gtcore::table_patch::check_car_model(&file, manifest, |file| read(file).ok()) {
            diagnostics.push(diagnostic(&file, why));
        }
    }
    diagnostics
}

/// What the game would skip.
pub fn check(mod_root: &Path) -> Vec<Diagnostic> {
    let mut diagnostics = Vec::new();
    let pictures = names(mod_root, ".png");
    if pictures.len() > MAX_PICTURES {
        diagnostics.push(diagnostic(FOLDER, format!("it holds more than {MAX_PICTURES} pictures")));
    }
    for name in &pictures {
        let file = format!("{FOLDER}{name}.png");
        let bytes = fs::read(mod_root.join(&file)).map_err(|e| e.to_string());
        if let Err(why) = bytes.and_then(|bytes| picture::check(name, &bytes)) {
            diagnostics.push(diagnostic(&file, why));
        }
    }
    for name in names(mod_root, ".svg").difference(&pictures) {
        diagnostics.push(diagnostic(&format!("{FOLDER}{name}.svg"), "it has no PNG yet: run `gtmod build`"));
    }
    let replaced: BTreeSet<String> = fs::read_dir(mod_root.join(REPLACE_FOLDER))
        .into_iter()
        .flatten()
        .flatten()
        .filter_map(|f| f.file_name().to_string_lossy().strip_suffix(".png").map(str::to_string))
        .collect();
    if replaced.len() > MAX_PICTURES {
        diagnostics.push(diagnostic(REPLACE_FOLDER, format!("it holds more than {MAX_PICTURES} pictures")));
    }
    for key in &replaced {
        let file = format!("{REPLACE_FOLDER}{key}.png");
        let bytes = fs::read(mod_root.join(&file)).map_err(|e| e.to_string());
        if let Err(why) = bytes.and_then(|bytes| picture::check_replacement(key, &bytes)) {
            diagnostics.push(diagnostic(&file, why));
        }
    }
    diagnostics
}
