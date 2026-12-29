//! `gtmod dev <folder>`: builds the mod, starts the game with it, and at every save builds it again and has the
//! running game read it anew (the game's test connection, runtime/app/headless_control.hpp). `find`, typed into its
//! terminal, names the picture of the game that is clicked next.

use std::collections::BTreeMap;
use std::fs;
use std::io::{BufRead, BufReader, Read, Seek, Write};
use std::path::{Path, PathBuf};
use std::process::{Child, Command, Stdio};
use std::sync::mpsc::{Receiver, channel};
use std::thread;
use std::time::{Duration, SystemTime};

use serde_json::Value;

const USAGE: &str = "usage: gtmod dev <folder> [--launcher PATH] [--data DIR] [--game-exe PATH] [--allow-unsafe] [--all]";
/// The launcher's preset for the mod being worked on; the player's presets and saves stay as they are.
const PRESET: &str = "gtmod-dev";

struct Options {
    folder: PathBuf,
    launcher: Option<PathBuf>,
    data: Option<PathBuf>,
    game_exe: Option<PathBuf>,
    allow_unsafe: bool,
    all: bool,
}

fn parse(args: &[String]) -> Result<Options, String> {
    let mut folder = None;
    let (mut launcher, mut data, mut game_exe, mut allow_unsafe, mut all) = (None, None, None, false, false);
    let mut args = args.iter();
    while let Some(arg) = args.next() {
        let mut path = || args.next().map(PathBuf::from).ok_or_else(|| format!("{arg} needs a value\n{USAGE}"));
        match arg.as_str() {
            "--launcher" => launcher = Some(path()?),
            "--data" => data = Some(path()?),
            "--game-exe" => game_exe = Some(path()?),
            "--allow-unsafe" => allow_unsafe = true,
            "--all" => all = true,
            other if !other.starts_with('-') && folder.is_none() => folder = Some(PathBuf::from(other)),
            _ => return Err(USAGE.to_string()),
        }
    }
    let folder = folder.ok_or(USAGE)?;
    Ok(Options { folder, launcher, data, game_exe, allow_unsafe, all })
}

pub fn run_dev(args: &[String]) -> (String, i32) {
    let options = match parse(args) {
        Ok(options) => options,
        Err(usage) => return (format!("{usage}\n"), 2),
    };
    match dev(options) {
        Ok(()) => (String::new(), 0),
        Err(error) => (format!("gtmod dev: {error}\n"), 1),
    }
}

fn dev(options: Options) -> Result<(), String> {
    let folder = std::path::absolute(&options.folder).map_err(|e| e.to_string())?;
    let id = gtcore::Manifest::load(&folder).map_err(|e| e.message)?.id;
    let mut seen = snapshot(&folder);
    // Nothing to start before the mod builds.
    while !build(&folder) {
        println!("gtmod: fix it and save; waiting");
        seen = changed(&folder, seen, || Ok(()))?;
    }

    let data = match &options.data {
        Some(data) => std::path::absolute(data).map_err(|e| e.to_string())?,
        None => data_dir().ok_or("no data folder of GT Beyond; give --data")?,
    };
    let plan = launch_plan(&options, &data, &folder, &id)?;
    let installed = installed_folder(&plan, &id)?;
    let text = |key: &str| plan[key].as_str().ok_or_else(|| format!("the launch plan lacks {key}"));
    let argv: Vec<&str> =
        plan["argv"].as_array().ok_or("the launch plan lacks argv")?.iter().filter_map(Value::as_str).collect();

    let mut secret = [0u8; 24];
    getrandom::fill(&mut secret).map_err(|e| e.to_string())?;
    let (secret, name) = (hex(&secret[..16]), Name::new(&hex(&secret[16..]))?);

    let log = PathBuf::from(text("log")?);
    let _ = fs::remove_file(&log);
    fs::create_dir_all(text("cwd")?).map_err(|e| e.to_string())?;
    let mut command = Command::new(text("executable")?);
    command.args(argv.iter().skip(1)).current_dir(text("cwd")?);
    for (key, value) in plan["env"].as_object().into_iter().flatten() {
        command.env(key, value.as_str().unwrap_or_default());
    }
    command
        .env("GT_BEYOND_CONTROL", &name.name)
        .env("GT_BEYOND_CONTROL_SECRET", &secret)
        .stdin(Stdio::null())
        .stdout(Stdio::piped())
        .stderr(Stdio::piped());
    let mut game = Game(command.spawn().map_err(|e| format!("cannot start the game: {e}"))?);
    let all = options.all;
    let printed = [
        game.0.stdout.take().map(|out| thread::spawn(move || show(out, all))),
        game.0.stderr.take().map(|out| thread::spawn(move || show(out, all))),
    ];
    let followed = {
        let log = log.clone();
        thread::spawn(move || follow(&log, all))
    };

    let done = watch(&folder, &installed, &id, &name, &secret, &mut game, seen);
    drop(game);
    for reader in printed.into_iter().flatten() {
        let _ = reader.join();
    }
    drop(followed); // ends with this program
    done
}

