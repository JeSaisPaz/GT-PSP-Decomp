//! `gtmod new`: scaffold a mod directory with mod.toml, scripts/main.ts and what a TypeScript editor needs to
//! show the errors the build shows: tsconfig.json and the two declaration files the compiler reads.

use std::fs;
use std::path::Path;

use crate::json::{
    to_json, Diagnostic, ModRef, NewResponse, E_MANIFEST_FIELD, E_TARGET_EXISTS, E_USAGE,
};
use crate::paths::{normalize_rel, repo_root};

fn toml_string(value: &str) -> String {
    let escaped = value.replace('\\', "\\\\").replace('"', "\\\"");
    format!("\"{escaped}\"")
}

const HELLO_SCRIPT: &str = r#"export function main(): void {
  // Register handlers with on(...) from "gtts:events" when needed.
}
"#;

/// The compiler's own settings; `noLib`, as a mod has none of TypeScript's libraries (types/gtts-lib.d.ts).
const TSCONFIG: &str = r#"{
  "compilerOptions": {
    "noLib": true,
    "strict": true,
    "noEmit": true,
    "target": "ES2020",
    "module": "ESNext",
    "moduleResolution": "Bundler",
    "skipLibCheck": true
  },
  "include": ["scripts", "types"]
}
"#;

fn respond(ok: bool, mod_info: Option<ModRef>, files: Vec<String>, diagnostics: Vec<Diagnostic>) -> (String, i32) {
    let code = if ok {
        0
    } else if diagnostics.first().map(|d| d.code == E_USAGE).unwrap_or(false) {
        2
    } else {
        1
    };
    (
        to_json(&NewResponse { ok, command: "new".to_string(), mod_info, files, diagnostics }),
        code,
    )
}

