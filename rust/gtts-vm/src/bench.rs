//! Deterministic benchmark harness for `gtts-vm` (G5).
//!
//! Runs one module entry repeatedly against a deterministic fake host, records
//! deterministic VM counters (instructions, steps, native calls, allocations)
//! and wall-time samples (p50/p95/p99), and emits the canonical `gtts-bench-v1`
//! JSON used by `tools/gtts/bench/{calibrate,report,compare}.mjs` and later
//! `gt_adhoc_bench --vm gtts`.

use std::fs;
use std::path::Path;
use std::time::Instant;

use crate::adc::{FrameDef, Operands};
use crate::cost::{CostCounts, CostEstimate, CostModel};
use crate::error::{VmError, VmResult};
use crate::frame::ModuleId;
use crate::native::Host;
use crate::opcodes::Opcode;
use crate::thread::{Vm, VmConfig};
use crate::trace::canonical_value;
use crate::value::{NativeId, Value};

pub const BENCH_SCHEMA: &str = "gtts-bench-v1";

#[derive(Clone, Debug, PartialEq, Eq)]
pub struct BenchConfig {
    pub function: String,
    pub iters: u32,
    pub warmup: u32,
}

impl Default for BenchConfig {
    fn default() -> Self {
        BenchConfig { function: "bench".to_string(), iters: 10, warmup: 2 }
    }
}

#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct BenchCounts {
    pub instructions: u64,
    pub steps: u64,
    pub native_calls: u64,
    pub allocations: u64,
}

#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct BenchDiagnostics {
    pub calls: u64,
    pub binary_ops: u64,
    pub attr_ops: u64,
    pub string_bytes: u64,
}

impl BenchCounts {
    pub fn to_cost_counts(self) -> CostCounts {
        CostCounts {
            instructions: self.instructions,
            steps: self.steps,
            native_calls: self.native_calls,
            allocations: self.allocations,
            ..Default::default()
        }
    }
}

#[derive(Clone, Debug, PartialEq)]
pub struct TimingStats {
    pub min_us: f64,
    pub mean_us: f64,
    pub p50_us: f64,
    pub p95_us: f64,
    pub p99_us: f64,
    pub samples_us: Vec<f64>,
}

#[derive(Clone, Debug, PartialEq)]
pub struct BenchCost {
    pub model_version: String,
    pub estimated_us: f64,
    pub budget_us: Option<f64>,
    pub over_budget: Option<bool>,
    pub within_budget: Option<bool>,
    pub native_body_us: f64,
    pub native_body_included: bool,
    pub note: &'static str,
}

#[derive(Clone, Debug, PartialEq)]
pub struct BenchResult {
    pub schema: &'static str,
    pub engine: &'static str,
    pub module_path: String,
    pub module_hash: String,
    pub module_bytes: usize,
    pub function: String,
    pub iters: u32,
    pub warmup: u32,
    pub host_os: String,
    pub host_arch: String,
    pub host_name: String,
    pub build_profile: String,
    pub vm_version: String,
    pub counts: BenchCounts,
    pub diagnostics: BenchDiagnostics,
    pub deterministic: bool,
    pub result_type: String,
    pub result_canonical: String,
    pub timing: TimingStats,
    pub cost: Option<BenchCost>,
}

#[derive(Default)]
struct BenchHost {
    calls: Vec<(NativeId, String, usize)>,
}

fn native_id_for(name: &str) -> NativeId {
    let mut hash: u32 = 0x811c_9dc5;
    for b in name.as_bytes() {
        hash ^= *b as u32;
        hash = hash.wrapping_mul(0x0100_0193);
    }
    if hash == 0 {
        1
    } else {
        hash
    }
}

impl Host for BenchHost {
    fn resolve_native(&mut self, name: &str) -> Option<NativeId> {
        Some(native_id_for(name))
    }

