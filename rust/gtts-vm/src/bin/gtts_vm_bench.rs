// Standalone deterministic gtts-vm benchmark harness (G5).
// Emits the canonical gtts-bench-v1 JSON; gt_adhoc_bench --vm gtts will use
// the same harness through the C ABI once G3 lands.

use std::path::{Path, PathBuf};
use std::process::ExitCode;

use gtts_vm::cost::CostModel;
use gtts_vm::bench::{benchmark_file, BenchConfig};

fn usage() -> ! {
    eprintln!(
        "usage: gtts_vm_bench <file.adc> [--fn <name>] [--iters N] [--warmup N] [--json] [--budget-us U] [--cost-model PATH]"
    );
    std::process::exit(2);
}

fn default_cost_model_path() -> PathBuf {
    Path::new(env!("CARGO_MANIFEST_DIR")).join("../../runtime/bench/cost_model.json")
}

fn main() -> ExitCode {
    let args: Vec<String> = std::env::args().skip(1).collect();
    let mut file: Option<PathBuf> = None;
    let mut config = BenchConfig::default();
    let mut json = false;
    let mut budget_us: Option<f64> = None;
    let mut cost_model_path: Option<PathBuf> = None;
    let mut i = 0usize;
    while i < args.len() {
        let arg = &args[i];
        match arg.as_str() {
            "--fn" => {
                i += 1;
                if i >= args.len() {
                    usage();
                }
                config.function = args[i].clone();
            }
            "--iters" => {
                i += 1;
                if i >= args.len() {
                    usage();
                }
                config.iters = match args[i].parse() {
                    Ok(v) => v,
                    Err(_) => usage(),
                };
            }
            "--warmup" => {
                i += 1;
                if i >= args.len() {
                    usage();
                }
                config.warmup = match args[i].parse() {
                    Ok(v) => v,
                    Err(_) => usage(),
                };
            }
            "--budget-us" => {
                i += 1;
                if i >= args.len() {
                    usage();
                }
                budget_us = match args[i].parse::<f64>() {
                    Ok(v) if v.is_finite() && v >= 0.0 => Some(v),
                    _ => usage(),
                };
            }
            "--cost-model" => {
                i += 1;
                if i >= args.len() {
                    usage();
                }
                cost_model_path = Some(PathBuf::from(&args[i]));
            }
            "--json" => json = true,
            "--vm" | "--engine" => {
                i += 1;
                if i >= args.len() || args[i] != "gtts" {
                    eprintln!("gtts_vm_bench supports only --vm gtts (readable/gt_adhoc_bench wait for G3)");
                    return ExitCode::from(2);
                }
            }
            "--help" | "-h" => usage(),
            other if other.starts_with("--") => usage(),
            other => {
                if file.is_some() {
                    usage();
                }
                file = Some(PathBuf::from(other));
            }
        }
        i += 1;
    }
    let Some(file) = file else { usage() };
    let explicit_model = cost_model_path.is_some();
    let model_path = cost_model_path.unwrap_or_else(default_cost_model_path);
    let cost_model = if model_path.exists() {
        match CostModel::from_file(&model_path) {
            Ok(model) => Some(model),
            Err(err) => {
                eprintln!("cost model error: {}", err);
                return ExitCode::from(2);
            }
        }
    } else if explicit_model || budget_us.is_some() {
        eprintln!("cost model not found at {}", model_path.display());
        return ExitCode::from(2);
    } else {
        None
    };
    let result = match benchmark_file(&file, &config, cost_model.as_ref(), budget_us) {
        Ok(result) => result,
        Err(err) => {
            eprintln!("benchmark error ({}): {}", err.code(), err.message());
            return ExitCode::from(1);
        }
    };
    if json {
        print!("{}", result.to_json());
    } else {
        println!(
            "engine={} func={} iters={} instructions={} steps={} native_calls={} allocations={} p50_us={:.3} p95_us={:.3} p99_us={:.3} deterministic={}",
            result.engine,
            result.function,
            result.iters,
            result.counts.instructions,
            result.counts.steps,
            result.counts.native_calls,
            result.counts.allocations,
            result.timing.p50_us,
            result.timing.p95_us,
            result.timing.p99_us,
            result.deterministic,
        );
        if let Some(cost) = &result.cost {
            println!(
                "estimated_us={:.3} budget_us={:?} over_budget={:?} native_body_included={}",
                cost.estimated_us, cost.budget_us, cost.over_budget, cost.native_body_included
            );
        }
    }
    ExitCode::SUCCESS
}
