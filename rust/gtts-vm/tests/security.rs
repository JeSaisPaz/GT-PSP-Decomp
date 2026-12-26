mod common;

use gtts_vm::{
    decode_module, FrameDef, Host, Module, NativeId, Operands, Opcode, Value, Vm, VmConfig,
    VmResult,
};
use common::{frame, i, TestHost};

#[test]
fn run_thread_enforces_configured_budget() {
    let mut vm = Vm::with_config(VmConfig { trace: false, trace_objects: false });
    vm.set_step_budget(40);
    let root = FrameDef::new(4, 1, 0, vec![i(Opcode::Jump, Operands::U32(0))]);
    let module = vm.load_module(Module::new(root));
    let thread = vm.create_root_thread(module).unwrap();
    let mut host = TestHost::default();
    let err = vm.run_thread(thread, &mut host).unwrap_err();
    assert_eq!(err.code(), "MAX_INSTRUCTIONS");
    assert!(vm.instructions_executed <= 48);
}

struct ReentryHost {
    module: usize,
}

impl Host for ReentryHost {
    fn resolve_native(&mut self, name: &str) -> Option<NativeId> {
        (name == "reenter").then_some(1)
    }

    fn invoke_native(
        &mut self,
        _id: NativeId,
        name: &str,
        _args: &mut [Value],
        vm: &mut Vm,
    ) -> VmResult<Value> {
        if name == "reenter" {
            let module = self.module;
            vm.call_function_sync(self, module, "loop", None, &[])
        } else {
            Ok(Value::Nil)
        }
    }
}

#[test]
fn reentrant_call_cannot_outlive_outer_budget() {
    let mut vm = Vm::with_config(VmConfig { trace: false, trace_objects: false });
    vm.set_step_budget(30);
    let loop_frame = FrameDef::new(4, 1, 0, vec![i(Opcode::Jump, Operands::U32(0))]);
    let root = frame(vec![
        i(Opcode::FunctionDefine, Operands::Named("loop".into())).with_child(loop_frame),
        i(Opcode::VariableEval, Operands::SymsIdx { syms: vec!["reenter".into(), "reenter".into()], idx: 0 }),
        i(Opcode::Call, Operands::U32(0)),
        i(Opcode::SetState, Operands::Byte(1)),
    ]);
    let module = vm.load_module(Module::new(root));
    let thread = vm.create_root_thread(module).unwrap();
    let mut host = ReentryHost { module };
    let err = vm.run_thread(thread, &mut host).unwrap_err();
    assert_eq!(err.code(), "MAX_INSTRUCTIONS");
}

fn nested_frame_bytes(depth: usize) -> Vec<u8> {
    let mut out = Vec::new();
    fn frame_bytes(depth: usize, out: &mut Vec<u8>) {
        out.push(0); // has_debug
        out.push(12); // frame version
        out.push(0); // has_rest
        out.extend_from_slice(&0u32.to_le_bytes()); // params
        out.extend_from_slice(&0u32.to_le_bytes()); // captured
        out.extend_from_slice(&0u32.to_le_bytes()); // unknown
        out.extend_from_slice(&4u32.to_le_bytes()); // stack
        out.extend_from_slice(&1u32.to_le_bytes()); // local
        out.extend_from_slice(&0u32.to_le_bytes()); // static
        out.extend_from_slice(&1u32.to_le_bytes()); // instructions
        if depth == 0 {
            out.push(Opcode::SetState as u8);
            out.push(0);
        } else {
            out.push(Opcode::FunctionConst as u8);
            frame_bytes(depth - 1, out);
        }
    }
    let mut module = b"ADCH012\0".to_vec();
    module.push(0); // symbol table count
    frame_bytes(depth, &mut module);
    out.extend_from_slice(&module);
    out
}

