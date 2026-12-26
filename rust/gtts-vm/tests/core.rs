mod common;

use common::*;
use gtts_vm::{
    Object,
    binary_operator, canonical_value, step_value, unary_operator, FrameDef, Instruction, Operands,
    Opcode, ParamDef, ScopeKind, ThreadState, Value, Vm, VmConfig,
};

fn array_in_store(vm: &mut Vm, items: Vec<Value>) -> Value {
    Value::Object(vm.store.new_array(items).unwrap())
}

#[test]
fn value_conversions_and_operators() {
    assert!(!Value::Nil.to_bool());
    assert!(!Value::Void { source: "x".into(), line: 1 }.to_bool());
    assert!(Value::Bool(true).to_bool());
    assert!(!Value::Int(0).to_bool());
    assert!(Value::Int(-1).to_bool());
    assert!(Value::Float(0.5).to_bool());
    assert!(!Value::String(String::new()).to_bool());
    assert!(Value::String("x".into()).to_bool());
    assert!(Value::Symbol("s".into()).to_bool());

    assert_eq!(Value::Bool(true).as_int(), 1);
    assert_eq!(Value::UInt(0xffff_ffff).as_int(), -1);
    assert_eq!(Value::Long(-7).as_long(), -7);
    assert_eq!(Value::String("42".into()).as_int(), 42);
    assert_eq!(Value::String("0x10".into()).as_int(), 16);
    assert_eq!(Value::Float(2.5).as_double(), 2.5);
    assert_eq!(Value::Int(3).as_ulong(), 3);
    assert_eq!(Value::String("3.5".into()).as_float(), 3.5);
    assert_eq!(Value::Int(9).type_name(), "int");
    assert_eq!(Value::Double(1.0).scalar_text(), "1");

    assert_eq!(binary_operator("__add__", &Value::Int(2), &Value::Int(3)).unwrap(), Value::Int(5));
    assert_eq!(binary_operator("__sub__", &Value::Int(2), &Value::Int(5)).unwrap(), Value::Int(-3));
    assert_eq!(binary_operator("__mul__", &Value::Float(2.0), &Value::Int(5)).unwrap(), Value::Float(10.0));
    assert_eq!(binary_operator("__div__", &Value::Int(7), &Value::Int(2)).unwrap(), Value::Int(3));
    assert_eq!(binary_operator("__mod__", &Value::Int(7), &Value::Int(3)).unwrap(), Value::Int(1));
    assert_eq!(binary_operator("__pow__", &Value::Double(2.0), &Value::Double(10.0)).unwrap(), Value::Double(1024.0));
    assert_eq!(binary_operator("__and__", &Value::Int(6), &Value::Int(3)).unwrap(), Value::Int(2));
    assert_eq!(binary_operator("__or__", &Value::Int(6), &Value::Int(1)).unwrap(), Value::Int(7));
    assert_eq!(binary_operator("__xor__", &Value::Int(6), &Value::Int(3)).unwrap(), Value::Int(5));
    assert_eq!(binary_operator("__lshift__", &Value::Int(1), &Value::Int(4)).unwrap(), Value::Int(16));
    assert_eq!(binary_operator("__rshift__", &Value::Int(16), &Value::Int(2)).unwrap(), Value::Int(4));
    assert_eq!(binary_operator("__lt__", &Value::Int(1), &Value::Int(2)).unwrap(), Value::Bool(true));
    assert_eq!(binary_operator("__ge__", &Value::Int(2), &Value::Int(2)).unwrap(), Value::Bool(true));
    assert_eq!(binary_operator("__eq__", &Value::Int(2), &Value::Float(2.0)).unwrap(), Value::Bool(true));
    assert_eq!(binary_operator("__ne__", &Value::String("a".into()), &Value::String("b".into())).unwrap(), Value::Bool(true));
    assert_eq!(binary_operator("__add__", &Value::String("a".into()), &Value::Symbol("b".into())).unwrap(), Value::String("ab".into()));
    assert_eq!(binary_operator("__lt__", &Value::String("a".into()), &Value::String("b".into())).unwrap(), Value::Bool(true));
    assert_eq!(
        binary_operator("__eq__", &Value::Object(1), &Value::Object(1)).unwrap(),
        Value::Bool(true)
    );
    assert_eq!(
        binary_operator("__eq__", &Value::Object(1), &Value::Object(2)).unwrap(),
        Value::Bool(false)
    );
    assert_eq!(binary_operator("__div__", &Value::Int(1), &Value::Int(0)).unwrap_err().code(), "DIV_ZERO");
    assert_eq!(unary_operator("__not__", &Value::Nil).unwrap(), Value::Nil);
    assert_eq!(unary_operator("__not__", &Value::Int(0)).unwrap(), Value::Bool(true));
    assert_eq!(unary_operator("__uminus__", &Value::Int(4)).unwrap(), Value::Int(-4));
    assert_eq!(unary_operator("__uminus__", &Value::Float(1.5)).unwrap(), Value::Float(-1.5));
    assert_eq!(unary_operator("__invert__", &Value::Int(0)).unwrap(), Value::Int(-1));
    assert_eq!(step_value(&Value::Int(5), 1), Value::Int(6));
    assert_eq!(step_value(&Value::UInt(0), -1), Value::UInt(u32::MAX));
    assert_eq!(step_value(&Value::Float(1.0), 1), Value::Float(2.0));
}

