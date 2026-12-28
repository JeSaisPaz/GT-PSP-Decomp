//! The complete Adhoc v12 opcode table (0..=66) for GT PSP EU UCES01245 v2.00.
//! Names and operand shapes are from note 16 / `tools/adhoc/lib/opcodes.mjs`.

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, PartialOrd, Ord)]
#[repr(u8)]
pub enum Opcode {
    ArrayConstOld = 0x00,
    AssignOld = 0x01,
    AttributeDefine = 0x02,
    AttributePush = 0x03,
    BinaryAssignOperator = 0x04,
    BinaryOperator = 0x05,
    Call = 0x06,
    ClassDefine = 0x07,
    Eval = 0x08,
    FloatConst = 0x09,
    FunctionDefine = 0x0a,
    Import = 0x0b,
    IntConst = 0x0c,
    Jump = 0x0d,
    JumpIfTrue = 0x0e,
    JumpIfFalse = 0x0f,
    ListAssignOld = 0x10,
    LocalDefine = 0x11,
    LogicalAndOld = 0x12,
    LogicalOrOld = 0x13,
    MethodDefine = 0x14,
    ModuleDefine = 0x15,
    NilConst = 0x16,
    Nop = 0x17,
    PopOld = 0x18,
    Print = 0x19,
    Require = 0x1a,
    SetStateOld = 0x1b,
    StaticDefine = 0x1c,
    StringConst = 0x1d,
    StringPush = 0x1e,
    Throw = 0x1f,
    TryCatch = 0x20,
    UnaryAssignOperator = 0x21,
    UnaryOperator = 0x22,
    Undef = 0x23,
    VariablePush = 0x24,
    AttributeEval = 0x25,
    VariableEval = 0x26,
    SourceFile = 0x27,
    FunctionConst = 0x28,
    MethodConst = 0x29,
    MapConstOld = 0x2a,
    LongConst = 0x2b,
    Assign = 0x2c,
    ListAssign = 0x2d,
    CallOld = 0x2e,
    ObjectSelector = 0x2f,
    SymbolConst = 0x30,
    Leave = 0x31,
    ArrayConst = 0x32,
    ArrayPush = 0x33,
    MapConst = 0x34,
    MapInsert = 0x35,
    Pop = 0x36,
    SetState = 0x37,
    VoidConst = 0x38,
    AssignPop = 0x39,
    UintConst = 0x3a,
    UlongConst = 0x3b,
    DoubleConst = 0x3c,
    ElementPush = 0x3d,
    ElementEval = 0x3e,
    LogicalAnd = 0x3f,
    LogicalOr = 0x40,
    BoolConst = 0x41,
    ModuleConstructor = 0x42,
}

pub const OPCODE_COUNT: usize = 67;

pub const ALL_OPCODES: [Opcode; OPCODE_COUNT] = [
    Opcode::ArrayConstOld,
    Opcode::AssignOld,
    Opcode::AttributeDefine,
    Opcode::AttributePush,
    Opcode::BinaryAssignOperator,
    Opcode::BinaryOperator,
    Opcode::Call,
    Opcode::ClassDefine,
    Opcode::Eval,
    Opcode::FloatConst,
    Opcode::FunctionDefine,
    Opcode::Import,
    Opcode::IntConst,
    Opcode::Jump,
    Opcode::JumpIfTrue,
    Opcode::JumpIfFalse,
    Opcode::ListAssignOld,
    Opcode::LocalDefine,
    Opcode::LogicalAndOld,
    Opcode::LogicalOrOld,
    Opcode::MethodDefine,
    Opcode::ModuleDefine,
    Opcode::NilConst,
    Opcode::Nop,
    Opcode::PopOld,
    Opcode::Print,
    Opcode::Require,
    Opcode::SetStateOld,
    Opcode::StaticDefine,
    Opcode::StringConst,
    Opcode::StringPush,
    Opcode::Throw,
    Opcode::TryCatch,
    Opcode::UnaryAssignOperator,
    Opcode::UnaryOperator,
    Opcode::Undef,
    Opcode::VariablePush,
    Opcode::AttributeEval,
    Opcode::VariableEval,
    Opcode::SourceFile,
    Opcode::FunctionConst,
    Opcode::MethodConst,
    Opcode::MapConstOld,
    Opcode::LongConst,
    Opcode::Assign,
    Opcode::ListAssign,
    Opcode::CallOld,
    Opcode::ObjectSelector,
    Opcode::SymbolConst,
    Opcode::Leave,
    Opcode::ArrayConst,
    Opcode::ArrayPush,
    Opcode::MapConst,
    Opcode::MapInsert,
    Opcode::Pop,
    Opcode::SetState,
    Opcode::VoidConst,
    Opcode::AssignPop,
    Opcode::UintConst,
    Opcode::UlongConst,
    Opcode::DoubleConst,
    Opcode::ElementPush,
    Opcode::ElementEval,
    Opcode::LogicalAnd,
    Opcode::LogicalOr,
    Opcode::BoolConst,
    Opcode::ModuleConstructor,
];

impl Opcode {
    pub fn from_u8(value: u8) -> Option<Opcode> {
        ALL_OPCODES.get(value as usize).copied()
    }

    pub fn from_name(name: &str) -> Option<Opcode> {
        ALL_OPCODES.iter().copied().find(|op| op.name() == name)
    }

