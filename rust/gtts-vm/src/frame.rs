//! Runtime frames, value stack, control stack and threads.

use std::rc::Rc;

use crate::adc::FrameDef;
use crate::error::{VmError, VmResult};
use crate::object::ObjectStore;
use crate::value::{ObjId, Value};

pub const MAX_CALL_DEPTH: usize = 256;

pub type ModuleId = usize;
pub type ThreadId = usize;

/// A closure's executable code: immutable frame definition plus bound defaults and scope.
#[derive(Debug, Clone)]
pub struct Code {
    pub frame: Rc<FrameDef>,
    pub params_defaults: Vec<Value>,
    pub captured_defaults: Vec<Value>,
    pub scope: Option<ObjId>,
    pub name: Option<String>,
    pub is_method: bool,
    pub module: Option<ModuleId>,
}

impl Code {
    pub fn new(frame: Rc<FrameDef>, module: Option<ModuleId>) -> Self {
        Code {
            params_defaults: vec![Value::Nil; frame.params.len()],
            captured_defaults: vec![Value::Nil; frame.captured.len()],
            scope: None,
            name: None,
            is_method: false,
            frame,
            module,
        }
    }
}

#[derive(Debug, Clone)]
pub enum LValue {
    Slot(usize),
    Member { target: Value, name: String },
    Element { target: Value, key: Value },
    /// Deferred EBOOT unresolved-target accessor: reading/writing it raises the
    /// release assert (`HValue`) at the instruction that uses it.
    Assert { symbol: &'static str },
}

#[derive(Debug, Clone)]
pub enum StackVal {
    Val(Value),
    LValue(LValue),
}

impl StackVal {
    pub fn into_lvalue(self) -> VmResult<LValue> {
        match self {
            StackVal::LValue(lv) => Ok(lv),
            StackVal::Val(_) => Err(VmError::runtime("BAD_LVALUE", "assignment target is not an lvalue")),
        }
    }
}

/// Value stack: persistent slots (static / captured / locals) plus the operand stack.
#[derive(Debug, Clone)]
pub struct ValueStack {
    pub static_count: usize,
    pub captured_count: usize,
    pub local_count: usize,
    pub stack_size: usize,
    pub slots: Vec<Value>,
    pub operand: Vec<StackVal>,
}

impl ValueStack {
    pub fn new(static_count: u32, captured_count: u32, local_count: u32, stack_size: u32) -> Self {
        let s = static_count as usize;
        let c = captured_count as usize;
        // Guest frames reserve local slot 0 for the receiver/frame holder even
        // when the bytecode declares zero locals; the flat guest value stack
        // still has storage at local_base + 0. Keep the slot so variable index
        // 0 resolves instead of failing with BAD_VAR_SLOT.
        let l = (local_count as usize).max(1);
        let st = stack_size as usize;
        ValueStack {
            static_count: s,
            captured_count: c,
            local_count: l,
            stack_size: st,
            slots: vec![Value::Nil; s + c + l],
            operand: Vec::with_capacity(st.max(4)),
        }
    }

    pub fn local_base(&self) -> usize {
        self.static_count + self.captured_count
    }

    /// Map a VM variable index to a slot: non-negative indexes are locals,
    /// negative (two's complement u32) indexes are captured slots (local_base - 1 - k).
    pub fn var_slot_index(&self, idx: u32) -> Option<usize> {
        let abs = (self.local_base() as u32).wrapping_add(idx) as usize;
        if abs < self.slots.len() {
            Some(abs)
        } else {
            None
        }
    }

    pub fn var_slot(&self, idx: u32) -> VmResult<usize> {
        self.var_slot_index(idx)
            .ok_or_else(|| VmError::runtime("BAD_VAR_SLOT", format!("variable index {} out of slot range", idx as i32)))
    }

    pub fn get_var(&self, idx: u32) -> VmResult<Value> {
        let slot = self.var_slot(idx)?;
        Ok(self.slots[slot].clone())
    }

    pub fn define_var(&mut self, idx: u32, value: Value) -> VmResult<usize> {
        let slot = self.var_slot(idx)?;
        self.slots[slot] = value;
        Ok(slot)
    }

    pub fn clear_locals_from(&mut self, first: u32) {
        let base = self.local_base();
        let start = base.saturating_add(first as usize);
        if start < self.slots.len() {
            for slot in &mut self.slots[start..] {
                *slot = Value::Nil;
            }
        }
    }

    pub fn clear_above_locals(&mut self) {
        self.operand.clear();
    }

