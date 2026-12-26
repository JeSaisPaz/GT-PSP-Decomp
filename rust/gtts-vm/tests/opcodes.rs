mod common;

use common::*;
use gtts_vm::{decode_module, FrameDef, Instruction, Object, Operands, Opcode, ScopeKind, ThreadState, Value, Vm};

fn arr_items(vm: &Vm, v: &Value) -> Vec<Value> {
    match v {
        Value::Object(id) => match vm.store.get(*id).unwrap() {
            Object::Array(items) => items.clone(),
            other => panic!("not array: {:?}", other),
        },
        other => panic!("not object array: {:?}", other),
    }
}

#[test]
fn opcode_00_array_const_old() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(10),
        int(20),
        i(Opcode::ArrayConstOld, Operands::U32(2)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(arr_items(&vm, &v), vec![Value::Int(10), Value::Int(20)]);
}

#[test]
fn opcode_01_assign_old() {
    let mut vm = Vm::new();
    let root = frame(vec![
        vpush("x", 0),
        int(42),
        i(Opcode::AssignOld, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(42));

    // Verify the assignment took effect by reading the local in a second run.
    let mut vm = Vm::new();
    let root = frame(vec![
        vpush("x", 0),
        int(42),
        i(Opcode::AssignOld, Operands::None),
        i(Opcode::Pop, Operands::None),
        veval("x", 0),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(42));
}

#[test]
fn opcode_02_attribute_define() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(7),
        i(Opcode::AttributeDefine, Operands::Symbol("attr".to_string())),
        i(Opcode::NilConst, Operands::None),
        return_value(),
    ]);
    let _ = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(vm.store.scope_member(vm.root_scope, "attr"), Some(Value::Int(7)));
}

#[test]
fn opcode_03_attribute_push() {
    let mut vm = Vm::new();
    let obj = vm.store.new_scope(ScopeKind::Module, "obj", Some(vm.root_scope)).unwrap();
    vm.define_global("obj", Value::Object(obj)).unwrap();
    let root = frame(vec![
        int(9),
        veval_chain(&["obj"], 0),
        i(Opcode::AttributePush, Operands::SymList(vec!["field".to_string()])),
        assign_pop(),
        i(Opcode::SetStateOld, Operands::Byte(0)),
    ]);
    let (_, v) = run_root_with_tid(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(9));
    assert_eq!(vm.store.scope_member(obj, "field"), Some(Value::Int(9)));
}

#[test]
fn opcode_04_binary_assign_operator() {
    let mut vm = Vm::new();
    let mut ins = set_slot("x", 0, int(5));
    ins.extend(vec![
        vpush("x", 0),
        int(3),
        i(Opcode::BinaryAssignOperator, Operands::Symbol("__add__".to_string())),
        return_value(),
    ]);
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(8));
}

#[test]
fn opcode_05_binary_operator() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(6),
        int(7),
        i(Opcode::BinaryOperator, Operands::Symbol("__mul__".to_string())),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(42));
}

#[test]
fn opcode_06_call() {
    let mut vm = Vm::new();
    let mut host = common::TestHost::with_native("sum", 5);
    let root = frame(vec![
        veval_chain(&["sum"], 0),
        int(4),
        int(5),
        i(Opcode::Call, Operands::U32(2)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut host).unwrap();
    assert_eq!(v, Value::Int(9));
    assert_eq!(host.calls.len(), 1);
    assert_eq!(host.calls[0].0, 5);
    assert_eq!(host.calls[0].2, vec![Value::Int(4), Value::Int(5)]);
}

#[test]
fn opcode_07_class_define() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::ClassDefine, Operands::NameBases { name: "Foo".to_string(), bases: vec![] }),
        int(1),
        i(Opcode::AttributeDefine, Operands::Symbol("x".to_string())),
        i(Opcode::Leave, Operands::Pair(0, 0)),
        i(Opcode::NilConst, Operands::None),
        return_value(),
    ]);
    let _ = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    let class = match vm.store.scope_member(vm.root_scope, "Foo") {
        Some(Value::Object(id)) => id,
        other => panic!("missing class: {:?}", other),
    };
    match vm.store.get(class).unwrap() {
        Object::Scope(s) => {
            assert_eq!(s.kind, ScopeKind::Class);
            assert_eq!(s.members.iter().find(|(k, _)| k == "x").map(|(_, v)| v.clone()), Some(Value::Int(1)));
        }
        _ => panic!("not scope"),
    }
}