#[test]
fn objects_alias_mutation_identity_and_weak_lifetime() {
    let mut store = gtts_vm::ObjectStore::new();
    let arr_id = store.new_array(vec![Value::Int(1)]).unwrap();
    let alias = Value::Object(arr_id);
    let copy = alias.clone();
    assert_eq!(alias, copy);
    store.array_push(arr_id, Value::Int(2)).unwrap();
    match &copy {
        Value::Object(id) => {
            assert_eq!(store.array_len(*id).unwrap(), 2);
            assert_eq!(store.array_get(*id, 1).unwrap(), Value::Int(2));
        }
        _ => unreachable!(),
    }
    store.array_set(arr_id, 5, Value::Int(9)).unwrap();
    assert_eq!(store.array_get(arr_id, 5).unwrap(), Value::Int(9));
    assert_eq!(store.array_get(arr_id, 4).unwrap(), Value::Nil);

    let map_id = store.new_map().unwrap();
    let key = Value::String("k".into());
    store.map_insert(map_id, key.clone(), Value::Int(1)).unwrap();
    store.map_insert(map_id, key.clone(), Value::Int(2)).unwrap();
    assert_eq!(store.map_len(map_id).unwrap(), 1);
    assert_eq!(store.map_get(map_id, &key).unwrap(), Some(Value::Int(2)));
    assert_eq!(store.element_get(&Value::Object(map_id), &key).unwrap(), Value::Int(2));
    store.element_set(&Value::Object(map_id), &Value::Symbol("s".into()), Value::Int(3)).unwrap();
    assert_eq!(store.map_get(map_id, &Value::Symbol("s".into())).unwrap(), Some(Value::Int(3)));

    // Alias through element assignment on an array.
    let holder = store.new_array(Vec::new()).unwrap();
    let inner = store.new_array(vec![Value::Int(7)]).unwrap();
    store.element_set(&Value::Object(holder), &Value::Int(0), Value::Object(inner)).unwrap();
    assert_eq!(
        store.element_get(&Value::Object(holder), &Value::Int(0)).unwrap(),
        Value::Object(inner)
    );

    // Strong/weak lifetime behaviour.
    let obj = store.new_scope(ScopeKind::Module, "m", None).unwrap();
    assert_eq!(store.strong_count(obj), 1);
    let weak = store.make_weak(obj).unwrap();
    assert_eq!(store.weak_target(weak), Some(obj));
    assert_eq!(store.weak_upgrade(weak), Some(obj));
    store.retain(obj);
    assert!(!store.release(obj));
    assert_eq!(store.weak_upgrade(weak), Some(obj));
    assert!(store.release(obj));
    assert_eq!(store.weak_upgrade(weak), None);
    assert_eq!(store.strong_count(obj), 0);
    assert!(store.get(obj).is_err());
}

#[test]
fn closures_capture_and_rest_arguments() {
    // Closure captures outer local x=5; child returns arg + x; default param value is 0.
    let child = FrameDef {
        has_debug: true,
        version: 12,
        source: None,
        has_rest: false,
        params: vec![ParamDef { name: "a".into(), index: 1 }],
        captured: vec![ParamDef { name: "x".into(), index: u32::MAX }],
        unknown: 0,
        stack_size: 8,
        local_count: 2,
        static_count: 0,
        instructions: vec![
            veval("a", 1),
            veval("x", u32::MAX),
            i(Opcode::BinaryOperator, Operands::Symbol("__add__".into())),
            return_value(),
        ],
    };
    let mut vm = Vm::new();
    let mut ins = set_slot("x", 0, int(5));
    ins.extend(vec![
        // param default for a, then captured value x (copied by FUNCTION_CONST)
        i(Opcode::NilConst, Operands::None),
        veval("x", 0),
        Instruction::new(Opcode::FunctionConst, Operands::Child).with_child(child),
        int(7),
        i(Opcode::Call, Operands::U32(1)),
        return_value(),
    ]);
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(12));

    // Rest arguments: child returns first + rest.length. With one argument rest is empty.
    let rest_child = FrameDef {
        has_debug: true,
        version: 12,
        source: None,
        has_rest: true,
        params: vec![
            ParamDef { name: "first".into(), index: 1 },
            ParamDef { name: "rest".into(), index: 2 },
        ],
        captured: vec![],
        unknown: 0,
        stack_size: 8,
        local_count: 3,
        static_count: 0,
        instructions: vec![
            veval("first", 1),
            veval("rest", 2),
            i(Opcode::AttributeEval, Operands::SymList(vec!["length".into()])),
            i(Opcode::BinaryOperator, Operands::Symbol("__add__".into())),
            return_value(),
        ],
    };
    for (args, expected) in [
        (vec![], 0),
        (vec![9], 9),
        (vec![2, 3, 4], 4),
    ] {
        let mut vm = Vm::new();
        let mut ins = vec![
            int(0), // default first
            i(Opcode::NilConst, Operands::None), // default rest
            Instruction::new(Opcode::FunctionConst, Operands::Child).with_child(rest_child.clone()),
        ];
        for a in &args {
            ins.push(int(*a));
        }
        ins.push(i(Opcode::Call, Operands::U32(args.len() as u32)));
        ins.push(return_value());
        let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
        assert_eq!(v, Value::Int(expected), "args {:?}", args);
    }
}

