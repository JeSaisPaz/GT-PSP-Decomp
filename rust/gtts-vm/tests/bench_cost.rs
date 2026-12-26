use std::path::PathBuf;

use gtts_vm::bench::{benchmark_file, benchmark_module, BenchConfig, BenchCounts};
use gtts_vm::cost::{CostCounts, CostModel};
use gtts_vm::{FrameDef, Instruction, Operands, Opcode, Vm};

fn repo_path(rel: &str) -> PathBuf {
    PathBuf::from(env!("CARGO_MANIFEST_DIR")).join("../..").join(rel)
}

const ARITHMETIC_FIXTURE: &[u8] =
    include_bytes!("../../../tests/gtts/bench/fixtures/arithmetic_loop.adc");
const ERROR_CATCH_FIXTURE: &[u8] = include_bytes!("../../../tests/gtts/bench/fixtures/error_catch.adc");

fn synthetic_model() -> CostModel {
    CostModel::from_json(
        r#"{
          "schema": "gtts.cost_model.v1",
          "model_version": "test-v1",
          "reference_host": "test/host",
          "generated_by": "test",
          "native_body_included": false,
          "per_instruction_us": 0.5,
          "per_step_us": 2.0,
          "per_native_call_us": 3.0,
          "per_allocation_us": 4.0,
          "per_frame_base_us": 1.0
        }"#,
    )
    .unwrap()
}