#[test]
fn opcode_08_eval() {
    let mut vm = Vm::new();
    let mut ins = set_slot("x", 0, int(11));
    ins.extend(vec![vpush("x", 0), i(Opcode::Eval, Operands::None), return_value()]);
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(11));
}

#[test]
fn opcode_09_float_const() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::FloatConst, Operands::U32(1.5f32.to_bits())),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Float(1.5));
}

#[test]
fn opcode_10_function_define() {
    let mut vm = Vm::new();
    let child = FrameDef::new(8, 1, 0, vec![int(77), return_value()]);
    let root = frame(vec![
        Instruction::new(Opcode::FunctionDefine, Operands::Named("foo".to_string())).with_child(child),
        veval_chain(&["foo"], 0),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(77));
}

#[test]
fn opcode_11_import() {
    let mut vm = Vm::new();
    let lib = vm.store.new_scope(ScopeKind::Module, "lib", Some(vm.root_scope)).unwrap();
    vm.store.define_scope_member(lib, "thing", Value::Int(99)).unwrap();
    vm.define_global("lib", Value::Object(lib)).unwrap();
    let root = frame(vec![
        i(
            Opcode::Import,
            Operands::Import {
                mods: vec!["lib".to_string(), "lib".to_string()],
                name: "thing".to_string(),
                extra: "alias".to_string(),
            },
        ),
        veval_chain(&["alias"], 0),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(99));
    assert_eq!(vm.store.scope_member(vm.root_scope, "alias"), Some(Value::Int(99)));
}

#[test]
fn opcode_12_int_const() {
    let mut vm = Vm::new();
    let root = frame(vec![int(-5), return_value()]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(-5));
}

#[test]
fn opcode_13_jump() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(1),
        i(Opcode::Jump, Operands::U32(3)),
        int(2),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(1));
}

#[test]
fn opcode_14_jump_if_true() {
    let mut vm = Vm::new();
    let root = frame(vec![
        bool_const(true),
        i(Opcode::JumpIfTrue, Operands::U32(4)),
        int(2),
        i(Opcode::SetStateOld, Operands::Byte(1)),
        int(9),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(9));
}

#[test]
fn opcode_15_jump_if_false() {
    let mut vm = Vm::new();
    let root = frame(vec![
        bool_const(false),
        i(Opcode::JumpIfFalse, Operands::U32(4)),
        int(2),
        i(Opcode::SetStateOld, Operands::Byte(1)),
        int(9),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(9));
}

fn make_two_item_array() -> Vec<Instruction> {
    vec![
        i(Opcode::ArrayConst, Operands::U32(0)),
        int(3),
        i(Opcode::ArrayPush, Operands::None),
        int(4),
        i(Opcode::ArrayPush, Operands::None),
    ]
}

#[test]
fn opcode_16_list_assign_old() {
    let mut vm = Vm::new();
    let mut ins = vec![vpush("a", 0), vpush("b", 1)];
    ins.extend(make_two_item_array());
    ins.push(i(Opcode::ListAssignOld, Operands::U32(2)));
    ins.push(i(Opcode::Pop, Operands::None));
    ins.push(veval("a", 0));
    ins.push(return_value());
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(3));

    let mut vm = Vm::new();
    let mut ins = vec![vpush("a", 0), vpush("b", 1)];
    ins.extend(make_two_item_array());
    ins.push(i(Opcode::ListAssignOld, Operands::U32(2)));
    ins.push(i(Opcode::Pop, Operands::None));
    ins.push(veval("b", 1));
    ins.push(return_value());
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(4));
}

#[test]
fn opcode_17_local_define() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(5),
        i(Opcode::LocalDefine, Operands::Symbol("x".to_string())),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(5));
}

