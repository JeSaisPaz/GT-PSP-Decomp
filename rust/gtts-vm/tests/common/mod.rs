#![allow(dead_code)]
use gtts_vm::{
    FrameDef, Host, Instruction, Module, NativeId, Operands, Opcode, ThreadId, Value, Vm, VmError, VmResult,
};

pub fn i(op: Opcode, operands: Operands) -> Instruction {
    Instruction::new(op, operands)
}

pub fn frame(instructions: Vec<Instruction>) -> FrameDef {
    FrameDef::new(16, 4, 1, instructions)
}

pub fn run_root(vm: &mut Vm, root: FrameDef, host: &mut dyn Host) -> VmResult<Value> {
    let mid = vm.load_module(Module::new(root));
    let tid = vm.create_root_thread(mid)?;
    vm.run_thread(tid, host)
}

pub fn run_root_with_tid(vm: &mut Vm, root: FrameDef, host: &mut dyn Host) -> VmResult<(ThreadId, Value)> {
    let mid = vm.load_module(Module::new(root));
    let tid = vm.create_root_thread(mid)?;
    let v = vm.run_thread(tid, host)?;
    Ok((tid, v))
}

#[derive(Default)]
pub struct TestHost {
    pub calls: Vec<(NativeId, String, Vec<Value>)>,
    pub native_name: String,
    pub native_id: NativeId,
    pub modules: Vec<(String, Vec<u8>)>,
}

impl TestHost {
    pub fn with_native(name: &str, id: NativeId) -> Self {
        TestHost { calls: Vec::new(), native_name: name.to_string(), native_id: id, modules: Vec::new() }
    }
}

impl Host for TestHost {
    fn resolve_native(&mut self, name: &str) -> Option<NativeId> {
        if !self.native_name.is_empty() && name == self.native_name {
            Some(self.native_id)
        } else {
            None
        }
    }

    fn invoke_native(
        &mut self,
        id: NativeId,
        name: &str,
        args: &mut [Value],
        vm: &mut Vm,
    ) -> VmResult<Value> {
        self.calls.push((id, name.to_string(), args.to_vec()));
        match name {
            "sum" => {
                let total: i64 = args.iter().map(|v| v.as_int() as i64).sum();
                Ok(Value::Int(total as i32))
            }
            "mutateArg" => {
                if let Some(Value::Object(arr)) = args.get(0).cloned() {
                    vm.store.array_push(arr, Value::Int(99))?;
                }
                Ok(Value::Nil)
            }
            "error" => Err(VmError::native(id, name, "native failure")),
            _ => Ok(Value::Nil),
        }
    }

    fn load_module(&mut self, path: &str) -> Option<Vec<u8>> {
        self.modules.iter().find(|(p, _)| p == path).map(|(_, b)| b.clone())
    }
}

/// ADCH012 module whose top-level defines one function returning `value`.
pub fn module_with_int_function_bytes(name: &str, value: i32) -> Vec<u8> {
    let mut b = b"ADCH012\0".to_vec();
    b.push(1); // symbol table count
    b.push(name.len() as u8);
    b.extend_from_slice(name.as_bytes());
    // root frame: no debug, v12, no rest, no params/captured/unknown
    b.extend_from_slice(&[0, 12, 0]);
    for _ in 0..3 { b.extend_from_slice(&0u32.to_le_bytes()); }
    b.extend_from_slice(&4u32.to_le_bytes()); // stack
    b.extend_from_slice(&1u32.to_le_bytes()); // local
    b.extend_from_slice(&0u32.to_le_bytes()); // static
    b.extend_from_slice(&2u32.to_le_bytes()); // instructions
    b.push(Opcode::FunctionDefine as u8);
    b.push(0); // symbol index of name
    // child frame
    b.extend_from_slice(&[0, 12, 0]);
    for _ in 0..3 { b.extend_from_slice(&0u32.to_le_bytes()); }
    b.extend_from_slice(&4u32.to_le_bytes());
    b.extend_from_slice(&1u32.to_le_bytes());
    b.extend_from_slice(&0u32.to_le_bytes());
    b.extend_from_slice(&2u32.to_le_bytes());
    b.push(Opcode::IntConst as u8);
    b.extend_from_slice(&(value as u32).to_le_bytes());
    b.push(Opcode::SetState as u8);
    b.push(1);
    // root ends with SET_STATE 0
    b.push(Opcode::SetState as u8);
    b.push(0);
    b
}

/// Minimal valid ADCH012 module with one SET_STATE 0 instruction (no symbols, no debug).
pub fn minimal_module_bytes() -> Vec<u8> {
    let mut b = b"ADCH012\0".to_vec();
    b.push(0); // symbol table count
    b.push(0); // has_debug
    b.push(12); // frame version
    b.push(0); // has_rest
    b.extend_from_slice(&0u32.to_le_bytes()); // params
    b.extend_from_slice(&0u32.to_le_bytes()); // captured
    b.extend_from_slice(&0u32.to_le_bytes()); // unknown
    b.extend_from_slice(&0u32.to_le_bytes()); // stack
    b.extend_from_slice(&1u32.to_le_bytes()); // local
    b.extend_from_slice(&0u32.to_le_bytes()); // static
    b.extend_from_slice(&1u32.to_le_bytes()); // instructions
    b.push(Opcode::SetState as u8);
    b.push(0);
    b
}

pub fn return_value() -> Instruction {
    i(Opcode::SetState, Operands::Byte(1))
}

pub fn done() -> Instruction {
    i(Opcode::SetStateOld, Operands::Byte(0))
}

pub fn int(v: i32) -> Instruction {
    i(Opcode::IntConst, Operands::U32(v as u32))
}

pub fn bool_const(v: bool) -> Instruction {
    i(Opcode::BoolConst, Operands::Byte(v as u8))
}

pub fn vpush(name: &str, idx: u32) -> Instruction {
    i(Opcode::VariablePush, Operands::SymsIdx { syms: vec![name.to_string()], idx })
}

pub fn vpush_chain(path: &[&str], idx: u32) -> Instruction {
    let mut syms: Vec<String> = path.iter().map(|s| s.to_string()).collect();
    let full = path.join("::");
    syms.push(full);
    i(Opcode::VariablePush, Operands::SymsIdx { syms, idx })
}

pub fn veval(name: &str, idx: u32) -> Instruction {
    i(Opcode::VariableEval, Operands::SymsIdx { syms: vec![name.to_string()], idx })
}

pub fn veval_chain(path: &[&str], idx: u32) -> Instruction {
    let mut syms: Vec<String> = path.iter().map(|s| s.to_string()).collect();
    let full = path.join("::");
    syms.push(full);
    i(Opcode::VariableEval, Operands::SymsIdx { syms, idx })
}

pub fn set_slot(name: &str, idx: u32, value: Instruction) -> Vec<Instruction> {
    vec![value, vpush(name, idx), i(Opcode::AssignPop, Operands::None)]
}

pub fn assign_pop() -> Instruction {
    i(Opcode::AssignPop, Operands::None)
}