#[test]
fn cost_model_estimate_budget_and_validation() {
    let model = synthetic_model();
    assert_eq!(model.schema, "gtts.cost_model.v1");
    assert_eq!(model.model_version, "test-v1");
    assert!(!model.native_body_included);
    let counts = CostCounts::new(10, 2, 1, 3);
    let est = model.estimate(&counts);
    // base 1 + 10*0.5 + 2*2 + 1*3 + 3*4 = 25
    assert!((est.script_us - 25.0).abs() < 1e-12, "script_us={}", est.script_us);
    assert_eq!(est.total_us, est.script_us);
    assert_eq!(est.native_body_us, 0.0);
    assert!(!est.native_body_included);
    assert!((est.base_us - 1.0).abs() < 1e-12);
    assert!((est.instructions_us - 5.0).abs() < 1e-12);
    assert!((est.steps_us - 4.0).abs() < 1e-12);
    assert!((est.native_calls_us - 3.0).abs() < 1e-12);
    assert!((est.allocations_us - 12.0).abs() < 1e-12);

    let over = model.estimate_with_budget(&counts, Some(10.0));
    assert_eq!(over.over_budget, Some(true));
    assert_eq!(over.within_budget, Some(false));
    assert!((over.over_budget_amount() - 15.0).abs() < 1e-12);
    let under = model.estimate_with_budget(&counts, Some(100.0));
    assert_eq!(under.over_budget, Some(false));
    assert_eq!(under.within_budget, Some(true));
    assert_eq!(under.over_budget_amount(), 0.0);
    let unbounded = model.estimate(&counts);
    assert_eq!(unbounded.budget_us, None);
    assert_eq!(unbounded.over_budget, None);

    // Aggregate budget estimation over multiple handlers/modules.
    let a = CostCounts::new(10, 1, 0, 0);
    let b = CostCounts::new(10, 1, 0, 0);
    let total = model.estimate_total_with_budget([&a, &b].into_iter(), Some(10.0));
    assert!((total.script_us - 15.0).abs() < 1e-12, "aggregate script_us={}", total.script_us);
    assert_eq!(total.over_budget, Some(true));
    let under_total = model.estimate_total_with_budget([&a, &b].into_iter(), Some(100.0));
    assert_eq!(under_total.within_budget, Some(true));

    // JSON round-trip.
    let roundtrip = CostModel::from_json(&model.to_json()).unwrap();
    assert_eq!(roundtrip, model);

    // Invalid models are typed errors, never panics.
    assert!(CostModel::from_json("{").is_err());
    assert!(CostModel::from_json(r#"{"schema":"nope"}"#).is_err());
    let bad_schema = model.to_json().replace("gtts.cost_model.v1", "gtts.cost_model.v99");
    assert!(CostModel::from_json(&bad_schema).is_err());
    let included = model.to_json().replace("\"native_body_included\": false", "\"native_body_included\": true");
    assert!(CostModel::from_json(&included).is_err());
    let negative = model.to_json().replace("\"per_instruction_us\": 0.5", "\"per_instruction_us\": -0.5");
    assert!(CostModel::from_json(&negative).is_err());
}

#[test]
fn committed_cost_model_loads_and_classifies_budgets() {
    let path = repo_path("runtime/bench/cost_model.json");
    let model = CostModel::from_file(&path).expect("committed cost model must parse");
    assert_eq!(model.schema, "gtts.cost_model.v1");
    assert!(!model.native_body_included);
    assert!(model.per_instruction_us >= 0.0);
    assert!(model.per_frame_base_us >= 0.0);
    let small = model.estimate_with_budget(&CostCounts::new(2, 1, 0, 0), Some(100_000.0));
    assert_eq!(small.within_budget, Some(true));
    let heavy = model.estimate_with_budget(&CostCounts::new(288, 1, 0, 0), Some(10.0));
    assert_eq!(heavy.over_budget, Some(true));
}

#[test]
fn benchmark_harness_reports_deterministic_counts_and_timing() {
    let model = synthetic_model();
    let config = BenchConfig { function: "bench".to_string(), iters: 4, warmup: 1 };
    let result = benchmark_module(ARITHMETIC_FIXTURE, Some("arithmetic_loop.adc"), &config, Some(&model), Some(10.0))
        .expect("benchmark arithmetic_loop");
    assert_eq!(result.schema, "gtts-bench-v1");
    assert_eq!(result.engine, "gtts");
    assert_eq!(result.function, "bench");
    assert_eq!(result.iters, 4);
    assert_eq!(result.warmup, 1);
    assert_eq!(
        result.counts,
        BenchCounts { instructions: 288, steps: 1, native_calls: 0, allocations: 0 }
    );
    assert!(result.deterministic);
    assert_eq!(result.result_type, "int");
    assert_eq!(result.result_canonical, "int:210");
    assert_eq!(result.timing.samples_us.len(), 4);
    assert!(result.timing.min_us <= result.timing.p50_us);
    assert!(result.timing.p50_us <= result.timing.p95_us);
    assert!(result.timing.p95_us <= result.timing.p99_us);
    assert!(result.timing.mean_us >= result.timing.min_us);
    let cost = result.cost.as_ref().expect("cost estimate");
    assert!(cost.over_budget == Some(true));
    assert_eq!(cost.budget_us, Some(10.0));
    assert_eq!(cost.native_body_us, 0.0);
    assert!(!cost.native_body_included);
    let json = result.to_json();
    assert!(json.contains("\"schema\": \"gtts-bench-v1\""));
    assert!(json.contains("\"instructions\": 288"));
    assert!(json.contains("\"p99\":"));
    assert!(json.contains("\"over_budget\":true"));
    assert!(json.contains("\"module_hash\"") || json.contains("\"hash\": \"fnv1a64:"));

    // Second run produces identical deterministic counters.
    let again = benchmark_module(ARITHMETIC_FIXTURE, Some("arithmetic_loop.adc"), &config, None, None).unwrap();
    assert_eq!(again.counts, result.counts);
    assert!(again.deterministic);
    assert!(again.cost.is_none());
}

#[test]
fn benchmark_harness_error_catch_native_and_bad_function() {
    let config = BenchConfig { function: "bench".to_string(), iters: 2, warmup: 0 };
    let result = benchmark_module(ERROR_CATCH_FIXTURE, Some("error_catch.adc"), &config, None, None).unwrap();
    assert_eq!(result.counts.native_calls, 1);
    assert_eq!(result.counts.instructions, 5);
    assert_eq!(result.result_canonical, "int:99");
    assert!(result.deterministic);

    let bad = BenchConfig { function: "missing_function".to_string(), iters: 1, warmup: 0 };
    let err = benchmark_module(ARITHMETIC_FIXTURE, None, &bad, None, None).unwrap_err();
    assert_eq!(err.code(), "NO_FUNCTION");

    let zero = BenchConfig { function: "bench".to_string(), iters: 0, warmup: 0 };
    assert_eq!(benchmark_module(ARITHMETIC_FIXTURE, None, &zero, None, None).unwrap_err().code(), "BAD_ARG");

    let path = repo_path("tests/gtts/bench/fixtures/objects_methods.adc");
    let file_result = benchmark_file(&path, &BenchConfig { function: "bench".to_string(), iters: 2, warmup: 0 }, None, None).unwrap();
    assert_eq!(file_result.counts.instructions, 53);
    assert!(file_result.deterministic);
}

#[test]
fn vm_steps_counter_and_reset_stats_are_deterministic() {
    let child = FrameDef::new(
        8,
        1,
        0,
        vec![
            Instruction::new(Opcode::IntConst, Operands::U32(7)),
            Instruction::new(Opcode::SetState, Operands::Byte(1)),
        ],
    );
    let root = FrameDef::new(
        8,
        1,
        0,
        vec![Instruction::new(Opcode::FunctionDefine, Operands::Named("bench".to_string())).with_child(child)],
    );
    let mut vm = Vm::new();
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let mut host = gtts_vm::NoopHost;
    let value = vm.call_function_sync(&mut host, mid, "bench", None, &[]).unwrap();
    assert_eq!(value, gtts_vm::Value::Int(7));
    assert_eq!(vm.instructions_executed, 2);
    assert_eq!(vm.steps, 1);
    vm.reset_stats();
    assert_eq!(vm.instructions_executed, 0);
    assert_eq!(vm.steps, 0);
    assert_eq!(vm.native_calls, 0);
    assert_eq!(vm.allocations, 0);
    let again = vm.call_function_sync(&mut host, mid, "bench", None, &[]).unwrap();
    assert_eq!(again, gtts_vm::Value::Int(7));
    assert_eq!(vm.instructions_executed, 2);
    assert_eq!(vm.steps, 1);
}
