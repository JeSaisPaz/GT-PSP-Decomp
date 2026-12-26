//! Layout parity: sizeof/offsetof of every struct under psp-gcc (guest) and gcc -m64 (native).
use crate::clang::{self, *};
use crate::temp_dir;
use clang_sys::*;
use std::collections::HashSet;
use std::fs;
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::Arc;
use std::thread;
use std::io::Write;

const CFLAGS: [&str; 4] = ["-std=gnu89", "-O2", "-fno-strict-aliasing", "-w"];

pub fn pspgcc() -> String {
    std::env::var("PSPGCC").unwrap_or_else(|_| {
        format!("{}/pspdev/bin/psp-gcc", std::env::var("HOME").unwrap_or_default())
    })
}

fn pspobjcopy(pspgcc: &str) -> String {
    if let Some(prefix) = pspgcc.strip_suffix("gcc") {
        format!("{}objcopy", prefix)
    } else {
        "objcopy".to_string()
    }
}

#[derive(Clone, Debug)]
pub struct LayoutDiff {
    pub type_name: String,
    pub first_name: String,
    pub first_guest: i64,
    pub first_native: i64,
    pub count: usize,
}

#[derive(Clone, Debug)]
pub struct LayoutResult {
    pub header: String, // display path (same convention as the original layout tool)
    pub structs: Option<usize>,
    pub diffs: Vec<LayoutDiff>,
    pub error: Option<String>,
}

struct CollectCtx {
    header_canon: PathBuf,
    seen: HashSet<String>,
    out: Vec<(String, Vec<String>)>,
}

extern "C" fn collect_cb(c: CXCursor, _parent: CXCursor, data: CXClientData) -> CXChildVisitResult {
    let ctx = unsafe { &mut *(data as *mut CollectCtx) };
    let kind = cursor_kind(c);
    if kind != CXCursor_StructDecl && kind != CXCursor_UnionDecl {
        return CXChildVisit_Recurse;
    }
    if unsafe { clang_isCursorDefinition(c) } == 0 {
        return CXChildVisit_Recurse;
    }
    let loc = cursor_loc(c);
    if loc.file.is_null() {
        return CXChildVisit_Recurse;
    }
    let Some(fp) = clang::file_name(loc.file) else { return CXChildVisit_Recurse };
    let fp_canon = fs::canonicalize(&fp).unwrap_or_else(|_| fp.clone());
    if fp_canon != ctx.header_canon {
        return CXChildVisit_Recurse;
    }
    if unsafe { clang_Cursor_isAnonymous(c) } != 0 {
        return CXChildVisit_Recurse;
    }
    let name = cursor_spelling(c);
    if name.is_empty() {
        return CXChildVisit_Recurse;
    }
    let kw = if kind == CXCursor_StructDecl { "struct" } else { "union" };
    let spelling = format!("{} {}", kw, name);
    if !ctx.seen.insert(spelling.clone()) {
        return CXChildVisit_Recurse;
    }
    let mut fields = Vec::new();
    for ch in clang::cursor_children(c) {
        if cursor_kind(ch) == CXCursor_FieldDecl {
            let sp = cursor_spelling(ch);
            if !sp.is_empty() && unsafe { clang_Cursor_isBitField(ch) } == 0 {
                fields.push(sp);
            }
        }
    }
    ctx.out.push((spelling, fields));
    CXChildVisit_Recurse
}

fn collect(header: &Path, inc: &Path) -> Result<Vec<(String, Vec<String>)>, String> {
    let header_canon = fs::canonicalize(header).unwrap_or_else(|_| clang::clean_path(header));
    let parsed = clang::parse_tu(header, inc, header.parent().unwrap_or(Path::new("")), false, clang::Arch::Host)?;
    let root = unsafe { clang_getTranslationUnitCursor(parsed.tu) };
    let mut ctx = CollectCtx {
        header_canon,
        seen: HashSet::new(),
        out: Vec::new(),
    };
    unsafe {
        clang_visitChildren(root, collect_cb, &mut ctx as *mut CollectCtx as CXClientData);
    }
    Ok(ctx.out)
}

fn gen_tu(header: &Path, structs: &[(String, Vec<String>)]) -> String {
    let header_canon = fs::canonicalize(header).unwrap_or_else(|_| clang::clean_path(header));
    let mut lines = vec![
        "#include <stddef.h>".to_string(),
        format!("#include \"{}\"", header_canon.display()),
        "const unsigned int gt_layout[] = {".to_string(),
    ];
    for (t, fields) in structs {
        lines.push(format!("  (unsigned int)sizeof({}),", t));
        for f in fields {
            lines.push(format!("  (unsigned int)offsetof({}, {}),", t, f));
        }
    }
    lines.push("  0u };".to_string());
    lines.join("\n") + "\n"
}

