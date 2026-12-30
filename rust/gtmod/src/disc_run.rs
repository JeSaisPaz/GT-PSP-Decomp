//! `gtmod disc-run <mod> <image.iso>`: runs a mod's converter as the launcher does (the same box, locked helper,
//! limits and checks of what it makes) and says what it made.

use std::io::Write;
use std::path::{Path, PathBuf};
use std::sync::Arc;
use std::sync::atomic::AtomicBool;
use std::time::Instant;

use discbox::{Folder, IsoDisc, Limits, Makes};
use gtcore::job::Job;
use gtcore::{CoreError, Manifest, disc_image};
use serde::Serialize;

const USAGE: &str = "usage: gtmod disc-run <mod folder> <image.iso> [--out <folder>]";

#[derive(Serialize)]
struct Response {
    ok: bool,
    command: &'static str,
    /// Which disc the image is, as `[[disc.versions]]` names it.
    #[serde(skip_serializing_if = "Option::is_none")]
    disc: Option<disc_image::DiscImage>,
    out: String,
    /// Each file made, from `out`, with its bytes.
    files: Vec<(String, u64)>,
    bytes: u64,
    seconds: f64,
    diagnostics: Vec<String>,
}

fn answer(response: Response) -> (String, i32) {
    let code = if response.ok { 0 } else { 1 };
    let mut text = serde_json::to_string_pretty(&response).unwrap_or_default();
    text.push('\n');
    (text, code)
}

fn files(dir: &Path, of: &str, into: &mut Vec<(String, u64)>) {
    for entry in std::fs::read_dir(dir.join(of)).into_iter().flatten().flatten() {
        let name = entry.file_name().to_string_lossy().into_owned();
        let bytes = entry.metadata().map_or(0, |m| m.len());
        into.push((format!("{of}/{name}"), bytes));
    }
    into.sort();
}

pub fn run(args: &[String]) -> (String, i32) {
    let mut paths = Vec::new();
    let mut out = None;
    let mut args = args.iter();
    while let Some(arg) = args.next() {
        match arg.as_str() {
            "--out" => out = args.next().map(PathBuf::from),
            "--json" => {}
            _ => paths.push(PathBuf::from(arg)),
        }
    }
    let [mod_dir, image] = paths.as_slice() else {
        return (format!("{USAGE}\n"), 2);
    };
    let mut response = Response {
        ok: false,
        command: "disc-run",
        disc: None,
        out: String::new(),
        files: Vec::new(),
        bytes: 0,
        seconds: 0.0,
        diagnostics: Vec::new(),
    };
    if let Err(e) = convert(mod_dir, image, out, &mut response) {
        response.diagnostics.push(format!("{}: {}", e.code, e.message));
    } else {
        response.ok = true;
    }
    answer(response)
}

fn convert(mod_dir: &Path, image: &Path, out: Option<PathBuf>, response: &mut Response) -> gtcore::Result<()> {
    let fail = |code: &str, message: String| CoreError::new(code, message);
    let manifest = Manifest::load(mod_dir)?;
    let Some(spec) = &manifest.disc else {
        return Err(fail("E_DISC_RUN", "mod.toml has no [disc]".into()));
    };
    let disc = disc_image::identify(image)?;
    response.disc = Some(disc.clone());
    if !spec.versions.iter().any(|v| v.part == disc.part && v.boot == disc.boot) {
        return Err(fail(
            "E_DISC_RUN",
            format!(
                "mod.toml does not list this disc; to add it:\n[[disc.versions]]\nlabel = \"...\"\nboot = \"{}\"\npart = \"{}\"",
                disc.boot, disc.part
            ),
        ));
    }
    let wasm = std::fs::read(Path::new(&manifest.root).join(&spec.converter))
        .map_err(|e| fail(discbox::code::MODULE, format!("{}: {e}", spec.converter)))?;
    let out = out.unwrap_or_else(|| PathBuf::from(format!("{}-converted", manifest.id)));
    if std::fs::read_dir(&out).is_ok_and(|mut d| d.next().is_some()) {
        return Err(fail("E_DISC_RUN", format!("{} is not empty", out.display())));
    }
    std::fs::create_dir_all(&out).map_err(|e| fail(discbox::code::IO, format!("{}: {e}", out.display())))?;
    response.out = out.display().to_string();
    let has = |what: &str| spec.makes.iter().any(|m| m == what);
    let limits = Limits::new(
        Makes {
            tracks: has("tracks"),
            pictures: has("pictures"),
            sounds: has("sounds"),
        },
        spec.space << 20,
    );
    let helper = discbox::Helper {
        program: std::env::current_exe().map_err(|e| fail(discbox::code::HELPER, e.to_string()))?,
        mode: discbox::HELPER_MODE.into(),
        container: "GTBeyond.Converter".into(),
    };
    let mut disc = IsoDisc::open(image).map_err(|e| fail(discbox::code::DISC, e.to_string()))?;
    let cancel = Arc::new(AtomicBool::new(false));
    let job = Job::with_cancel(cancel.clone(), |done, total| {
        eprint!("\r{done} / {total}  ");
        let _ = std::io::stderr().flush();
    });
    let started = Instant::now();
    let mut folder = Folder::new(&out, &cancel);
    let made = discbox::run_apart(&helper, &wasm, &mut disc, &mut folder, &limits, &job);
    eprintln!();
    response.seconds = (started.elapsed().as_secs_f64() * 10.0).round() / 10.0;
    for of in ["tracks", "pictures", "sounds"] {
        files(&out, of, &mut response.files);
    }
    let made = made?;
    response.bytes = made.bytes;
    if made.unlocked {
        response.diagnostics.push("this system could not lock the helper in completely".into());
    }
    Ok(())
}