/// Reads the mod into the game again after each save, until the game ends.
fn watch(
    folder: &Path,
    installed: &Path,
    id: &str,
    name: &Name,
    secret: &str,
    game: &mut Game,
    mut seen: Snapshot,
) -> Result<(), String> {
    let mut running = || match game.0.try_wait() {
        Ok(None) => Ok(()),
        Ok(Some(status)) => Err(format!("the game ended ({status})")),
        Err(e) => Err(e.to_string()),
    };
    let mut control = loop {
        running()?;
        match Control::open(&name.name, secret) {
            Ok(control) => break control,
            Err(_) => thread::sleep(Duration::from_millis(200)),
        }
    };
    // The socket's folder has done its work: gone now, it cannot stay behind when this program is killed.
    name.remove();
    println!("gtmod: the game runs with {id}; save a file and it is read again");
    println!("gtmod: type find and press Enter, then click a picture in the game: you get the name to replace it by");
    let (line, typed) = channel();
    // In the background of a shell (`gtmod dev my-mod &`) reading the terminal would stop this program.
    #[cfg(unix)]
    unsafe {
        libc::signal(libc::SIGTTIN, libc::SIG_IGN);
    }
    thread::spawn(move || std::io::stdin().lines().map_while(Result::ok).all(|text| line.send(text).is_ok()));
    let mut awaited = false;
    loop {
        let alive = || {
            running()?;
            find(&typed, &mut awaited, |line| control.command(line)).map_err(|e| format!("the game does not answer: {e}"))
        };
        match changed(folder, seen, alive) {
            Ok(now) => seen = now,
            // Closing the game is how this ends.
            Err(end) => {
                println!("gtmod: {end}");
                return Ok(());
            }
        }
        if !build(folder) {
            println!("gtmod: the game still runs the last version that built");
            continue;
        }
        mirror(folder, installed)?;
        let answer = control.command(&format!("reload {id}")).map_err(|e| format!("the game does not answer: {e}"))?;
        println!("gtmod: {answer}");
    }
}

/// Has the game wait for a click when the author asked for one, and shows what it found.
fn find(typed: &Receiver<String>, awaited: &mut bool, mut ask: impl FnMut(&str) -> std::io::Result<String>) -> std::io::Result<()> {
    for line in typed.try_iter() {
        match line.trim() {
            "" => {}
            "find" => {
                let answer = ask("find click")?;
                *awaited = answer.starts_with("ok");
                println!("gtmod: {}", if *awaited { "click the picture in the game's window, or type find off" } else { &answer });
            }
            "find off" => {
                *awaited = false;
                println!("gtmod: {}", if ask("find off")?.starts_with("ok") { "the next click is the game's" } else { "no click was asked for" });
            }
            other => println!("gtmod: {other}? Type find, or save a file of the mod"),
        }
    }
    if *awaited {
        let answer = ask("find")?;
        if answer != "ok waiting" {
            *awaited = false;
            found(&answer).iter().for_each(|line| println!("gtmod: {line}"));
        }
    }
    Ok(())
}