fn values(
    cc: &str,
    objcopy: &str,
    tu: &str,
    inc: &Path,
    incdir: &Path,
    extra: &[&str],
) -> Result<Vec<i64>, String> {
    let tmp = temp_dir("layout");
    let obj = tmp.path().join("l.o");
    let raw = tmp.path().join("l.bin");
    let mut cmd = Command::new(cc);
    cmd.args(CFLAGS);
    cmd.args(extra);
    cmd.arg(format!("-I{}", inc.display()));
    cmd.arg(format!("-I{}", incdir.display()));
    cmd.args(["-c", "-x", "c", "-", "-o"]);
    cmd.arg(&obj);
    cmd.stdin(Stdio::piped());
    cmd.stdout(Stdio::piped());
    cmd.stderr(Stdio::piped());
    let mut child = cmd.spawn().map_err(|e| format!("spawn {}: {}", cc, e))?;
    if let Some(mut stdin) = child.stdin.take() {
        stdin.write_all(tu.as_bytes()).map_err(|e| e.to_string())?;
    }
    let out = child.wait_with_output().map_err(|e| e.to_string())?;
    if !out.status.success() {
        let stderr = String::from_utf8_lossy(&out.stderr).into_owned();
        let n = stderr.len();
        return Err(stderr[n.saturating_sub(800)..].to_string());
    }
    let st = Command::new(objcopy)
        .args(["-O", "binary", "-j", ".rodata"])
        .arg(&obj)
        .arg(&raw)
        .status()
        .map_err(|e| format!("spawn {}: {}", objcopy, e))?;
    if !st.success() {
        return Err(format!("{} failed on {}", objcopy, obj.display()));
    }
    let b = fs::read(&raw).map_err(|e| e.to_string())?;
    let mut v = Vec::with_capacity(b.len() / 4);
    let mut i = 0;
    while i + 4 <= b.len() {
        let mut a = [0u8; 4];
        a.copy_from_slice(&b[i..i + 4]);
        v.push(u32::from_le_bytes(a) as i64);
        i += 4;
    }
    Ok(v)
}

/// Check one header. `arg_display` is the argument as given (used in error entries, like
/// the original layout tool); `root` is the tree root used for relative header paths.
pub fn check_header(header: &Path, root: &Path, arg_display: &str) -> LayoutResult {
    let inc = root.join("rewrite/include");
    let header_canon = fs::canonicalize(header).unwrap_or_else(|_| clang::clean_path(header));
    let run = || -> Result<LayoutResult, String> {
        let structs = collect(header, &inc)?;
        if structs.is_empty() {
            return Ok(LayoutResult {
                header: header_canon.to_string_lossy().into_owned(),
                structs: Some(0),
                diffs: Vec::new(),
                error: None,
            });
        }
        let tu = gen_tu(header, &structs);
        let g = values(&pspgcc(), &pspobjcopy(&pspgcc()), &tu, &inc, header.parent().unwrap_or(Path::new("")), &["-G0"])?;
        let n = values("gcc", "objcopy", &tu, &inc, header.parent().unwrap_or(Path::new("")), &["-m64"])?;
        let mut diffs = Vec::new();
        let mut i = 0usize;
        for (t, fields) in &structs {
            let mut names: Vec<&str> = Vec::with_capacity(fields.len() + 1);
            names.push("sizeof");
            names.extend(fields.iter().map(|s| s.as_str()));
            let mut bad: Option<(String, i64, i64)> = None;
            let mut count = 0usize;
            for (k, nm) in names.iter().enumerate() {
                let gv = *g.get(i + k).unwrap_or(&-999);
                let nv = *n.get(i + k).unwrap_or(&-998);
                if gv != nv {
                    count += 1;
                    if bad.is_none() {
                        bad = Some((nm.to_string(), gv, nv));
                    }
                }
            }
            if let Some((first_name, fg, fnat)) = bad {
                diffs.push(LayoutDiff {
                    type_name: t.clone(),
                    first_name,
                    first_guest: fg,
                    first_native: fnat,
                    count,
                });
            }
            i += names.len();
        }
        let rel = header_canon
            .strip_prefix(root)
            .map(|p| p.to_string_lossy().into_owned())
            .unwrap_or_else(|_| header_canon.to_string_lossy().into_owned());
        Ok(LayoutResult {
            header: rel,
            structs: Some(structs.len()),
            diffs,
            error: None,
        })
    };
    match run() {
        Ok(r) => r,
        Err(e) => LayoutResult {
            header: arg_display.to_string(),
            structs: None,
            diffs: Vec::new(),
            error: Some(e),
        },
    }
}

fn json_escape(s: &str) -> String {
    let mut out = String::with_capacity(s.len() + 2);
    out.push('"');
    for c in s.chars() {
        match c {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            c if (c as u32) < 0x20 => out.push_str(&format!("\\u{:04x}", c as u32)),
            c => out.push(c),
        }
    }
    out.push('"');
    out
}