#[test]
fn opcode_18_logical_and_old() {
    let mut vm = Vm::new();
    let root = frame(vec![
        bool_const(false),
        i(Opcode::LogicalAndOld, Operands::U32(4)),
        int(7),
        i(Opcode::Pop, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(0));
}

#[test]
fn opcode_19_logical_or_old() {
    let mut vm = Vm::new();
    let root = frame(vec![
        bool_const(true),
        i(Opcode::LogicalOrOld, Operands::U32(4)),
        int(7),
        i(Opcode::Pop, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(1));
}

#[test]
fn opcode_20_method_define() {
    let mut vm = Vm::new();
    let child = FrameDef::new(8, 1, 0, vec![int(8), return_value()]);
    let root = frame(vec![
        Instruction::new(Opcode::MethodDefine, Operands::Named("m".to_string())).with_child(child),
        veval_chain(&["m"], 0),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(8));
    let fid = match vm.store.scope_member(vm.root_scope, "m") {
        Some(Value::Object(id)) => id,
        other => panic!("missing method: {:?}", other),
    };
    match vm.store.get(fid).unwrap() {
        Object::Function(f) => assert!(f.is_method),
        _ => panic!("not function"),
    }
}

#[test]
fn opcode_21_module_define() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::ModuleDefine, Operands::SymList(vec!["Mod".to_string()])),
        i(Opcode::StaticDefine, Operands::Symbol("v".to_string())),
        int(4),
        vpush_chain(&["v"], 0),
        assign_pop(),
        i(Opcode::Leave, Operands::Pair(0, 0)),
        i(Opcode::NilConst, Operands::None),
        return_value(),
    ]);
    let _ = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    let mod_id = match vm.store.scope_member(vm.root_scope, "Mod") {
        Some(Value::Object(id)) => id,
        other => panic!("missing module: {:?}", other),
    };
    assert_eq!(vm.store.scope_member(mod_id, "v"), Some(Value::Int(4)));
}

#[test]
fn opcode_22_nil_const() {
    let mut vm = Vm::new();
    let root = frame(vec![i(Opcode::NilConst, Operands::None), return_value()]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Nil);
}

#[test]
fn opcode_23_nop() {
    let mut vm = Vm::new();
    let root = frame(vec![int(3), i(Opcode::Nop, Operands::None), return_value()]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(3));
}

#[test]
fn opcode_24_pop_old() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(7),
        i(Opcode::PopOld, Operands::None),
        i(Opcode::SetStateOld, Operands::Byte(0)),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(7));
}

#[test]
fn opcode_25_print() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(1),
        int(2),
        int(3),
        i(Opcode::Print, Operands::U32(2)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(2));
}

#[test]
fn opcode_26_require() {
    let mut vm = Vm::new();
    let mut host = common::TestHost::default();
    host.modules.push(("/foo/bar".to_string(), minimal_module_bytes()));
    let root = frame(vec![
        i(Opcode::StringConst, Operands::Symbol("/foo\\bar".to_string())),
        i(Opcode::Require, Operands::None),
        i(Opcode::NilConst, Operands::None),
        return_value(),
    ]);
    let _ = run_root(&mut vm, root, &mut host).unwrap();
    assert_eq!(vm.modules.len(), 2);
    assert_eq!(decode_module(&minimal_module_bytes()).unwrap().version, 12);
}

#[test]
fn opcode_27_set_state_old() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(5),
        i(Opcode::PopOld, Operands::None),
        i(Opcode::SetStateOld, Operands::Byte(0)),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(5));
}

#[test]
fn opcode_28_static_define() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::StaticDefine, Operands::Symbol("s".to_string())),
        veval_chain(&["s"], 0),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Nil);
    assert_eq!(vm.store.scope_member(vm.root_scope, "s"), Some(Value::Nil));
}

#[test]
fn opcode_29_string_const() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::StringConst, Operands::Symbol("hello".to_string())),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::String("hello".to_string()));
}

#[test]
fn opcode_30_string_push() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::StringConst, Operands::Symbol("a".to_string())),
        i(Opcode::StringConst, Operands::Symbol("b".to_string())),
        i(Opcode::StringConst, Operands::Symbol("c".to_string())),
        i(Opcode::StringPush, Operands::U32(3)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::String("abc".to_string()));
}