/// The game's answer about a place of the screen for people, the topmost picture first.
fn found(answer: &str) -> Vec<String> {
    let Some(pictures) = answer.strip_prefix("ok ").and_then(|json| serde_json::from_str::<Vec<Value>>(json).ok()) else {
        return vec![answer.to_string()];
    };
    let said = pictures.iter().map(|picture| {
        let text = |field: &str| picture[field].as_str().unwrap_or_default();
        let size = format!("the game's is {} x {}", picture["width"], picture["height"]);
        match text("why") {
            "" if text("name").starts_with("p-") && text("name") != text("palette") => {
                format!("pictures/replace/{}.png  (a car's paint, in every size; {size})", text("name"))
            }
            "" => format!("pictures/replace/{}.png  ({size})", text("name")),
            "text" => "a letter of a text: a mod cannot replace it".into(),
            "mod" => format!("{}: not the game's", text("file")),
            "mod_car" => "a mod's car: its pictures are in its model".into(),
            _ => "made by the game while it runs (a film, a copy of the screen), with another name each time: a mod cannot replace it".into(),
        }
    });
    let mut lines: Vec<String> =
        said.enumerate().map(|(n, line)| if n == 0 { line } else { format!("  under it: {line}") }).collect();
    if lines.is_empty() {
        lines.push("no picture there, only colour".into());
    }
    lines
}

/// `gtmod build`, its errors as `file:line:column: what`.
fn build(folder: &Path) -> bool {
    let (json, code) = crate::build::run_build(&[folder.to_string_lossy().into_owned()]);
    let response: Value = serde_json::from_str(&json).unwrap_or_default();
    for diagnostic in response["diagnostics"].as_array().into_iter().flatten() {
        println!("gtmod: {}", diagnostic_line(diagnostic));
    }
    code == 0
}

fn diagnostic_line(diagnostic: &Value) -> String {
    let message = diagnostic["message"].as_str().unwrap_or_default();
    match diagnostic["file"].as_str() {
        Some(file) => {
            let mut place = file.to_string();
            for key in ["line", "col"] {
                if let Some(n) = diagnostic[key].as_u64() {
                    place.push_str(&format!(":{n}"));
                }
            }
            format!("{place}: {message}")
        }
        None => message.to_string(),
    }
}

/// Puts the mod into the dev preset with the launcher and asks it how to start the game.
fn launch_plan(options: &Options, data: &Path, folder: &Path, id: &str) -> Result<Value, String> {
    let launcher = options.launcher.clone().unwrap_or_else(find_launcher);
    let run = |args: &[&str]| -> Result<String, String> {
        let mut command = Command::new(&launcher);
        command.arg("--state-dir").arg(data).arg("--standard-memstick").arg(data.join("memstick"));
        if let Some(game) = &options.game_exe {
            command.arg("--game-exe").arg(game);
        }
        let out = command.args(args).output().map_err(|e| format!("cannot run {}: {e}; give --launcher", launcher.display()))?;
        if out.status.success() {
            Ok(String::from_utf8_lossy(&out.stdout).into_owned())
        } else {
            Err(String::from_utf8_lossy(&out.stderr).trim().to_string())
        }
    };
    if !data.join("profiles").join(PRESET).join("profile.json").is_file() {
        // With a copy of the save of the game without mods.
        run(&["--create-preset", PRESET, "--preset-name", "gtmod dev", "--copy-save-from", "vanilla"])?;
    }
    let folder = folder.to_string_lossy();
    let mut install = vec!["--profile", PRESET, "--install-mod", &*folder];
    if options.allow_unsafe {
        install.extend(["--grant", id]);
    }
    install.extend(["--enable-mod", id]);
    run(&install).map_err(|e| {
        if e.contains("permission") {
            format!("{e}\nthis mod needs a permission; if it is your own, run again with --allow-unsafe")
        } else {
            e
        }
    })?;
    let plan = run(&["--profile", PRESET, "--print-launch-plan"])?;
    serde_json::from_str(&plan).map_err(|e| format!("the launcher's plan cannot be read: {e}"))
}

/// The folder of the launcher's copy of the mod, which the game loads.
fn installed_folder(plan: &Value, id: &str) -> Result<PathBuf, String> {
    let path = plan["profile_resolved_path"].as_str().ok_or("the launch plan lacks the mods")?;
    let text = fs::read(path).map_err(|e| format!("{path}: {e}"))?;
    let resolved: Value = serde_json::from_slice(&text).map_err(|e| format!("{path}: {e}"))?;
    resolved["mods"]
        .as_array()
        .and_then(|mods| mods.iter().find(|m| m["id"] == id))
        .and_then(|m| m["path"].as_str())
        .map(PathBuf::from)
        .ok_or_else(|| format!("{path} does not list {id}"))
}