pub fn write_json(results: &[LayoutResult], path: &Path) -> Result<(), String> {
    let mut s = String::new();
    s.push_str("[\n");
    for (ri, r) in results.iter().enumerate() {
        if ri > 0 {
            s.push_str(",\n");
        }
        s.push_str(" {\n");
        s.push_str(&format!("  \"header\": {},\n", json_escape(&r.header)));
        if let Some(err) = &r.error {
            s.push_str(&format!("  \"error\": {}\n", json_escape(err)));
        } else {
            let n = r.structs.unwrap_or(0);
            s.push_str(&format!("  \"structs\": {},\n", n));
            if r.diffs.is_empty() {
                s.push_str("  \"diffs\": []\n");
            } else {
                s.push_str("  \"diffs\": [\n");
                for (di, d) in r.diffs.iter().enumerate() {
                    if di > 0 {
                        s.push_str(",\n");
                    }
                    s.push_str("   {\n");
                    s.push_str(&format!("    \"type\": {},\n", json_escape(&d.type_name)));
                    s.push_str("    \"first\": [\n");
                    s.push_str(&format!("     {},\n", json_escape(&d.first_name)));
                    s.push_str(&format!("     {},\n", d.first_guest));
                    s.push_str(&format!("     {}\n", d.first_native));
                    s.push_str("    ],\n");
                    s.push_str(&format!("    \"count\": {}\n", d.count));
                    s.push_str("   }");
                }
                s.push_str("\n  ]\n");
            }
        }
        s.push_str(" }");
    }
    s.push_str("\n]\n");
    fs::write(path, s).map_err(|e| format!("write {}: {}", path.display(), e))
}

pub fn print_result(r: &LayoutResult) {
    let nd = r.diffs.len();
    match &r.error {
        Some(_) => println!("{}: structs=? diffs={} ERROR", r.header, nd),
        None => println!("{}: structs={} diffs={}", r.header, r.structs.unwrap_or(0), nd),
    }
}

pub fn print_total(results: &[LayoutResult]) {
    let tot: usize = results.iter().map(|r| r.structs.unwrap_or(0)).sum();
    let nd: usize = results.iter().map(|r| r.diffs.len()).sum();
    let errs: usize = results.iter().filter(|r| r.error.is_some()).count();
    println!(
        "total headers={} structs={} differing={} errors={}",
        results.len(),
        tot,
        nd,
        errs
    );
}

pub fn find_root_for_header(header: &Path, fallback: &Path) -> PathBuf {
    let abs = fs::canonicalize(header).unwrap_or_else(|_| {
        let cwd = std::env::current_dir().unwrap_or_else(|_| PathBuf::from("."));
        clang::clean_path(&cwd.join(header))
    });
    for anc in abs.ancestors() {
        if anc.join("rewrite/include/gt_types.h").exists() {
            return anc.to_path_buf();
        }
    }
    fallback.to_path_buf()
}

pub fn run_layout(
    args: &[String],
    json_out: Option<&Path>,
    jobs: usize,
    lib: &Lib,
    cwd_root: &Path,
) -> Result<i32, String> {
    struct Item {
        path: PathBuf,
        root: PathBuf,
        display: String,
    }
    let items: Vec<Item> = args
        .iter()
        .map(|a| {
            let p = Path::new(a);
            let abs = fs::canonicalize(p).unwrap_or_else(|_| {
                let cwd = std::env::current_dir().unwrap_or_else(|_| PathBuf::from("."));
                clang::clean_path(&cwd.join(p))
            });
            let root = find_root_for_header(&abs, cwd_root);
            Item { path: abs, root, display: a.clone() }
        })
        .collect();
    let n = items.len();
    let jobs = jobs.max(1).min(n.max(1));
    let results: Arc<Vec<std::sync::Mutex<Option<LayoutResult>>>> =
        Arc::new((0..n).map(|_| std::sync::Mutex::new(None)).collect());
    let next = Arc::new(AtomicUsize::new(0));
    let items = Arc::new(items);
    let mut handles = Vec::new();
    for _ in 0..jobs {
        let lib = lib.clone();
        let results = results.clone();
        let next = next.clone();
        let items = items.clone();
        handles.push(thread::spawn(move || {
            clang::attach(&lib);
            loop {
                let i = next.fetch_add(1, Ordering::SeqCst);
                if i >= n {
                    break;
                }
                let it = &items[i];
                let r = check_header(&it.path, &it.root, &it.display);
                *results[i].lock().unwrap() = Some(r);
            }
        }));
    }
    for h in handles {
        h.join().map_err(|_| "layout worker panicked".to_string())?;
    }
    let mut out = Vec::with_capacity(n);
    for r in results.iter() {
        out.push(r.lock().unwrap().take().unwrap());
    }
    for r in &out {
        print_result(r);
    }
    print_total(&out);
    if let Some(p) = json_out {
        write_json(&out, p)?;
    }
    let bad = out.iter().any(|r| r.error.is_some() || !r.diffs.is_empty());
    Ok(if bad { 1 } else { 0 })
}
