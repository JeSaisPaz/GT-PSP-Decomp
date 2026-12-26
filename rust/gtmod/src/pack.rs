//! `gtmod pack` / `gtmod unpack`: deterministic `.gtmod` packages.

use std::path::Path;

use gtcore::package::{default_package_path, pack_dir, unpack_file};

use crate::json::{
    to_json, Diagnostic, W_LAYOUT_HEADER, PackPackage, PackResponse, UnpackPackage, UnpackResponse, E_USAGE,
};

fn pack_response(ok: bool, package: Option<PackPackage>, diagnostics: Vec<Diagnostic>, usage: bool) -> (String, i32) {
    let code = if ok {
        0
    } else if usage {
        2
    } else {
        1
    };
    (
        to_json(&PackResponse {
            ok,
            command: "pack".to_string(),
            package,
            diagnostics,
        }),
        code,
    )
}

/// Sources the Workshop's reviewer cannot read, so that their author knows before publishing.
fn layout_header_warnings(mod_dir: &Path) -> Vec<Diagnostic> {
    let Ok(manifest) = gtcore::Manifest::load(mod_dir) else {
        return Vec::new();
    };
    manifest
        .scripts
        .iter()
        .chain(&manifest.data_entry)
        .filter(|script| {
            std::fs::read_to_string(mod_dir.join(script)).is_ok_and(|text| gtcore::manifest::has_layout_header(&text))
        })
        .map(|script| {
            Diagnostic::simple(
                W_LAYOUT_HEADER,
                format!("{script} has a @gtts layout header: published to the Workshop, the owner has to review it by hand"),
            )
        })
        .collect()
}

pub fn run_pack(args: &[String]) -> (String, i32) {
    let mut dir: Option<String> = None;
    let mut out: Option<String> = None;
    let mut i = 0;
    while i < args.len() {
        let arg = &args[i];
        if arg == "--json" {
            i += 1;
        } else if arg == "-o" || arg == "--out" || arg == "--output" {
            if i + 1 >= args.len() {
                return pack_response(false, None, vec![Diagnostic::simple(E_USAGE, format!("{arg} requires a value"))], true);
            }
            out = Some(args[i + 1].clone());
            i += 2;
        } else if arg.starts_with('-') {
            return pack_response(false, None, vec![Diagnostic::simple(E_USAGE, format!("unknown option: {arg}"))], true);
        } else if dir.is_none() {
            dir = Some(arg.clone());
            i += 1;
        } else {
            return pack_response(
                false,
                None,
                vec![Diagnostic::simple(E_USAGE, "usage: gtmod pack <dir> [-o <out.gtmod>] [--json]")],
                true,
            );
        }
    }
    let Some(dir) = dir else {
        return pack_response(
            false,
            None,
            vec![Diagnostic::simple(E_USAGE, "usage: gtmod pack <dir> [-o <out.gtmod>] [--json]")],
            true,
        );
    };
    let mod_dir = Path::new(&dir);
    let out_path = match out {
        Some(o) => std::path::PathBuf::from(o),
        None => {
            let manifest = match gtcore::Manifest::load(mod_dir) {
                Ok(m) => m,
                Err(e) => {
                    return pack_response(
                        false,
                        None,
                        vec![Diagnostic::simple(&e.code, e.message)],
                        false,
                    );
                }
            };
            default_package_path(mod_dir, &manifest.id)
        }
    };
    match pack_dir(mod_dir, &out_path) {
        Ok(info) => pack_response(
            true,
            Some(PackPackage {
                path: info.path,
                hash: info.hash,
                entries: info.entries,
                bytes: info.bytes,
            }),
            layout_header_warnings(mod_dir),
            false,
        ),
        Err(e) => pack_response(false, None, vec![Diagnostic::simple(&e.code, e.message)], false),
    }
}

fn unpack_response(
    ok: bool,
    package: Option<UnpackPackage>,
    diagnostics: Vec<Diagnostic>,
    usage: bool,
) -> (String, i32) {
    let code = if ok {
        0
    } else if usage {
        2
    } else {
        1
    };
    (
        to_json(&UnpackResponse {
            ok,
            command: "unpack".to_string(),
            package,
            diagnostics,
        }),
        code,
    )
}

pub fn run_unpack(args: &[String]) -> (String, i32) {
    let mut package: Option<String> = None;
    let mut dest: Option<String> = None;
    let mut i = 0;
    while i < args.len() {
        let arg = &args[i];
        if arg == "--json" {
            i += 1;
        } else if arg == "-d" || arg == "--dest" || arg == "--out" || arg == "-o" {
            if i + 1 >= args.len() {
                return unpack_response(false, None, vec![Diagnostic::simple(E_USAGE, format!("{arg} requires a value"))], true);
            }
            dest = Some(args[i + 1].clone());
            i += 2;
        } else if arg.starts_with('-') {
            return unpack_response(false, None, vec![Diagnostic::simple(E_USAGE, format!("unknown option: {arg}"))], true);
        } else if package.is_none() {
            package = Some(arg.clone());
            i += 1;
        } else {
            return unpack_response(
                false,
                None,
                vec![Diagnostic::simple(E_USAGE, "usage: gtmod unpack <file.gtmod> [-d <dest>] [--json]")],
                true,
            );
        }
    }
    let Some(package) = package else {
        return unpack_response(
            false,
            None,
            vec![Diagnostic::simple(E_USAGE, "usage: gtmod unpack <file.gtmod> [-d <dest>] [--json]")],
            true,
        );
    };
    let pkg_path = Path::new(&package);
    let dest_path = match dest {
        Some(d) => std::path::PathBuf::from(d),
        None => {
            let stem = pkg_path
                .file_stem()
                .map(|s| s.to_string_lossy().into_owned())
                .unwrap_or_else(|| "mod".to_string());
            std::path::PathBuf::from(stem)
        }
    };
    match unpack_file(pkg_path, &dest_path) {
        Ok(info) => unpack_response(
            true,
            Some(UnpackPackage {
                path: info.path,
                entries: info.entries,
                files: info.files,
            }),
            Vec::new(),
            false,
        ),
        Err(e) => unpack_response(false, None, vec![Diagnostic::simple(&e.code, e.message)], false),
    }
}