#[test]
fn uncaught_error_reports_position_and_state() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::NilConst, Operands::None).with_line(7),
        i(Opcode::AttributeEval, Operands::SymList(vec!["x".into()])).with_line(8),
        return_value(),
    ]);
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
    assert_eq!(err.code(), "EBOOT_ASSERT");
    assert_eq!(err.message(), "HObject");
    match &err {
        gtts_vm::VmError::Runtime(r) => {
            assert_eq!(r.pc, Some(1));
            assert_eq!(r.line, Some(8));
        }
        _ => panic!("expected runtime error"),
    }
    assert_eq!(vm.thread(tid).unwrap().state, ThreadState::Error);
}

#[test]
fn native_error_is_caught_and_out_mutation_is_visible() {
    // Native error caught by TRY_CATCH. Compiler layout: TRY_CATCH target points at
    // the catch-skipper JUMP, the placeholder INT_CONST 0 follows, and the caught
    // exception lands at target+2 on the restored operand stack.
    let mut vm = Vm::new();
    let mut host = common::TestHost::with_native("error", 3);
    let root = frame(vec![
        i(Opcode::TryCatch, Operands::U32(3)), // 0: try
        veval_chain(&["error"], 0),            // 1
        i(Opcode::Call, Operands::U32(0)),     // 2: raises
        i(Opcode::Jump, Operands::U32(6)),     // 3: catch skipper (normal path target)
        int(0),                                // 4: placeholder (empty catch pops at target+2=5)
        return_value(),                        // 5: catch body (exception on stack)
        return_value(),                        // 6: normal continuation
    ]);
    let v = run_root(&mut vm, root, &mut host).unwrap();
    match v {
        Value::Exception(msg) => assert!(msg.contains("native failure"), "{}", msg),
        other => panic!("expected exception, got {:?}", other),
    }
    assert_eq!(host.calls.len(), 1);

    // Native mutates an argument object in place; VM sees mutation.
    let mut vm = Vm::new();
    let mut host = common::TestHost::with_native("mutateArg", 4);
    let arr = array_in_store(&mut vm, Vec::new());
    vm.define_global("arr", arr).unwrap();
    let root = frame(vec![
        veval_chain(&["mutateArg"], 0),
        veval_chain(&["arr"], 0),
        i(Opcode::Call, Operands::U32(1)),
        i(Opcode::Pop, Operands::None),
        veval_chain(&["arr"], 0),
        int(0),
        i(Opcode::ElementEval, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut host).unwrap();
    assert_eq!(v, Value::Int(99));
    assert_eq!(host.calls.len(), 1);
    assert_eq!(host.calls[0].2.len(), 1);
}

#[test]
fn threads_yield_resume_and_frame_boundaries() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(7),
        i(Opcode::SetState, Operands::Byte(2)),
        int(1),
        return_value(),
    ]);
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let state = vm.step_thread(tid, 100, &mut common::TestHost::default()).unwrap();
    assert_eq!(state, ThreadState::Yielded);
    assert_eq!(vm.thread_result(tid).unwrap(), Value::Int(7));
    vm.resume_thread(tid).unwrap();
    let v = vm.run_thread(tid, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(1));
    assert_eq!(vm.thread_state(tid).unwrap(), ThreadState::Returned);

    // Frame boundary: child function call returns and caller continues with the result.
    let child = FrameDef::new(8, 1, 0, vec![int(5), return_value()]);
    let root = frame(vec![
        Instruction::new(Opcode::FunctionConst, Operands::Child).with_child(child),
        i(Opcode::Call, Operands::U32(0)),
        int(1),
        i(Opcode::BinaryOperator, Operands::Symbol("__add__".into())),
        return_value(),
    ]);
    let mut vm = Vm::new();
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(6));
}

#[test]
fn deterministic_scheduler_group_order_and_trace_hashes() {
    let build_a = || {
        frame(vec![
            int(1),
            i(Opcode::SetState, Operands::Byte(2)),
            int(10),
            return_value(),
        ])
    };
    let build_b = || frame(vec![int(20), return_value()]);

    let mut outcome_log = Vec::new();
    for _ in 0..2 {
        let mut vm = Vm::with_config(VmConfig { trace: true, trace_objects: true });
        let ma = vm.load_module(gtts_vm::Module::new(build_a()));
        let mb = vm.load_module(gtts_vm::Module::new(build_b()));
        let ta = vm.create_root_thread(ma).unwrap();
        let tb = vm.create_root_thread(mb).unwrap();
        let mut host = common::TestHost::default();
        let outcome = vm.run_group(&[ta, tb], 2, 10, &mut host).unwrap();
        let results: Vec<(usize, Value)> = outcome.results.clone();
        assert_eq!(results.len(), 2);
        assert_eq!(results[0].0, tb);
        assert_eq!(results[0].1, Value::Int(20));
        assert_eq!(results[1].0, ta);
        assert_eq!(results[1].1, Value::Int(10));
        assert!(outcome.pending.is_empty());
        assert_eq!(outcome.slices_used, 3);
        let hash = vm.trace.hash(&vm.store);
        let text = vm.trace.canonical_text(&vm.store);
        assert!(!text.is_empty());
        outcome_log.push((outcome.slices_used, results, hash));
        // Trace values are canonical (no host addresses).
        let _ = canonical_value(&Value::Int(1), &vm.store);
    }
    assert_eq!(outcome_log[0], outcome_log[1]);
    assert_eq!(outcome_log[0].2, outcome_log[1].2);
}