fn find_launcher() -> PathBuf {
    let program = format!("gtlauncher{}", std::env::consts::EXE_SUFFIX);
    let beside = std::env::current_exe().ok().map(|exe| exe.with_file_name(&program));
    let installed = std::env::var_os("LOCALAPPDATA")
        .filter(|_| cfg!(windows))
        .map(|base| PathBuf::from(base).join("GT Beyond").join(&program));
    beside.into_iter().chain(installed).find(|path| path.is_file()).unwrap_or_else(|| program.into())
}

/// Where GT Beyond keeps its data (rust/launcher/src/paths.rs).
fn data_dir() -> Option<PathBuf> {
    let var = |name: &str| std::env::var_os(name).filter(|v| !v.is_empty()).map(PathBuf::from);
    if let Some(home) = var("GT_BEYOND_HOME") {
        return Some(home);
    }
    let xdg = |name: &str, under: &str| var(name).filter(|p| p.is_absolute()).or_else(|| Some(std::env::home_dir()?.join(under)));
    let config = if cfg!(windows) { var("APPDATA") } else { xdg("XDG_CONFIG_HOME", ".config") };
    let moved = config
        .and_then(|base| fs::read_to_string(base.join("GT Beyond").join("data-folder")).ok())
        .map(|text| PathBuf::from(text.trim_end_matches(['\n', '\r'])))
        .filter(|path| path.is_absolute());
    moved.or_else(|| {
        if cfg!(windows) {
            Some(var("LOCALAPPDATA")?.join("GT Beyond").join("data"))
        } else {
            Some(xdg("XDG_DATA_HOME", ".local/share")?.join("GT Beyond"))
        }
    })
}

type Snapshot = BTreeMap<PathBuf, (SystemTime, u64)>;

/// The files of the mod that a person writes: not what the build writes, the editor's types or hidden files.
fn snapshot(folder: &Path) -> Snapshot {
    fn walk(dir: &Path, top: bool, out: &mut Snapshot) {
        for entry in fs::read_dir(dir).into_iter().flatten().flatten() {
            let name = entry.file_name();
            let name = name.to_string_lossy();
            if name.starts_with('.') || name.ends_with('~') || name.ends_with(".gtmod") {
                continue;
            }
            let Ok(meta) = entry.metadata() else { continue };
            if meta.is_dir() {
                if !(top && (name == "build" || name == "types")) {
                    walk(&entry.path(), false, out);
                }
            } else {
                out.insert(entry.path(), (meta.modified().unwrap_or(SystemTime::UNIX_EPOCH), meta.len()));
            }
        }
    }
    let mut out = Snapshot::new();
    walk(folder, true, &mut out);
    out
}

/// Waits until a file has changed and the changes have stopped; `alive` ends the wait.
fn changed(folder: &Path, seen: Snapshot, mut alive: impl FnMut() -> Result<(), String>) -> Result<Snapshot, String> {
    let mut last = None;
    loop {
        thread::sleep(Duration::from_millis(300));
        alive()?;
        let now = snapshot(folder);
        if now != seen && last.as_ref() == Some(&now) {
            return Ok(now);
        }
        last = Some(now);
    }
}

/// Makes `to` hold what `from` holds (without hidden files and links, which the launcher refuses).
fn mirror(from: &Path, to: &Path) -> Result<(), String> {
    let fail = |path: &Path, e: std::io::Error| format!("{}: {e}", path.display());
    fs::create_dir_all(to).map_err(|e| fail(to, e))?;
    let mut kept = Vec::new();
    for entry in fs::read_dir(from).map_err(|e| fail(from, e))? {
        let entry = entry.map_err(|e| fail(from, e))?;
        let name = entry.file_name();
        let kind = entry.file_type().map_err(|e| fail(&entry.path(), e))?;
        if name.to_string_lossy().starts_with('.') || kind.is_symlink() {
            continue;
        }
        let target = to.join(&name);
        if kind.is_dir() {
            mirror(&entry.path(), &target)?;
        } else {
            fs::copy(entry.path(), &target).map_err(|e| fail(&target, e))?;
        }
        kept.push(name);
    }
    for entry in fs::read_dir(to).map_err(|e| fail(to, e))? {
        let entry = entry.map_err(|e| fail(to, e))?;
        if !kept.contains(&entry.file_name()) {
            let path = entry.path();
            if path.is_dir() { fs::remove_dir_all(&path) } else { fs::remove_file(&path) }.map_err(|e| fail(&path, e))?;
        }
    }
    Ok(())
}

