//! The sounds of a mod: what the game would refuse in `sounds/` is told when the author checks or
//! builds it.

use std::fs;
use std::path::Path;

use gtcore::sound::{self, FOLDER, MAX_SOUNDS};

use crate::json::{Diagnostic, E_SOUND};

fn diagnostic(file: &str, why: impl std::fmt::Display) -> Diagnostic {
    Diagnostic::simple(E_SOUND, format!("{file}: {why}")).with_file(file, None, None)
}

/// What the game would not play.
pub fn check(mod_root: &Path) -> Vec<Diagnostic> {
    let mut names: Vec<String> = fs::read_dir(mod_root.join(FOLDER))
        .into_iter()
        .flatten()
        .flatten()
        .map(|f| format!("{FOLDER}{}", f.file_name().to_string_lossy()))
        .filter(|path| sound::file_name(path).is_some())
        .collect();
    names.sort();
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
    diagnostics
}