fn sum_program() -> FrameDef {
    // locals: i=0 (slot0), total=1 (slot1)
    let mut ins = Vec::new();
    for (name, idx) in [("i", 0u32), ("total", 1u32)] {
        ins.push(int(0));
        ins.push(vpush(name, idx));
        ins.push(assign_pop());
    }
    let loop_start = ins.len();
    // total = total + i
    ins.push(veval("total", 1));
    ins.push(veval("i", 0));
    ins.push(i(Opcode::BinaryOperator, Operands::Symbol("__add__".into())));
    ins.push(vpush("total", 1));
    ins.push(assign_pop());
    // i = i + 1
    ins.push(veval("i", 0));
    ins.push(int(1));
    ins.push(i(Opcode::BinaryOperator, Operands::Symbol("__add__".into())));
    ins.push(vpush("i", 0));
    ins.push(assign_pop());
    // if i < 5 loop
    ins.push(veval("i", 0));
    ins.push(int(5));
    ins.push(i(Opcode::BinaryOperator, Operands::Symbol("__lt__".into())));
    ins.push(i(Opcode::JumpIfTrue, Operands::U32(loop_start as u32)));
    ins.push(veval("total", 1));
    ins.push(return_value());
    frame(ins)
}

#[test]
fn trace_hash_identical_on_two_runs() {
    let mut runs = Vec::new();
    for _ in 0..2 {
        let mut vm = Vm::with_config(VmConfig { trace: true, trace_objects: true });
        let mut host = common::TestHost::default();
        let v = run_root(&mut vm, sum_program(), &mut host).unwrap();
        assert_eq!(v, Value::Int(10));
        let hash = vm.trace.hash(&vm.store);
        let text = vm.trace.canonical_text(&vm.store);
        assert!(vm.trace.event_count() > 10);
        assert!(text.contains("instr"));
        runs.push((hash, text, vm.instructions_executed));
    }
    assert_eq!(runs[0].0, runs[1].0, "deterministic trace hash");
    assert_eq!(runs[0].1, runs[1].1, "deterministic trace text");
    assert_eq!(runs[0].2, runs[1].2, "deterministic instruction count");
    assert!(runs[0].2 > 0);
}

#[test]
fn opcode_table_is_complete_67() {
    assert_eq!(gtts_vm::ALL_OPCODES.len(), 67);
    for (idx, op) in gtts_vm::ALL_OPCODES.iter().enumerate() {
        assert_eq!(*op as u8, idx as u8);
        assert_eq!(gtts_vm::Opcode::from_u8(idx as u8), Some(*op));
        assert_eq!(gtts_vm::Opcode::from_name(op.name()), Some(*op));
        assert_ne!(op.name(), "");
    }
    assert_eq!(gtts_vm::Opcode::from_u8(67), None);
}

#[test]
fn map_attribute_fields_read_and_write() {
    // Object literals compile to MAP_CONST and fields are read with ATTRIBUTE_EVAL
    // and written with ATTRIBUTE_PUSH/ATTRIBUTE_EVAL assignment.
    let mut vm = Vm::new();
    let map = vm.store.new_map().unwrap();
    vm.store
        .map_insert(map, Value::String("kind".into()), Value::String("payload".into()))
        .unwrap();
    vm.define_global("m", Value::Object(map)).unwrap();
    let read_root = frame(vec![
        veval_chain(&["m"], 0),
        i(Opcode::AttributeEval, Operands::SymList(vec!["kind".into()])),
        return_value(),
    ]);
    let read = run_root(&mut vm, read_root, &mut common::TestHost::default()).unwrap();
    assert_eq!(read, Value::String("payload".into()));

    let write_root = frame(vec![
        int(4),
        veval_chain(&["m"], 0),
        i(Opcode::AttributePush, Operands::SymList(vec!["count".into()])),
        i(Opcode::AssignPop, Operands::None),
        veval_chain(&["m"], 0),
        i(Opcode::AttributeEval, Operands::SymList(vec!["count".into()])),
        return_value(),
    ]);
    let written = run_root(&mut vm, write_root, &mut common::TestHost::default()).unwrap();
    assert_eq!(written, Value::Int(4));
    assert_eq!(vm.store.map_get(map, &Value::String("count".into())).unwrap(), Some(Value::Int(4)));
}
#[test]
fn entry_function_uses_definition_module_scope() {
    use gtts_vm::Module;
    let mut vm = Vm::new();
    let mut host = common::TestHost::default();
    let helper = FrameDef::new(8, 1, 0, vec![int(41), return_value()]);
    let entry = FrameDef::new(
        8,
        1,
        0,
        vec![
            veval_chain(&["helper"], 0),
            i(Opcode::Call, Operands::U32(0)),
            return_value(),
        ],
    );
    let root = frame(vec![
        i(Opcode::ModuleDefine, Operands::SymList(vec!["Mod".to_string()])),
        Instruction::new(Opcode::FunctionDefine, Operands::Named("helper".into())).with_child(helper),
        Instruction::new(Opcode::FunctionDefine, Operands::Named("entry".into())).with_child(entry),
        i(Opcode::SetState, Operands::Byte(0)),
        i(Opcode::SetState, Operands::Byte(0)),
    ]);
    let mid = vm.load_module(Module::new(root));
    let root_thread = vm.create_root_thread(mid).unwrap();
    vm.run_thread(root_thread, &mut host).unwrap();

    let tid = vm.create_function_thread(mid, "entry", &[]).unwrap();
    let value = vm.run_thread(tid, &mut host).unwrap();
    assert_eq!(value, Value::Int(41));

    let direct = vm.call_function_sync(&mut host, mid, "entry", None, &[]).unwrap();
    assert_eq!(direct, Value::Int(41));
}


