use ptr32::clang;
use ptr32::{default_jobs, facts, find_root, gate, layout, slots, transform};
use std::path::{Path, PathBuf};

fn usage() -> ! {
    eprintln!(
        "usage: gt-ptr32 <transform|slots|layout|gate|facts> ...\n\
         \n\
         gt-ptr32 transform <folders...> [--dry-run] [--report out.json] [--jobs N]\n\
         gt-ptr32 slots <files.c... | list> [--jobs N]\n\
         gt-ptr32 layout <headers...> [--json OUT] [--jobs N]\n\
         gt-ptr32 gate <folders...> [--jobs N]\n\
         gt-ptr32 facts <link_manifest.tsv | files.c...> --out FILE.jsonl [--jobs N]"
    );
    std::process::exit(2);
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

fn write_transform_report(reports: &[transform::FolderReport], path: &Path) -> Result<(), String> {
    let mut s = String::new();
    s.push_str("[\n");
    for (ri, r) in reports.iter().enumerate() {
        if ri > 0 {
            s.push_str(",\n");
        }
        s.push_str(" {\n");
        s.push_str(&format!("  \"folder\": {},\n", json_escape(&r.folder)));
        s.push_str(&format!("  \"fields\": {},\n", r.fields));
        s.push_str(&format!("  \"globals\": {},\n", r.globals));
        s.push_str(&format!("  \"loads\": {},\n", r.loads));
        s.push_str(&format!("  \"stores\": {},\n", r.stores));
        if r.manual.is_empty() {
            s.push_str("  \"manual\": [],\n");
        } else {
            s.push_str("  \"manual\": [\n");
            for (mi, m) in r.manual.iter().enumerate() {
                if mi > 0 {
                    s.push_str(",\n");
                }
                s.push_str("   {\n");
                s.push_str(&format!("    \"file\": {},\n", json_escape(&m.file)));
                if let Some(line) = m.line {
                    s.push_str(&format!("    \"line\": {},\n", line));
                }
                s.push_str(&format!("    \"why\": {}\n", json_escape(&m.why)));
                s.push_str("   }");
            }
            s.push_str("\n  ],\n");
        }
        s.push_str(&format!("  \"files\": {}\n", r.files));
        s.push_str(" }");
    }
    s.push_str("\n]\n");
    std::fs::write(path, s).map_err(|e| format!("write {}: {}", path.display(), e))
}

fn folder_root_for(root: &Path, folder: &Path) -> PathBuf {
    for anc in folder.ancestors() {
        if anc.join("rewrite/include/gt_types.h").exists() {
            return anc.to_path_buf();
        }
    }
    root.to_path_buf()
}

fn resolve_transform_folders(root: &Path, args: &[String]) -> Result<Vec<(PathBuf, PathBuf)>, String> {
    let mut out = Vec::new();
    for a in args {
        let p = Path::new(a);
        let folder = if p.is_dir() {
            std::fs::canonicalize(p).map_err(|e| format!("resolve {}: {}", a, e))?
        } else {
            let q = root.join("rewrite").join(a);
            std::fs::canonicalize(&q).map_err(|e| format!("resolve {}: {}", q.display(), e))?
        };
        let tree_root = folder_root_for(root, &folder);
        out.push((tree_root, folder));
    }
    Ok(out)
}

fn parse_flag_value(args: &[String], i: &mut usize, name: &str) -> Result<String, String> {
    if *i + 1 >= args.len() {
        return Err(format!("{} needs a value", name));
    }
    *i += 1;
    Ok(args[*i].clone())
}

fn main() {
    let argv: Vec<String> = std::env::args().skip(1).collect();
    if argv.is_empty() {
        usage();
    }
    let cmd = argv[0].as_str();
    let rest = &argv[1..];
    let root = find_root();
    let lib = match clang::init(&root) {
        Ok(l) => l,
        Err(e) => {
            eprintln!("gt-ptr32: libclang load failed: {}", e);
            std::process::exit(1);
        }
    };
    match cmd {
        "transform" => {
            let mut folders = Vec::new();
            let mut dry_run = false;
            let mut report: Option<PathBuf> = None;
            let mut jobs: Option<usize> = None;
            let mut i = 0usize;
            while i < rest.len() {
                match rest[i].as_str() {
                    "--dry-run" => dry_run = true,
                    "--report" => match parse_flag_value(rest, &mut i, "--report") {
                        Ok(v) => report = Some(PathBuf::from(v)),
                        Err(e) => {
                            eprintln!("gt-ptr32: {}", e);
                            std::process::exit(2);
                        }
                    },
                    "--jobs" => match parse_flag_value(rest, &mut i, "--jobs") {
                        Ok(v) => jobs = Some(v.parse::<usize>().unwrap_or_else(|_| {
                            eprintln!("gt-ptr32: bad --jobs value");
                            std::process::exit(2);
                        })),
                        Err(e) => {
                            eprintln!("gt-ptr32: {}", e);
                            std::process::exit(2);
                        }
                    },
                    s if s.starts_with("--jobs=") => {
                        jobs = Some(s["--jobs=".len()..].parse().unwrap_or_else(|_| {
                            eprintln!("gt-ptr32: bad --jobs value");
                            std::process::exit(2);
                        }));
                    }
                    s if s.starts_with("--") => {
                        eprintln!("gt-ptr32: unknown flag {}", s);
                        std::process::exit(2);
                    }
                    s => folders.push(s.to_string()),
                }
                i += 1;
            }
            if folders.is_empty() {
                usage();
            }
            let specs = match resolve_transform_folders(&root, &folders) {
                Ok(v) => v,
                Err(e) => {
                    eprintln!("gt-ptr32: {}", e);
                    std::process::exit(1);
                }
            };
            let jobs = default_jobs(jobs);
            match transform::run_transform_fixpoint(&specs, dry_run, jobs, &lib) {
                Ok(reports) => {
                    for r in &reports {
                        println!(
                            "{}: fields={} globals={} loads={} stores={} files={} manual={}",
                            r.folder,
                            r.fields,
                            r.globals,
                            r.loads,
                            r.stores,
                            r.files,
                            r.manual.len()
                        );
                    }
                    if let Some(p) = report {
                        if let Err(e) = write_transform_report(&reports, &p) {
                            eprintln!("gt-ptr32: {}", e);
                            std::process::exit(1);
                        }
                    }
                }
                Err(e) => {
                    eprintln!("gt-ptr32: {}", e);
                    std::process::exit(1);
                }
            }
        }
        "layout" => {
            let mut headers = Vec::new();
            let mut json_out: Option<PathBuf> = None;
            let mut jobs: Option<usize> = None;
            let mut i = 0usize;
            while i < rest.len() {
                match rest[i].as_str() {
                    "--json" => match parse_flag_value(rest, &mut i, "--json") {
                        Ok(v) => json_out = Some(PathBuf::from(v)),
                        Err(e) => {
                            eprintln!("gt-ptr32: {}", e);
                            std::process::exit(2);
                        }
                    },
                    "--jobs" => match parse_flag_value(rest, &mut i, "--jobs") {
                        Ok(v) => jobs = Some(v.parse::<usize>().unwrap_or_else(|_| {
                            eprintln!("gt-ptr32: bad --jobs value");
                            std::process::exit(2);
                        })),
                        Err(e) => {
                            eprintln!("gt-ptr32: {}", e);
                            std::process::exit(2);
                        }
                    },
                    s if s.starts_with("--jobs=") => {
                        jobs = Some(s["--jobs=".len()..].parse().unwrap_or_else(|_| {
                            eprintln!("gt-ptr32: bad --jobs value");
                            std::process::exit(2);
                        }));
                    }
                    s if s.starts_with("--") => {
                        eprintln!("gt-ptr32: unknown flag {}", s);
                        std::process::exit(2);
                    }
                    s => headers.push(s.to_string()),
                }
                i += 1;
            }
            if headers.is_empty() {
                usage();
            }
            let jobs = default_jobs(jobs);
            match layout::run_layout(&headers, json_out.as_deref(), jobs, &lib, &root) {
                Ok(rc) => std::process::exit(rc),
                Err(e) => {
                    eprintln!("gt-ptr32: {}", e);
                    std::process::exit(1);
                }
            }
        }
        "gate" => {
            let mut folders = Vec::new();
            let mut jobs: Option<usize> = None;
            let mut i = 0usize;
            while i < rest.len() {
                match rest[i].as_str() {
                    "--jobs" => match parse_flag_value(rest, &mut i, "--jobs") {
                        Ok(v) => jobs = Some(v.parse::<usize>().unwrap_or_else(|_| {
                            eprintln!("gt-ptr32: bad --jobs value");
                            std::process::exit(2);
                        })),
                        Err(e) => {
                            eprintln!("gt-ptr32: {}", e);
                            std::process::exit(2);
                        }
                    },
                    s if s.starts_with("--jobs=") => {
                        jobs = Some(s["--jobs=".len()..].parse().unwrap_or_else(|_| {
                            eprintln!("gt-ptr32: bad --jobs value");
                            std::process::exit(2);
                        }));
                    }
                    s if s.starts_with("--") => {
                        eprintln!("gt-ptr32: unknown flag {}", s);
                        std::process::exit(2);
                    }
                    s => folders.push(s.to_string()),
                }
                i += 1;
            }
            if folders.is_empty() {
                usage();
            }
            let jobs = default_jobs(jobs);
            match gate::run_gate(&root, &folders, jobs, &lib) {
                Ok(rc) => std::process::exit(rc),
                Err(e) => {
                    eprintln!("gt-ptr32: {}", e);
                    std::process::exit(1);
                }
            }
        }
        "facts" => {
            let (mut files, mut out, mut jobs) = (Vec::new(), None, None);
            let mut it = rest.iter();
            while let Some(a) = it.next() {
                match a.as_str() {
                    "--out" => out = it.next().map(PathBuf::from),
                    "--jobs" => jobs = it.next().and_then(|v| v.parse().ok()),
                    s if s.ends_with(".tsv") => files.extend(
                        std::fs::read_to_string(s)
                            .unwrap_or_default()
                            .lines()
                            .filter(|l| !l.starts_with('#'))
                            .filter_map(|l| l.split('\t').nth(1).map(str::to_string)),
                    ),
                    s => files.push(s.to_string()),
                }
            }
            let Some(out) = out.filter(|_| !files.is_empty()) else { usage() };
            if let Err(e) = facts::run_facts(&root, &files, &out, default_jobs(jobs), &lib) {
                eprintln!("gt-ptr32: {}", e);
                std::process::exit(1);
            }
        }
        "slots" => {
            let (mut files, mut jobs) = (Vec::new(), None);
            let mut it = rest.iter();
            while let Some(a) = it.next() {
                match a.as_str() {
                    "--jobs" => jobs = it.next().and_then(|v| v.parse().ok()),
                    s if !s.ends_with(".c") => {
                        // one path per line
                        files.extend(std::fs::read_to_string(s).unwrap_or_default().lines().map(str::to_string))
                    }
                    s => files.push(s.to_string()),
                }
            }
            if files.is_empty() {
                usage();
            }
            match slots::run_slots(&root, &files, default_jobs(jobs), &lib) {
                Ok(n) => println!("{n} files changed"),
                Err(e) => {
                    eprintln!("gt-ptr32: {e}");
                    std::process::exit(1);
                }
            }
        }
        _ => usage(),
    }
}