    fn invoke_native(
        &mut self,
        id: NativeId,
        name: &str,
        args: &mut [Value],
        _vm: &mut Vm,
    ) -> VmResult<Value> {
        self.calls.push((id, name.to_string(), args.len()));
        if name == "bench_error" || name.starts_with("error") {
            return Err(VmError::native(id, name, "bench native failure"));
        }
        let mut total: i64 = 0;
        for arg in args.iter() {
            total = total.wrapping_add(arg.as_int() as i64);
        }
        Ok(Value::Int(total as i32))
    }

    fn load_module(&mut self, _path: &str) -> Option<Vec<u8>> {
        None
    }
}

pub fn fnv1a64(bytes: &[u8]) -> u64 {
    let mut hash: u64 = 0xcbf2_9ce4_8422_2325;
    for b in bytes {
        hash ^= *b as u64;
        hash = hash.wrapping_mul(0x0000_0100_0000_01b3);
    }
    hash
}

fn frame_has_entry(frame: &FrameDef, name: &str) -> bool {
    for ins in &frame.instructions {
        if matches!(ins.op, Opcode::FunctionDefine | Opcode::MethodDefine) {
            if let Operands::Named(n) = &ins.operands {
                if n == name {
                    return true;
                }
            }
        }
        if let Some(child) = &ins.child {
            if frame_has_entry(child, name) {
                return true;
            }
        }
    }
    false
}

fn percentile(sorted: &[f64], p: f64) -> f64 {
    if sorted.is_empty() {
        return 0.0;
    }
    let rank = ((p / 100.0) * sorted.len() as f64).ceil() as usize;
    let idx = rank.saturating_sub(1).min(sorted.len() - 1);
    sorted[idx]
}

fn summarize_timing(samples: &[f64]) -> TimingStats {
    if samples.is_empty() {
        return TimingStats {
            min_us: 0.0,
            mean_us: 0.0,
            p50_us: 0.0,
            p95_us: 0.0,
            p99_us: 0.0,
            samples_us: Vec::new(),
        };
    }
    let mut sorted = samples.to_vec();
    sorted.sort_by(|a, b| a.partial_cmp(b).unwrap_or(std::cmp::Ordering::Equal));
    let min_us = sorted[0];
    let mean_us = sorted.iter().sum::<f64>() / sorted.len() as f64;
    let p50_us = percentile(&sorted, 50.0);
    let p95_us = percentile(&sorted, 95.0);
    let p99_us = percentile(&sorted, 99.0);
    TimingStats { min_us, mean_us, p50_us, p95_us, p99_us, samples_us: samples.to_vec() }
}

fn host_profile() -> (&'static str, &'static str, String, &'static str) {
    let hostname = std::env::var("HOSTNAME")
        .ok()
        .filter(|s| !s.trim().is_empty())
        .unwrap_or_else(|| "unknown".to_string());
    let profile = if cfg!(debug_assertions) { "debug" } else { "release" };
    (std::env::consts::OS, std::env::consts::ARCH, hostname, profile)
}