#[test]
fn module_load_builtin_runs_loaded_script_into_receiver_scope() {
    let mut vm = Vm::new();
    let mut host = common::TestHost::default();
    host.modules.push((
        "scripts/test/loaded.adc".to_string(),
        common::module_with_int_function_bytes("helper", 42),
    ));
    let mut root = frame(vec![
        i(Opcode::ModuleDefine, Operands::SymList(vec!["bootstrap_module".to_string()])),
        i(Opcode::SetState, Operands::Byte(0)),
        veval_chain(&["bootstrap_module"], 1),
        i(Opcode::AttributeEval, Operands::SymList(vec!["load".to_string()])),
        i(Opcode::StringConst, Operands::Symbol("loaded".to_string())),
        i(Opcode::Call, Operands::U32(1)),
        i(Opcode::Pop, Operands::None),
        veval_chain(&["bootstrap_module", "helper"], 2),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ]);
    root.source = Some("scripts/test/A.ad".to_string());
    let v = run_root(&mut vm, root, &mut host).unwrap();
    assert_eq!(v, Value::Int(42));
}

#[test]
fn stub_line_setter_opcodes_preserve_previous_line() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::IntConst, Operands::U32(7)).with_line(10),
        i(Opcode::Nop, Operands::None).with_line(99),      // empty +8 line setter stub
        i(Opcode::NilConst, Operands::None).with_line(0),
        i(Opcode::Call, Operands::U32(0)).with_line(0),    // call on nil -> EBOOT_ASSERT HObject
    ]);
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
    assert_eq!(err.code(), "EBOOT_ASSERT");
    assert_eq!(err.message(), "HObject");
    match err {
        gtts_vm::VmError::Runtime(r) => {
            assert_eq!(r.pc, Some(3));
            assert_eq!(r.line, Some(10), "NOP stub must not update the thread line");
        }
        other => panic!("expected runtime error, got {:?}", other),
    }

    // A setter-bearing opcode still updates the line.
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::NilConst, Operands::None).with_line(0),
        i(Opcode::Call, Operands::U32(0)).with_line(25),
    ]);
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
    match err {
        gtts_vm::VmError::Runtime(r) => assert_eq!(r.line, Some(25)),
        other => panic!("expected runtime error, got {:?}", other),
    }
}

#[test]
fn class_constructor_runs_init_with_self_and_returns_instance() {
    let inits = [
        // VEval a; VEval self; AttributePush x; AssignPop; VoidConst; Return
        vec![
            veval("a", 1),
            veval("self", 0),
            i(Opcode::AttributePush, Operands::SymList(vec!["x".to_string()])),
            assign_pop(),
            i(Opcode::VoidConst, Operands::None),
            return_value(),
        ],
    ];
    let mut init_frame = FrameDef::new(8, 2, 0, inits[0].clone());
    init_frame.params = vec![gtts_vm::ParamDef { name: "a".to_string(), index: 1 }];

    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::ClassDefine, Operands::NameBases { name: "Foo".to_string(), bases: vec![] }),
        i(Opcode::NilConst, Operands::None),
        i(Opcode::AttributeDefine, Operands::Symbol("x".to_string())),
        i(Opcode::NilConst, Operands::None), // default value operand for __init__'s one param
        i(Opcode::MethodDefine, Operands::Named("__init__".to_string())).with_child(init_frame),
        i(Opcode::Leave, Operands::Pair(1, 1)),
        i(Opcode::SetState, Operands::Byte(0)),
        veval_chain(&["Foo"], 0),
        int(5),
        i(Opcode::Call, Operands::U32(1)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    let Value::Object(inst) = v else { panic!("expected instance, got {:?}", v) };
    match vm.store.get(inst).unwrap() {
        Object::Instance(i) => {
            assert_eq!(i.fields.iter().find(|(k, _)| k == "x").map(|(_, v)| v.clone()), Some(Value::Int(5)));
        }
        other => panic!("not instance: {:?}", other),
    }
}