#[test]
fn opcode_31_throw() {
    let mut vm = Vm::new();
    let root = frame(vec![int(5), i(Opcode::Throw, Operands::None), return_value()]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    // EBOOT handler 0x41b808 is an empty stub (note 16).
    assert_eq!(v, Value::Int(5));
}

#[test]
fn opcode_32_try_catch() {
    let mut vm = Vm::new();
    // Compiler-style catch layout: target=3 points at the skipper JUMP, index 4 is
    // the placeholder INT_CONST 0, and exception entry is target+2 = 5. The catch
    // prelude binds `e` (local 1) and `catch#0` (local 2) from the caught stack value.
    let root = frame(vec![
        i(Opcode::TryCatch, Operands::U32(3)), // 0
        i(Opcode::NilConst, Operands::None),    // 1
        i(Opcode::Call, Operands::U32(0)),      // 2: call nil -> NULL_CALLEE
        i(Opcode::Jump, Operands::U32(11)),     // 3: catch skipper
        int(0),                                 // 4: placeholder (skipped by exception path)
        vpush("e", 1),                          // 5: target+2: catch prelude
        i(Opcode::Assign, Operands::None),      // 6: e = exception (source stays on stack)
        vpush("catch#0", 2),                    // 7
        i(Opcode::AssignPop, Operands::None),   // 8: catch#0 = exception, result = exception
        veval("e", 1),                          // 9: verify e bound
        return_value(),                         // 10
        return_value(),                         // 11: normal continuation
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert!(matches!(v, Value::Exception(_)), "expected caught exception value, got {:?}", v);
}

#[test]
fn opcode_33_unary_assign_operator() {
    let mut vm = Vm::new();
    let mut ins = set_slot("x", 0, int(5));
    ins.extend(vec![
        vpush("x", 0),
        i(Opcode::UnaryAssignOperator, Operands::Symbol("__post_incr__".to_string())),
        return_value(),
    ]);
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(5)); // post-increment returns the old value
}

#[test]
fn opcode_34_unary_operator() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(4),
        i(Opcode::UnaryOperator, Operands::Symbol("__uminus__".to_string())),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(-4));
}

#[test]
fn opcode_35_undef() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::StaticDefine, Operands::Symbol("x".to_string())),
        i(Opcode::Undef, Operands::SymList(vec!["x".to_string()])),
        i(Opcode::NilConst, Operands::None),
        return_value(),
    ]);
    let _ = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(vm.store.scope_member(vm.root_scope, "x"), None);
}

#[test]
fn opcode_36_variable_push() {
    let mut vm = Vm::new();
    let root = frame(vec![
        int(42),
        vpush("v", 1),
        assign_pop(),
        done(),
    ]);
    let (tid, v) = run_root_with_tid(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(42));
    assert_eq!(vm.thread(tid).unwrap().state, ThreadState::Done);
}

#[test]
fn opcode_37_attribute_eval() {
    let mut vm = Vm::new();
    let obj = vm.store.new_scope(ScopeKind::Module, "obj", Some(vm.root_scope)).unwrap();
    vm.store.define_scope_member(obj, "val", Value::Int(12)).unwrap();
    vm.define_global("obj", Value::Object(obj)).unwrap();
    let root = frame(vec![
        veval_chain(&["obj"], 0),
        i(Opcode::AttributeEval, Operands::SymList(vec!["val".to_string()])),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(12));
}

#[test]
fn opcode_38_variable_eval() {
    let mut vm = Vm::new();
    let mut ins = set_slot("x", 0, int(3));
    ins.extend(vec![veval("x", 0), return_value()]);
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(3));
}

#[test]
fn opcode_39_source_file() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::SourceFile, Operands::Symbol("file.ad".to_string())),
        i(Opcode::VoidConst, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    match v {
        Value::Void { source, line } => {
            assert_eq!(source, "file.ad");
            assert_eq!(line, 0);
        }
        other => panic!("not void: {:?}", other),
    }
}

#[test]
fn opcode_40_function_const() {
    let mut vm = Vm::new();
    let child = FrameDef::new(8, 1, 0, vec![int(42), return_value()]);
    let root = frame(vec![
        Instruction::new(Opcode::FunctionConst, Operands::Child).with_child(child),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(42));
}

#[test]
fn opcode_41_method_const() {
    let mut vm = Vm::new();
    let child = FrameDef::new(8, 1, 0, vec![int(7), return_value()]);
    let root = frame(vec![
        Instruction::new(Opcode::MethodConst, Operands::Child).with_child(child),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(7));
}

#[test]
fn opcode_42_map_const_old() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::StringConst, Operands::Symbol("a".to_string())),
        int(5),
        i(Opcode::MapConstOld, Operands::U32(1)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    let Value::Object(id) = v else { panic!("not map") };
    assert_eq!(vm.store.map_get(id, &Value::String("a".to_string())).unwrap(), Some(Value::Int(5)));
}

#[test]
fn opcode_43_long_const() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::LongConst, Operands::U64((-3i64) as u64)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Long(-3));
}