#[test]
fn deep_nesting_and_huge_frame_headers_are_typed_decode_errors() {
    let deep = nested_frame_bytes(200);
    let err = decode_module(&deep).expect_err("deep nesting must fail");
    assert_eq!(err.code(), "BAD_FRAME");
    let mut huge = b"ADCH012\0".to_vec();
    huge.push(0);
    huge.push(0);
    huge.push(12);
    huge.push(0);
    huge.extend_from_slice(&0u32.to_le_bytes());
    huge.extend_from_slice(&0u32.to_le_bytes());
    huge.extend_from_slice(&0u32.to_le_bytes());
    huge.extend_from_slice(&4u32.to_le_bytes());
    huge.extend_from_slice(&u32::MAX.to_le_bytes()); // local_count
    huge.extend_from_slice(&0u32.to_le_bytes());
    huge.extend_from_slice(&1u32.to_le_bytes());
    huge.push(Opcode::Nop as u8);
    let err = decode_module(&huge).expect_err("huge local count must fail");
    assert_eq!(err.code(), "BAD_FRAME");
}

#[test]
fn cyclic_and_huge_index_values_are_safe() {
    let mut vm = Vm::default();
    let array = vm.store.new_array(Vec::new()).unwrap();
    vm.store.array_push(array, Value::Object(array)).unwrap();
    let text = vm.store.display_value(&Value::Object(array));
    assert!(text.contains("[cycle]"), "cycle marker expected: {text}");
    let err = vm.store.array_set(array, u32::MAX as usize, Value::Int(1)).unwrap_err();
    assert_eq!(err.code(), "BAD_INDEX");
    let err = vm.store.array_set(array, 2_000_000, Value::Int(1)).unwrap_err();
    assert_eq!(err.code(), "BAD_INDEX");
}

#[test]
fn aggregate_object_and_byte_quotas_return_typed_errors() {
    use gtts_vm::ObjectStore;
    let mut store = ObjectStore::new();
    store.set_quotas(4, 1_000_000);
    for _ in 0..4 {
        store.new_array(Vec::new()).unwrap();
    }
    let err = store.new_array(Vec::new()).unwrap_err();
    assert_eq!(err.code(), "OUT_OF_MEMORY");

    let mut store = ObjectStore::new();
    store.set_quotas(100, 200);
    let arr = store.new_array(Vec::new()).unwrap();
    let err = store.array_set(arr, 1000, Value::Int(1)).unwrap_err();
    assert_eq!(err.code(), "OUT_OF_MEMORY");
    assert!(store.bytes_used() <= store.max_bytes());
}