#[test]
fn class_super_init_and_unqualified_self_method_binding() {
    // Base.__init__(a) sets self.x = a.
    let mut base_init = FrameDef::new(8, 2, 0, vec![
        veval("a", 1),
        veval("self", 0),
        i(Opcode::AttributePush, Operands::SymList(vec!["x".to_string()])),
        assign_pop(),
        i(Opcode::VoidConst, Operands::None),
        return_value(),
    ]);
    base_init.params = vec![gtts_vm::ParamDef { name: "a".to_string(), index: 1 }];

    // Derived.__init__(a) calls __super__::__init__(a).
    let mut derived_init = FrameDef::new(8, 2, 0, vec![
        veval_chain(&["__super__", "__init__"], 0),
        veval("a", 1),
        i(Opcode::Call, Operands::U32(1)),
        i(Opcode::Pop, Operands::None),
        i(Opcode::VoidConst, Operands::None),
        return_value(),
    ]);
    derived_init.params = vec![gtts_vm::ParamDef { name: "a".to_string(), index: 1 }];

    // helper() returns self.x; main() calls helper() unqualified.
    let helper = FrameDef::new(8, 1, 0, vec![
        veval("self", 0),
        i(Opcode::AttributeEval, Operands::SymList(vec!["x".to_string()])),
        return_value(),
    ]);
    let main = FrameDef::new(8, 1, 0, vec![
        veval_chain(&["helper"], 0),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ]);

    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::ClassDefine, Operands::NameBases { name: "Base".to_string(), bases: vec![] }),
        i(Opcode::NilConst, Operands::None),
        i(Opcode::AttributeDefine, Operands::Symbol("x".to_string())),
        i(Opcode::NilConst, Operands::None),
        i(Opcode::MethodDefine, Operands::Named("__init__".to_string())).with_child(base_init),
        i(Opcode::Leave, Operands::Pair(1, 1)),
        i(Opcode::SetState, Operands::Byte(0)),
        i(Opcode::ClassDefine, Operands::NameBases { name: "Derived".to_string(), bases: vec!["Base".to_string()] }),
        i(Opcode::NilConst, Operands::None),
        i(Opcode::MethodDefine, Operands::Named("__init__".to_string())).with_child(derived_init),
        i(Opcode::MethodDefine, Operands::Named("helper".to_string())).with_child(helper),
        i(Opcode::MethodDefine, Operands::Named("main".to_string())).with_child(main),
        i(Opcode::Leave, Operands::Pair(1, 1)),
        i(Opcode::SetState, Operands::Byte(0)),
        veval_chain(&["Derived"], 0),
        int(9),
        i(Opcode::Call, Operands::U32(1)), // Derived(9) -> Base.__init__ sets x=9
        i(Opcode::AttributeEval, Operands::SymList(vec!["main".to_string()])),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(9));
}


#[test]
fn try_catch_normal_exit_unwinds_to_skipper_jump() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::TryCatch, Operands::U32(2)), // target = catch-skipper JUMP
        i(Opcode::SetState, Operands::Byte(0)), // normal block exit unwinds try -> pc=2
        i(Opcode::Jump, Operands::U32(6)),
        int(0),          // placeholder INT_CONST 0
        int(99),         // catch body (exception entry target+2=4)
        return_value(),
        int(7),          // normal continuation
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(7));
}

#[test]
fn unsupported_operators_yield_nil_and_continue_to_assert() {
    assert_eq!(binary_operator("__mul__", &Value::Nil, &Value::Nil).unwrap(), Value::Nil);
    assert_eq!(binary_operator("__sub__", &Value::Nil, &Value::Int(3)).unwrap(), Value::Nil);
    assert_eq!(binary_operator("__mul__", &Value::String("a".into()), &Value::String("b".into())).unwrap(), Value::Nil);
    assert_eq!(unary_operator("__uminus__", &Value::Nil).unwrap(), Value::Nil);
    assert_eq!(unary_operator("__not__", &Value::Nil).unwrap(), Value::Nil);
    assert_eq!(unary_operator("__unknown__", &Value::Int(1)).unwrap(), Value::Nil);

    // EBOOT: nil * nil yields the empty holder; execution continues to the next
    // ATTRIBUTE_EVAL which asserts HObject.
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::NilConst, Operands::None).with_line(397),
        i(Opcode::NilConst, Operands::None).with_line(397),
        i(Opcode::BinaryOperator, Operands::Symbol("__mul__".into())).with_line(398),
        i(Opcode::AttributeEval, Operands::SymList(vec!["x".into()])).with_line(401),
        return_value(),
    ]);
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
    assert_eq!(err.code(), "EBOOT_ASSERT");
    assert_eq!(err.message(), "HObject");
    match err {
        gtts_vm::VmError::Runtime(r) => {
            assert_eq!(r.pc, Some(3));
            assert_eq!(r.line, Some(401));
        }
        other => panic!("expected runtime error, got {:?}", other),
    }
}

