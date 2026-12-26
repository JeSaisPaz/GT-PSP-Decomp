//! r9: differential harness for rewrites. Compiles each rewrite with psp-gcc and runs it and the
//! original EBOOT code on the same recorded contexts and fuzz variants, comparing memory, return
//! and callee-saved registers, and calls.
mod analysis;
mod context;
mod cpu;
mod decode;
mod eboot;
mod function;
mod hle;
mod judge;
mod mem;
mod paths;
mod report;
mod rewrite;
mod sensitivity;
mod tables;
mod values;

use eboot::{Eboot, LOAD, Res};
use function::{Entry, Options, Shared, Worker};
use report::Row;
use sensitivity::{Mutation, Probe};
use serde::Serialize;
use std::cell::LazyCell;
use std::collections::{BTreeMap, HashMap};
use std::io::Write;
use std::path::{Path, PathBuf};
use std::process::{Command, ExitCode, Stdio};
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::{Mutex, mpsc};
use std::time::Instant;

const USAGE: &str = "\
usage: gt-r9 <target> [--contexts N] [--fuzz M] [--jobs J] [--ctx-dir DIR] [--out NAME]

target: a list file (lines `0xADDR [path [name]]`, a .c path, or a subsystem), a subsystem of
        rewrite/, one .c file, or 0xADDR (ELF or runtime address of a rewritten function); an
        address without a path means the file config/link_manifest.tsv links
--contexts N   recorded contexts per function, 0 for all (default 4)
--fuzz M       mutated contexts per function (default 4)
--jobs J       worker threads (default: DIFF_JOBS, else 4)
--ctx-dir DIR  preferred capture directory (default: GT_DIFF_CTX_DIR, else work/diff/ctx_recomp)
--mutations N  instead of verdicts, change N executed instructions of every passing rewrite, one
               at a time, and report which changes the comparison catches
               (work/diff/results/NAME.mutations.jsonl)
--paths        instead of verdicts, list what the two sides pass to calls and store differently on
               any path, without running them (work/diff/results/NAME.paths.txt); each line needs a look