#[test]
fn call_depth_is_bounded_per_thread_and_reentry() {
    let rec = FrameDef::new(
        8,
        2,
        0,
        vec![
            i(Opcode::VariableEval, Operands::SymsIdx { syms: vec!["f".into(), "f".into()], idx: 0 }),
            i(Opcode::Call, Operands::U32(0)),
            i(Opcode::SetState, Operands::Byte(1)),
        ],
    );
    let root = frame(vec![
        i(Opcode::FunctionDefine, Operands::Named("f".into())).with_child(rec),
        i(Opcode::SetState, Operands::Byte(0)),
    ]);
    let mut vm = Vm::new();
    vm.set_step_budget(1_000_000);
    let mid = vm.load_module(Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let mut host = TestHost::default();
    vm.run_thread(tid, &mut host).unwrap();
    let err = vm.call_function_sync(&mut host, mid, "f", None, &[]).unwrap_err();
    assert_eq!(err.code(), "CALL_DEPTH");

    struct ReentryDepthHost {
        module: usize,
    }
    impl Host for ReentryDepthHost {
        fn resolve_native(&mut self, name: &str) -> Option<NativeId> {
            (name == "reenter").then_some(1)
        }
        fn invoke_native(
            &mut self,
            _id: NativeId,
            name: &str,
            _args: &mut [Value],
            vm: &mut Vm,
        ) -> VmResult<Value> {
            if name == "reenter" {
                let module = self.module;
                vm.call_function_sync(self, module, "go", None, &[])
            } else {
                Ok(Value::Nil)
            }
        }
    }
    let go = FrameDef::new(
        8,
        1,
        0,
        vec![
            i(Opcode::VariableEval, Operands::SymsIdx { syms: vec!["reenter".into(), "reenter".into()], idx: 0 }),
            i(Opcode::Call, Operands::U32(0)),
            i(Opcode::SetState, Operands::Byte(1)),
        ],
    );
    let root2 = frame(vec![
        i(Opcode::FunctionDefine, Operands::Named("go".into())).with_child(go),
        i(Opcode::SetState, Operands::Byte(0)),
    ]);
    let mut vm2 = Vm::new();
    vm2.set_step_budget(1_000_000);
    let mid2 = vm2.load_module(Module::new(root2));
    let t2 = vm2.create_root_thread(mid2).unwrap();
    let mut h2 = TestHost::default();
    vm2.run_thread(t2, &mut h2).unwrap();
    let mut rh = ReentryDepthHost { module: mid2 };
    let err = vm2.call_function_sync(&mut rh, mid2, "go", None, &[]).unwrap_err();
    assert_eq!(err.code(), "CALL_DEPTH");
}

#[test]
fn string_byte_quota_returns_typed_error() {
    let mut vm = Vm::new();
    vm.set_string_quota(64);
    let root = FrameDef::new(
        4,
        1,
        0,
        vec![
            i(Opcode::StringConst, Operands::Symbol("x".repeat(100))),
            i(Opcode::SetState, Operands::Byte(1)),
        ],
    );
    let mid = vm.load_module(Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let mut host = TestHost::default();
    let err = vm.run_thread(tid, &mut host).unwrap_err();
    assert_eq!(err.code(), "OUT_OF_MEMORY");
}

#[test]
fn large_cloned_strings_and_set_attr_are_charged_and_array_growth_is_charged_before_reserve() {
    use gtts_vm::{ObjectStore, ScopeKind};
    let big = Value::String("x".repeat(10_000));
    // Array push of a large cloned string is rejected by payload byte quota.
    let mut store = ObjectStore::new();
    store.set_quotas(100, 1000);
    let arr = store.new_array(Vec::new()).unwrap();
    let err = store.array_push(arr, big.clone()).unwrap_err();
    assert_eq!(err.code(), "OUT_OF_MEMORY");
    assert!(store.bytes_used() <= 1000);
    let err = store.array_set(arr, 0, big.clone()).unwrap_err();
    assert_eq!(err.code(), "OUT_OF_MEMORY");
    assert!(store.bytes_used() <= 1000);
    // Instance/scope attribute fields charge the stored string bytes too.
    let mut store = ObjectStore::new();
    store.set_quotas(100, 1000);
    let scope = store.new_scope(ScopeKind::Module, "o", None).unwrap();
    let err = store.set_attr(scope, "field", big.clone()).unwrap_err();
    assert_eq!(err.code(), "OUT_OF_MEMORY");
    assert!(store.bytes_used() <= 1000);
    // A forced large-index growth is rejected before reserving backing storage.
    let mut store = ObjectStore::new();
    store.set_quotas(100, 1000);
    let arr = store.new_array(Vec::new()).unwrap();
    let before = store.bytes_used();
    let err = store.array_set(arr, 100_000, Value::Nil).unwrap_err();
    assert_eq!(err.code(), "OUT_OF_MEMORY");
    assert_eq!(store.bytes_used(), before, "rejected growth must not leave charged unallocated bytes");
    // Many pushes of a 1 KiB string hit the byte cap (not just the slot cap).
    let mut store = ObjectStore::new();
    store.set_quotas(100, 10_000);
    let arr = store.new_array(Vec::new()).unwrap();
    let chunk = Value::String("y".repeat(1000));
    let mut rejected = false;
    for _ in 0..20 {
        if let Err(e) = store.array_push(arr, chunk.clone()) {
            assert_eq!(e.code(), "OUT_OF_MEMORY");
            rejected = true;
            break;
        }
    }
    assert!(rejected, "cloned large string pushes must hit byte quota");
    assert!(store.bytes_used() <= 10_000);
}
