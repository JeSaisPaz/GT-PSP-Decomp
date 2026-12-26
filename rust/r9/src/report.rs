//! Result rows (work/diff/results/<name>.jsonl) and their summary.
use crate::function::Entry;
use serde::Serialize;
use serde_json::{Value, json};
use std::collections::BTreeMap;
use std::fmt::Write;

#[derive(Serialize, Clone)]
pub struct Detail {
    pub test: String,
    pub detail: String,
}

#[derive(Serialize, Clone)]
pub struct SideCoverage {
    pub blocks_hit: usize,
    pub blocks_total: usize,
    pub pct: f64,
    pub paths: usize,
}

fn percent(hit: usize, total: usize) -> f64 {
    if total == 0 {
        0.0
    } else {
        (1e4 * 100.0 * hit as f64 / total as f64).round() / 1e4
    }
}

impl SideCoverage {
    pub fn new(blocks_hit: usize, blocks_total: usize, paths: usize) -> Self {
        SideCoverage {
            blocks_hit,
            blocks_total,
            pct: percent(blocks_hit, blocks_total),
            paths,
        }
    }
}

#[derive(Serialize, Clone)]
pub struct Coverage {
    pub orig: SideCoverage,
    pub rewrite: SideCoverage,
}

#[derive(Serialize, Clone, Default)]
pub struct Row {
    pub tool: String,
    pub addr: String,
    pub name: String,
    pub status: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub contexts_source: Option<String>,
    pub valid_tests: usize,
    pub invalid_tests: usize,
    pub valid_contexts: u32,
    pub coverage_ok: bool,
    pub coverage_rule: String,
    pub synthetic_only: bool,
    pub captured_contexts: usize,
    pub synthetic_contexts: usize,
    pub contexts: usize,
    pub fuzz: u32,
    pub tests: usize,
    pub failed_tests: usize,
    /// Tests repeated with other values in the globals and object fields the original reads (values.rs).
    pub value_tests: usize,
    pub value_invalid: usize,
    pub value_failed: usize,
    pub import_arg_unchecked: bool,
    pub original_no_return: u32,
    pub original_no_return_contexts: u32,
    pub original_no_return_fuzz: u32,
    pub original_uninit_stack: u32,
    pub original_uninit_stack_contexts: u32,
    pub original_uninit_stack_fuzz: u32,
    pub uninit_masked_bytes: BTreeMap<String, usize>,
    pub uninit_masked_calls: BTreeMap<String, usize>,
    pub original_proven_loop: u32,
    pub original_trap: u32,
    pub original_exit: u32,
    pub reason: String,
    pub verdict_flags: Vec<String>,
    pub failed_clauses: Vec<String>,
    pub details: Vec<Detail>,
    pub invalid_details: Vec<Detail>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub coverage: Option<Coverage>,
    pub source: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub error: Option<String>,
    pub elapsed_s: f64,
    pub harness_version: String,
}

pub const VERSION: &str = env!("R9_VERSION");

impl Row {
    pub fn new(entry: &Entry) -> Row {
        Row {
            tool: "gt-diff".into(),
            addr: format!("0x{:08x}", entry.addr),
            name: entry.name.clone(),
            source: entry.source.display().to_string(),
            harness_version: VERSION.into(),
            ..Row::default()
        }
    }

    pub fn failed(entry: &Entry, error: String) -> Row {
        let details = vec![Detail {
            test: "batch".into(),
            detail: error.clone(),
        }];
        Row {
            status: "ERROR".into(),
            failed_clauses: vec!["execution".into()],
            details,
            error: Some(error),
            ..Row::new(entry)
        }
    }

    fn passed(&self) -> bool {
        self.status.starts_with("PASS")
    }
}

const CLAUSES: [&str; 7] = [
    "clause1_memory",
    "clause2_return_regs",
    "clause3_callee_saved",
    "clause4_calls",
    "execution",
    "globals",
    "fields",
];
const STATUSES: [&str; 5] = ["PASS", "PASS-LOW-COVERAGE", "FAIL", "INCONCLUSIVE", "ERROR"];