    pub fn name(self) -> &'static str {
        match self {
            Opcode::ArrayConstOld => "ARRAY_CONST_OLD",
            Opcode::AssignOld => "ASSIGN_OLD",
            Opcode::AttributeDefine => "ATTRIBUTE_DEFINE",
            Opcode::AttributePush => "ATTRIBUTE_PUSH",
            Opcode::BinaryAssignOperator => "BINARY_ASSIGN_OPERATOR",
            Opcode::BinaryOperator => "BINARY_OPERATOR",
            Opcode::Call => "CALL",
            Opcode::ClassDefine => "CLASS_DEFINE",
            Opcode::Eval => "EVAL",
            Opcode::FloatConst => "FLOAT_CONST",
            Opcode::FunctionDefine => "FUNCTION_DEFINE",
            Opcode::Import => "IMPORT",
            Opcode::IntConst => "INT_CONST",
            Opcode::Jump => "JUMP",
            Opcode::JumpIfTrue => "JUMP_IF_TRUE",
            Opcode::JumpIfFalse => "JUMP_IF_FALSE",
            Opcode::ListAssignOld => "LIST_ASSIGN_OLD",
            Opcode::LocalDefine => "LOCAL_DEFINE",
            Opcode::LogicalAndOld => "LOGICAL_AND_OLD",
            Opcode::LogicalOrOld => "LOGICAL_OR_OLD",
            Opcode::MethodDefine => "METHOD_DEFINE",
            Opcode::ModuleDefine => "MODULE_DEFINE",
            Opcode::NilConst => "NIL_CONST",
            Opcode::Nop => "NOP",
            Opcode::PopOld => "POP_OLD",
            Opcode::Print => "PRINT",
            Opcode::Require => "REQUIRE",
            Opcode::SetStateOld => "SET_STATE_OLD",
            Opcode::StaticDefine => "STATIC_DEFINE",
            Opcode::StringConst => "STRING_CONST",
            Opcode::StringPush => "STRING_PUSH",
            Opcode::Throw => "THROW",
            Opcode::TryCatch => "TRY_CATCH",
            Opcode::UnaryAssignOperator => "UNARY_ASSIGN_OPERATOR",
            Opcode::UnaryOperator => "UNARY_OPERATOR",
            Opcode::Undef => "UNDEF",
            Opcode::VariablePush => "VARIABLE_PUSH",
            Opcode::AttributeEval => "ATTRIBUTE_EVAL",
            Opcode::VariableEval => "VARIABLE_EVAL",
            Opcode::SourceFile => "SOURCE_FILE",
            Opcode::FunctionConst => "FUNCTION_CONST",
            Opcode::MethodConst => "METHOD_CONST",
            Opcode::MapConstOld => "MAP_CONST_OLD",
            Opcode::LongConst => "LONG_CONST",
            Opcode::Assign => "ASSIGN",
            Opcode::ListAssign => "LIST_ASSIGN",
            Opcode::CallOld => "CALL_OLD",
            Opcode::ObjectSelector => "OBJECT_SELECTOR",
            Opcode::SymbolConst => "SYMBOL_CONST",
            Opcode::Leave => "LEAVE",
            Opcode::ArrayConst => "ARRAY_CONST",
            Opcode::ArrayPush => "ARRAY_PUSH",
            Opcode::MapConst => "MAP_CONST",
            Opcode::MapInsert => "MAP_INSERT",
            Opcode::Pop => "POP",
            Opcode::SetState => "SET_STATE",
            Opcode::VoidConst => "VOID_CONST",
            Opcode::AssignPop => "ASSIGN_POP",
            Opcode::UintConst => "UINT_CONST",
            Opcode::UlongConst => "ULONG_CONST",
            Opcode::DoubleConst => "DOUBLE_CONST",
            Opcode::ElementPush => "ELEMENT_PUSH",
            Opcode::ElementEval => "ELEMENT_EVAL",
            Opcode::LogicalAnd => "LOGICAL_AND",
            Opcode::LogicalOr => "LOGICAL_OR",
            Opcode::BoolConst => "BOOL_CONST",
            Opcode::ModuleConstructor => "MODULE_CONSTRUCTOR",
        }
    }
}

use crate::adc::{Instruction, Operands};
use crate::error::{VmError, VmResult};
use crate::frame::{Code, ControlEntry, LValue, StackVal, Thread, ThreadState};
use crate::native::Host;
use crate::object::{Object, ScopeKind};
use crate::thread::{CallOutcome, Vm};
use crate::value::{binary_operator, step_value, unary_operator, ObjId, Value};
use std::rc::Rc;

fn mode_to_state(mode: u8) -> ThreadState {
    match mode {
        0 => ThreadState::Done,
        1 => ThreadState::Returned,
        2 => ThreadState::Yielded,
        _ => ThreadState::Running,
    }
}

/// The 21 instruction classes whose EBOOT vtable +8 line-setter is an empty
/// return stub (note 16): their instruction line field stays 0 and the VM keeps
/// the previous thread line. All other 46 classes use `0x41b624` (line stored).
pub fn opcode_sets_line(op: Opcode) -> bool {
    !matches!(
        op,
        Opcode::AssignOld
            | Opcode::Eval
            | Opcode::Jump
            | Opcode::JumpIfTrue
            | Opcode::JumpIfFalse
            | Opcode::Nop
            | Opcode::PopOld
            | Opcode::SourceFile
            | Opcode::Assign
            | Opcode::ObjectSelector
            | Opcode::Leave
            | Opcode::ArrayPush
            | Opcode::MapInsert
            | Opcode::Pop
            | Opcode::SetState
            | Opcode::AssignPop
            | Opcode::ElementPush
            | Opcode::ElementEval
            | Opcode::LogicalAnd
            | Opcode::LogicalOr
            | Opcode::ModuleConstructor
    )
}

impl Vm {
    pub(crate) fn pop_val(&mut self, th: &mut Thread, host: &mut dyn Host) -> VmResult<Value> {
        let sv = th.stack.pop()?;
        self.read_stackval(th, &sv, host)
    }

    /// Pop a branch/logical condition: EBOOT handlers assert HObject when the
    /// holder is null (Value::Nil) before calling the value's `to_bool`.
    fn pop_condition(&mut self, th: &mut Thread, host: &mut dyn Host) -> VmResult<Value> {
        let v = self.pop_val(th, host)?;
        if v.is_nil() {
            return Err(VmError::assert_fault("HObject"));
        }
        Ok(v)
    }