/// The lines of the game worth showing: what is about mods, what they did, and why the game could not run.
fn wanted(line: &str) -> bool {
    line.starts_with("[mods]") || line.starts_with("gt_native:") || (line.starts_with("[gtts] ") && !line.starts_with("[gtts] event "))
}

fn show(out: impl Read, all: bool) {
    for line in BufReader::new(out).split(b'\n').map_while(Result::ok) {
        let line = String::from_utf8_lossy(&line);
        if all || wanted(&line) {
            println!("{}", line.trim_end());
        }
    }
}

/// The game's own log as it grows.
fn follow(log: &Path, all: bool) {
    let mut at = 0;
    let mut pending = Vec::new();
    loop {
        thread::sleep(Duration::from_millis(200));
        let Ok(mut file) = fs::File::open(log) else { continue };
        if file.seek(std::io::SeekFrom::Start(at)).is_err() {
            continue;
        }
        at += file.read_to_end(&mut pending).unwrap_or(0) as u64;
        if let Some(end) = pending.iter().rposition(|&b| b == b'\n') {
            show(&pending[..=end], all);
            pending.drain(..=end);
        }
    }
}

/// Ends the game with this program's error.
struct Game(Child);

impl Drop for Game {
    fn drop(&mut self) {
        let _ = self.0.kill();
        let _ = self.0.wait();
    }
}

/// The connection's name, made for this start: a socket in a folder of this user alone, or a pipe's name.
struct Name {
    name: String,
    folder: Option<PathBuf>,
}

impl Name {
    fn remove(&self) {
        if let Some(folder) = &self.folder {
            let _ = fs::remove_dir_all(folder);
        }
    }

    fn new(random: &str) -> Result<Self, String> {
        #[cfg(unix)]
        {
            use std::os::unix::fs::DirBuilderExt;
            // A socket's path has 107 bytes at most.
            let mut base = std::env::temp_dir();
            if base.as_os_str().len() > 70 {
                base = "/tmp".into();
            }
            let folder = base.join(format!("gtmod-dev-{random}"));
            fs::DirBuilder::new().mode(0o700).create(&folder).map_err(|e| format!("{}: {e}", folder.display()))?;
            Ok(Name { name: folder.join("game").to_string_lossy().into_owned(), folder: Some(folder) })
        }
        #[cfg(not(unix))]
        Ok(Name { name: format!("gtbeyond-{random}"), folder: None })
    }
}

impl Drop for Name {
    fn drop(&mut self) {
        self.remove();
    }
}

struct Control {
    reader: BufReader<Box<dyn Read>>,
    writer: Box<dyn Write>,
}

impl Control {
    fn open(name: &str, secret: &str) -> std::io::Result<Self> {
        #[cfg(unix)]
        let (read, write) = {
            let stream = std::os::unix::net::UnixStream::connect(name)?;
            (stream.try_clone()?, stream)
        };
        #[cfg(not(unix))]
        let (read, write) = {
            let pipe = fs::OpenOptions::new().read(true).write(true).open(format!(r"\\.\pipe\{name}"))?;
            (pipe.try_clone()?, pipe)
        };
        let mut control = Control { reader: BufReader::new(Box::new(read)), writer: Box::new(write) };
        control.command(&format!("auth {secret}"))?;
        Ok(control)
    }

    /// One command and the game's answer, which comes once it has done it.
    fn command(&mut self, line: &str) -> std::io::Result<String> {
        self.writer.write_all(format!("{line}\n").as_bytes())?;
        self.writer.flush()?;
        let mut answer = String::new();
        if self.reader.read_line(&mut answer)? == 0 {
            return Err(std::io::ErrorKind::UnexpectedEof.into());
        }
        Ok(answer.trim_end().to_string())
    }
}

