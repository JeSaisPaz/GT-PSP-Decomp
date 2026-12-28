//! The sounds of a mod: what the game would refuse in `sounds/` is told when the author checks or
//! builds it.

use std::fs;
use std::path::Path;

use gtcore::sound::{self, ENGINE_FOLDER, FOLDER, MAX_ENGINE_SOUNDS, MAX_SOUNDS, REPLACE_FOLDER};

use crate::json::{Diagnostic, E_SOUND};

fn diagnostic(file: &str, why: impl std::fmt::Display) -> Diagnostic {
    Diagnostic::simple(E_SOUND, format!("{file}: {why}")).with_file(file, None, None)
}

/// The paths of the files in `folder` of the mod that `name` takes, sorted.
fn files(mod_root: &Path, folder: &str, name: fn(&str) -> Option<&str>) -> Vec<String> {
    let mut paths: Vec<String> = fs::read_dir(mod_root.join(folder))
        .into_iter()
        .flatten()
        .flatten()
        .map(|f| format!("{folder}{}", f.file_name().to_string_lossy()))
        .filter(|path| name(path).is_some())
        .collect();
    paths.sort();
    paths
}

/// The recordings of engines, which may lie one folder deeper.
fn engines(mod_root: &Path, diagnostics: &mut Vec<Diagnostic>) {
    let deeper = fs::read_dir(mod_root.join(ENGINE_FOLDER)).into_iter().flatten().flatten().filter(|f| f.path().is_dir());
    let mut folders: Vec<String> = deeper.map(|f| format!("{ENGINE_FOLDER}{}/", f.file_name().to_string_lossy())).collect();
    folders.sort();
    folders.insert(0, ENGINE_FOLDER.to_string());
    let names: Vec<String> = folders.iter().flat_map(|folder| files(mod_root, folder, sound::engine_name)).collect();
    if names.len() > MAX_ENGINE_SOUNDS {
        diagnostics.push(diagnostic(ENGINE_FOLDER, format!("it holds more than {MAX_ENGINE_SOUNDS} recordings")));
        return;
    }
    for file in &names {
        let read = fs::read(mod_root.join(file)).map_err(|e| e.to_string());
        if let Err(why) = read.and_then(|bytes| sound::check_engine(file, &bytes)) {
            diagnostics.push(diagnostic(file, why));
        }
    }
}

/// What the game would not play.
pub fn check(mod_root: &Path) -> Vec<Diagnostic> {
    let names = files(mod_root, FOLDER, sound::file_name);
    let mut diagnostics = Vec::new();
    if names.len() > MAX_SOUNDS {
        diagnostics.push(diagnostic(FOLDER, format!("it holds more than {MAX_SOUNDS} sounds")));
    }
    for file in &names {
        let name = sound::file_name(file).expect("filtered above");
        let read = fs::read(mod_root.join(file)).map_err(|e| e.to_string());
        if let Err(why) = read.and_then(|bytes| sound::check(name, &bytes)) {
            diagnostics.push(diagnostic(file, why));
        }
    }
    engines(mod_root, &mut diagnostics);
    for file in files(mod_root, REPLACE_FOLDER, sound::replace_file_name) {
        let name = sound::replace_file_name(&file).expect("filtered above");
        let read = fs::read(mod_root.join(&file)).map_err(|e| e.to_string());
        if let Err(why) = read.and_then(|bytes| sound::check_replacement(name, &bytes)) {
            diagnostics.push(diagnostic(&file, why));
        }
    }
    diagnostics
}