pub fn summary(name: &str, rows: &[Row], elapsed: f64, jobs: usize) -> Value {
    let count = |f: &dyn Fn(&Row) -> bool| rows.iter().filter(|r| f(r)).count();
    let names = |f: &dyn Fn(&Row) -> bool| {
        rows.iter()
            .filter(|r| f(r))
            .map(|r| r.name.clone())
            .collect::<Vec<_>>()
    };
    let status = |s: &str| count(&|r| r.status == s);
    let sum = |f: &dyn Fn(&Row) -> u32| rows.iter().map(f).sum::<u32>();
    let listed = |total: &dyn Fn(&Row) -> (u32, u32, u32)| {
        let hit = rows.iter().map(|r| (r, total(r))).filter(|(_, t)| t.0 > 0);
        hit.map(|(r, t)| json!({"addr": r.addr, "name": r.name, "count": t.0, "contexts": t.1, "fuzz": t.2})).collect::<Vec<_>>()
    };
    let executed = count(&|r| r.passed() || r.status == "FAIL");
    let clauses: serde_json::Map<String, Value> = CLAUSES
        .iter()
        .map(|c| (c, count(&|r| r.failed_clauses.iter().any(|f| f == c))))
        .map(|(c, failed)| {
            (
                c.to_string(),
                json!({"passed": executed.saturating_sub(failed), "failed": failed}),
            )
        })
        .collect();
    let mut by_source: BTreeMap<&str, BTreeMap<&str, usize>> = BTreeMap::new();
    for r in rows {
        let counts = by_source
            .entry(r.contexts_source.as_deref().unwrap_or("error"))
            .or_default();
        STATUSES
            .iter()
            .for_each(|s| *counts.entry(s).or_default() += (r.status == *s) as usize);
        *counts.entry("total").or_default() += 1;
    }
    let failed: Vec<Value> = rows
        .iter()
        .filter(|r| !r.passed())
        .map(|r| {
            json!({"addr": r.addr, "name": r.name, "status": r.status, "failed_clauses": r.failed_clauses,
                "details": &r.details[..r.details.len().min(2)], "contexts_source": r.contexts_source,
                "synthetic_only": r.synthetic_only, "valid_tests": r.valid_tests, "invalid_tests": r.invalid_tests,
                "error": r.error, "original_no_return": r.original_no_return, "original_uninit_stack": r.original_uninit_stack})
        })
        .collect();
    let low: Vec<Value> = rows
        .iter()
        .filter(|r| r.status == "PASS-LOW-COVERAGE")
        .map(|r| {
            json!({"addr": r.addr, "name": r.name, "coverage": r.coverage, "contexts_source": r.contexts_source,
                "synthetic_only": r.synthetic_only})
        })
        .collect();
    let blocks = |f: &dyn Fn(&Coverage) -> usize| {
        rows.iter()
            .filter_map(|r| r.coverage.as_ref())
            .map(f)
            .sum::<usize>()
    };
    let (orig_hit, orig_total) = (
        blocks(&|c| c.orig.blocks_hit),
        blocks(&|c| c.orig.blocks_total),
    );
    let (rw_hit, rw_total) = (
        blocks(&|c| c.rewrite.blocks_hit),
        blocks(&|c| c.rewrite.blocks_total),
    );
    let no_context = names(&|r| r.captured_contexts == 0);
    let synthetic_pass = names(&|r| r.synthetic_only && r.passed());
    json!({
        "subsystem": name,
        "harness_version": VERSION,
        "total": rows.len(),
        "pass": status("PASS"),
        "pass_low_coverage": status("PASS-LOW-COVERAGE"),
        "fail": status("FAIL"),
        "inconclusive": status("INCONCLUSIVE"),
        "error": status("ERROR"),
        "failed_functions": failed,
        "low_coverage_functions": low,
        "import_arg_unchecked": count(&|r| r.import_arg_unchecked),
        "original_no_return": sum(&|r| r.original_no_return),
        "original_no_return_contexts": sum(&|r| r.original_no_return_contexts),
        "original_no_return_fuzz": sum(&|r| r.original_no_return_fuzz),
        "original_no_return_functions":
            listed(&|r| (r.original_no_return, r.original_no_return_contexts, r.original_no_return_fuzz)),
        "original_uninit_stack": sum(&|r| r.original_uninit_stack),
        "original_uninit_stack_contexts": sum(&|r| r.original_uninit_stack_contexts),
        "original_uninit_stack_fuzz": sum(&|r| r.original_uninit_stack_fuzz),
        "original_uninit_stack_functions":
            listed(&|r| (r.original_uninit_stack, r.original_uninit_stack_contexts, r.original_uninit_stack_fuzz)),
        "clause_counts": clauses,
        "by_source": by_source,
        "no_context": no_context.len(),
        "no_context_functions": no_context,
        "no_valid_context": status("INCONCLUSIVE"),
        "synthetic_only": count(&|r| r.synthetic_only),
        "synthetic_pass": synthetic_pass.len(),
        "synthetic_pass_functions": synthetic_pass,
        "coverage": {
            "orig_blocks_hit": orig_hit, "orig_blocks_total": orig_total, "orig_pct": percent(orig_hit, orig_total),
            "rewrite_blocks_hit": rw_hit, "rewrite_blocks_total": rw_total, "rewrite_pct": percent(rw_hit, rw_total),
        },
        "elapsed_s": elapsed,
        "jobs": jobs,
    })
}