/// Benchmark a decoded/loaded module entry.
///
/// `function` can be a named function/method in the module, or `"root"` (empty
/// also means root) to run the root frame as a thread.
pub fn benchmark_module(
    bytes: &[u8],
    source_path: Option<&str>,
    config: &BenchConfig,
    cost_model: Option<&CostModel>,
    budget_us: Option<f64>,
) -> Result<BenchResult, VmError> {
    if config.iters == 0 {
        return Err(VmError::runtime("BAD_ARG", "bench iters must be >= 1"));
    }
    let module = crate::adc::decode_module(bytes)?;
    let root = module.root.clone();
    let function = config.function.trim();
    let use_root = function.is_empty() || function == "root";
    if !use_root && !frame_has_entry(&root, function) {
        return Err(VmError::runtime(
            "NO_FUNCTION",
            format!("benchmark function {} not found in module", function),
        ));
    }
    let mut vm = Vm::with_config(VmConfig { trace: false, trace_objects: false });
    let module_id: ModuleId = vm.load_module(module);
    let mut host = BenchHost::default();

    let invoke = |vm: &mut Vm, host: &mut BenchHost| -> VmResult<Value> {
        if use_root {
            let tid = vm.create_root_thread(module_id)?;
            vm.run_thread(tid, host)
        } else {
            vm.call_function_sync(host, module_id, function, None, &[])
        }
    };

    for _ in 0..config.warmup {
        let _ = invoke(&mut vm, &mut host)?;
    }

    let mut samples = Vec::with_capacity(config.iters as usize);
    let mut first_counts: Option<BenchCounts> = None;
    let mut first_diag: Option<BenchDiagnostics> = None;
    let mut deterministic = true;
    let mut result_type = String::new();
    let mut result_canonical = String::new();

    for i in 0..config.iters {
        vm.reset_stats();
        let start = Instant::now();
        let value = invoke(&mut vm, &mut host)?;
        let elapsed_us = start.elapsed().as_secs_f64() * 1_000_000.0;
        let counts = BenchCounts {
            instructions: vm.instructions_executed,
            steps: vm.steps,
            native_calls: vm.native_calls,
            allocations: vm.allocations,
        };
        let diag = BenchDiagnostics {
            calls: vm.calls,
            binary_ops: vm.binary_ops,
            attr_ops: vm.attr_ops,
            string_bytes: vm.string_bytes,
        };
        match first_counts {
            None => {
                first_counts = Some(counts);
                first_diag = Some(diag);
                result_type = value.type_name().to_string();
                result_canonical = canonical_value(&value, &vm.store);
            }
            Some(first) => {
                if first != counts || first_diag != Some(diag) {
                    deterministic = false;
                }
            }
        }
        samples.push(elapsed_us);
        let _ = i;
    }

    let counts = first_counts.unwrap_or_default();
    let diagnostics = first_diag.unwrap_or_default();
    let timing = summarize_timing(&samples);
    let (os, arch, host_name, build_profile) = host_profile();
    let module_path = source_path.unwrap_or("").to_string();
    let notes = crate::cost::ESTIMATE_NOTE;

    let cost = cost_model.map(|model| {
        let cc = counts.to_cost_counts().with_diagnostics(
            diagnostics.calls,
            diagnostics.binary_ops,
            diagnostics.attr_ops,
            diagnostics.string_bytes,
        );
        let estimate: CostEstimate = model.estimate_with_budget(&cc, budget_us);
        BenchCost {
            model_version: model.model_version.clone(),
            estimated_us: estimate.script_us,
            budget_us: estimate.budget_us,
            over_budget: estimate.over_budget,
            within_budget: estimate.within_budget,
            native_body_us: estimate.native_body_us,
            native_body_included: estimate.native_body_included,
            note: if notes.is_empty() { ESTIMATE_NOTE } else { notes },
        }
    });

    Ok(BenchResult {
        schema: BENCH_SCHEMA,
        engine: "gtts",
        module_path,
        module_hash: format!("fnv1a64:{:016x}", fnv1a64(bytes)),
        module_bytes: bytes.len(),
        function: if use_root { "root".to_string() } else { function.to_string() },
        iters: config.iters,
        warmup: config.warmup,
        host_os: os.to_string(),
        host_arch: arch.to_string(),
        host_name,
        build_profile: build_profile.to_string(),
        vm_version: env!("CARGO_PKG_VERSION").to_string(),
        counts,
        diagnostics,
        deterministic,
        result_type,
        result_canonical,
        timing,
        cost,
    })
}

pub fn benchmark_file(
    path: &Path,
    config: &BenchConfig,
    cost_model: Option<&CostModel>,
    budget_us: Option<f64>,
) -> Result<BenchResult, VmError> {
    let bytes = fs::read(path).map_err(|e| {
        VmError::runtime("BENCH_IO", format!("cannot read {}: {}", path.display(), e))
    })?;
    benchmark_module(&bytes, Some(&path.to_string_lossy()), config, cost_model, budget_us)
}

