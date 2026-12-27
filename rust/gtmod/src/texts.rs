//! The texts of a mod, `texts/<language>.json`.

use std::fs;
use std::path::Path;

use gtcore::texts::{self, FOLDER};

use crate::json::{Diagnostic, E_TEXTS};

/// What the game would leave out.
pub fn check(mod_root: &Path) -> Vec<Diagnostic> {
    let mut files: Vec<_> = fs::read_dir(mod_root.join(FOLDER)).into_iter().flatten().flatten().map(|f| f.path()).collect();
    files.sort();
    let mut diagnostics = Vec::new();
    for path in files {
        let file = format!("{FOLDER}{}", path.file_name().unwrap_or_default().to_string_lossy());
        let why = match texts::stem(&file) {
            None => Err("only <language>.json files belong here".to_string()),
            Some(name) => fs::read(&path).map_err(|e| e.to_string()).and_then(|bytes| texts::check(name, &bytes)),
        };
        if let Err(why) = why {
            diagnostics.push(Diagnostic::simple(E_TEXTS, format!("{file}: {why}")).with_file(&file, None, None));
        }
    }
    diagnostics
}
