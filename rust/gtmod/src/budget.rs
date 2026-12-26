//! G5: per-frame budget estimation for `gtmod check --budget-us`.
//! Executes each module's top-level zero-argument handlers on gtts-vm with a
//! deterministic fake host and maps deterministic VM counters through the
//! calibrated cost model (`runtime/bench/cost_model.json`).

use std::collections::BTreeSet;

use gtts_vm::cost::{CostCounts, CostModel};
use gtts_vm::{
    decode_module, Host, Module, NativeId, Opcode, Operands, ScopeKind, Value, Vm, VmError,
    VmResult,
};

use crate::json::BudgetHandler;
use crate::paths::module_imports;

fn native_id_for(name: &str) -> NativeId {
    let mut hash: u32 = 0x811c_9dc5;
    for b in name.as_bytes() {
        hash ^= *b as u32;
        hash = hash.wrapping_mul(0x0100_0193);
    }
    if hash == 0 { 1 } else { hash }
}

struct BudgetHost;

impl Host for BudgetHost {
    fn resolve_native(&mut self, name: &str) -> Option<NativeId> {
        Some(native_id_for(name))
    }

    fn invoke_native(
        &mut self,
        _id: NativeId,
        _name: &str,
        _args: &mut [Value],
        vm: &mut Vm,
    ) -> VmResult<Value> {
        // Deterministic typed success result envelope: { ok: true, value: nil }.
        let id = vm.store.new_map()?;
        vm.store.map_insert(id, Value::String("ok".to_string()), Value::Bool(true))?;
        vm.store.map_insert(id, Value::String("value".to_string()), Value::Nil)?;
        Ok(Value::Object(id))
    }
}

fn add_counts(total: &mut CostCounts, c: &CostCounts) {
    total.instructions = total.instructions.saturating_add(c.instructions);
    total.steps = total.steps.saturating_add(c.steps);
    total.native_calls = total.native_calls.saturating_add(c.native_calls);
    total.allocations = total.allocations.saturating_add(c.allocations);
    total.calls = total.calls.saturating_add(c.calls);
    total.binary_ops = total.binary_ops.saturating_add(c.binary_ops);
    total.attr_ops = total.attr_ops.saturating_add(c.attr_ops);
    total.string_bytes = total.string_bytes.saturating_add(c.string_bytes);
}

fn root_functions(module: &Module) -> Vec<(String, usize)> {
    let mut out = Vec::new();
    for ins in &module.root.instructions {
        if ins.op != Opcode::FunctionDefine {
            continue;
        }
        if let Operands::Named(name) = &ins.operands {
            let arity = ins.child.as_ref().map(|c| c.params.len()).unwrap_or(0);
            if !out.iter().any(|(n, _)| n == name) {
                out.push((name.clone(), arity));
            }
        }
    }
    out
}

fn measure_one(
    module: &Module,
    imports: &[(String, String)],
    name: &str,
    arity: usize,
) -> Result<CostCounts, VmError> {
    let mut vm = Vm::new();
    let mut seen = BTreeSet::new();
    for (m, _) in imports {
        if !m.is_empty() && m != "nil" && seen.insert(m.clone()) {
            vm.store.new_scope(ScopeKind::Module, m.clone(), None)?;
        }
    }
    let module_id = vm.load_module(module.clone());
    let mut host = BudgetHost;
    let root_tid = vm.create_root_thread(module_id)?;
    vm.run_thread(root_tid, &mut host)?;
    vm.reset_stats();
    let args = vec![Value::Nil; arity];
    let _ = vm.call_function_sync(&mut host, module_id, name, None, &args)?;
    Ok(vm.cost_counts())
}

pub struct ModBudget {
    pub handlers: Vec<BudgetHandler>,
    pub total: CostCounts,
    pub errors: Vec<(String, String)>,
}

pub fn measure_mod(
    mod_id: &str,
    scripts: &[(String, Vec<u8>)],
    model: &CostModel,
    budget_us: Option<f64>,
) -> ModBudget {
    let mut out = ModBudget {
        handlers: Vec::new(),
        total: CostCounts::default(),
        errors: Vec::new(),
    };
    for (script, bytes) in scripts {
        let module = match decode_module(bytes) {
            Ok(m) => m,
            Err(e) => {
                out.errors.push((script.clone(), format!("decode: {}", e)));
                continue;
            }
        };
        let imports = module_imports(bytes).unwrap_or_default();
        let funcs = root_functions(&module);
        let mut selected: Vec<(String, usize)> =
            funcs.iter().filter(|(_, arity)| *arity == 0).cloned().collect();
        if selected.is_empty() {
            selected = funcs;
        }
        for (name, arity) in selected {
            match measure_one(&module, &imports, &name, arity) {
                Ok(counts) => {
                    let estimate = model.estimate(&counts);
                    let handler = BudgetHandler {
                        mod_id: mod_id.to_string(),
                        handler: name,
                        script: script.clone(),
                        counts: crate::json::BudgetCounts {
                            instructions: counts.instructions,
                            steps: counts.steps,
                            native_calls: counts.native_calls,
                            allocations: counts.allocations,
                        },
                        estimated_us: estimate.script_us,
                        over_budget: budget_us.map(|b| estimate.script_us > b).unwrap_or(false),
                    };
                    out.handlers.push(handler);
                    add_counts(&mut out.total, &counts);
                }
                Err(e) => out
                    .errors
                    .push((script.clone(), format!("{name}: {}", e.message()))),
            }
        }
    }
    out
}