    pub fn push_val(&mut self, value: Value) -> VmResult<()> {
        if self.operand.len() >= self.stack_size.max(1) + 256 {
            // Game scripts stay within the declared stack size; allow headroom but reject runaway stacks.
            return Err(VmError::runtime("STACK_OVERFLOW", "operand stack overflow"));
        }
        self.operand.push(StackVal::Val(value));
        Ok(())
    }

    pub fn push_lvalue(&mut self, lv: LValue) -> VmResult<()> {
        if self.operand.len() >= self.stack_size.max(1) + 256 {
            return Err(VmError::runtime("STACK_OVERFLOW", "operand stack overflow"));
        }
        self.operand.push(StackVal::LValue(lv));
        Ok(())
    }

    pub fn pop(&mut self) -> VmResult<StackVal> {
        self.operand
            .pop()
            .ok_or_else(|| VmError::runtime("STACK_UNDERFLOW", "operand stack underflow"))
    }

    pub fn peek(&self, depth: usize) -> VmResult<&StackVal> {
        let len = self.operand.len();
        if depth == 0 || depth > len {
            return Err(VmError::runtime("STACK_UNDERFLOW", "operand stack underflow"));
        }
        Ok(&self.operand[len - depth])
    }

    pub fn peek_top(&self) -> VmResult<&StackVal> {
        self.peek(1)
    }

    /// Destructive block pop (the game's `pop_n` / `adhoc_stack_peek`): returns the block's start.
    pub fn pop_block(&mut self, count: usize) -> VmResult<Vec<StackVal>> {
        if count > self.operand.len() {
            return Err(VmError::runtime("STACK_UNDERFLOW", "operand stack underflow"));
        }
        let start = self.operand.len() - count;
        Ok(self.operand.split_off(start))
    }
}

#[derive(Debug, Clone)]
pub struct CallFrame {
    pub code: Option<Rc<Code>>,
    pub scope: Option<ObjId>,
    pub pc: usize,
    pub stack: ValueStack,
    pub base_pc: usize,
    pub line: u32,
    pub result: Value,
    pub source: Option<String>,
    /// Active constructor result override for the caller frame (saved/restored
    /// across nested calls so a constructor frame returns its fresh instance).
    pub ctor_result: Option<Value>,
}

#[derive(Debug, Clone)]
pub enum ControlEntry {
    Frame(CallFrame),
    Scope { saved_scope: Option<ObjId> },
    Try { target: u32, saved_top: usize },
}

impl ControlEntry {
    pub fn is_frame(&self) -> bool {
        matches!(self, ControlEntry::Frame(_))
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum ThreadState {
    Ready,
    Running,
    Yielded,
    Breakpoint,
    Done,
    Returned,
    Error,
}

impl ThreadState {
    pub fn as_u32(self) -> u32 {
        match self {
            ThreadState::Ready => 3,
            ThreadState::Running => 3,
            ThreadState::Yielded | ThreadState::Breakpoint => 2,
            ThreadState::Done => 0,
            ThreadState::Returned => 1,
            ThreadState::Error => 2,
        }
    }

    pub fn name(self) -> &'static str {
        match self {
            ThreadState::Ready => "ready",
            ThreadState::Running => "running",
            ThreadState::Yielded => "yield",
            ThreadState::Breakpoint => "breakpoint",
            ThreadState::Done => "done",
            ThreadState::Returned => "returned",
            ThreadState::Error => "error",
        }
    }
}

#[derive(Debug, Clone)]
pub struct Thread {
    pub id: ThreadId,
    pub code: Option<Rc<Code>>,
    pub scope: Option<ObjId>,
    pub pc: usize,
    pub stack: ValueStack,
    pub root_stack: ValueStack,
    pub control: Vec<ControlEntry>,
    pub result: Value,
    pub ctor_result: Option<Value>,
    pub state: ThreadState,
    pub line: u32,
    pub call_depth: u32,
    pub base_pc: usize,
    pub error: Option<VmError>,
    pub pending_exception: Option<VmError>,
    pub source: Option<String>,
    pub instructions: u64,
    pub debug_flag: bool,
}

impl Thread {
    pub fn empty(id: ThreadId) -> Self {
        Thread {
            id,
            code: None,
            scope: None,
            pc: 0,
            stack: ValueStack::new(0, 0, 0, 1),
            root_stack: ValueStack::new(0, 0, 0, 1),
            control: Vec::new(),
            result: Value::Nil,
            ctor_result: None,
            state: ThreadState::Ready,
            line: 0,
            call_depth: 0,
            base_pc: 0,
            error: None,
            pending_exception: None,
            source: None,
            instructions: 0,
            debug_flag: false,
        }
    }

    pub fn new(id: ThreadId) -> Self {
        Self::empty(id)
    }