    fn jump(&mut self, th: &mut Thread, target: u32) -> VmResult<()> {
        let len = th
            .code
            .as_ref()
            .map(|c| c.frame.instructions.len())
            .unwrap_or(0);
        let t = target as usize;
        if t > len {
            return Err(VmError::runtime("BAD_JUMP", format!("jump target {} outside frame ({})", t, len)));
        }
        th.pc = t;
        Ok(())
    }

    fn text_of(&self, value: &Value) -> String {
        match value {
            Value::String(s) | Value::Symbol(s) => s.clone(),
            other => self.store.display_value(other),
        }
    }

    pub(crate) fn make_array_value(&mut self, items: Vec<Value>) -> VmResult<Value> {
        self.allocations += 1;
        Ok(Value::Object(self.store.new_array(items)?))
    }

    fn make_map_value(&mut self) -> VmResult<Value> {
        self.allocations += 1;
        Ok(Value::Object(self.store.new_map()?))
    }

    fn assign_target(&mut self, th: &mut Thread, target: Option<StackVal>, value: Value, allow_omitted: bool, host: &mut dyn Host) -> VmResult<()> {
        match target {
            Some(StackVal::LValue(lv)) => self.write_lvalue(th, &lv, value),
            Some(StackVal::Val(Value::Nil)) if allow_omitted => Ok(()),
            Some(StackVal::Val(v)) => {
                let _ = host;
                Err(VmError::runtime("BAD_LVALUE", format!("list assignment target is {}", v.type_name())))
            }
            None => Ok(()),
        }
    }