pub fn run_new(args: &[String]) -> (String, i32) {
    let mut dir: Option<String> = None;
    let mut id: Option<String> = None;
    let mut name: Option<String> = None;
    let mut author: Option<String> = None;
    let mut i = 0;
    while i < args.len() {
        let arg = &args[i];
        if arg == "--json" {
            i += 1;
        } else if arg == "--id" {
            if i + 1 >= args.len() {
                return respond(false, None, Vec::new(), vec![Diagnostic::simple(E_USAGE, "--id requires a value")]);
            }
            id = Some(args[i + 1].clone());
            i += 2;
        } else if arg == "--name" {
            if i + 1 >= args.len() {
                return respond(false, None, Vec::new(), vec![Diagnostic::simple(E_USAGE, "--name requires a value")]);
            }
            name = Some(args[i + 1].clone());
            i += 2;
        } else if arg == "--author" {
            if i + 1 >= args.len() {
                return respond(false, None, Vec::new(), vec![Diagnostic::simple(E_USAGE, "--author requires a value")]);
            }
            author = Some(args[i + 1].clone());
            i += 2;
        } else if arg.starts_with('-') {
            return respond(false, None, Vec::new(), vec![Diagnostic::simple(E_USAGE, format!("unknown option: {arg}"))]);
        } else if dir.is_none() {
            dir = Some(arg.clone());
            i += 1;
        } else {
            return respond(
                false,
                None,
                Vec::new(),
                vec![Diagnostic::simple(E_USAGE, "usage: gtmod new <dir> --id <id> [--name <name>] [--author <author>] [--json]")],
            );
        }
    }
    let Some(dir_arg) = dir else {
        return respond(
            false,
            None,
            Vec::new(),
            vec![Diagnostic::simple(E_USAGE, "usage: gtmod new <dir> --id <id> [--name <name>] [--author <author>] [--json]")],
        );
    };
    let Some(id) = id else {
        return respond(false, None, Vec::new(), vec![Diagnostic::simple(E_USAGE, "--id is required")]);
    };
    if !gtcore::manifest::is_valid_mod_id(&id) {
        return respond(
            false,
            None,
            Vec::new(),
            vec![Diagnostic::simple(E_MANIFEST_FIELD, format!("invalid mod id '{id}'")).with_mod(id.clone())],
        );
    }
    let name = name.unwrap_or_else(|| id.clone());
    let author = author.unwrap_or_else(|| "unknown".to_string());
    if name.trim().is_empty() {
        return respond(false, None, Vec::new(), vec![Diagnostic::simple(E_MANIFEST_FIELD, "name must not be empty")]);
    }
    if author.trim().is_empty() {
        return respond(false, None, Vec::new(), vec![Diagnostic::simple(E_MANIFEST_FIELD, "author must not be empty")]);
    }
    let root = Path::new(&dir_arg);
    if root.exists() {
        let empty = root.is_dir()
            && fs::read_dir(root)
                .map(|mut rd| rd.next().is_none())
                .unwrap_or(false);
        if !empty {
            return respond(
                false,
                None,
                Vec::new(),
                vec![Diagnostic::simple(E_TARGET_EXISTS, format!("target directory is not empty: {dir_arg}"))],
            );
        }
    }
    let manifest_text = format!(
        "id = {}\nname = {}\nversion = \"0.1.0\"\nauthor = {}\ngame = \"UCES01245@2.00\"\napi = \"^1\"\n",
        toml_string(&id),
        toml_string(&name),
        toml_string(&author)
    );
    // Validate the generated manifest with gtcore before writing anything.
    if let Err(e) = gtcore::Manifest::parse_str(&manifest_text) {
        return respond(
            false,
            None,
            Vec::new(),
            vec![Diagnostic {
                code: e.code,
                message: e.message,
                mod_id: Some(id),
                file: None,
                line: None,
                col: None,
                key: None,
            }],
        );
    }
    if let Err(e) = fs::create_dir_all(root.join("scripts")) {
        return respond(
            false,
            None,
            Vec::new(),
            vec![Diagnostic::simple(crate::json::E_COMPILER, format!("cannot create mod directory: {e}"))],
        );
    }
    if let Err(e) = fs::write(root.join("mod.toml"), manifest_text) {
        return respond(
            false,
            None,
            Vec::new(),
            vec![Diagnostic::simple(crate::json::E_COMPILER, format!("cannot write mod.toml: {e}"))],
        );
    }
    if let Err(e) = fs::write(root.join("scripts").join("main.ts"), HELLO_SCRIPT) {
        return respond(
            false,
            None,
            Vec::new(),
            vec![Diagnostic::simple(crate::json::E_COMPILER, format!("cannot write scripts/main.ts: {e}"))],
        );
    }
    let mut files = vec!["mod.toml".to_string(), "scripts/main.ts".to_string()];
    if let Err(e) = write_editor_files(root, &mut files) {
        return respond(false, None, Vec::new(), vec![Diagnostic::simple(crate::json::E_COMPILER, e)]);
    }
    respond(
        true,
        Some(ModRef { id, name, path: normalize_rel(root) }),
        files,
        Vec::new(),
    )
}

/// tsconfig.json and types/, copies of the declarations of this install; `gtmod pack` leaves them out.
fn write_editor_files(root: &Path, files: &mut Vec<String>) -> Result<(), String> {
    let write = |name: &str, text: &[u8]| {
        fs::write(root.join(name), text).map_err(|e| format!("cannot write {name}: {e}"))
    };
    fs::create_dir_all(root.join("types")).map_err(|e| format!("cannot create types/: {e}"))?;
    write("tsconfig.json", TSCONFIG.as_bytes())?;
    files.push("tsconfig.json".to_string());
    for name in ["gtts-lib.d.ts", "gtts.d.ts"] {
        let from = repo_root().join("api").join(name);
        let text = fs::read(&from).map_err(|e| format!("cannot read {}: {e}", from.display()))?;
        write(&format!("types/{name}"), &text)?;
        files.push(format!("types/{name}"));
    }
    Ok(())
}