const ESTIMATE_NOTE: &str = crate::cost::ESTIMATE_NOTE;

fn escape_json(text: &str) -> String {
    let mut out = String::with_capacity(text.len());
    for c in text.chars() {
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
    out
}

fn fmt_f64(value: f64) -> String {
    if value.is_finite() {
        format!("{:.6}", value)
    } else {
        "0.000000".to_string()
    }
}

impl BenchResult {
    pub fn to_json(&self) -> String {
        let samples: Vec<String> = self.timing.samples_us.iter().map(|v| fmt_f64(*v)).collect();
        let cost_json = match &self.cost {
            Some(cost) => format!(
                "{{\"model_version\":\"{}\",\"estimated_us\":{},\"budget_us\":{},\"over_budget\":{},\"within_budget\":{},\"native_body_us\":{},\"native_body_included\":{},\"note\":\"{}\"}}",
                escape_json(&cost.model_version),
                fmt_f64(cost.estimated_us),
                opt_f64(cost.budget_us),
                opt_bool(cost.over_budget),
                opt_bool(cost.within_budget),
                fmt_f64(cost.native_body_us),
                if cost.native_body_included { "true" } else { "false" },
                escape_json(cost.note),
            ),
            None => "null".to_string(),
        };
        format!(
            "{{\n  \"schema\": \"{}\",\n  \"engine\": \"{}\",\n  \"module\": {{\"path\": \"{}\", \"hash\": \"{}\", \"hash_algorithm\": \"fnv1a64\", \"bytes\": {}}},\n  \"function\": \"{}\",\n  \"iters\": {},\n  \"warmup\": {},\n  \"host\": {{\"os\": \"{}\", \"arch\": \"{}\", \"hostname\": \"{}\", \"build_profile\": \"{}\", \"vm\": \"gtts-vm\", \"version\": \"{}\"}},\n  \"counts\": {{\"instructions\": {}, \"steps\": {}, \"native_calls\": {}, \"allocations\": {}}},\n  \"diagnostics\": {{\"calls\": {}, \"binary_ops\": {}, \"attr_ops\": {}, \"string_bytes\": {}}},\n  \"deterministic\": {},\n  \"result\": {{\"type\": \"{}\", \"canonical\": \"{}\"}},\n  \"timing_us\": {{\"min\": {}, \"mean\": {}, \"p50\": {}, \"p95\": {}, \"p99\": {}, \"samples\": [{}]}},\n  \"cost\": {}\n}}\n",
            escape_json(self.schema),
            escape_json(self.engine),
            escape_json(&self.module_path),
            escape_json(&self.module_hash),
            self.module_bytes,
            escape_json(&self.function),
            self.iters,
            self.warmup,
            escape_json(&self.host_os),
            escape_json(&self.host_arch),
            escape_json(&self.host_name),
            escape_json(&self.build_profile),
            escape_json(&self.vm_version),
            self.counts.instructions,
            self.counts.steps,
            self.counts.native_calls,
            self.counts.allocations,
            self.diagnostics.calls,
            self.diagnostics.binary_ops,
            self.diagnostics.attr_ops,
            self.diagnostics.string_bytes,
            if self.deterministic { "true" } else { "false" },
            escape_json(&self.result_type),
            escape_json(&self.result_canonical),
            fmt_f64(self.timing.min_us),
            fmt_f64(self.timing.mean_us),
            fmt_f64(self.timing.p50_us),
            fmt_f64(self.timing.p95_us),
            fmt_f64(self.timing.p99_us),
            samples.join(", "),
            cost_json,
        )
    }
}

fn opt_f64(value: Option<f64>) -> String {
    match value {
        Some(v) => fmt_f64(v),
        None => "null".to_string(),
    }
}

fn opt_bool(value: Option<bool>) -> String {
    match value {
        Some(b) => (if b { "true" } else { "false" }).to_string(),
        None => "null".to_string(),
    }
}