#[test]
fn unresolved_variable_eval_asserts_hvalue_without_creating_slot() {
    let mut vm = Vm::new();
    let root = frame(vec![
        veval_chain(&["gGameStatus"], 0).with_line(425),
        return_value(),
    ]);
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
    assert_eq!(err.code(), "EBOOT_ASSERT");
    assert_eq!(err.message(), "HValue");
    match err {
        gtts_vm::VmError::Runtime(r) => {
            assert_eq!(r.pc, Some(0));
            assert_eq!(r.line, Some(425));
        }
        other => panic!("expected runtime error, got {:?}", other),
    }
    assert_eq!(vm.store.scope_member(vm.root_scope, "gGameStatus"), None);

    let mut vm = Vm::new();
    let root = frame(vec![
        veval_chain(&["main", "pdiext", "MSystemPatch", "begin"], 0).with_line(17),
        return_value(),
    ]);
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
    assert_eq!(err.code(), "EBOOT_ASSERT");
    assert_eq!(err.message(), "HValue");
    match err {
        gtts_vm::VmError::Runtime(r) => {
            assert_eq!(r.pc, Some(0));
            assert_eq!(r.line, Some(17));
        }
        other => panic!("expected runtime error, got {:?}", other),
    }
}

#[test]
fn nil_call_asserts_hobject() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::NilConst, Operands::None).with_line(12),
        i(Opcode::Call, Operands::U32(0)).with_line(13),
    ]);
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
    assert_eq!(err.code(), "EBOOT_ASSERT");
    assert_eq!(err.message(), "HObject");
    match err {
        gtts_vm::VmError::Runtime(r) => {
            assert_eq!(r.pc, Some(1));
            assert_eq!(r.line, Some(13));
        }
        other => panic!("expected runtime error, got {:?}", other),
    }
}

#[test]
fn nil_not_yields_nil_then_logical_and_asserts_at_stub_line() {
    // Mirrors ModuleLicense::onComplete/onDisqualify: `is_forced` nil -> __not__
    // yields empty holder -> LOGICAL_AND asserts HObject at pc2/line169 (or 185),
    // with the LOGICAL_AND stub line setter retaining the previous line.
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::NilConst, Operands::None).with_line(169),
        i(Opcode::UnaryOperator, Operands::Symbol("__not__".into())).with_line(169),
        i(Opcode::LogicalAnd, Operands::U32(4)).with_line(0),
        i(Opcode::NilConst, Operands::None).with_line(170),
        return_value(),
    ]);
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
    assert_eq!(err.code(), "EBOOT_ASSERT");
    assert_eq!(err.message(), "HObject");
    match err {
        gtts_vm::VmError::Runtime(r) => {
            assert_eq!(r.pc, Some(2));
            assert_eq!(r.line, Some(169));
        }
        other => panic!("expected runtime error, got {:?}", other),
    }
}

#[test]
fn nil_condition_ops_assert_hobject_at_instruction_line() {
    for op in [
        Opcode::JumpIfTrue,
        Opcode::JumpIfFalse,
        Opcode::LogicalAnd,
        Opcode::LogicalOr,
        Opcode::LogicalAndOld,
        Opcode::LogicalOrOld,
    ] {
        let mut vm = Vm::new();
        let operands = match op {
            Opcode::JumpIfTrue | Opcode::JumpIfFalse => Operands::U32(0),
            Opcode::LogicalAnd | Opcode::LogicalOr => Operands::U32(0),
            _ => Operands::U32(0),
        };
        let root = frame(vec![
            i(Opcode::IntConst, Operands::U32(1)).with_line(169),
            i(Opcode::NilConst, Operands::None).with_line(0),
            i(op, operands).with_line(0),
            return_value(),
        ]);
        let mid = vm.load_module(gtts_vm::Module::new(root));
        let tid = vm.create_root_thread(mid).unwrap();
        let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
        assert_eq!(err.code(), "EBOOT_ASSERT", "op {:?}", op);
        assert_eq!(err.message(), "HObject", "op {:?}", op);
        match err {
            gtts_vm::VmError::Runtime(r) => {
                assert_eq!(r.pc, Some(2), "op {:?}", op);
                assert_eq!(r.line, Some(169), "op {:?}", op);
            }
            other => panic!("expected runtime error for {:?}, got {:?}", op, other),
        }
    }
}

#[test]
fn list_assign_nil_source_asserts_hobject() {
    for old in [false, true] {
        let mut vm = Vm::new();
        // New LIST_ASSIGN: source pushed first, targets on top. Old LIST_ASSIGN_OLD:
        // targets first, source is the top slot.
        let ins = if old {
            vec![
                vpush("x", 0),
                i(Opcode::NilConst, Operands::None),
                i(Opcode::ListAssignOld, Operands::U32(1)).with_line(421),
                return_value(),
            ]
        } else {
            vec![
                i(Opcode::NilConst, Operands::None),
                vpush("x", 0),
                i(Opcode::ListAssign, Operands::ListAssign { count: 1, rest: 0 }).with_line(421),
                return_value(),
            ]
        };
        let root = frame(ins);
        let mid = vm.load_module(gtts_vm::Module::new(root));
        let tid = vm.create_root_thread(mid).unwrap();
        let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
        assert_eq!(err.code(), "EBOOT_ASSERT", "old={old}");
        assert_eq!(err.message(), "HObject", "old={old}");
        match err {
            gtts_vm::VmError::Runtime(r) => {
                assert_eq!(r.pc, Some(2), "old={old}");
                assert_eq!(r.line, Some(421), "old={old}");
            }
            other => panic!("expected runtime error old={old}, got {:?}", other),
        }
    }
}