/// Totals, then every function that did not plainly pass.
pub fn text(summary: &Value, rows: &[Row]) -> String {
    let s = summary;
    let mut out = String::new();
    let _ = writeln!(
        out,
        "subsystem={} total={} pass={} pass_low={} import_unchecked={} original_no_return={}(ctx={},fuzz={}) \
         uninit_stack={}(ctx={},fuzz={}) fail={} inconclusive={} error={} no_context={} no_valid_context={} jobs={} elapsed={}s",
        s["subsystem"].as_str().unwrap_or(""),
        s["total"],
        s["pass"],
        s["pass_low_coverage"],
        s["import_arg_unchecked"],
        s["original_no_return"],
        s["original_no_return_contexts"],
        s["original_no_return_fuzz"],
        s["original_uninit_stack"],
        s["original_uninit_stack_contexts"],
        s["original_uninit_stack_fuzz"],
        s["fail"],
        s["inconclusive"],
        s["error"],
        s["no_context"],
        s["no_valid_context"],
        s["jobs"],
        s["elapsed_s"]
    );
    let clauses = CLAUSES.map(|c| {
        format!(
            "{c}={}P/{}F",
            s["clause_counts"][c]["passed"], s["clause_counts"][c]["failed"]
        )
    });
    let _ = writeln!(out, "clauses: {}", clauses.join(" "));
    let sources = s["by_source"].as_object().into_iter().flatten();
    let sources: Vec<String> = sources
        .map(|(k, v)| {
            let n = STATUSES.map(|s| v[s].to_string());
            format!("{k}:{}P/{}PL/{}F/{}I/{}E", n[0], n[1], n[2], n[3], n[4])
        })
        .collect();
    let _ = writeln!(out, "by_source: {}", sources.join(" "));
    let c = &s["coverage"];
    let _ = writeln!(
        out,
        "coverage: orig {}/{} ({:.1}%), rewrite {}/{} ({:.1}%)",
        c["orig_blocks_hit"],
        c["orig_blocks_total"],
        c["orig_pct"].as_f64().unwrap_or(0.0),
        c["rewrite_blocks_hit"],
        c["rewrite_blocks_total"],
        c["rewrite_pct"].as_f64().unwrap_or(0.0)
    );
    for r in rows.iter().filter(|r| !r.passed()) {
        let _ = writeln!(
            out,
            "  {} {} {} {} src={} valid={}/{}{}",
            r.status,
            r.addr,
            r.name,
            r.failed_clauses.join(","),
            r.contexts_source.as_deref().unwrap_or("none"),
            r.valid_tests,
            r.invalid_tests,
            if r.synthetic_only { " [synthetic]" } else { "" }
        );
        if let Some(d) = r.details.first() {
            let first: String = d.detail.chars().take(400).collect();
            let _ = writeln!(out, "      {}: {first}", d.test);
        }
    }
    for r in rows.iter().filter(|r| r.status == "PASS-LOW-COVERAGE") {
        let c = r
            .coverage
            .as_ref()
            .map_or((0, 0), |c| (c.orig.blocks_hit, c.orig.blocks_total));
        let _ = writeln!(
            out,
            "  PASS-LOW-COVERAGE {} {} src={} orig_blocks={}/{}",
            r.addr,
            r.name,
            r.contexts_source.as_deref().unwrap_or("none"),
            c.0,
            c.1
        );
    }
    out
}