--out NAME     results name (default: the target's); writes work/diff/results/NAME.jsonl and
               NAME.summary.json. A single function prints its row instead, unless given.

Exit status: 0 done (read the rows for verdicts), 1 a single function's FAIL or ERROR,
             2 bad usage or environment.";

pub fn hex(s: &str) -> Res<u32> {
    let digits = s.strip_prefix("0x").or(s.strip_prefix("0X")).unwrap_or(s);
    u32::from_str_radix(digits, 16).map_err(|_| format!("bad address {s:?}"))
}

/// The address in a rewrite's header comment (`EBOOT 0x0030f038`, or a leading `/* 0x...`).
fn header_address(text: &str) -> Option<u32> {
    let digits = |s: &str| {
        let s = s.trim_start();
        let s = s.strip_prefix("0x").unwrap_or(s);
        s.get(..8).and_then(|d| u32::from_str_radix(d, 16).ok())
    };
    let tagged = text
        .match_indices("EBOOT")
        .filter(|(i, _)| text[i + 5..].starts_with(char::is_whitespace));
    let mut tagged = tagged.filter_map(|(i, _)| digits(&text[i + 5..]));
    tagged.next().or_else(|| {
        let comment = text.trim_start().strip_prefix("/*")?;
        let first_digit = comment.find(|c: char| c.is_ascii_digit())?;
        comment[first_digit..]
            .starts_with("0x")
            .then(|| digits(&comment[first_digit..]))?
    })
}

fn entry_for(root: &Path, source: &Path) -> Res<Entry> {
    let text = String::from_utf8_lossy(&eboot::read(root.join(source))?).into_owned();
    let name = source
        .file_stem()
        .unwrap_or_default()
        .to_string_lossy()
        .into_owned();
    let addr = header_address(&text).ok_or_else(|| {
        format!(
            "{}: no EBOOT address in the header comment",
            source.display()
        )
    })?;
    Ok(Entry {
        addr,
        source: source.to_owned(),
        name,
    })
}

fn subsystem(root: &Path, name: &str) -> Res<Vec<Entry>> {
    let dir = Path::new("rewrite").join(name);
    let mut files: Vec<PathBuf> = std::fs::read_dir(root.join(&dir))
        .map_err(|_| format!("not a list file, .c file, address or rewrite subsystem: {name}"))?
        .flatten()
        .map(|e| dir.join(e.file_name()))
        .filter(|p| p.extension().is_some_and(|e| e == "c"))
        .collect();
    files.sort();
    files.iter().map(|f| entry_for(root, f)).collect()
}

fn to_elf(addr: u32) -> u32 {
    if addr >= LOAD { addr - LOAD } else { addr }
}

/// The file the game links for each function (config/link_manifest.tsv); rewrite/ also holds older copies.
fn linked_files(root: &Path) -> Res<HashMap<u32, PathBuf>> {
    let text = std::fs::read_to_string(root.join("config/link_manifest.tsv"))
        .map_err(|e| format!("config/link_manifest.tsv: {e}"))?;
    let mut files = HashMap::new();
    for line in text.lines().filter(|l| !l.starts_with('#')) {
        if let [addr, source, ..] = line.split('\t').collect::<Vec<_>>()[..] {
            files.insert(hex(addr)?, PathBuf::from(source));
        }
    }
    Ok(files)
}

fn find_function(root: &Path, linked: &HashMap<u32, PathBuf>, addr: u32) -> Res<Entry> {
    if let Some(source) = linked.get(&addr) {
        let name = source.file_stem().unwrap_or_default();
        return Ok(Entry {
            addr,
            source: source.clone(),
            name: name.to_string_lossy().into_owned(),
        });
    }
    // Not linked yet: a new rewrite.
    let folders = std::fs::read_dir(root.join("rewrite")).map_err(|e| e.to_string())?;
    let mut folders: Vec<_> = folders
        .flatten()
        .filter(|e| e.path().is_dir())
        .map(|e| e.file_name())
        .collect();
    folders.sort();
    let tag = format!("{addr:08x}");
    for folder in folders {
        for file in std::fs::read_dir(root.join("rewrite").join(&folder))
            .into_iter()
            .flatten()
            .flatten()
        {
            let source = Path::new("rewrite").join(&folder).join(file.file_name());
            if source.extension().is_some_and(|e| e == "c")
                && let Ok(text) = std::fs::read(root.join(&source))
                && memchr::memmem::find(&text.to_ascii_lowercase(), tag.as_bytes()).is_some()
                && let Ok(e) = entry_for(root, &source)
                && e.addr == addr
            {
                return Ok(e);
            }
        }
    }
    Err(format!("no rewrite of 0x{addr:08x}"))
}

/// Results name and entries of a target.
fn collect(root: &Path, target: &str) -> Res<(String, Vec<Entry>, bool)> {
    let path = Path::new(target);
    if target.ends_with(".c") {
        let e = entry_for(root, path)?;
        return Ok((e.name.clone(), vec![e], true));
    }
    if target.starts_with("0x") {
        let e = find_function(root, &linked_files(root)?, to_elf(hex(target)?))?;
        return Ok((e.name.clone(), vec![e], true));
    }
    let Ok(text) = std::fs::read_to_string(path) else {
        return Ok((target.to_owned(), subsystem(root, target)?, false));
    };
    let linked = LazyCell::new(|| linked_files(root));
    let mut entries = Vec::new();
    for line in text
        .lines()
        .map(str::trim)
        .filter(|l| !l.is_empty() && !l.starts_with('#'))
    {
        match line.split_whitespace().collect::<Vec<_>>()[..] {
            [addr, source, ref rest @ ..] if addr.starts_with("0x") => {
                let source = PathBuf::from(source);
                let stem = || {
                    source
                        .file_stem()
                        .unwrap_or_default()
                        .to_string_lossy()
                        .into_owned()
                };
                let name = rest.first().map_or_else(stem, |n| n.to_string());
                entries.push(Entry {
                    addr: to_elf(hex(addr)?),
                    name,
                    source,
                });
            }
            [addr] if addr.starts_with("0x") => {
                let files = linked.as_ref().map_err(Clone::clone)?;
                entries.push(find_function(root, files, to_elf(hex(addr)?))?);
            }
            [source] if source.ends_with(".c") => entries.push(entry_for(root, Path::new(source))?),
            [name] => entries.extend(subsystem(root, name)?),
            _ => return Err(format!("{target}: bad line {line:?}")),
        }
    }
    let name = path
        .file_stem()
        .unwrap_or_default()
        .to_string_lossy()
        .into_owned();
    Ok((name, entries, false))
}

struct Args {
    target: String,
    options: Options,
    jobs: usize,
    out: Option<String>,
    mutations: usize,
    paths: bool,
}

fn parse_args(root: &Path) -> Res<Args> {
    let env = |name: &str| std::env::var(name).ok().filter(|v| !v.is_empty());
    let number = |s: String| s.parse::<u32>().map_err(|_| format!("bad number {s:?}"));
    let mut target = None;
    let (mut contexts, mut fuzz) = (4, 4);
    let mut jobs = env("DIFF_JOBS").map_or(Ok(4), number)?;
    let mut ctx_dir = env("GT_DIFF_CTX_DIR").unwrap_or("work/diff/ctx_recomp".into());
    let mut out = None;
    let mut mutations = 0;
    let mut paths = false;
    let mut args = std::env::args().skip(1);
    while let Some(arg) = args.next() {
        let mut value = || args.next().ok_or_else(|| format!("{arg} needs a value"));
        match arg.as_str() {
            "--contexts" => contexts = number(value()?)?,
            "--fuzz" => fuzz = number(value()?)?,
            "--jobs" => jobs = number(value()?)?,
            "--ctx-dir" => ctx_dir = value()?,
            "--out" => out = Some(value()?),
            "--mutations" => mutations = number(value()?)?,
            "--paths" => paths = true,
            _ if arg.starts_with('-') || target.is_some() => {
                return Err(format!("unexpected argument {arg}"));
            }
            _ => target = Some(arg),
        }
    }
    let work = root.join("work/diff");
    let first = root.join(ctx_dir);
    let first_name = if first.ends_with("ctx_ppsspp") {
        "ppsspp"
    } else {
        "recomp"
    };
    let context_dirs = vec![
        (first, first_name),
        (work.join("ctx_ppsspp"), "ppsspp"),
        (work.join("ctx"), "captured"),
    ];
    if !context_dirs[0].0.join("_base.z").is_file() {
        return Err(format!(
            "{}: no _base.z (not a capture directory)",
            context_dirs[0].0.display()
        ));
    }
    Ok(Args {
        target: target.ok_or("no target")?,
        options: Options {
            contexts: contexts as usize,
            fuzz,
            context_dirs,
        },
        jobs: jobs.max(1) as usize,
        out,
        mutations: mutations as usize,
        paths,
    })
}

/// Contexts for functions no capture reached; synth.py types them from the rewrite's headers.
fn generate_synthetic(
    shared: &Shared,
    entries: &[Entry],
    jobs: usize,
) -> Res<HashMap<(u32, PathBuf), PathBuf>> {
    let missing: Vec<&Entry> = entries
        .iter()
        .filter(|e| shared.captured_files(e.addr).is_none())
        .collect();
    if missing.is_empty() {
        return Ok(HashMap::new());
    }
    let line = |e: &&Entry| format!("0x{:08x} {}\n", e.addr, e.source.display());
    let mut child = Command::new("python3")
        .args(["tools/diff/synth.py", "-"])
        .env("DIFF_JOBS", jobs.to_string())
        .current_dir(&shared.root)
        .stdin(Stdio::piped())
        .stdout(Stdio::piped())
        .spawn()
        .map_err(|e| format!("synth.py: {e}"))?;
    // synth.py reads the whole list before it prints anything.
    let list: String = missing.iter().map(line).collect();
    let written = child.stdin.take().unwrap().write_all(list.as_bytes());
    let out = written
        .and_then(|()| child.wait_with_output())
        .map_err(|e| format!("synth.py: {e}"))?;
    if !out.status.success() {
        return Err("synth.py failed".into());
    }
    let text = String::from_utf8_lossy(&out.stdout);
    let rows = text.lines().filter_map(|l| {
        let mut words = l.splitn(3, ' ');
        Some((words.next()?, words.next()?, words.next()?))
    });
    rows.map(|(addr, source, dir)| Ok(((hex(addr)?, source.into()), dir.into())))
        .collect()
}

/// Runs `work` on every entry with `jobs` threads; `done` sees results as they finish, the
/// returned list is in entry order.
fn for_all<T: Send>(
    entries: &[Entry],
    jobs: usize,
    work: impl Fn(&mut Worker, &Entry) -> T + Sync,
    mut done: impl FnMut(&T) -> Res<()>,
) -> Res<Vec<T>> {
    let next = AtomicUsize::new(0);
    let (send, receive) = mpsc::channel();
    let mut results: Vec<Option<T>> = entries.iter().map(|_| None).collect();
    std::thread::scope(|scope| -> Res<()> {
        for _ in 0..jobs.min(entries.len()) {
            let (send, next, work) = (send.clone(), &next, &work);
            scope.spawn(move || {
                let mut worker = Worker::default();
                loop {
                    let index = next.fetch_add(1, Ordering::Relaxed);
                    let Some(entry) = entries.get(index) else {
                        break;
                    };
                    let _ = send.send((index, work(&mut worker, entry)));
                }
            });
        }
        drop(send);
        for (index, result) in receive {
            done(&result)?;
            results[index] = Some(result);
        }
        Ok(())
    })?;
    Ok(results
        .into_iter()
        .map(|r| r.expect("every entry was run"))
        .collect())
}

fn write(path: &Path, text: &str) -> Res<()> {
    let tmp = path.with_extension("tmp");
    std::fs::write(&tmp, text)
        .and_then(|()| std::fs::rename(&tmp, path))
        .map_err(|e| format!("{}: {e}", path.display()))
}

/// For output someone may stop reading (`| head`).
fn say(text: &str) {
    let _ = std::io::stdout().write_all(text.as_bytes());
}

fn json_line(value: &impl Serialize) -> String {
    serde_json::to_string(value).unwrap() + "\n"
}

fn probe_mutations(
    shared: &Shared,
    entries: &[Entry],
    jobs: usize,
    count: usize,
    path: &Path,
) -> Res<()> {
    let probe = |worker: &mut Worker, e: &Entry| {
        sensitivity::probe(shared, worker, e, count).unwrap_or_else(|error| {
            eprintln!("0x{:08x} {}: {error}", e.addr, e.source.display());
            Probe::default()
        })
    };
    let probes = for_all(entries, jobs, probe, |_| Ok(()))?;
    let total: usize = probes.iter().map(|p| p.total).sum();
    let executed: usize = probes.iter().map(|p| p.executed).sum();
    let all: Vec<&Mutation> = probes.iter().flat_map(|p| &p.changes).collect();
    write(path, &all.iter().map(json_line).collect::<String>())?;
    let caught = all.iter().filter(|m| m.caught).count();
    let mut causes = BTreeMap::new();
    all.iter()
        .filter_map(|m| m.cause)
        .for_each(|c| *causes.entry(c).or_insert(0) += 1);
    let share = 100.0 * caught as f64 / all.len().max(1) as f64;
    say(&format!(
        "changes={} caught={caught} ({share:.1}%)\n",
        all.len()
    ));
    causes
        .iter()
        .for_each(|(cause, n)| say(&format!("  survived {n}: {cause}\n")));
    let ran = 100.0 * executed as f64 / total.max(1) as f64;
    say(&format!(
        "never changed: {} of {total} instructions no test ran ({ran:.1}% ran)\nresults: {}\n",
        total - executed,
        path.display()
    ));
    Ok(())
}

/// Whether to exit with success.
fn run() -> Res<bool> {
    let started = Instant::now();
    let cwd = std::env::current_dir().map_err(|e| e.to_string())?;
    let root = cwd
        .ancestors()
        .find(|p| p.join("rewrite").is_dir() && p.join("tools/diff").is_dir());
    let root = root.ok_or("run from inside the repository")?.to_owned();
    let args = match parse_args(&root) {
        Ok(a) => a,
        Err(e) => {
            eprintln!("{e}\n{USAGE}");
            std::process::exit(2);
        }
    };
    let (name, entries, single) = collect(&root, &args.target)?;
    let work = root.join("work/diff");
    let eboot = Eboot::load(&root)?;
    let mut shared = Shared {
        compiler: rewrite::Compiler::new(&root, &work, &eboot)?,
        tables: tables::Tables::load(&work)?,
        eboot,
        options: args.options,
        root,
        baselines: Mutex::new(HashMap::new()),
        synthetic: HashMap::new(),
    };
    let results = work.join("results");
    std::fs::create_dir_all(&results).map_err(|e| e.to_string())?;
    let print_only = single && args.out.is_none();
    let name = args.out.unwrap_or(name);
    if args.paths {
        let compare = |_: &mut Worker, e: &Entry| {
            let lines = function::compare_paths(&shared, e).unwrap_or_else(|error| vec![error]);
            let head = format!("0x{:08x} {}: ", e.addr, e.source.display());
            lines
                .iter()
                .map(|l| format!("{head}{l}\n"))
                .collect::<String>()
        };
        let text = for_all(&entries, args.jobs, compare, |_| Ok(()))?.concat();
        if print_only {
            say(&text);
        } else {
            write(&results.join(format!("{name}.paths.txt")), &text)?;
        }
        return Ok(text.is_empty());
    }
    shared.synthetic = generate_synthetic(&shared, &entries, args.jobs)?;
    if args.mutations > 0 {
        let path = results.join(format!("{name}.mutations.jsonl"));
        probe_mutations(&shared, &entries, args.jobs, args.mutations, &path)?;
        return Ok(true);
    }

    let check = |worker: &mut Worker, entry: &Entry| {
        let started = Instant::now();
        let mut row = function::check(&shared, worker, entry)
            .unwrap_or_else(|error| Row::failed(entry, error));
        row.elapsed_s = (started.elapsed().as_secs_f64() * 1e4).round() / 1e4;
        row
    };
    if print_only {
        let row = &for_all(&entries, 1, check, |_| Ok(()))?[0];
        say(&json_line(row));
        return Ok(!matches!(row.status.as_str(), "FAIL" | "ERROR"));
    }
    // Rows land in the file as they finish; the final file is in list order.
    let jsonl = results.join(format!("{name}.jsonl"));
    let mut partial = std::fs::File::create(&jsonl).map_err(|e| e.to_string())?;
    let rows = for_all(&entries, args.jobs, check, |row| {
        partial
            .write_all(json_line(row).as_bytes())
            .map_err(|e| e.to_string())
    })?;
    write(&jsonl, &rows.iter().map(json_line).collect::<String>())?;
    let elapsed = (started.elapsed().as_secs_f64() * 100.0).round() / 100.0;
    let summary = report::summary(&name, &rows, elapsed, args.jobs);
    let summary_path = results.join(format!("{name}.summary.json"));
    write(
        &summary_path,
        &(serde_json::to_string_pretty(&summary).unwrap() + "\n"),
    )?;
    say(&report::text(&summary, &rows));
    say(&format!(
        "results: {} summary: {}\n",
        jsonl.display(),
        summary_path.display()
    ));
    Ok(true)
}

fn main() -> ExitCode {
    match run() {
        Ok(true) => ExitCode::SUCCESS,
        Ok(false) => ExitCode::FAILURE,
        Err(e) => {
            eprintln!("gt-r9: {e}");
            ExitCode::from(2)
        }
    }
}