#[test]
fn element_eval_nil_index_asserts_hobject() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::ArrayConst, Operands::U32(0)).with_line(52),
        i(Opcode::NilConst, Operands::None).with_line(0),
        i(Opcode::ElementEval, Operands::None).with_line(0),
        return_value(),
    ]);
    let mid = vm.load_module(gtts_vm::Module::new(root));
    let tid = vm.create_root_thread(mid).unwrap();
    let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
    assert_eq!(err.code(), "EBOOT_ASSERT");
    assert_eq!(err.message(), "HObject");
    match err {
        gtts_vm::VmError::Runtime(r) => {
            assert_eq!(r.pc, Some(2));
            assert_eq!(r.line, Some(52));
        }
        other => panic!("expected runtime error, got {:?}", other),
    }
}

#[test]
fn unresolved_variable_push_defers_hvalue_assert_to_assign_pop() {
    for (path, line) in [(vec!["missing"], 35), (vec!["main", "pdiext", "MSystemPatch", "begin"], 598)] {
        let mut vm = Vm::new();
        let root = frame(vec![
            int(7).with_line(line),
            vpush_chain(&path, 0).with_line(line),
            i(Opcode::AssignPop, Operands::None).with_line(999),
            return_value(),
        ]);
        let mid = vm.load_module(gtts_vm::Module::new(root));
        let tid = vm.create_root_thread(mid).unwrap();
        let err = vm.run_thread(tid, &mut common::TestHost::default()).unwrap_err();
        assert_eq!(err.code(), "EBOOT_ASSERT", "path {:?}", path);
        assert_eq!(err.message(), "HValue", "path {:?}", path);
        match err {
            gtts_vm::VmError::Runtime(r) => {
                assert_eq!(r.pc, Some(2), "path {:?}", path);
                assert_eq!(r.line, Some(line), "path {:?}", path);
            }
            other => panic!("expected runtime error path {:?}, got {:?}", path, other),
        }
        assert_eq!(vm.store.scope_member(vm.root_scope, "missing"), None);
        assert_eq!(vm.store.scope_member(vm.root_scope, "main"), None);
    }
}

#[test]
fn scalar_primitive_methods_match_object_interface() {
    // toFloat on an Int -> Float bit pattern; toInt truncates Float toward zero.
    let mut ins = vec![
        int(25),
        i(Opcode::AttributeEval, Operands::SymList(vec!["toFloat".into()])),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ];
    let mut vm = Vm::new();
    assert_eq!(run_root(&mut vm, frame(ins.drain(..).collect()), &mut common::TestHost::default()).unwrap(), Value::Float(25.0));

    let ins = vec![
        i(Opcode::FloatConst, Operands::U32((-2.9f32).to_bits())),
        i(Opcode::AttributeEval, Operands::SymList(vec!["toInt".into()])),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ];
    let mut vm = Vm::new();
    assert_eq!(run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap(), Value::Int(-2));

    // getObjectAttribute on a scalar is the base HValue no-op and yields nil.
    let ins = vec![
        int(7),
        i(Opcode::AttributeEval, Operands::SymList(vec!["getObjectAttribute".into()])),
        i(Opcode::StringConst, Operands::Symbol("value".into())),
        i(Opcode::Call, Operands::U32(1)),
        return_value(),
    ];
    let mut vm = Vm::new();
    assert_eq!(run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap(), Value::Nil);
}

#[test]
fn scalar_and_non_container_element_eval_yield_nil() {
    // EBOOT HValue::element_get / element_set default writes an empty holder;
    // evaluating `123[3]` must not raise TYPE_ERROR.
    let ins = vec![
        int(123),
        int(3),
        i(Opcode::ElementEval, Operands::None),
        return_value(),
    ];
    let mut vm = Vm::new();
    assert_eq!(run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap(), Value::Nil);

    let ins = vec![
        bool_const(true),
        i(Opcode::StringConst, Operands::Symbol("attr".into())),
        i(Opcode::ElementEval, Operands::None),
        return_value(),
    ];
    let mut vm = Vm::new();
    assert_eq!(run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap(), Value::Nil);
}

#[test]
fn root_array_builtin_constructs_empty_array() {
    let ins = vec![
        veval_chain(&["Array"], 0),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ];
    let mut vm = Vm::new();
    let value = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    match value {
        Value::Object(id) => match vm.store.get(id).unwrap() {
            Object::Array(items) => assert!(items.is_empty()),
            other => panic!("expected array, got {:?}", other),
        },
        other => panic!("expected array object, got {:?}", other),
    }
}
