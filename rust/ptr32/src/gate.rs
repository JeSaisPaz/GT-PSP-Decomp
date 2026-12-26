//! Fast folder gate: HEAD psp-gcc objects cached by preprocessed-content hash,
//! folders gated in parallel, byte-identical / layout parity / check.sh unchanged.
use crate::clang::{self, Lib};
use crate::layout;
use crate::{temp_dir, TempDir};
use sha2::{Digest, Sha256};
use std::collections::BTreeSet;
use std::fs;
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};
use std::sync::{Arc, Mutex};
use std::thread;

struct FolderInfo {
    display: String,
    name: String,
    rel: String, // rewrite/<name>
}

#[derive(Clone, Debug, Default)]
struct FolderGateResult {
    out: String,
    ok: bool,
}

fn tail_from_line4(data: &[u8]) -> Vec<u8> {
    let mut count = 0usize;
    for (i, &b) in data.iter().enumerate() {
        if b == b'\n' {
            count += 1;
            if count == 3 {
                return data[i + 1..].to_vec();
            }
        }
    }
    Vec::new()
}

fn generate_key(
    root: &Path,
    pspgcc: &str,
    flags: &[String],
    old_src: &Path,
    old_inc: &Path,
) -> Vec<u8> {
    let mut cmd = Command::new(pspgcc);
    cmd.args(flags);
    cmd.arg(format!("-I{}", old_inc.display()));
    cmd.args(["-E", "-P"]);
    cmd.arg(old_src);
    cmd.current_dir(root);
    cmd.stdout(Stdio::piped());
    cmd.stderr(Stdio::null());
    let out = cmd.output();
    let mut hasher = Sha256::new();
    match out {
        Ok(o) if o.status.success() => {
            hasher.update(&o.stdout);
        }
        _ => {
            // Fallback for an uncompilable old file: still distinct and deterministic.
            let src = fs::read(old_src).unwrap_or_default();
            hasher.update(&src);
            hasher.update(b"preprocess-failed");
        }
    }
    hasher.update(b"\0");
    hasher.update(flags.join(" ").as_bytes());
    hasher.update(b"\0");
    hasher.update(pspgcc.as_bytes());
    let digest = hasher.finalize();
    let mut hex = String::with_capacity(64);
    for b in digest {
        hex.push_str(&format!("{:02x}", b));
    }
    hex.into_bytes()
}

fn run_capture(cmd: &mut Command) -> Result<std::process::Output, String> {
    cmd.output().map_err(|e| format!("spawn failed: {}", e))
}