    pub fn is_alive(&self) -> bool {
        !matches!(self.state, ThreadState::Done | ThreadState::Error)
    }

    pub fn current_code(&self) -> Option<&Rc<Code>> {
        self.code.as_ref()
    }

    pub fn current_frame_def(&self) -> Option<&Rc<FrameDef>> {
        self.code.as_ref().map(|c| &c.frame)
    }

    /// Enter a code frame (the game's frame call helper): bind params/captured/rest, save caller.
    pub fn enter_code(
        &mut self,
        store: &mut ObjectStore,
        code: Rc<Code>,
        receiver: Option<Value>,
        args: &[Value],
    ) -> VmResult<()> {
        if self.call_depth as usize >= MAX_CALL_DEPTH {
            return Err(VmError::runtime(
                "CALL_DEPTH",
                format!("call depth exceeds limit {}", MAX_CALL_DEPTH),
            ));
        }
        let saved = CallFrame {
            code: self.code.clone(),
            scope: self.scope,
            pc: self.pc,
            stack: self.stack.clone(),
            base_pc: self.base_pc,
            line: self.line,
            result: self.result.clone(),
            source: self.source.clone(),
            ctor_result: self.ctor_result.take(),
        };
        self.control.push(ControlEntry::Frame(saved));

        let frame = code.frame.clone();
        let static_count = frame.static_count;
        let captured_count = frame.captured.len() as u32;
        let local_count = frame.local_count;
        let stack_size = frame.stack_size;
        if static_count > crate::adc::MAX_STATIC_COUNT
            || local_count > crate::adc::MAX_LOCAL_COUNT
            || stack_size > crate::adc::MAX_STACK_SIZE
            || frame.params.len() > crate::adc::MAX_PARAMS
            || frame.captured.len() > crate::adc::MAX_CAPTURED
            || (static_count as u64 + captured_count as u64 + local_count as u64)
                > (crate::adc::MAX_STATIC_COUNT as u64
                    + crate::adc::MAX_LOCAL_COUNT as u64
                    + crate::adc::MAX_CAPTURED as u64)
        {
            return Err(VmError::runtime(
                "BAD_FRAME",
                format!(
                    "frame storage exceeds limits (stack={}, local={}, static={}, params={}, captured={})",
                    stack_size,
                    local_count,
                    static_count,
                    frame.params.len(),
                    frame.captured.len()
                ),
            ));
        }
        let mut stack = ValueStack::new(static_count, captured_count, local_count, stack_size);

        // Local 0 (HInst field_0c, 0 in every shipped frame) is the receiver/self/frame holder.
        let receiver_value = receiver.unwrap_or(Value::Nil);
        stack.define_var(frame.unknown, receiver_value)?;

        // Bind formal parameters with defaults and rest semantics (vm_call_code 0x25edc8).
        let param_count = frame.params.len();
        if param_count > 0 {
            let last = param_count - 1;
            let default_at = |i: usize| -> Value {
                code.params_defaults.get(i).cloned().unwrap_or(Value::Nil)
            };
            if args.len() < param_count {
                for i in 0..args.len() {
                    stack.define_var(frame.params[i].index, args[i].clone())?;
                }
                for i in args.len()..last {
                    stack.define_var(frame.params[i].index, default_at(i))?;
                }
                if frame.has_rest {
                    let rest = Value::Object(store.new_array(Vec::new())?);
                    stack.define_var(frame.params[last].index, rest)?;
                } else {
                    stack.define_var(frame.params[last].index, default_at(last))?;
                }
            } else {
                for i in 0..last {
                    stack.define_var(frame.params[i].index, args[i].clone())?;
                }
                if frame.has_rest {
                    let rest_args: Vec<Value> = args[last..].to_vec();
                    let rest = Value::Object(store.new_array(rest_args)?);
                    stack.define_var(frame.params[last].index, rest)?;
                } else {
                    stack.define_var(frame.params[last].index, args[last].clone())?;
                }
            }
        }

        // Captured defaults (bound through captured local indexes, which are negative u32).
        for (i, cap) in frame.captured.iter().enumerate() {
            let value = code.captured_defaults.get(i).cloned().unwrap_or(Value::Nil);
            stack.define_var(cap.index, value)?;
        }

        self.code = Some(code.clone());
        self.scope = code.scope.or(self.scope);
        self.pc = 0;
        self.stack = stack;
        self.call_depth = self.call_depth.saturating_add(1);
        self.base_pc = self.control.len();
        self.result = Value::Nil;
        self.ctor_result = None;
        self.source = frame.source.clone().or_else(|| self.source.clone());
        self.line = 0;
        self.state = ThreadState::Running;
        Ok(())
    }
}