#[test]
fn opcode_44_assign() {
    let mut vm = Vm::new();
    let root = frame(vec![int(8), vpush("x", 0), i(Opcode::Assign, Operands::None), return_value()]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(8));
}

#[test]
fn opcode_45_list_assign() {
    let mut vm = Vm::new();
    let mut ins = vec![
        i(Opcode::ArrayConst, Operands::U32(0)),
        int(1),
        i(Opcode::ArrayPush, Operands::None),
        int(2),
        i(Opcode::ArrayPush, Operands::None),
        vpush("a", 0),
        vpush("b", 1),
        i(Opcode::ListAssign, Operands::ListAssign { count: 2, rest: 0 }),
        i(Opcode::Pop, Operands::None),
        veval("b", 1),
        return_value(),
    ];
    let v = run_root(&mut vm, frame(ins.clone()), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(2));
    // Check first target too.
    ins.truncate(ins.len() - 2);
    ins.push(veval("a", 0));
    ins.push(return_value());
    let mut vm2 = Vm::new();
    let v2 = run_root(&mut vm2, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v2, Value::Int(1));
}

#[test]
fn opcode_46_call_old() {
    let mut vm = Vm::new();
    let mut host = common::TestHost::with_native("sum", 9);
    let root = frame(vec![
        int(2),
        int(3),
        veval_chain(&["sum"], 0),
        i(Opcode::CallOld, Operands::U32(2)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut host).unwrap();
    assert_eq!(v, Value::Int(5));
    assert_eq!(host.calls.len(), 1);
}

#[test]
fn opcode_47_object_selector() {
    let mut vm = Vm::new();
    let child = FrameDef::new(8, 1, 0, vec![veval("self", 0), return_value()]);
    let root = frame(vec![
        int(77),
        Instruction::new(Opcode::MethodConst, Operands::Child).with_child(child),
        i(Opcode::ObjectSelector, Operands::None),
        i(Opcode::Call, Operands::U32(0)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(77));
}

#[test]
fn opcode_48_symbol_const() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::SymbolConst, Operands::Symbol("sym".to_string())),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Symbol("sym".to_string()));
}

#[test]
fn opcode_49_leave() {
    let mut vm = Vm::new();
    let mut ins = set_slot("x", 0, int(9));
    ins.extend(vec![
        i(Opcode::ModuleDefine, Operands::SymList(vec!["M".to_string()])),
        i(Opcode::Leave, Operands::Pair(0, 0)),
        i(Opcode::StaticDefine, Operands::Symbol("z".to_string())),
        veval("x", 0),
        return_value(),
    ]);
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Nil);
    assert_eq!(vm.store.scope_member(vm.root_scope, "z"), Some(Value::Nil));
}

#[test]
fn opcode_50_array_const() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::ArrayConst, Operands::U32(1)),
        int(5),
        i(Opcode::ArrayPush, Operands::None),
        int(6),
        i(Opcode::ArrayPush, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(arr_items(&vm, &v), vec![Value::Int(5), Value::Int(6)]);
}

#[test]
fn opcode_51_array_push() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::ArrayConst, Operands::U32(1)),
        int(1),
        i(Opcode::ArrayPush, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(arr_items(&vm, &v), vec![Value::Int(1)]);
}

#[test]
fn opcode_52_map_const() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::MapConst, Operands::None),
        i(Opcode::StringConst, Operands::Symbol("k".to_string())),
        int(9),
        i(Opcode::MapInsert, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    let Value::Object(id) = v else { panic!("not map") };
    assert_eq!(vm.store.map_get(id, &Value::String("k".to_string())).unwrap(), Some(Value::Int(9)));
}

#[test]
fn opcode_53_map_insert() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::MapConst, Operands::None),
        i(Opcode::StringConst, Operands::Symbol("a".to_string())),
        int(1),
        i(Opcode::MapInsert, Operands::None),
        i(Opcode::StringConst, Operands::Symbol("b".to_string())),
        int(2),
        i(Opcode::MapInsert, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    let Value::Object(id) = v else { panic!("not map") };
    assert_eq!(vm.store.map_len(id).unwrap(), 2);
    assert_eq!(vm.store.map_get(id, &Value::String("b".to_string())).unwrap(), Some(Value::Int(2)));
}