fn gate_folder(
    root: &Path,
    old_root: &Path,
    info: &FolderInfo,
    cache_dir: &Path,
    jobs_unused: usize,
) -> FolderGateResult {
    let _ = jobs_unused;
    let mut out = String::new();
    let pspgcc = layout::pspgcc();
    let pspobjdump = if let Some(prefix) = pspgcc.strip_suffix("gcc") {
        format!("{}objdump", prefix)
    } else {
        "objdump".to_string()
    };
    let folder_path = root.join(&info.rel);
    let old_folder = old_root.join(&info.rel);
    let old_inc = old_root.join("rewrite/include");
    let new_inc = root.join("rewrite/include");

    // Source files, sorted like shell globs.
    let mut c_files: Vec<PathBuf> = Vec::new();
    if let Ok(rd) = fs::read_dir(&folder_path) {
        for e in rd.flatten() {
            let p = e.path();
            if p.extension().and_then(|x| x.to_str()) == Some("c") {
                c_files.push(p);
            }
        }
    }
    c_files.sort();
    let mut diffs: usize = 0;
    let mut compile_failures: usize = 0;
    let work = temp_dir("gate");
    for (idx, f) in c_files.iter().enumerate() {
        let base = f.file_name().unwrap();
        let rel_text = format!("{}/{}", info.rel, base.to_string_lossy());
        let src_bytes = match fs::read(f) {
            Ok(b) => b,
            Err(_) => {
                out.push_str(&format!("NOT-IDENTICAL {} (no longer compiles)\n", rel_text));
                diffs += 1;
                compile_failures += 1;
                continue;
            }
        };
        let mut flags: Vec<String> = vec![
            "-std=gnu89".into(),
            "-O2".into(),
            "-G0".into(),
            "-fno-strict-aliasing".into(),
        ];
        if !src_bytes.windows(b"gt-stack8:".len()).any(|w| w == b"gt-stack8:") {
            flags.push("-mpreferred-stack-boundary=4".into());
        }
        flags.push("-w".into());
        let old_src = old_folder.join(base);
        let key = generate_key(root, &pspgcc, &flags, &old_src, &old_inc);
        let key_hex = String::from_utf8(key.clone()).unwrap_or_default();
        let cache_obj = cache_dir.join(format!("{}.o", key_hex));
        let old_obj: PathBuf;
        if cache_obj.exists() {
            old_obj = cache_obj;
        } else {
            let tmp_old = work.path().join(format!("old-{}.o", idx));
            let mut cmd = Command::new(&pspgcc);
            cmd.args(&flags);
            cmd.arg(format!("-I{}", old_inc.display()));
            cmd.args(["-c"]);
            cmd.arg(&old_src);
            cmd.arg("-o");
            cmd.arg(&tmp_old);
            cmd.current_dir(root);
            cmd.stdout(Stdio::null());
            cmd.stderr(Stdio::null());
            let st = cmd.status();
            if !matches!(st, Ok(s) if s.success()) || !tmp_old.exists() {
                out.push_str(&format!("OLD-NOCOMPILE {}\n", rel_text));
                compile_failures += 1;
                continue;
            }
            // Atomic cache publish.
            let tmp_cache = cache_dir.join(format!(".tmp-{}-{}-{}", std::process::id(), idx, key_hex));
            let _ = fs::copy(&tmp_old, &tmp_cache);
            let _ = fs::rename(&tmp_cache, &cache_obj);
            old_obj = tmp_old;
        }
        let new_obj = work.path().join(format!("new-{}.o", idx));
        let mut cmd = Command::new(&pspgcc);
        cmd.args(&flags);
        cmd.arg(format!("-I{}", new_inc.display()));
        cmd.args(["-c"]);
        cmd.arg(f);
        cmd.arg("-o");
        cmd.arg(&new_obj);
        cmd.current_dir(root);
        cmd.stdout(Stdio::null());
        cmd.stderr(Stdio::null());
        let st = cmd.status();
        if !matches!(st, Ok(s) if s.success()) || !new_obj.exists() {
            out.push_str(&format!("NOT-IDENTICAL {} (no longer compiles)\n", rel_text));
            diffs += 1;
            compile_failures += 1;
            continue;
        }
        let dump = |obj: &Path| -> Result<Vec<u8>, String> {
            let mut c = Command::new(&pspobjdump);
            c.args(["-d", "-s", "-j", ".text", "-j", ".data", "-j", ".rodata"]);
            c.arg(obj);
            let o = run_capture(&mut c)?;
            if !o.status.success() {
                return Err(format!("{} failed on {}", pspobjdump, obj.display()));
            }
            Ok(tail_from_line4(&o.stdout))
        };
        let a = match dump(&old_obj) {
            Ok(v) => v,
            Err(e) => {
                out.push_str(&format!("NOT-IDENTICAL {} ({})\n", rel_text, e));
                diffs += 1;
                compile_failures += 1;
                continue;
            }
        };
        let b = match dump(&new_obj) {
            Ok(v) => v,
            Err(e) => {
                out.push_str(&format!("NOT-IDENTICAL {} ({})\n", rel_text, e));
                diffs += 1;
                compile_failures += 1;
                continue;
            }
        };
        if a != b {
            out.push_str(&format!("NOT-IDENTICAL {}\n", rel_text));
            diffs += 1;
        }
    }
    out.push_str(&format!("byte-identical: {} diffs={}\n", info.display, diffs));

    // Layout parity of folder headers.
    let mut headers: Vec<PathBuf> = Vec::new();
    if let Ok(rd) = fs::read_dir(&folder_path) {
        for e in rd.flatten() {
            let p = e.path();
            if p.extension().and_then(|x| x.to_str()) == Some("h") {
                headers.push(p);
            }
        }
    }
    headers.sort();
    let mut layout_results = Vec::new();
    for h in &headers {
        let display = format!("{}/{}", info.rel, h.file_name().unwrap().to_string_lossy());
        layout_results.push(layout::check_header(h, root, &display));
    }
    let tot: usize = layout_results.iter().map(|r| r.structs.unwrap_or(0)).sum();
    let nd: usize = layout_results.iter().map(|r| r.diffs.len()).sum();
    let errs: usize = layout_results.iter().filter(|r| r.error.is_some()).count();
    for r in &layout_results {
        if r.error.is_some() || !r.diffs.is_empty() {
            out.push_str(&format!("{}: structs={} diffs={}{}\n",
                r.header,
                r.structs.map(|n| n.to_string()).unwrap_or_else(|| "?".into()),
                r.diffs.len(),
                if r.error.is_some() { " ERROR" } else { "" }
            ));
        }
    }
    out.push_str(&format!(
        "total headers={} structs={} differing={} errors={}\n",
        layout_results.len(),
        tot,
        nd,
        errs
    ));

    // rewrite/check.sh <folder>
    let mut cmd = Command::new("bash");
    cmd.args(["rewrite/check.sh", &info.name]);
    cmd.current_dir(root);
    cmd.stdout(Stdio::piped());
    cmd.stderr(Stdio::piped());
    let check = run_capture(&mut cmd);
    let check_ok = match check {
        Ok(o) => {
            let stdout = String::from_utf8_lossy(&o.stdout);
            let stderr = String::from_utf8_lossy(&o.stderr);
            if !o.status.success() {
                for l in stdout.lines() {
                    if l.contains("FAIL") {
                        out.push_str(l);
                        out.push('\n');
                    }
                }
            }
            let tail = stdout
                .lines()
                .rev()
                .find(|l| !l.trim().is_empty())
                .or_else(|| stderr.lines().rev().find(|l| !l.trim().is_empty()))
                .unwrap_or("");
            out.push_str(tail);
            out.push('\n');
            o.status.success()
        }
        Err(e) => {
            out.push_str(&format!("check.sh spawn failed: {}\n", e));
            false
        }
    };
    let ok = diffs == 0 && compile_failures == 0 && nd == 0 && errs == 0 && check_ok;
    FolderGateResult { out, ok }
}