fn hex(bytes: &[u8]) -> String {
    bytes.iter().map(|b| format!("{b:02x}")).collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_save_is_seen_once_it_is_done_and_the_build_output_is_not_one() {
        let dir = std::env::temp_dir().join(format!("gtmod-dev-watch-{}", std::process::id()));
        fs::create_dir_all(dir.join("scripts")).unwrap();
        fs::write(dir.join("scripts/main.ts"), "a").unwrap();
        let seen = snapshot(&dir);
        fs::create_dir_all(dir.join("build/adc")).unwrap();
        fs::write(dir.join("build/adc/main.adc"), "x").unwrap();
        fs::write(dir.join(".swp"), "x").unwrap();
        assert_eq!(snapshot(&dir), seen, "what the build writes would start a build again, for ever");
        fs::write(dir.join("scripts/main.ts"), "ab").unwrap();
        assert!(changed(&dir, seen, || Ok(())).unwrap().values().any(|(_, len)| *len == 2));
        fs::remove_dir_all(dir).unwrap();
    }

    #[test]
    fn a_click_is_asked_for_once_and_its_pictures_are_named() {
        let (line, typed) = channel();
        let mut awaited = false;
        let mut asked = Vec::new();
        let mut game = |answers: &[&str], awaited: &mut bool| {
            let mut answers = answers.iter();
            asked.clear();
            find(&typed, awaited, |line| {
                asked.push(line.to_string());
                Ok(answers.next().expect("one more question").to_string())
            })
            .unwrap();
            asked.clone()
        };
        assert!(game(&[], &mut awaited).is_empty(), "nobody asked for anything");
        line.send(" find ".into()).unwrap();
        assert_eq!(game(&["ok 5", "ok waiting"], &mut awaited), ["find click", "find"]);
        assert_eq!(game(&["ok []"], &mut awaited), ["find"]);
        line.send("find".into()).unwrap();
        line.send("find off".into()).unwrap();
        assert_eq!(game(&["ok 5", "ok 6"], &mut awaited), ["find click", "find off"], "given up");
        assert!(game(&[], &mut awaited).is_empty(), "one click, one answer");
        line.send("find".into()).unwrap();
        assert_eq!(game(&["error: this program has no window to click in"], &mut awaited), ["find click"]);
        assert!(!awaited);
    }

    #[test]
    fn found_pictures_are_the_files_a_mod_needs() {
        let answer = r#"ok [{"why":"text","key":"32x32-0123456789abcdef","width":32,"height":32},
            {"name":"p-0123456789abcdef-00ff03","palette":"p-0123456789abcdef-00ff03-128x64","key":"128x64-0123456789abcdef","width":128,"height":64},
            {"name":"p-0123456789abcdef-00ff03-8x8","palette":"p-0123456789abcdef-00ff03-8x8","key":"8x8-0123456789abcdef","width":8,"height":8},
            {"why":"mod","file":"my-mod/pictures/flag.png","key":"8x8-0123456789abcdee","width":8,"height":8}]"#;
        let lines = found(answer);
        assert_eq!(lines.len(), 4);
        assert!(lines[0].contains("cannot replace"), "{}", lines[0]);
        assert!(lines[1].starts_with("  under it: pictures/replace/p-0123456789abcdef-00ff03.png  (a car's paint"), "{}", lines[1]);
        assert!(lines[2].starts_with("  under it: pictures/replace/p-0123456789abcdef-00ff03-8x8.png  (the game's is 8 x 8"), "{}", lines[2]);
        assert!(lines[3].contains("my-mod/pictures/flag.png"), "{}", lines[3]);
        assert_eq!(found("ok []"), ["no picture there, only colour"]);
        assert_eq!(found("error: no"), ["error: no"]);
    }

    #[test]
    fn the_game_gets_the_folder_as_it_is_now() {
        let root = std::env::temp_dir().join(format!("gtmod-dev-mirror-{}", std::process::id()));
        let (from, to) = (root.join("from"), root.join("to"));
        fs::create_dir_all(from.join("pictures")).unwrap();
        fs::create_dir_all(to.join("sounds")).unwrap();
        fs::write(from.join("pictures/a.png"), "new").unwrap();
        fs::write(to.join("sounds/gone.ogg"), "old").unwrap();
        mirror(&from, &to).unwrap();
        assert_eq!(fs::read_to_string(to.join("pictures/a.png")).unwrap(), "new");
        assert!(!to.join("sounds").exists(), "a file taken out of the mod stays out of the game");
        fs::remove_dir_all(root).unwrap();
    }
}