    pub(crate) fn exec_instr(&mut self, th: &mut Thread, instr: &Instruction, host: &mut dyn Host) -> VmResult<()> {
        use Opcode::*;
        match instr.op {
            ArrayConstOld => {
                let count = instr.operands.as_u32().unwrap_or(0) as usize;
                let block = th.stack.pop_block(count)?;
                let mut items = Vec::with_capacity(count);
                for sv in &block {
                    items.push(self.read_stackval(th, sv, host)?);
                }
                let array = self.make_array_value(items)?;
                th.stack.push_val(array)?;
            }
            AssignOld => {
                let value = self.pop_val(th, host)?;
                let target = th.stack.pop()?.into_lvalue()?;
                self.write_lvalue(th, &target, value.clone())?;
                th.stack.push_val(value)?;
            }
            AttributeDefine => {
                let sym = instr.operands.as_sym().unwrap_or("").to_string();
                let version = th.current_frame_def().map(|f| f.version).unwrap_or(12);
                let value = if version > 6 {
                    self.pop_val(th, host)?
                } else {
                    Value::Nil
                };
                let scope = th.scope.unwrap_or(self.root_scope);
                self.store.define_attribute(scope, &sym, value)?;
            }
            AttributePush => {
                self.attr_ops += 1;
                let target = self.pop_val(th, host)?;
                if matches!(target, Value::Nil) {
                    return Err(VmError::assert_fault("HObject"));
                }
                let path = Vm::chain_path(match &instr.operands {
                    Operands::SymList(v) => v,
                    _ => return Err(VmError::runtime("BAD_OPERAND", "ATTRIBUTE_PUSH expects symbol list")),
                });
                let name = path.last().cloned().unwrap_or_default();
                th.stack.push_lvalue(LValue::Member { target, name })?;
            }
            BinaryAssignOperator => {
                self.binary_ops += 1;
                let op = instr.operands.as_sym().unwrap_or("").to_string();
                let rhs = self.pop_val(th, host)?;
                let lv = th.stack.pop()?.into_lvalue()?;
                let lhs = self.read_lvalue(th, &lv, host)?;
                let result = binary_operator(&op, &lhs, &rhs)?;
                if let Value::String(text) = &result {
                    let len = text.len();
                    self.charge_string_bytes(len)?;
                }
                self.write_lvalue(th, &lv, result.clone())?;
                th.stack.push_val(result)?;
            }
            BinaryOperator => {
                self.binary_ops += 1;
                let op = instr.operands.as_sym().unwrap_or("").to_string();
                let rhs = self.pop_val(th, host)?;
                let lhs = self.pop_val(th, host)?;
                let result = binary_operator(&op, &lhs, &rhs)?;
                if let Value::String(text) = &result {
                    let len = text.len();
                    self.charge_string_bytes(len)?;
                }
                th.stack.push_val(result)?;
            }
            Call => {
                let nargs = instr.operands.as_u32().unwrap_or(0) as usize;
                let block = th.stack.pop_block(nargs + 1)?;
                let mut vals = Vec::with_capacity(nargs + 1);
                for sv in &block {
                    vals.push(self.read_stackval(th, sv, host)?);
                }
                if vals.is_empty() {
                    return Err(VmError::runtime("BAD_CALL", "missing callee"));
                }
                let callee = vals.remove(0);
                match self.call_value(th, callee, vals, None, host)? {
                    CallOutcome::Entered => {
                        if self.trace.enabled {
                            self.trace.record(crate::trace::TraceEvent::Boundary {
                                thread: th.id,
                                kind: "frame_boundary",
                            });
                        }
                    }
                    CallOutcome::Returned(v) => th.stack.push_val(v)?,
                }
            }
            ClassDefine => {
                let (name, bases) = match &instr.operands {
                    Operands::NameBases { name, bases } => (name.clone(), bases.clone()),
                    _ => return Err(VmError::runtime("BAD_OPERAND", "CLASS_DEFINE operands")),
                };
                let current = th.scope.unwrap_or(self.root_scope);
                let class_id = if let Some(existing) = self.store.scope_member(current, &name) {
                    match existing {
                        Value::Object(id) if matches!(self.store.get(id), Ok(Object::Scope(s)) if s.kind == ScopeKind::Class) => id,
                        _ => return Err(VmError::runtime("TYPE_ERROR", format!("{} is not a class", name))),
                    }
                } else {
                    let mut base_ids = Vec::new();
                    for b in &bases {
                        let path = Vm::chain_path(std::slice::from_ref(b));
                        if let Some((_, v)) = self.store.lookup_scope_chain(current, &path[0]) {
                            if let Value::Object(id) = v {
                                if matches!(self.store.get(id), Ok(Object::Scope(s)) if s.kind == ScopeKind::Class) {
                                    base_ids.push(id);
                                }
                            }
                        }
                    }
                    let id = self.store.new_scope(ScopeKind::Class, name.clone(), Some(current))?;
                    if let Ok(Object::Scope(s)) = self.store.get_mut(id) {
                        s.bases = base_ids;
                        s.track_attributes = true;
                    }
                    self.store.define_scope_member(current, &name, Value::Object(id))?;
                    id
                };
                let saved = th.scope;
                th.control.push(ControlEntry::Scope { saved_scope: saved });
                th.scope = Some(class_id);
                th.state = ThreadState::Running;
            }
            Eval => {
                let top = th.stack.pop()?;
                let value = match top {
                    StackVal::Val(v) => v,
                    StackVal::LValue(lv) => self.read_lvalue(th, &lv, host)?,
                };
                let value = if let Value::Object(id) = &value {
                    if let Object::Iterator { current, .. } = self.store.get(*id)? {
                        current.clone().unwrap_or(Value::Nil)
                    } else {
                        value
                    }
                } else {
                    value
                };
                th.stack.push_val(value)?;
            }
            FloatConst => {
                let bits = instr.operands.as_u32().unwrap_or(0);
                th.stack.push_val(Value::Float(f32::from_bits(bits)))?;
            }
            FunctionDefine => {
                let name = match &instr.operands {
                    Operands::Named(s) => s.clone(),
                    _ => String::new(),
                };
                let child = instr
                    .child
                    .clone()
                    .ok_or_else(|| VmError::runtime("BAD_INSTRUCTION", "FUNCTION_DEFINE missing child frame"))?;
                let version = th.current_frame_def().map(|f| f.version).unwrap_or(12);
                let scope = th.scope.unwrap_or(self.root_scope);
                self.record_frame_scope(&child, scope);
                let code = self.make_code(
                    th,
                    child,
                    Some(name.clone()),
                    false,
                    host,
                    version >= 8,
                    version > 6,
                )?;
                self.allocations += 1;
                let fid = self.store.new_function(code, Some(name.clone()), false)?;
                self.store.define_scope_member(scope, &name, Value::Object(fid))?;
            }
            Import => {
                let (mods, name, extra) = match &instr.operands {
                    Operands::Import { mods, name, extra } => (mods.clone(), name.clone(), extra.clone()),
                    _ => return Err(VmError::runtime("BAD_OPERAND", "IMPORT operands")),
                };
                let path = Vm::chain_path(&mods);
                let current = th.scope.unwrap_or(self.root_scope);
                let mut imported = Value::Nil;
                if !path.is_empty() {
                    let resolved = match self.resolve_chain(th, &path, host, false) {
                        Ok(Ok(lv)) => self.read_lvalue(th, &lv, host).unwrap_or(Value::Nil),
                        Ok(Err(v)) => v,
                        Err(_) => Value::Nil,
                    };
                    imported = resolved;
                }
                let bound = if name == "nil" {
                    imported.clone()
                } else {
                    match &imported {
                        Value::Object(_) => self.attr_get(&imported, &name, host).unwrap_or(Value::Nil),
                        _ => Value::Nil,
                    }
                };
                let alias = if extra.is_empty() || extra == "nil" { name.clone() } else { extra.clone() };
                if alias != "nil" && !alias.is_empty() {
                    self.store.define_scope_member(current, &alias, bound)?;
                }
            }
            IntConst => {
                let v = instr.operands.as_u32().unwrap_or(0) as i32;
                th.stack.push_val(Value::Int(v))?;
            }
            Jump => {
                let target = instr.operands.as_u32().unwrap_or(0);
                self.jump(th, target)?;
            }
            JumpIfTrue => {
                let target = instr.operands.as_u32().unwrap_or(0);
                let v = self.pop_condition(th, host)?;
                if v.to_bool() {
                    self.jump(th, target)?;
                }
            }
            JumpIfFalse => {
                let target = instr.operands.as_u32().unwrap_or(0);
                let v = self.pop_condition(th, host)?;
                if !v.to_bool() {
                    self.jump(th, target)?;
                }
            }
            ListAssignOld => {
                let count = instr.operands.as_u32().unwrap_or(0) as usize;
                let source = self.pop_val(th, host)?;
                if source.is_nil() {
                    return Err(VmError::assert_fault("HObject"));
                }
                let targets = th.stack.pop_block(count)?;
                // Wrap a non-array source in a one-element array (h_list_assign_old).
                let (source_val, items) = match &source {
                    Value::Object(id) if matches!(self.store.get(*id), Ok(Object::Array(_))) => {
                        let items = match self.store.get(*id)? {
                            Object::Array(v) => v.clone(),
                            _ => unreachable!(),
                        };
                        (source.clone(), items)
                    }
                    _ => (self.make_array_value(vec![source.clone()])?, vec![source.clone()]),
                };
                let src_count = items.len();
                if count > 0 {
                    if count == src_count {
                        for i in 0..count {
                            self.assign_target(th, Some(targets[i].clone()), items[i].clone(), false, host)?;
                        }
                    } else if src_count < count {
                        for i in 0..src_count {
                            self.assign_target(th, Some(targets[i].clone()), items[i].clone(), false, host)?;
                        }
                        for i in src_count..count {
                            self.assign_target(th, Some(targets[i].clone()), Value::Nil, false, host)?;
                        }
                    } else {
                        for i in 0..count - 1 {
                            self.assign_target(th, Some(targets[i].clone()), items[i].clone(), false, host)?;
                        }
                        let rest = self.make_array_value(items[count - 1..].to_vec())?;
                        self.assign_target(th, Some(targets[count - 1].clone()), rest, false, host)?;
                    }
                }
                th.stack.push_val(source_val)?;
            }
            ListAssign => {
                let (count, rest) = match &instr.operands {
                    Operands::ListAssign { count, rest } => (*count as usize, *rest != 0),
                    _ => (0, false),
                };
                let targets = th.stack.pop_block(count)?;
                let source = self.pop_val(th, host)?;
                if source.is_nil() {
                    return Err(VmError::assert_fault("HObject"));
                }
                let (source_val, items) = match &source {
                    Value::Object(id) if matches!(self.store.get(*id), Ok(Object::Array(_))) => {
                        let items = match self.store.get(*id)? {
                            Object::Array(v) => v.clone(),
                            _ => unreachable!(),
                        };
                        (source.clone(), items)
                    }
                    _ => (self.make_array_value(vec![source.clone()])?, vec![source.clone()]),
                };
                let src_count = items.len();
                if src_count >= count {
                    for i in 0..count.saturating_sub(1) {
                        self.assign_target(th, Some(targets[i].clone()), items[i].clone(), true, host)?;
                    }
                    if count > 0 {
                        if rest {
                            let rest_arr = self.make_array_value(items[count - 1..].to_vec())?;
                            self.assign_target(th, Some(targets[count - 1].clone()), rest_arr, true, host)?;
                        } else {
                            self.assign_target(th, Some(targets[count - 1].clone()), items[count - 1].clone(), true, host)?;
                        }
                    }
                } else {
                    for i in 0..src_count {
                        self.assign_target(th, Some(targets[i].clone()), items[i].clone(), true, host)?;
                    }
                    for i in src_count..count.saturating_sub(1) {
                        self.assign_target(th, Some(targets[i].clone()), Value::Nil, true, host)?;
                    }
                    if count > 0 {
                        if rest {
                            let empty = self.make_array_value(Vec::new())?;
                            self.assign_target(th, Some(targets[count - 1].clone()), empty, true, host)?;
                        } else {
                            self.assign_target(th, Some(targets[count - 1].clone()), Value::Nil, true, host)?;
                        }
                    }
                }
                th.stack.push_val(source_val)?;
            }
            LocalDefine => {}
            LogicalAndOld => {
                let target = instr.operands.as_u32().unwrap_or(0);
                let v = self.pop_condition(th, host)?;
                if !v.to_bool() {
                    self.jump(th, target)?;
                    th.stack.push_val(Value::Int(0))?;
                } else {
                    th.stack.push_val(Value::Int(1))?;
                }
            }
            LogicalOrOld => {
                let target = instr.operands.as_u32().unwrap_or(0);
                let v = self.pop_condition(th, host)?;
                if v.to_bool() {
                    self.jump(th, target)?;
                    th.stack.push_val(Value::Int(1))?;
                } else {
                    th.stack.push_val(Value::Int(0))?;
                }
            }
            MethodDefine => {
                let name = match &instr.operands {
                    Operands::Named(s) => s.clone(),
                    _ => String::new(),
                };
                let child = instr
                    .child
                    .clone()
                    .ok_or_else(|| VmError::runtime("BAD_INSTRUCTION", "METHOD_DEFINE missing child frame"))?;
                let version = th.current_frame_def().map(|f| f.version).unwrap_or(12);
                let scope = th.scope.unwrap_or(self.root_scope);
                self.record_frame_scope(&child, scope);
                let code = self.make_code(
                    th,
                    child,
                    Some(name.clone()),
                    true,
                    host,
                    version >= 8,
                    version > 6,
                )?;
                self.allocations += 1;
                let fid = self.store.new_function(code, Some(name.clone()), true)?;
                self.store.define_scope_member(scope, &name, Value::Object(fid))?;
            }
            ModuleDefine => {
                let syms = match &instr.operands {
                    Operands::SymList(v) => v.clone(),
                    _ => Vec::new(),
                };
                // Compiler symbol list = path components followed by an optional
                // canonical `a::b::c` name (the VM's symvec_count ignores the
                // trailing canonical name when the list is longer than one).
                let components: Vec<String> = if syms.len() > 1
                    && (syms.last().map(|s| s.contains("::")).unwrap_or(false)
                        || syms.last() == syms.first())
                {
                    syms[..syms.len() - 1].to_vec()
                } else {
                    syms.clone()
                };
                let current = th.scope.unwrap_or(self.root_scope);
                let is_module = |vm: &Vm, id: ObjId| {
                    matches!(vm.store.get(id), Ok(Object::Scope(s)) if matches!(s.kind, ScopeKind::Module | ScopeKind::Root))
                };
                let first = components.first().cloned().unwrap_or_default();
                let mut module_id = None;
                let mut cursor = Some(current);
                while let Some(id) = cursor {
                    if let Some(Value::Object(mid)) = self.store.scope_member(id, &first) {
                        if is_module(self, mid) {
                            module_id = Some(mid);
                            break;
                        }
                    }
                    cursor = match self.store.get(id)? {
                        Object::Scope(s) => s.parent,
                        _ => None,
                    };
                }
                let mut module_id = match module_id {
                    Some(id) => id,
                    None => {
                        let id = self.store.new_scope(ScopeKind::Module, first.clone(), Some(current))?;
                        self.store.define_scope_member(current, &first, Value::Object(id))?;
                        id
                    }
                };
                for seg in components.iter().skip(1) {
                    let existing = self.store.scope_member(module_id, seg);
                    module_id = match existing {
                        Some(Value::Object(id)) if is_module(self, id) => id,
                        _ => {
                            let id = self.store.new_scope(ScopeKind::Module, seg.clone(), Some(module_id))?;
                            self.store.define_scope_member(module_id, seg, Value::Object(id))?;
                            id
                        }
                    };
                }
                self.inherit_scope_source(current, module_id);
                let saved = th.scope;
                th.control.push(ControlEntry::Scope { saved_scope: saved });
                th.scope = Some(module_id);
            }
            NilConst => th.stack.push_val(Value::Nil)?,
            Nop => {}
            PopOld => {
                let v = self.pop_val(th, host)?;
                th.result = v;
            }
            Print => {
                let n = instr.operands.as_u32().unwrap_or(0) as usize;
                let _block = th.stack.pop_block(n)?;
                th.stack.push_val(Value::Int(n as i32))?;
            }
            Require => {
                let value = self.pop_val(th, host)?;
                let path = self.text_of(&value).replace('\\', "/");
                let relative = path.trim_start_matches('/').to_string();
                let mut require_paths = vec![path.clone()];
                if relative != path {
                    require_paths.push(relative.clone());
                }
                if !relative.ends_with(".adc") && !relative.ends_with(".ad") {
                    require_paths.push(format!("{}.adc", relative));
                }
                let mut loaded = false;
                for candidate in &require_paths {
                    if let Some(bytes) = host.load_module(candidate) {
                        let module = crate::adc::decode_module(&bytes)?;
                        let module_id = self.load_module(module);
                        // EBOOT REQUIRE loads and synchronously executes the required
                        // module root (HModule loader 0x2992d8 -> 0x2981c0) in the
                        // caller's current scope, so top-level definitions/registrations
                        // are visible before the next instruction (e.g. MenuClassDefine
                        // registering native classes and projects).
                        let root = self.modules[module_id].root.clone();
                        let scope = th.scope.unwrap_or(self.root_scope);
                        self.record_frame_scope(&root, scope);
                        let mut code = Code::new(root, Some(module_id));
                        code.scope = Some(scope);
                        let mut sub = Thread::new(self.threads.len());
                        sub.state = ThreadState::Ready;
                        sub.enter_code(&mut self.store, Rc::new(code), Some(Value::Object(scope)), &[])?;
                        let budget = self.effective_step_budget();
                        self.run_loop(&mut sub, budget, host)?;
                        match sub.state {
                            ThreadState::Returned | ThreadState::Done => {}
                            ThreadState::Breakpoint => {
                                return Err(VmError::runtime(
                                    "BREAKPOINT_REENTRANT",
                                    "a breakpoint cannot pause a module required inside a native",
                                ));
                            }
                            ThreadState::Error => {
                                return Err(sub.error.clone().unwrap_or_else(|| {
                                    VmError::runtime("THREAD_ERROR", "required module failed")
                                }));
                            }
                            _ => {
                                return Err(VmError::runtime(
                                    "MODULE_YIELDED",
                                    format!("required module {} did not finish synchronously", path),
                                ));
                            }
                        }
                        loaded = true;
                        break;
                    }
                }
                if !loaded {
                    // EBOOT native/global module (pre-registered in Adhoc system root).
                    if host.native_module_exists(&relative) || host.native_module_exists(&path) {
                        loaded = true;
                    }
                }
                if !loaded {
                    // Check loaded modules whose source matches the required path.
                    let trimmed = path.trim_start_matches('/');
                    for m in &self.modules {
                        if let Some(src) = &m.root.source {
                            if src == &path || src.trim_start_matches('/') == trimmed {
                                loaded = true;
                                break;
                            }
                        }
                    }
                }
                if !loaded {
                    return Err(VmError::runtime(
                        "MODULE_NOT_FOUND",
                        format!("can't open module : {} or relational modules", path),
                    ));
                }
            }
            SetStateOld => {
                let mode = match instr.operands {
                    Operands::Byte(b) => b,
                    _ => 0,
                };
                th.state = mode_to_state(mode);
            }
            StaticDefine => {
                let sym = instr.operands.as_sym().unwrap_or("").to_string();
                let scope = th.scope.unwrap_or(self.root_scope);
                self.store.define_scope_member(scope, &sym, Value::Nil)?;
            }
            StringConst => {
                let s = instr.operands.as_sym().unwrap_or("").to_string();
                self.charge_string_bytes(s.len())?;
                self.string_bytes += s.len() as u64;
                th.stack.push_val(Value::String(s))?;
            }
            StringPush => {
                let n = instr.operands.as_u32().unwrap_or(0) as usize;
                self.string_bytes += n as u64;
                let mut accum = String::new();
                for _ in 0..n {
                    let sv = th.stack.pop()?;
                    let item = self.read_stackval(th, &sv, host)?;
                    if matches!(item, Value::Nil) {
                        continue;
                    }
                    let text = self.text_of(&item);
                    accum = format!("{}{}", text, accum);
                }
                self.charge_string_bytes(accum.len())?;
                th.stack.push_val(Value::String(accum))?;
            }
            Throw => {
                // EBOOT handler 0x41b808 is an empty stub; no shipped script uses THROW.
                // Open semantic question recorded in note 55 (G1 progress).
            }
            TryCatch => {
                let target = instr.operands.as_u32().unwrap_or(0);
                let saved_top = th.stack.operand.len();
                th.control.push(ControlEntry::Try { target, saved_top });
                th.state = ThreadState::Running;
            }
            UnaryAssignOperator => {
                self.binary_ops += 1;
                let op = instr.operands.as_sym().unwrap_or("").to_string();
                let lv = th.stack.pop()?.into_lvalue()?;
                let old = self.read_lvalue(th, &lv, host)?;
                match op.as_str() {
                    "__pre_incr__" | "__post_incr__" | "__pre_decr__" | "__post_decr__" => {
                        let delta = if op.contains("decr") { -1 } else { 1 };
                        let new = step_value(&old, delta);
                        self.write_lvalue(th, &lv, new.clone())?;
                        let pushed = if op.contains("post") { old } else { new };
                        th.stack.push_val(pushed)?;
                    }
                    _ => {
                        let result = unary_operator(&op, &old)?;
                        self.write_lvalue(th, &lv, result.clone())?;
                        th.stack.push_val(result)?;
                    }
                }
            }
            UnaryOperator => {
                self.binary_ops += 1;
                let op = instr.operands.as_sym().unwrap_or("").to_string();
                let v = self.pop_val(th, host)?;
                let result = unary_operator(&op, &v)?;
                th.stack.push_val(result)?;
            }
            Undef => {
                let syms = match &instr.operands {
                    Operands::SymList(v) => v.clone(),
                    _ => Vec::new(),
                };
                let path = Vm::chain_path(&syms);
                if let Some(name) = path.last() {
                    let current = th.scope.unwrap_or(self.root_scope);
                    if let Some((owner, _)) = self.store.lookup_scope_chain(current, name) {
                        self.store.remove_scope_member(owner, name)?;
                    } else {
                        let _ = self.store.remove_scope_member(current, name);
                    }
                }
            }
            VariablePush => {
                let (syms, idx) = match &instr.operands {
                    Operands::SymsIdx { syms, idx } => (syms.clone(), *idx),
                    _ => return Err(VmError::runtime("BAD_OPERAND", "VARIABLE_PUSH operands")),
                };
                if syms.len() < 2 {
                    let slot = th.stack.var_slot(idx)?;
                    th.stack.push_lvalue(LValue::Slot(slot))?;
                } else {
                    let path = Vm::chain_path(&syms);
                    let lv = self.resolve_push_chain(th, &path, host)?;
                    th.stack.push_lvalue(lv)?;
                }
            }
            AttributeEval => {
                self.attr_ops += 1;
                let mut target = self.pop_val(th, host)?;
                let syms = match &instr.operands {
                    Operands::SymList(v) => v.clone(),
                    _ => Vec::new(),
                };
                let path = Vm::chain_path(&syms);
                if path.is_empty() {
                    return Err(VmError::runtime("BAD_OPERAND", "ATTRIBUTE_EVAL missing symbols"));
                }
                for seg in &path {
                    target = self.attr_get(&target, seg, host)?;
                }
                th.stack.push_val(target)?;
            }
            VariableEval => {
                let (syms, idx) = match &instr.operands {
                    Operands::SymsIdx { syms, idx } => (syms.clone(), *idx),
                    _ => return Err(VmError::runtime("BAD_OPERAND", "VARIABLE_EVAL operands")),
                };
                if syms.len() < 2 {
                    let slot = th.stack.var_slot(idx)?;
                    let value = th.stack.slots[slot].clone();
                    th.stack.push_val(value)?;
                } else {
                    let path = Vm::chain_path(&syms);
                    let mut special = None;
                    if path.first().map(|s| s == "__super__").unwrap_or(false) {
                        special = self.try_resolve_super(th, &path, host)?;
                    }
                    if special.is_none() {
                        special = self.try_resolve_self_method(th, &path, host)?;
                    }
                    if let Some(v) = special {
                        th.stack.push_val(v)?;
                    } else {
                        match self.resolve_chain(th, &path, host, true)? {
                            Ok(lv) => {
                                let v = self.read_lvalue(th, &lv, host)?;
                                let v = self.bind_current_method(th, v)?;
                                th.stack.push_val(v)?;
                            }
                            Err(v) => th.stack.push_val(v)?,
                        }
                    }
                }
            }
            SourceFile => {
                if let Some(sym) = instr.operands.as_sym() {
                    th.source = Some(sym.to_string());
                }
            }
            FunctionConst => {
                let child = instr
                    .child
                    .clone()
                    .ok_or_else(|| VmError::runtime("BAD_INSTRUCTION", "FUNCTION_CONST missing child frame"))?;
                let code = self.make_code(th, child, None, false, host, true, true)?;
                self.allocations += 1;
                let fid = self.store.new_function(code, None, false)?;
                th.stack.push_val(Value::Object(fid))?;
            }
            MethodConst => {
                let child = instr
                    .child
                    .clone()
                    .ok_or_else(|| VmError::runtime("BAD_INSTRUCTION", "METHOD_CONST missing child frame"))?;
                let code = self.make_code(th, child, None, true, host, true, true)?;
                self.allocations += 1;
                let fid = self.store.new_function(code, None, true)?;
                th.stack.push_val(Value::Object(fid))?;
            }
            MapConstOld => {
                let count = instr.operands.as_u32().unwrap_or(0) as usize;
                let total = count.saturating_mul(2);
                let block = th.stack.pop_block(total)?;
                let mut vals = Vec::with_capacity(total);
                for sv in &block {
                    vals.push(self.read_stackval(th, sv, host)?);
                }
                let map_val = self.make_map_value()?;
                if let Value::Object(mid) = map_val {
                    for i in (0..total).step_by(2) {
                        self.store.map_insert(mid, vals[i].clone(), vals[i + 1].clone())?;
                    }
                }
                th.stack.push_val(map_val)?;
            }
            LongConst => {
                let bits = instr.operands.as_u64().unwrap_or(0);
                th.stack.push_val(Value::Long(bits as i64))?;
            }
            Assign => {
                let lv = th.stack.pop()?.into_lvalue()?;
                let source_sv = th.stack.peek_top()?.clone();
                let rhs = self.read_stackval(th, &source_sv, host)?;
                self.write_lvalue(th, &lv, rhs)?;
            }
            CallOld => {
                let nargs = instr.operands.as_u32().unwrap_or(0) as usize;
                let callee = self.pop_val(th, host)?;
                let block = th.stack.pop_block(nargs)?;
                let mut args = Vec::with_capacity(nargs);
                for sv in &block {
                    args.push(self.read_stackval(th, sv, host)?);
                }
                match self.call_value(th, callee, args, None, host)? {
                    CallOutcome::Entered => {}
                    CallOutcome::Returned(v) => th.stack.push_val(v)?,
                }
            }
            ObjectSelector => {
                self.attr_ops += 1;
                let target = self.pop_val(th, host)?;
                let receiver = self.pop_val(th, host)?;
                let bound = match target {
                    Value::Object(id) => match self.store.get(id)?.clone() {
                        Object::Function(_) => {
                            let bid = self.store.new_bound_method(receiver, id)?;
                            Value::Object(bid)
                        }
                        Object::BoundMethod { function, .. } => {
                            let bid = self.store.new_bound_method(receiver, function)?;
                            Value::Object(bid)
                        }
                        _ => return Err(VmError::runtime("TYPE_ERROR", "OBJECT_SELECTOR target is not a function")),
                    },
                    _ => return Err(VmError::runtime("TYPE_ERROR", "OBJECT_SELECTOR target is not an object")),
                };
                th.stack.push_val(bound)?;
            }
            SymbolConst => {
                let sym = instr.operands.as_sym().unwrap_or("").to_string();
                th.stack.push_val(Value::Symbol(sym))?;
            }
            Leave => {
                let (a, b) = match instr.operands {
                    Operands::Pair(a, b) => (a as usize, b as u32),
                    _ => (0, 0),
                };
                th.stack.clear_above_locals();
                th.stack.clear_locals_from(b);
                let target_depth = th.base_pc + a;
                while th.control.len() > target_depth {
                    match th.control.pop() {
                        Some(ControlEntry::Scope { saved_scope }) => th.scope = saved_scope,
                        Some(ControlEntry::Try { .. }) => {}
                        Some(ControlEntry::Frame(saved)) => {
                            let saved_result = th.result.clone();
                            th.code = saved.code;
                            th.scope = saved.scope;
                            th.pc = saved.pc;
                            th.stack = saved.stack;
                            th.base_pc = saved.base_pc;
                            th.line = saved.line;
                            th.result = saved_result;
                            th.ctor_result = saved.ctor_result;
                            th.source = saved.source;
                            th.call_depth = th.call_depth.saturating_sub(1);
                        }
                        None => break,
                    }
                }
            }
            ArrayConst => {
                let count = instr.operands.as_u32().unwrap_or(0) as usize;
                self.allocations += 1;
                let items = Vec::with_capacity(count.min(4096));
                let id = self.store.new_array(items)?;
                th.stack.push_val(Value::Object(id))?;
            }
            ArrayPush => {
                let value = self.pop_val(th, host)?;
                let top = {
                    let sv = th.stack.peek_top()?.clone();
                    self.read_stackval(th, &sv, host)?
                };
                match top {
                    Value::Object(id) => self.store.array_push(id, value)?,
                    _ => return Err(VmError::runtime("TYPE_ERROR", "ARRAY_PUSH target is not an array")),
                }
            }
            MapConst => {
                let map = self.make_map_value()?;
                th.stack.push_val(map)?;
            }
            MapInsert => {
                let value = self.pop_val(th, host)?;
                let key = self.pop_val(th, host)?;
                let top = {
                    let sv = th.stack.peek_top()?.clone();
                    self.read_stackval(th, &sv, host)?
                };
                match top {
                    Value::Object(id) => self.store.map_insert(id, key, value)?,
                    _ => return Err(VmError::runtime("TYPE_ERROR", "MAP_INSERT target is not a map")),
                }
            }
            Pop => {
                let v = self.pop_val(th, host)?;
                th.result = v;
            }
            SetState => {
                let mode = match instr.operands {
                    Operands::Byte(b) => b,
                    _ => 0,
                };
                if mode == 1 || mode == 2 {
                    let v = self.pop_val(th, host)?;
                    th.result = v;
                }
                th.state = mode_to_state(mode);
            }
            VoidConst => {
                let source = th.source.clone().unwrap_or_else(|| "__no_file__".to_string());
                let line = th.line;
                th.stack.push_val(Value::Void { source, line })?;
            }
            AssignPop => {
                let lv = th.stack.pop()?.into_lvalue()?;
                let rhs = self.pop_val(th, host)?;
                self.write_lvalue(th, &lv, rhs.clone())?;
                th.result = rhs;
            }
            UintConst => {
                let v = instr.operands.as_u32().unwrap_or(0);
                th.stack.push_val(Value::UInt(v))?;
            }
            UlongConst => {
                let bits = instr.operands.as_u64().unwrap_or(0);
                th.stack.push_val(Value::ULong(bits))?;
            }
            DoubleConst => {
                let bits = instr.operands.as_u64().unwrap_or(0);
                th.stack.push_val(Value::Double(f64::from_bits(bits)))?;
            }
            ElementPush => {
                self.attr_ops += 1;
                let key = self.pop_val(th, host)?;
                let target = self.pop_val(th, host)?;
                th.stack.push_lvalue(LValue::Element { target, key })?;
            }
            ElementEval => {
                self.attr_ops += 1;
                let key = self.pop_val(th, host)?;
                let target = self.pop_val(th, host)?;
                let value = self.store.element_get(&target, &key)?;
                th.stack.push_val(value)?;
            }
            LogicalAnd => {
                let target = instr.operands.as_u32().unwrap_or(0);
                let v = self.pop_condition(th, host)?;
                if !v.to_bool() {
                    self.jump(th, target)?;
                    th.stack.push_val(Value::Bool(false))?;
                }
            }
            LogicalOr => {
                let target = instr.operands.as_u32().unwrap_or(0);
                let v = self.pop_condition(th, host)?;
                if v.to_bool() {
                    self.jump(th, target)?;
                    th.stack.push_val(Value::Bool(true))?;
                }
            }
            BoolConst => {
                let v = match instr.operands {
                    Operands::Byte(b) => b != 0,
                    _ => false,
                };
                th.stack.push_val(Value::Bool(v))?;
            }
            ModuleConstructor => {
                let module = self.pop_val(th, host)?;
                let scope_id = match module {
                    Value::Object(id) => id,
                    _ => return Err(VmError::runtime("TYPE_ERROR", "MODULE_CONSTRUCTOR expects a module object")),
                };
                let saved = th.scope;
                th.control.push(ControlEntry::Scope { saved_scope: saved });
                th.scope = Some(scope_id);
            }
        }
        Ok(())
    }
}