fn normalize_folder(root: &Path, arg: &str) -> Result<FolderInfo, String> {
    let root_canon = fs::canonicalize(root).unwrap_or_else(|_| root.to_path_buf());
    let path = Path::new(arg);
    let candidate = if path.is_absolute() {
        path.to_path_buf()
    } else if root.join("rewrite").join(arg).exists() {
        root.join("rewrite").join(arg)
    } else if root.join(arg).exists() {
        root.join(arg)
    } else {
        root.join("rewrite").join(arg)
    };
    let abs = fs::canonicalize(&candidate).unwrap_or_else(|_| clang::clean_path(&candidate));
    let rel = abs
        .strip_prefix(root_canon.join("rewrite"))
        .map(|p| format!("rewrite/{}", p.to_string_lossy()))
        .unwrap_or_else(|_| format!("rewrite/{}", arg));
    let name = rel.strip_prefix("rewrite/").unwrap_or(&rel).to_string();
    Ok(FolderInfo { display: arg.to_string(), name, rel })
}

pub fn run_gate(
    root: &Path,
    folder_args: &[String],
    jobs: usize,
    lib: &Lib,
) -> Result<i32, String> {
    let mut infos = Vec::new();
    for a in folder_args {
        infos.push(normalize_folder(root, a)?);
    }
    let tmp: TempDir = temp_dir("gate-old");
    let old_root = tmp.path().join("old");
    fs::create_dir_all(&old_root).map_err(|e| e.to_string())?;
    // Extract HEAD versions of all folders + rewrite/include in one archive.
    let mut pathspecs: BTreeSet<String> = BTreeSet::new();
    pathspecs.insert("rewrite/include".to_string());
    for i in &infos {
        pathspecs.insert(i.rel.clone());
    }
    let git = Command::new("git")
        .args(["archive", "HEAD", "--"])
        .args(pathspecs.iter())
        .current_dir(root)
        .stdout(Stdio::piped())
        .spawn()
        .map_err(|e| format!("spawn git archive: {}", e))?;
    let git_out = git.stdout.as_ref().map(|_| ()).is_some();
    let mut tar = Command::new("tar")
        .args(["x", "-C"])
        .arg(&old_root)
        .stdin(Stdio::from(git.stdout.unwrap()))
        .spawn()
        .map_err(|e| format!("spawn tar: {}", e))?;
    let _ = git_out;
    let tar_status = tar.wait().map_err(|e| e.to_string())?;
    if !tar_status.success() {
        return Err("git archive | tar failed".into());
    }
    let cache_dir = root.join("work/x64/ptr32/objcache");
    fs::create_dir_all(&cache_dir).map_err(|e| format!("mkdir cache: {}", e))?;

    let n = infos.len();
    let results: Arc<Vec<Mutex<Option<FolderGateResult>>>> =
        Arc::new((0..n).map(|_| Mutex::new(None)).collect());
    let next = Arc::new(std::sync::atomic::AtomicUsize::new(0));
    let infos = Arc::new(infos);
    let root_b = Arc::new(root.to_path_buf());
    let old_root_b = Arc::new(old_root.clone());
    let cache_b = Arc::new(cache_dir);
    let jobs = jobs.max(1).min(n.max(1));
    let mut handles = Vec::new();
    for _ in 0..jobs {
        let lib = lib.clone();
        let results = results.clone();
        let next = next.clone();
        let infos = infos.clone();
        let root_b = root_b.clone();
        let old_root_b = old_root_b.clone();
        let cache_b = cache_b.clone();
        handles.push(thread::spawn(move || {
            clang::attach(&lib);
            loop {
                let i = next.fetch_add(1, std::sync::atomic::Ordering::SeqCst);
                if i >= n {
                    break;
                }
                let r = gate_folder(&root_b, &old_root_b, &infos[i], &cache_b, 1);
                *results[i].lock().unwrap() = Some(r);
            }
        }));
    }
    for h in handles {
        h.join().map_err(|_| "gate worker panicked".to_string())?;
    }
    let mut all_ok = true;
    for i in 0..n {
        let r = results[i].lock().unwrap().take().unwrap();
        print!("{}", r.out);
        if !r.ok {
            all_ok = false;
        }
    }
    let _ = tmp;
    Ok(if all_ok { 0 } else { 1 })
}