#[test]
fn opcode_54_pop() {
    let mut vm = Vm::new();
    let root = frame(vec![int(4), i(Opcode::Pop, Operands::None), done()]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(4));
}

#[test]
fn opcode_55_set_state() {
    let mut vm = Vm::new();
    let root = frame(vec![int(8), return_value()]);
    let (tid, v) = run_root_with_tid(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(8));
    assert_eq!(vm.thread(tid).unwrap().state, ThreadState::Returned);
}

#[test]
fn opcode_56_void_const() {
    let mut vm = Vm::new();
    let root = frame(vec![i(Opcode::VoidConst, Operands::None), return_value()]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    match v {
        Value::Void { source, .. } => assert_eq!(source, "__no_file__"),
        other => panic!("not void: {:?}", other),
    }
}

#[test]
fn opcode_57_assign_pop() {
    let mut vm = Vm::new();
    let mut ins = set_slot("x", 0, int(3));
    ins.push(veval("x", 0));
    ins.push(return_value());
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(3));
}

#[test]
fn opcode_58_uint_const() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::UintConst, Operands::U32(u32::MAX)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::UInt(u32::MAX));
}

#[test]
fn opcode_59_ulong_const() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::UlongConst, Operands::U64(0x1122334455667788)),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::ULong(0x1122334455667788));
}

#[test]
fn opcode_60_double_const() {
    let mut vm = Vm::new();
    let root = frame(vec![
        i(Opcode::DoubleConst, Operands::U64(2.5f64.to_bits())),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Double(2.5));
}

#[test]
fn opcode_61_element_push() {
    let mut vm = Vm::new();
    let mut ins = vec![
        i(Opcode::ArrayConst, Operands::U32(0)),
        vpush("arr", 0),
        assign_pop(),
        int(42),
        veval("arr", 0),
        int(0),
        i(Opcode::ElementPush, Operands::None),
        assign_pop(),
        veval("arr", 0),
        return_value(),
    ];
    let _ = &mut ins;
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(arr_items(&vm, &v), vec![Value::Int(42)]);
}

fn make_array_in_slot(name: &str) -> Vec<Instruction> {
    vec![
        i(Opcode::ArrayConst, Operands::U32(0)),
        int(10),
        i(Opcode::ArrayPush, Operands::None),
        int(20),
        i(Opcode::ArrayPush, Operands::None),
        vpush(name, 0),
        assign_pop(),
    ]
}

#[test]
fn opcode_62_element_eval() {
    let mut vm = Vm::new();
    let mut ins = make_array_in_slot("arr");
    ins.extend(vec![veval("arr", 0), int(1), i(Opcode::ElementEval, Operands::None), return_value()]);
    let v = run_root(&mut vm, frame(ins), &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Int(20));
}

#[test]
fn opcode_63_logical_and() {
    let mut vm = Vm::new();
    let root = frame(vec![
        bool_const(false),
        i(Opcode::LogicalAnd, Operands::U32(4)),
        int(7),
        i(Opcode::Pop, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Bool(false));
}

#[test]
fn opcode_64_logical_or() {
    let mut vm = Vm::new();
    let root = frame(vec![
        bool_const(true),
        i(Opcode::LogicalOr, Operands::U32(4)),
        int(7),
        i(Opcode::Pop, Operands::None),
        return_value(),
    ]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Bool(true));
}

#[test]
fn opcode_65_bool_const() {
    let mut vm = Vm::new();
    let root = frame(vec![bool_const(true), return_value()]);
    let v = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(v, Value::Bool(true));
}

#[test]
fn opcode_66_module_constructor() {
    let mut vm = Vm::new();
    let scope = vm.store.new_scope(ScopeKind::Module, "M2", Some(vm.root_scope)).unwrap();
    vm.define_global("M2", Value::Object(scope)).unwrap();
    let root = frame(vec![
        veval_chain(&["M2"], 0),
        i(Opcode::ModuleConstructor, Operands::None),
        i(Opcode::StaticDefine, Operands::Symbol("k".to_string())),
        i(Opcode::Leave, Operands::Pair(0, 0)),
        i(Opcode::NilConst, Operands::None),
        return_value(),
    ]);
    let _ = run_root(&mut vm, root, &mut common::TestHost::default()).unwrap();
    assert_eq!(vm.store.scope_member(scope, "k"), Some(Value::Nil));
}
