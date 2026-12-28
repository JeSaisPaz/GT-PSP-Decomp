//! VM core: module loading, thread creation/stepping, control stack, scopes, calls and errors.

use std::collections::HashMap;
use std::rc::Rc;

use crate::adc::{FrameDef, Module, Operands};
use crate::error::{VmError, VmResult};
use crate::frame::{
    CallFrame, Code, ControlEntry, LValue, ModuleId, StackVal, Thread, ThreadId, ThreadState,
};
use crate::native::Host;
use crate::object::{Object, ObjectStore, ScopeKind};
use crate::opcodes::Opcode;
use crate::scheduler::{GroupOutcome, Scheduler};
use crate::trace::{canonical_graph, Trace, TraceEvent};
use crate::value::{ObjId, Value};

pub const DEFAULT_INSTRUCTION_BUDGET: u32 = 1_000_000;

#[derive(Debug, Clone, Default)]
pub struct VmConfig {
    pub trace: bool,
    pub trace_objects: bool,
}

/// A line of a script's source at which the host is told (`Host::on_breakpoint`).
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Breakpoint {
    pub id: u32,
    pub module: ModuleId,
    /// The file as the build names it (`main.ts`, and `scripts/lib/x.ts` for one it imports).
    pub source: String,
    pub line: u32,
}

pub struct Vm {
    pub store: ObjectStore,
    pub modules: Vec<Module>,
    pub threads: Vec<Thread>,
    pub root_scope: ObjId,
    /// Defining scope recorded when FUNCTION_DEFINE/METHOD_DEFINE executes, keyed
    /// by the frame definition allocation. Entry threads start in the function's
    /// defining module scope, matching HCode::scope in the game VM.
    frame_scopes: HashMap<usize, ObjId>,
    /// Pre-order index of each FrameDef within its module, used by route trace
    /// metadata (matches guest HCode tree walk order in route_trace.cpp).
    frame_indices: HashMap<usize, u32>,
    /// Source path associated with each module/root scope, used by HModule.load
    /// to resolve relative script names (for example `scripts/gt5m/Application.ad`).
    scope_sources: HashMap<ObjId, String>,
    breakpoints: Vec<Breakpoint>,
    next_breakpoint: u32,
    /// Where they stop: (frame definition allocation, instruction) to the breakpoint's id.
    stops: HashMap<(usize, usize), u32>,
    pub trace: Trace,
    pub scheduler: Scheduler,
    pub config: VmConfig,
    pub instructions_executed: u64,
    /// Deterministic count of VM execution slices (`run_loop` entries, i.e.
    /// step_thread/run_group slices and synchronous frame calls).
    pub steps: u64,
    pub native_calls: u64,
    pub allocations: u64,
    /// Deterministic diagnostic counters used by the calibrated cost model.
    pub calls: u64,
    pub binary_ops: u64,
    pub attr_ops: u64,
    pub string_bytes: u64,
    /// Maximum instructions a synchronous run (run_thread/re-entrant call) or
    /// default step_thread slice may execute before returning MAX_INSTRUCTIONS.
    pub step_budget: u32,
    budget_limit: Option<u64>,
    pub current_thread: Option<u32>,
    pub sync_depth: usize,
    pub max_string_bytes: u64,
    pub string_quota_used: u64,
}

/// The first instruction of each stretch of code on `line` of `source`, in `frame` and the functions in it.
fn line_starts(frame: &Rc<FrameDef>, source: &str, line: u32, found: &mut Vec<(usize, usize)>) {
    let mut file = frame.source.as_deref();
    let mut inside = false;
    for (pc, instr) in frame.instructions.iter().enumerate() {
        if let (Opcode::SourceFile, Operands::Symbol(name)) = (instr.op, &instr.operands) {
            file = Some(name);
            continue;
        }
        let here = instr.line == line && file == Some(source);
        if here && !inside {
            found.push((Rc::as_ptr(frame) as usize, pc));
        }
        inside = here;
        if let Some(child) = &instr.child {
            line_starts(child, source, line, found);
        }
    }
}

pub(crate) enum CallOutcome {
    Entered,
    Returned(Value),
}

impl Vm {
    pub fn new() -> Self {
        Self::with_config(VmConfig::default())
    }

    pub fn with_config(config: VmConfig) -> Self {
        let mut store = ObjectStore::new();
        let root_scope = store.alloc_initial(Object::Scope(crate::object::ScopeObj {
            kind: ScopeKind::Root,
            name: "<root>".to_string(),
            members: Vec::new(),
            parent: None,
            bases: Vec::new(),
            attributes: Vec::new(),
            track_attributes: false,
        }));
        // The EBOOT system root exposes the native Array class globally; shipped
        // scripts construct arrays with `Array()`. Model it as a builtin callable
        // on the VM root scope so direct fixtures do not need a game host.
        let array_builtin = store
            .new_builtin("Array", None)
            .expect("allocate built-in Array object");
        let _ = store.define_scope_member(root_scope, "Array", Value::Object(array_builtin));
        let mut trace = Trace::default();
        trace.enabled = config.trace;
        trace.trace_objects = config.trace_objects;
        Vm {
            store,
            modules: Vec::new(),
            threads: Vec::new(),
            root_scope,
            frame_scopes: HashMap::new(),
            frame_indices: HashMap::new(),
            scope_sources: HashMap::new(),
            breakpoints: Vec::new(),
            next_breakpoint: 1,
            stops: HashMap::new(),
            trace,
            scheduler: Scheduler::new(),
            config,
            instructions_executed: 0,
            steps: 0,
            native_calls: 0,
            allocations: 0,
            calls: 0,
            binary_ops: 0,
            attr_ops: 0,
            string_bytes: 0,
            step_budget: DEFAULT_INSTRUCTION_BUDGET,
            budget_limit: None,
            current_thread: None,
            sync_depth: 0,
            max_string_bytes: 16 * 1024 * 1024,
            string_quota_used: 0,
        }
    }

    pub fn set_string_quota(&mut self, max_bytes: u64) {
        self.max_string_bytes = max_bytes;
    }

    pub(crate) fn charge_string_bytes(&mut self, bytes: usize) -> VmResult<()> {
        if self.string_quota_used.saturating_add(bytes as u64) > self.max_string_bytes {
            return Err(VmError::runtime(
                "OUT_OF_MEMORY",
                format!("string byte quota exceeded ({} bytes)", self.max_string_bytes),
            ));
        }
        self.string_quota_used = self.string_quota_used.saturating_add(bytes as u64);
        Ok(())
    }

    /// Configure the synchronous/default instruction budget. 0 selects the
    /// finite default (never unbounded).
    pub fn set_step_budget(&mut self, budget: u32) {
        self.step_budget = if budget == 0 { DEFAULT_INSTRUCTION_BUDGET } else { budget };
    }

    pub fn effective_step_budget(&self) -> u32 {
        if self.step_budget == 0 { DEFAULT_INSTRUCTION_BUDGET } else { self.step_budget }
    }

    /// Reset deterministic benchmark/diagnostic counters without changing VM state.
    pub fn reset_stats(&mut self) {
        self.instructions_executed = 0;
        self.steps = 0;
        self.native_calls = 0;
        self.allocations = 0;
        self.calls = 0;
        self.binary_ops = 0;
        self.attr_ops = 0;
        self.string_bytes = 0;
    }

    /// Deterministic counters in the shape consumed by the G5 cost model.
    pub fn cost_counts(&self) -> crate::cost::CostCounts {
        let mut counts = crate::cost::CostCounts::new(
            self.instructions_executed,
            self.steps,
            self.native_calls,
            self.allocations,
        );
        counts.calls = self.calls;
        counts.binary_ops = self.binary_ops;
        counts.attr_ops = self.attr_ops;
        counts.string_bytes = self.string_bytes;
        counts
    }

    pub fn load_module(&mut self, module: Module) -> ModuleId {
        let id = self.modules.len();
        fn index_frame(frame: &Rc<FrameDef>, next: &mut u32, map: &mut HashMap<usize, u32>) {
            map.insert(Rc::as_ptr(frame) as usize, *next);
            for instr in &frame.instructions {
                if let Some(child) = &instr.child {
                    *next += 1;
                    index_frame(child, next, map);
                }
            }
        }
        let mut next = 0u32;
        index_frame(&module.root, &mut next, &mut self.frame_indices);
        self.modules.push(module);
        id
    }

    fn current_frame_index(&self, th: &Thread) -> u32 {
        th.code
            .as_ref()
            .map(|c| self.frame_indices.get(&(Rc::as_ptr(&c.frame) as usize)).copied().unwrap_or(0))
            .unwrap_or(0)
    }

    pub fn decode_and_load(&mut self, bytes: &[u8]) -> VmResult<ModuleId> {
        let module = crate::adc::decode_module(bytes)?;
        Ok(self.load_module(module))
    }

    /// Tells the host each time a run comes to `line` of `source` in `module`, in every function that has code on it.
    /// Answers the breakpoint's id: that of the one already there, if any.
    pub fn set_breakpoint(&mut self, module: ModuleId, source: &str, line: u32) -> VmResult<u32> {
        if let Some(there) = self.breakpoints.iter().find(|b| b.module == module && b.line == line && b.source == source) {
            return Ok(there.id);
        }
        let mut found = Vec::new();
        line_starts(&self.module(module)?.root, source, line, &mut found);
        if found.is_empty() {
            return Err(VmError::runtime("NO_CODE_ON_LINE", format!("{source}:{line} has no code to stop at")));
        }
        let id = self.next_breakpoint;
        self.next_breakpoint += 1;
        self.stops.extend(found.into_iter().map(|at| (at, id)));
        self.breakpoints.push(Breakpoint { id, module, source: source.to_string(), line });
        Ok(id)
    }

    /// Whether there was one with this id.
    pub fn clear_breakpoint(&mut self, id: u32) -> bool {
        let before = self.breakpoints.len();
        self.breakpoints.retain(|b| b.id != id);
        self.stops.retain(|_, stop| *stop != id);
        self.breakpoints.len() != before
    }

    pub fn breakpoints(&self) -> &[Breakpoint] {
        &self.breakpoints
    }

    pub fn current_thread_id(&self) -> u32 {
        self.current_thread.unwrap_or(0)
    }

    pub fn module(&self, id: ModuleId) -> VmResult<&Module> {
        self.modules.get(id).ok_or_else(|| VmError::runtime("BAD_MODULE", format!("no module {}", id)))
    }

    pub fn define_global(&mut self, name: &str, value: Value) -> VmResult<()> {
        self.store.define_scope_member(self.root_scope, name, value)
    }

    pub fn global(&self, name: &str) -> Option<Value> {
        self.store.scope_member(self.root_scope, name)
    }

    pub fn create_root_thread(&mut self, module: ModuleId) -> VmResult<ThreadId> {
        let root = self.module(module)?.root.clone();
        self.create_thread_from_frame(module, root, None, &[])
    }

    pub fn create_root_thread_with_args(&mut self, module: ModuleId, args: &[Value]) -> VmResult<ThreadId> {
        let root = self.module(module)?.root.clone();
        self.create_thread_from_frame(module, root, None, args)
    }

    /// Convenience for tests: find a named FUNCTION_DEFINE/METHOD_DEFINE child frame and start a thread.
    pub fn create_function_thread(&mut self, module: ModuleId, name: &str, args: &[Value]) -> VmResult<ThreadId> {
        let root = self.module(module)?.root.clone();
        let found = find_named_frame(&root, name)
            .ok_or_else(|| VmError::runtime("NO_FUNCTION", format!("function {} not found", name)))?;
        let (frame, is_method) = found;
        self.create_thread_from_frame(module, frame, Some(is_method), args)
    }

    fn create_thread_from_frame(
        &mut self,
        module: ModuleId,
        frame: Rc<FrameDef>,
        is_method: Option<bool>,
        args: &[Value],
    ) -> VmResult<ThreadId> {
        let scope = self.frame_scope(&frame);
        if let Some(source) = self.modules.get(module).and_then(|m| m.root.source.clone()) {
            self.scope_sources.entry(scope).or_insert(source);
        }
        let id = self.threads.len();
        let mut th = Thread::new(id);
        th.state = ThreadState::Ready;
        let mut code = Code::new(frame, Some(module));
        code.scope = Some(scope);
        code.is_method = is_method.unwrap_or(false);
        th.enter_code(&mut self.store, Rc::new(code), None, args)?;
        self.threads.push(th);
        Ok(id)
    }

    pub(crate) fn record_frame_scope(&mut self, frame: &Rc<FrameDef>, scope: ObjId) {
        self.frame_scopes.insert(Rc::as_ptr(frame) as usize, scope);
    }

    fn frame_scope(&self, frame: &Rc<FrameDef>) -> ObjId {
        self.frame_scopes
            .get(&(Rc::as_ptr(frame) as usize))
            .copied()
            .unwrap_or(self.root_scope)
    }

    pub fn thread(&self, id: ThreadId) -> VmResult<&Thread> {
        self.threads.get(id).ok_or_else(|| VmError::runtime("BAD_THREAD", format!("no thread {}", id)))
    }

    pub fn thread_state(&self, id: ThreadId) -> VmResult<ThreadState> {
        Ok(self.thread(id)?.state)
    }

    pub fn thread_result(&self, id: ThreadId) -> VmResult<Value> {
        Ok(self.thread(id)?.result.clone())
    }

    pub fn thread_source(&self, id: ThreadId) -> VmResult<Option<String>> {
        Ok(self.thread(id)?.source.clone())
    }

    pub fn resume_thread(&mut self, id: ThreadId) -> VmResult<()> {
        let th = self
            .threads
            .get_mut(id)
            .ok_or_else(|| VmError::runtime("BAD_THREAD", format!("no thread {}", id)))?;
        if matches!(th.state, ThreadState::Yielded | ThreadState::Breakpoint) {
            th.state = ThreadState::Running;
        }
        Ok(())
    }

    fn take_thread(&mut self, id: ThreadId) -> VmResult<Thread> {
        let slot = self
            .threads
            .get_mut(id)
            .ok_or_else(|| VmError::runtime("BAD_THREAD", format!("no thread {}", id)))?;
        Ok(std::mem::replace(slot, Thread::empty(id)))
    }

    fn put_thread(&mut self, th: Thread) {
        let id = th.id;
        if id < self.threads.len() {
            self.threads[id] = th;
        }
    }

    /// Step a thread by an instruction budget (0 uses the configured/default
    /// finite budget; a cut slice returns ThreadState::Running).
    pub fn step_thread(&mut self, id: ThreadId, budget: u32, host: &mut dyn Host) -> VmResult<ThreadState> {
        let effective = if budget == 0 { self.effective_step_budget() } else { budget };
        let mut th = self.take_thread(id)?;
        let res = self.run_loop(&mut th, effective, host);
        let state = th.state;
        self.put_thread(th);
        match res {
            Ok(()) => Ok(state),
            Err(err) => Err(err),
        }
    }

    /// Run a thread until it yields or finishes. Yields return the yielded result.
    /// Exceeding the configured instruction budget is a typed MAX_INSTRUCTIONS error.
    pub fn run_thread(&mut self, id: ThreadId, host: &mut dyn Host) -> VmResult<Value> {
        let budget = self.effective_step_budget();
        let state = self.step_thread(id, budget, host)?;
        match state {
            ThreadState::Running | ThreadState::Ready => {
                let err = VmError::runtime(
                    "MAX_INSTRUCTIONS",
                    format!("thread {} exceeded instruction budget {}", id, budget),
                );
                if let Some(th) = self.threads.get_mut(id) {
                    th.state = ThreadState::Error;
                    th.error = Some(err.clone());
                }
                Err(err)
            }
            ThreadState::Yielded | ThreadState::Breakpoint | ThreadState::Done | ThreadState::Returned => {
                Ok(self.thread_result(id)?)
            }
            ThreadState::Error => {
                let err = self
                    .thread(id)?
                    .error
                    .clone()
                    .unwrap_or_else(|| VmError::runtime("THREAD_ERROR", "thread failed"));
                Err(err)
            }
        }
    }

    /// Deterministic round-robin group run with per-slice instruction budgets.
    pub fn run_group(
        &mut self,
        threads: &[ThreadId],
        slice_budget: u32,
        max_slices: u32,
        host: &mut dyn Host,
    ) -> VmResult<GroupOutcome> {
        self.scheduler.clear();
        for t in threads {
            self.scheduler.enqueue(*t);
        }
        let mut results = Vec::new();
        let mut slices = 0u32;
        while slices < max_slices {
            let Some(tid) = self.scheduler.pop_next() else { break };
            slices += 1;
            let prev = self.thread_state(tid)?;
            if matches!(prev, ThreadState::Done | ThreadState::Returned | ThreadState::Error) {
                results.push((tid, self.thread_result(tid)?));
                continue;
            }
            let state = self.step_thread(tid, slice_budget.max(1), host)?;
            match state {
                ThreadState::Running | ThreadState::Ready => self.scheduler.push_back(tid),
                ThreadState::Yielded => {
                    self.trace.record(TraceEvent::ThreadTransition {
                        thread: tid,
                        from: "running",
                        to: "yield",
                    });
                    self.scheduler.push_back(tid);
                    self.resume_thread(tid)?;
                }
                ThreadState::Done | ThreadState::Returned => {
                    results.push((tid, self.thread_result(tid)?));
                }
                ThreadState::Error => {
                    let err = self
                        .thread(tid)?
                        .error
                        .clone()
                        .unwrap_or_else(|| VmError::runtime("THREAD_ERROR", "thread failed"));
                    return Err(err);
                }
                ThreadState::Breakpoint => {
                    self.trace.record(TraceEvent::ThreadTransition {
                        thread: tid,
                        from: "running",
                        to: "breakpoint",
                    });
                    self.scheduler.push_back(tid);
                    break;
                }
            }
        }
        let pending: Vec<ThreadId> = self.scheduler.queue().iter().copied().collect();
        Ok(GroupOutcome { results, pending, slices_used: slices })
    }

    pub(crate) fn run_loop(&mut self, th: &mut Thread, budget: u32, host: &mut dyn Host) -> VmResult<()> {
        if matches!(th.state, ThreadState::Done | ThreadState::Returned | ThreadState::Error | ThreadState::Yielded | ThreadState::Breakpoint) {
            return Ok(());
        }
        self.steps += 1;
        let effective = if budget == 0 { self.effective_step_budget() } else { budget };
        let prev_thread = self.current_thread.replace(th.id as u32);
        let prev_limit = self.budget_limit;
        let own_limit = self.instructions_executed.saturating_add(effective as u64);
        let limit = match prev_limit {
            Some(prev) => prev.min(own_limit),
            None => own_limit,
        };
        self.budget_limit = Some(limit);
        let res = self.run_loop_inner(th, effective, host);
        self.budget_limit = prev_limit;
        self.current_thread = prev_thread;
        res
    }

    fn run_loop_inner(&mut self, th: &mut Thread, budget: u32, host: &mut dyn Host) -> VmResult<()> {
        th.state = ThreadState::Running;
        let mut executed: u32 = 0;
        loop {
            if (budget > 0 && executed >= budget)
                || self
                    .budget_limit
                    .map(|limit| self.instructions_executed >= limit)
                    .unwrap_or(false)
            {
                th.state = ThreadState::Running;
                return Ok(());
            }
            if th.code.is_none() {
                th.state = ThreadState::Done;
                return Ok(());
            }
            let (frame_rc, pc_before) = {
                let code = th.code.as_ref().unwrap();
                let frame = code.frame.clone();
                if th.pc >= frame.instructions.len() {
                    let err = VmError::runtime("PC_OUT_OF_RANGE", format!("pc {} outside frame", th.pc))
                        .with_position(th.pc, th.line, code.name.clone());
                    return self.uncaught(th, err, host);
                }
                (frame, th.pc)
            };
            let instr = frame_rc.instructions[pc_before].clone();
            if instr.line != 0 && crate::opcodes::opcode_sets_line(instr.op) {
                th.line = instr.line;
            }
            if !self.stops.is_empty()
                && let Some(&id) = self.stops.get(&(Rc::as_ptr(&frame_rc) as usize, pc_before))
            {
                if host.on_breakpoint(id, th, self) {
                    th.state = ThreadState::Breakpoint;
                    return Ok(());
                }
            }
            th.pc = pc_before + 1;
            self.instructions_executed += 1;
            th.instructions += 1;
            executed += 1;
            if self.trace.enabled {
                let module = th.code.as_ref().and_then(|c| c.module).unwrap_or(0);
                let frame = self.current_frame_index(th);
                self.trace.record(TraceEvent::Instruction {
                    thread: th.id,
                    pc: pc_before,
                    line: th.line,
                    opcode: instr.op,
                    stack_depth: th.stack.operand.len(),
                    module,
                    frame,
                });
            }

            let result = self.exec_instr(th, &instr, host);
            if let Err(err) = result {
                let err = err.with_position(pc_before, th.line, th.code.as_ref().and_then(|c| c.name.clone()));
                if !self.raise_or_catch(th, err.clone(), host) {
                    self.trace.record(TraceEvent::Boundary { thread: th.id, kind: "error" });
                    th.state = ThreadState::Error;
                    th.error = Some(err.clone());
                    let _ = host.on_error(&err);
                    return Err(err);
                }
                continue;
            }

            match th.state {
                ThreadState::Running => continue,
                ThreadState::Ready => {
                    th.state = ThreadState::Running;
                    continue;
                }
                ThreadState::Yielded => {
                    self.state_event(th);
                    self.trace.record(TraceEvent::Boundary { thread: th.id, kind: "yield" });
                    return Ok(());
                }
                ThreadState::Done => {
                    self.process_state_zero(th);
                    match th.state {
                        ThreadState::Done => {
                            self.state_event(th);
                            self.trace.record(TraceEvent::Boundary { thread: th.id, kind: "completion" });
                            if self.trace.trace_objects && self.trace.enabled {
                                self.snapshot_graph(th);
                            }
                            return Ok(());
                        }
                        ThreadState::Running => continue,
                        _ => continue,
                    }
                }
                ThreadState::Returned => {
                    self.process_state_one(th);
                    match th.state {
                        ThreadState::Returned => {
                            self.state_event(th);
                            self.trace.record(TraceEvent::Boundary { thread: th.id, kind: "completion" });
                            if self.trace.trace_objects && self.trace.enabled {
                                self.snapshot_graph(th);
                            }
                            return Ok(());
                        }
                        ThreadState::Running => {
                            if th.code.is_some() {
                                continue;
                            }
                            th.state = ThreadState::Returned;
                            return Ok(());
                        }
                        _ => continue,
                    }
                }
                ThreadState::Breakpoint => return Ok(()),
                ThreadState::Error => {
                    let err = th
                        .error
                        .clone()
                        .unwrap_or_else(|| VmError::runtime("THREAD_ERROR", "thread failed"));
                    return Err(err);
                }
            }
        }
    }

    /// Re-entrant script call from a native callback (frame call helper): call a module entry
    /// function on the same VM/store, preserving scopes and results.
    pub fn call_function_sync(
        &mut self,
        host: &mut dyn Host,
        module: ModuleId,
        name: &str,
        receiver: Option<Value>,
        args: &[Value],
    ) -> VmResult<Value> {
        let root = self.module(module)?.root.clone();
        let (frame, is_method) = find_named_frame(&root, name)
            .ok_or_else(|| VmError::runtime("NO_FUNCTION", format!("function {} not found", name)))?;
        let scope = self.frame_scope(&frame);
        let mut code = Code::new(frame, Some(module));
        code.scope = Some(scope);
        code.name = Some(name.to_string());
        code.is_method = is_method;
        let fid = self.store.new_function(Rc::new(code), Some(name.to_string()), is_method)?;
        let callee = Value::Object(fid);
        self.call_value_sync(host, callee, receiver, args)
    }

    /// Re-entrant script method call from a native callback, preserving receiver/scope.
    pub fn call_method_sync(
        &mut self,
        host: &mut dyn Host,
        receiver: Value,
        name: &str,
        args: &[Value],
    ) -> VmResult<Value> {
        let callee = self.attr_get(&receiver, name, host)?;
        if matches!(callee, Value::Nil) {
            return Err(VmError::runtime("NO_METHOD", format!("method {} not found", name)));
        }
        let recv = if matches!(callee, Value::Object(id) if matches!(self.store.get(id), Ok(Object::BoundMethod{..}))) {
            None
        } else {
            Some(receiver)
        };
        self.call_value_sync(host, callee, recv, args)
    }

    /// Run a callable value synchronously on a temporary thread rooted on this VM.
    pub fn call_value_sync(
        &mut self,
        host: &mut dyn Host,
        callee: Value,
        receiver: Option<Value>,
        args: &[Value],
    ) -> VmResult<Value> {
        const MAX_REENTRANT_DEPTH: usize = 16;
        if self.sync_depth >= MAX_REENTRANT_DEPTH {
            return Err(VmError::runtime(
                "CALL_DEPTH",
                format!("re-entrant call depth exceeds limit {}", MAX_REENTRANT_DEPTH),
            ));
        }
        self.sync_depth += 1;
        let result = self.call_value_sync_inner(host, callee, receiver, args);
        self.sync_depth -= 1;
        result
    }

    fn call_value_sync_inner(
        &mut self,
        host: &mut dyn Host,
        callee: Value,
        receiver: Option<Value>,
        args: &[Value],
    ) -> VmResult<Value> {
        let mut th = Thread::new(self.threads.len());
        th.state = ThreadState::Ready;
        match self.call_value(&mut th, callee, args.to_vec(), receiver, host)? {
            CallOutcome::Returned(v) => return Ok(v),
            CallOutcome::Entered => {}
        }
        if th.state == ThreadState::Ready {
            th.state = ThreadState::Running;
        }
        let budget = self.effective_step_budget();
        self.run_loop(&mut th, budget, host)?;
        match th.state {
            ThreadState::Returned | ThreadState::Done | ThreadState::Yielded => Ok(th.result.clone()),
            ThreadState::Breakpoint => Err(VmError::runtime(
                "BREAKPOINT_REENTRANT",
                "a breakpoint cannot pause a script called inside a native",
            )),
            ThreadState::Error => Err(th
                .error
                .clone()
                .unwrap_or_else(|| VmError::runtime("THREAD_ERROR", "re-entrant call failed"))),
            ThreadState::Running => Err(VmError::runtime(
                "MAX_INSTRUCTIONS",
                format!("re-entrant call exceeded instruction budget {}", budget),
            )),
            _ => Err(VmError::runtime("THREAD_ERROR", "re-entrant call did not finish")),
        }
    }

    fn snapshot_graph(&mut self, th: &Thread) {
        let mut roots = vec![Value::Object(self.root_scope)];
        if let Value::Object(id) = &th.result {
            roots.push(Value::Object(*id));
        }
        let snap = canonical_graph(&self.store, &roots);
        self.trace.record(TraceEvent::ObjectGraph { snapshot: snap });
    }

    /// SET_STATE mode 0: unwind one control entry (scope/try or return-like frame pop).
    fn process_state_zero(&mut self, th: &mut Thread) {
        if th.control.is_empty() {
            th.state = if th.code.is_some() { ThreadState::Done } else { ThreadState::Done };
            th.code = None;
            return;
        }
        let entry = th.control.pop().unwrap();
        match entry {
            ControlEntry::Frame(saved) => {
                let finished_result = th.ctor_result.take().unwrap_or_else(|| th.result.clone());
                self.restore_frame(th, saved);
                th.result = finished_result;
                if th.code.is_some() {
                    th.state = ThreadState::Running;
                } else {
                    th.state = ThreadState::Done;
                }
            }
            ControlEntry::Scope { saved_scope } => {
                th.scope = saved_scope;
                th.state = if th.code.is_some() { ThreadState::Running } else { ThreadState::Done };
            }
            ControlEntry::Try { target, saved_top } => {
                // TryEntry::unwind (note 25): restore the stack and jump to the
                // catch-clause skipper at `target` on the normal block exit path.
                th.stack.operand.truncate(saved_top);
                th.pc = target as usize;
                th.state = if th.code.is_some() { ThreadState::Running } else { ThreadState::Done };
            }
        }
    }

    /// SET_STATE mode 1: return, unwinding scopes/trys until the caller frame and pushing the result.
    fn process_state_one(&mut self, th: &mut Thread) {
        loop {
            let Some(entry) = th.control.pop() else {
                th.state = ThreadState::Returned;
                return;
            };
            match entry {
                ControlEntry::Scope { saved_scope } => {
                    th.scope = saved_scope;
                }
                ControlEntry::Try { saved_top, .. } => {
                    // TryEntry::restore keeps the stack at the TRY_CATCH entry top.
                    th.stack.operand.truncate(saved_top);
                }
                ControlEntry::Frame(saved) => {
                    let value = th.ctor_result.take().unwrap_or_else(|| th.result.clone());
                    let has_caller = saved.code.is_some();
                    self.restore_frame(th, saved);
                    if let Err(err) = th.stack.push_val(value.clone()) {
                        th.error = Some(err.clone());
                        th.pending_exception = Some(err);
                        th.state = ThreadState::Error;
                        return;
                    }
                    th.result = Value::Nil;
                    if has_caller {
                        th.state = ThreadState::Running;
                        return;
                    }
                    th.result = value;
                    th.state = ThreadState::Returned;
                    return;
                }
            }
        }
    }

    fn restore_frame(&mut self, th: &mut Thread, saved: CallFrame) {
        th.code = saved.code;
        th.scope = saved.scope;
        th.pc = saved.pc;
        th.stack = saved.stack;
        th.base_pc = saved.base_pc;
        th.line = saved.line;
        th.result = saved.result;
        th.ctor_result = saved.ctor_result;
        th.source = saved.source;
        th.call_depth = th.call_depth.saturating_sub(1);
    }

    /// Raise or catch a VM error. Returns true if a TRY_CATCH entry caught it.
    pub(crate) fn raise_or_catch(&mut self, th: &mut Thread, err: VmError, host: &mut dyn Host) -> bool {
        let mut restored_frames = 0u32;
        while let Some(entry) = th.control.pop() {
            match entry {
                ControlEntry::Try { target, saved_top } => {
                    // Compiler try/catch layout (GTAdhocToolchain CompileTryStatement):
                    // target points at the catch-skipper JUMP, `target + 1` is a
                    // placeholder INT_CONST 0 (used with POP by empty catches), and
                    // the real catch body/prelude starts at `target + 2`. The caught
                    // value is pushed on the restored operand stack; the prelude
                    // (`VARIABLE_PUSH e; ASSIGN; VARIABLE_PUSH catch#0; ASSIGN_POP`)
                    // consumes it.
                    th.stack.operand.truncate(saved_top);
                    // Compiler bytecode always has the catch-skipper JUMP at `target`;
                    // malformed synthetic bytecode whose target is not a JUMP keeps the
                    // historical direct-target behavior (an unobservable path in game code).
                    let compiler_layout = th
                        .code
                        .as_ref()
                        .and_then(|c| c.frame.instructions.get(target as usize))
                        .map(|i| i.op == Opcode::Jump)
                        .unwrap_or(false);
                    let catch_pc = if compiler_layout { target as usize + 2 } else { target as usize };
                    th.pc = catch_pc;
                    let msg = err.message();
                    let _ = th.stack.push_val(Value::Exception(msg));
                    th.state = ThreadState::Running;
                    self.trace.record(TraceEvent::Error {
                        thread: th.id,
                        code: err.code().to_string(),
                        message: err.message(),
                        caught: true,
                        catch_pc: Some(catch_pc),
                    });
                    return true;
                }
                ControlEntry::Scope { saved_scope } => {
                    th.scope = saved_scope;
                }
                ControlEntry::Frame(saved) => {
                    let has_caller = saved.code.is_some();
                    self.restore_frame(th, saved);
                    restored_frames += 1;
                    if !has_caller {
                        break;
                    }
                }
            }
        }
        let _ = restored_frames;
        let _ = host;
        self.trace.record(TraceEvent::Error {
            thread: th.id,
            code: err.code().to_string(),
            message: err.message(),
            caught: false,
            catch_pc: None,
        });
        false
    }

    fn uncaught(&mut self, th: &mut Thread, err: VmError, host: &mut dyn Host) -> VmResult<()> {
        if self.raise_or_catch(th, err.clone(), host) {
            return Ok(());
        }
        th.state = ThreadState::Error;
        th.error = Some(err.clone());
        let _ = host.on_error(&err);
        Err(err)
    }

    // --- call helpers ---

    /// Gather attribute defaults for a class, base classes first so derived
    /// declarations override inherited ones. Compiled classes copy only declared
    /// `attribute` members; host/test-created scopes keep the legacy non-function copy.
    fn collect_class_defaults(&self, class: ObjId, visited: &mut Vec<ObjId>, out: &mut Vec<(String, Value)>) {
        if visited.contains(&class) {
            return;
        }
        visited.push(class);
        let scope = match self.store.get(class) {
            Ok(Object::Scope(s)) => s.clone(),
            _ => return,
        };
        for base in &scope.bases {
            self.collect_class_defaults(*base, visited, out);
        }
        let put = |out: &mut Vec<(String, Value)>, k: &str, v: Value| {
            if let Some(slot) = out.iter_mut().find(|(n, _)| n == k) {
                slot.1 = v;
            } else {
                out.push((k.to_string(), v));
            }
        };
        if scope.track_attributes {
            for name in &scope.attributes {
                if let Some((_, v)) = scope.members.iter().find(|(k, _)| k == name) {
                    put(out, name, v.clone());
                }
            }
        } else if scope.kind == ScopeKind::Class {
            for (k, v) in &scope.members {
                if matches!(v, Value::Object(fid) if matches!(self.store.get(*fid), Ok(Object::Function(_)))) {
                    continue;
                }
                put(out, k, v.clone());
            }
        }
    }

    fn current_receiver(&self, th: &Thread) -> Value {
        let idx = th.current_frame_def().map(|f| f.unknown).unwrap_or(0);
        th.stack.get_var(idx).unwrap_or(Value::Nil)
    }

    fn bind_method_value(&mut self, receiver: &Value, value: Value) -> VmResult<Value> {
        if let Value::Object(fid) = value {
            if let Ok(Object::Function(f)) = self.store.get(fid) {
                if f.is_method {
                    let b = self.store.new_bound_method(receiver.clone(), fid)?;
                    return Ok(Value::Object(b));
                }
            }
            Ok(Value::Object(fid))
        } else {
            Ok(value)
        }
    }

    pub(crate) fn bind_current_method(&mut self, th: &Thread, value: Value) -> VmResult<Value> {
        let recv = self.current_receiver(th);
        if matches!(recv, Value::Object(_)) {
            self.bind_method_value(&recv, value)
        } else {
            Ok(value)
        }
    }

    /// Resolve the compiler-emitted `__super__::member` chain inside a method:
    /// the base class comes from the method's defining class and the resolved
    /// method is bound to the current `self` receiver.
    pub(crate) fn try_resolve_super(
        &mut self,
        th: &Thread,
        path: &[String],
        host: &mut dyn Host,
    ) -> VmResult<Option<Value>> {
        if path.first().map(|s| s == "__super__").unwrap_or(false) != true {
            return Ok(None);
        }
        let class = th
            .code
            .as_ref()
            .and_then(|c| c.scope)
            .or_else(|| th.scope)
            .filter(|id| matches!(self.store.get(*id), Ok(Object::Scope(s)) if s.kind == ScopeKind::Class));
        let Some(class) = class else {
            return Ok(None);
        };
        let base = match self.store.get(class) {
            Ok(Object::Scope(s)) if s.kind == ScopeKind::Class => s.bases.first().copied(),
            _ => None,
        };
        let Some(base) = base else {
            return Ok(Some(Value::Nil));
        };
        let receiver = self.current_receiver(th);
        let mut value = Value::Object(base);
        if path.len() == 1 {
            return Ok(Some(value));
        }
        for seg in &path[1..] {
            value = self.attr_get(&value, seg, host)?;
        }
        let bound = self.bind_method_value(&receiver, value)?;
        Ok(Some(bound))
    }

    /// Unqualified variable path resolution first looks for a method on the
    /// current instance receiver (`self`), matching VARIABLE_EVAL 0x41cb4c.
    pub(crate) fn try_resolve_self_method(
        &mut self,
        th: &Thread,
        path: &[String],
        host: &mut dyn Host,
    ) -> VmResult<Option<Value>> {
        let _ = host;
        if path.is_empty() {
            return Ok(None);
        }
        let receiver = self.current_receiver(th);
        let Value::Object(rid) = &receiver else {
            return Ok(None);
        };
        if !matches!(self.store.get(*rid), Ok(Object::Instance(_))) {
            return Ok(None);
        }
        let Some((_, value)) = self.store.lookup_scope_chain(*rid, &path[0]) else {
            return Ok(None);
        };
        let is_method = matches!(&value, Value::Object(fid) if matches!(self.store.get(*fid), Ok(Object::Function(f)) if f.is_method));
        if !is_method {
            return Ok(None);
        }
        let bound = self.bind_method_value(&receiver, value)?;
        if path.len() == 1 {
            return Ok(Some(bound));
        }
        Ok(None)
    }

    pub(crate) fn call_value(
        &mut self,
        th: &mut Thread,
        callee: Value,
        args: Vec<Value>,
        receiver: Option<Value>,
        host: &mut dyn Host,
    ) -> VmResult<CallOutcome> {
        self.calls += 1;
        match callee {
            Value::Object(id) => {
                let obj = self.store.get(id)?.clone();
                match obj {
                    Object::Function(func) => {
                        let recv = receiver.or(if func.is_method { Some(Value::Nil) } else { None });
                        th.enter_code(&mut self.store, func.code.clone(), recv, &args)?;
                        Ok(CallOutcome::Entered)
                    }
                    Object::BoundMethod { receiver: bound, function } => {
                        let func = match self.store.get(function)? {
                            Object::Function(f) => f.clone(),
                            _ => return Err(VmError::runtime("NOT_CALLABLE", "bound method target is not a function")),
                        };
                        let recv = receiver.or(Some(bound));
                        th.enter_code(&mut self.store, func.code.clone(), recv, &args)?;
                        Ok(CallOutcome::Entered)
                    }
                    Object::BoundNative { receiver: bound, id: nid, name } => {
                        self.native_calls += 1;
                        let mut call_args = args;
                        let result = host.invoke_native_bound(nid, &name, bound, &mut call_args, self);
                        match result {
                            Ok(value) => {
                                self.trace.record(TraceEvent::NativeCall {
                                    thread: th.id,
                                    id: nid,
                                    name,
                                    args: call_args,
                                    result: value.clone(),
                                });
                                Ok(CallOutcome::Returned(value))
                            }
                            Err(err) => {
                                self.trace.record(TraceEvent::NativeCall {
                                    thread: th.id,
                                    id: nid,
                                    name,
                                    args: call_args,
                                    result: Value::Exception(err.message()),
                                });
                                Err(err)
                            }
                        }
                    }
                    Object::Native { id: nid, name } => {
                        self.native_calls += 1;
                        let mut call_args = args;
                        let result = host.invoke_native(nid, &name, &mut call_args, self);
                        match result {
                            Ok(value) => {
                                self.trace.record(TraceEvent::NativeCall {
                                    thread: th.id,
                                    id: nid,
                                    name,
                                    args: call_args,
                                    result: value.clone(),
                                });
                                Ok(CallOutcome::Returned(value))
                            }
                            Err(err) => {
                                self.trace.record(TraceEvent::NativeCall {
                                    thread: th.id,
                                    id: nid,
                                    name,
                                    args: call_args,
                                    result: Value::Exception(err.message()),
                                });
                                Err(err)
                            }
                        }
                    }
                    Object::Builtin { name, receiver: recv } => {
                        let result = self.call_builtin(th, host, &name, recv.as_deref(), &args)?;
                        Ok(CallOutcome::Returned(result))
                    }
                    Object::Scope(scope) if scope.kind == ScopeKind::Class => {
                        let mut fields = Vec::new();
                        let mut visited = Vec::new();
                        self.collect_class_defaults(id, &mut visited, &mut fields);
                        let inst = self.store.new_instance(Some(id), Some(scope.name.clone()), fields)?;
                        // Direct `ClassName(args)` calls construct an instance and
                        // run `__init__` with `self` = the new instance (shipped
                        // scripts use this, e.g. SingleRacePerformer(context, params)).
                        let init_code = match self.store.lookup_scope_chain(id, "__init__") {
                            Some((_, Value::Object(fid))) => match self.store.get(fid) {
                                Ok(Object::Function(f)) => Some(f.code.clone()),
                                _ => None,
                            },
                            _ => None,
                        };
                        if let Some(code) = init_code {
                            let recv = Value::Object(inst);
                            th.enter_code(&mut self.store, code, Some(recv.clone()), &args)?;
                            th.ctor_result = Some(recv);
                            Ok(CallOutcome::Entered)
                        } else {
                            Ok(CallOutcome::Returned(Value::Object(inst)))
                        }
                    }
                    _ => Err(VmError::runtime("NOT_CALLABLE", format!("object #{} is not callable", id))),
                }
            }
            Value::Nil => Err(VmError::assert_fault("HObject")),
            other => Err(VmError::runtime("NOT_CALLABLE", format!("{} is not callable", other.type_name()))),
        }
    }

    pub(crate) fn inherit_scope_source(&mut self, parent: ObjId, child: ObjId) {
        if let Some(source) = self.scope_sources.get(&parent).cloned() {
            self.scope_sources.entry(child).or_insert(source);
        }
    }

    /// HModule.load(name): resolve `name` relative to the receiver module's
    /// source directory, decode the ADCH012 container and execute its root frame
    /// with the receiver module scope. Top-level refs/definitions land in the
    /// receiver module (so `m.load("x"); m.entry()` resolves `entry`), matching
    /// Application.adc/bootstrap.adc and Module_load (0x00278194 -> 0x00299890).
    fn module_load_builtin(
        &mut self,
        _th: &mut Thread,
        host: &mut dyn Host,
        receiver: &Value,
        args: &[Value],
    ) -> VmResult<Value> {
        let Value::Object(scope_id) = receiver else {
            return Err(VmError::runtime("BAD_RECEIVER", "HModule.load receiver is not a module"));
        };
        if !matches!(self.store.get(*scope_id)?, Object::Scope(_)) {
            return Err(VmError::runtime("BAD_RECEIVER", "HModule.load receiver is not a module"));
        }
        let script = match args.first() {
            Some(Value::String(s)) | Some(Value::Symbol(s)) => s.clone(),
            Some(other) => self.store.display_value(other),
            None => return Err(VmError::runtime("BAD_ARG_COUNT", "HModule.load expects a script name")),
        };
        let mut filename = script.replace('\\', "/");
        // EBOOT Module.load (0x2992d8) appends `.adc` unless the path already
        // carries the expected extension and preserves absolute paths verbatim.
        if filename.ends_with(".ad") {
            filename.push('c');
        } else if !filename.ends_with(".adc") {
            filename.push_str(".adc");
        }
        let source = self.scope_sources.get(scope_id).cloned().unwrap_or_default();
        let dir = source
            .rsplit_once('/')
            .map(|(d, _)| format!("{}/", d))
            .unwrap_or_default();
        let mut candidates = Vec::new();
        if filename.starts_with('/') {
            // Absolute paths go to the host unchanged; the host decides whether
            // the direct-fixture or mounted VFS context can resolve them.
            candidates.push(filename.clone());
        } else {
            if !dir.is_empty() {
                candidates.push(format!("{}{}", dir, filename));
            }
            candidates.push(filename.clone());
        }
        let mut loaded_bytes = None;
        for candidate in &candidates {
            if let Some(bytes) = host.load_module(candidate) {
                loaded_bytes = Some((candidate.clone(), bytes));
                break;
            }
        }
        let Some((loaded_path, bytes)) = loaded_bytes else {
            // Missing modules are a false return from Module.load, not an
            // exception (the caller stores the boolean result).
            return Ok(Value::Bool(false));
        };
        let module = crate::adc::decode_module(&bytes)?;
        let root_instructions = module.root.instructions.len();
        let module_id = self.load_module(module);
        if root_instructions == 0 {
            // EBOOT checks HInst::instr vector non-empty before executing;
            // zero-instruction code yields false without running.
            return Ok(Value::Bool(false));
        }
        if let Some(src) = self.modules[module_id].root.source.clone() {
            self.scope_sources.insert(*scope_id, src);
        } else if let Some(root_path) = loaded_path.strip_suffix(".adc") {
            self.scope_sources.insert(*scope_id, format!("{}.ad", root_path));
        }
        let root = self.modules[module_id].root.clone();
        self.record_frame_scope(&root, *scope_id);
        let mut code = Code::new(root, Some(module_id));
        code.scope = Some(*scope_id);
        let mut sub = Thread::new(self.threads.len());
        sub.state = ThreadState::Ready;
        sub.enter_code(&mut self.store, Rc::new(code), Some(receiver.clone()), &[])?;
        let budget = self.effective_step_budget();
        self.run_loop(&mut sub, budget, host)?;
        match sub.state {
            ThreadState::Returned | ThreadState::Done => Ok(Value::Bool(true)),
            ThreadState::Breakpoint => Err(VmError::runtime(
                "BREAKPOINT_REENTRANT",
                "a breakpoint cannot pause a module loaded inside a native",
            )),
            ThreadState::Error => Err(sub
                .error
                .clone()
                .unwrap_or_else(|| VmError::runtime("THREAD_ERROR", "loaded module failed"))),
            _ => Err(VmError::runtime(
                "MODULE_YIELDED",
                format!("loaded module {} did not finish synchronously", script),
            )),
        }
    }

    pub(crate) fn call_builtin(
        &mut self,
        th: &mut Thread,
        host: &mut dyn Host,
        name: &str,
        receiver: Option<&Value>,
        args: &[Value],
    ) -> VmResult<Value> {
        let recv = receiver.cloned().unwrap_or(Value::Nil);
        match name {
            "load" => self.module_load_builtin(th, host, &recv, args),
            "clearStatic" => Ok(Value::Nil),
            "defined" => {
                let member = args.first().map(|v| match v {
                    Value::String(s) | Value::Symbol(s) => s.clone(),
                    other => self.store.display_value(other),
                });
                let present = if let (Value::Object(id), Some(key)) = (&recv, member) {
                    match self.store.get(*id)? {
                        Object::Scope(s) => s.members.iter().any(|(k, _)| k == &key),
                        Object::Instance(inst) => inst.fields.iter().any(|(k, _)| k == &key),
                        _ => false,
                    }
                } else {
                    false
                };
                Ok(Value::Bool(present))
            }
            "defineStatic" => {
                let Value::Object(id) = recv else {
                    return Err(VmError::runtime("TYPE_ERROR", "defineStatic on non-module"));
                };
                if !matches!(self.store.get(id)?, Object::Scope(_)) {
                    return Err(VmError::runtime("TYPE_ERROR", "defineStatic on non-module"));
                }
                let key = args.first().map(|v| match v {
                    Value::String(s) | Value::Symbol(s) => s.clone(),
                    other => self.store.display_value(other),
                });
                if let Some(key) = key {
                    let value = args.get(1).cloned().unwrap_or(Value::Nil);
                    self.store.define_scope_member(id, &key, value)?;
                }
                Ok(Value::Nil)
            }
            "toString" => {
                let out = self.store.display_value(&recv);
                self.charge_string_bytes(out.len())?;
                Ok(Value::String(out))
            }
            // Object interface primitives (EBOOT 0x00276614): every HValue supplies
            // these methods; the concrete vtbl converts the underlying payload.
            "toFloat" => Ok(Value::Float(recv.as_float())),
            "toDouble" => Ok(Value::Double(recv.as_double())),
            "toInt" => Ok(Value::Int(recv.as_int())),
            "toLong" => Ok(Value::Long(recv.as_long())),
            "toULong" => Ok(Value::ULong(recv.as_ulong())),
            "toUInt" => Ok(Value::UInt(recv.as_int() as u32)),
            "toBool" => Ok(Value::Bool(recv.to_bool())),
            "toByte" => Ok(Value::Int((recv.as_int() as i8) as i32)),
            "toShort" => Ok(Value::Int((recv.as_int() as i16) as i32)),
            "toUByte" => Ok(Value::Int((recv.as_int() as u8) as i32)),
            "toUShort" => Ok(Value::Int((recv.as_int() as u16) as i32)),
            "toSymbol" => Ok(Value::Symbol(recv.scalar_text())),
            // Object.getObjectAttribute (0x0027358c): HValue's base method
            // returns an empty/nil attribute; containers look up a member.
            "getObjectAttribute" => {
                let key = args.first().map(|v| v.scalar_text()).unwrap_or_default();
                let value = match &recv {
                    Value::Object(id) => match self.store.get(*id)? {
                        Object::Map(_) => self
                            .store
                            .map_get(*id, &Value::String(key.clone()))?
                            .unwrap_or(Value::Nil),
                        Object::Scope(s) => {
                            let _ = s;
                            self.store.lookup_scope_chain(*id, &key).map(|(_, v)| v).unwrap_or(Value::Nil)
                        }
                        Object::Instance(inst) => inst
                            .fields
                            .iter()
                            .find(|(k, _)| k == &key)
                            .map(|(_, v)| v.clone())
                            .unwrap_or(Value::Nil),
                        _ => Value::Nil,
                    },
                    _ => Value::Nil,
                };
                Ok(value)
            }
            "Array" => self.make_array_value(args.to_vec()),
            "format" => {
                // EBOOT HString::format native (0x00268fc0): no arguments returns nil
                // without touching the result, regardless of the format text.
                if args.is_empty() {
                    return Ok(Value::Nil);
                }
                let template = match &recv {
                    Value::String(s) | Value::Symbol(s) => s.clone(),
                    _ => {
                        return Err(VmError::runtime("UNKNOWN_METHOD", "unknown builtin method format"));
                    }
                };
                let out = format_string(&template, args, &self.store)?;
                self.charge_string_bytes(out.len())?;
                Ok(Value::String(out))
            }
            "push" => {
                if let Value::Object(id) = recv {
                    if args.is_empty() {
                        return Err(VmError::runtime("BAD_ARG_COUNT", "push expects 1 argument"));
                    }
                    self.store.array_push(id, args[0].clone())?;
                    return Ok(Value::Nil);
                }
                Err(VmError::runtime("TYPE_ERROR", "push on non-array"))
            }
            "pop" => {
                if let Value::Object(id) = recv {
                    if let Object::Array(items) = self.store.get_mut(id)? {
                        return Ok(items.pop().unwrap_or(Value::Nil));
                    }
                }
                Err(VmError::runtime("TYPE_ERROR", "pop on non-array"))
            }
            "shift" => {
                if std::env::var_os("GT_RUST_BUILTIN_DEBUG").is_some() {
                    eprintln!("builtin shift recv={:?}", recv);
                }
                if let Value::Object(id) = recv {
                    if let Object::Array(items) = self.store.get_mut(id)? {
                        if std::env::var_os("GT_RUST_BUILTIN_DEBUG").is_some() {
                            eprintln!("  before len={} ", items.len());
                        }
                        return if items.is_empty() {
                            Ok(Value::Nil)
                        } else {
                            Ok(items.remove(0))
                        };
                    }
                }
                Err(VmError::runtime("TYPE_ERROR", "shift on non-array"))
            }
            "iterator" => {
                if let Value::Object(id) = recv {
                    if let Object::Array(items) = self.store.get(id)? {
                        let snapshot = items.clone();
                        if std::env::var_os("GT_RUST_BUILTIN_DEBUG").is_some() {
                            eprintln!("builtin iterator snapshot len={}", snapshot.len());
                        }
                        let it = self.store.new_iterator(snapshot)?;
                        return Ok(Value::Object(it));
                    }
                }
                Err(VmError::runtime("TYPE_ERROR", "iterator on non-array"))
            }
            "fetch_next" => {
                if let Value::Object(id) = recv {
                    if let Object::Iterator { items, next, current } = self.store.get_mut(id)? {
                        if std::env::var_os("GT_RUST_BUILTIN_DEBUG").is_some() {
                            eprintln!("builtin fetch_next next={} len={}", *next, items.len());
                        }
                        if *next < items.len() {
                            *current = Some(items[*next].clone());
                            *next += 1;
                            return Ok(Value::Bool(true));
                        }
                        return Ok(Value::Bool(false));
                    }
                }
                Err(VmError::runtime("TYPE_ERROR", "fetch_next on non-iterator"))
            }
            "split" => {
                let text = self.display_string(&recv);
                let sep = args.first().map(|v| self.display_string(v)).unwrap_or_default();
                let pieces: Vec<Value> = if sep.is_empty() {
                    text.chars().map(|c| Value::String(c.to_string())).collect()
                } else {
                    text.split(&sep).map(|s| Value::String(s.to_string())).collect()
                };
                let arr = self.store.new_array(pieces)?;
                return Ok(Value::Object(arr));
            }
            "beginsWith" | "startsWith" | "endsWith" => {
                let text = self.display_string(&recv);
                let needle = args.first().map(|v| self.display_string(v)).unwrap_or_default();
                let result = if name == "endsWith" {
                    text.ends_with(&needle)
                } else {
                    text.starts_with(&needle)
                };
                return Ok(Value::Bool(result));
            }
            "at" => {
                if let Value::Object(id) = recv {
                    let idx = args.first().map(|v| v.as_int()).unwrap_or(0);
                    if idx < 0 {
                        return Ok(Value::Nil);
                    }
                    return self.store.array_get(id, idx as usize);
                }
                Err(VmError::runtime("TYPE_ERROR", "at on non-array"))
            }
            "join" => {
                if let Value::Object(id) = recv {
                    let sep = args.first().map(|v| self.store.display_value(v)).unwrap_or_default();
                    if let Object::Array(items) = self.store.get(id)? {
                        let parts: Vec<String> = items.iter().map(|v| self.store.display_value(v)).collect();
                        let out = parts.join(&sep);
                        self.charge_string_bytes(out.len())?;
                        return Ok(Value::String(out));
                    }
                }
                Err(VmError::runtime("TYPE_ERROR", "join on non-array"))
            }
            "has" | "contains" => {
                if let Value::Object(id) = recv {
                    let key = args.first().cloned().unwrap_or(Value::Nil);
                    match self.store.get(id)? {
                        Object::Map(_) => {
                            return Ok(Value::Bool(self.store.map_get(id, &key)?.is_some()));
                        }
                        Object::Array(items) => {
                            return Ok(Value::Bool(items.iter().any(|v| v == &key)));
                        }
                        _ => {}
                    }
                }
                Ok(Value::Bool(false))
            }
            "get" => {
                if let Value::Object(id) = recv {
                    let key = args.first().cloned().unwrap_or(Value::Nil);
                    if let Ok(Object::Map(_)) = self.store.get(id) {
                        return Ok(self.store.map_get(id, &key)?.unwrap_or(Value::Nil));
                    }
                }
                Ok(Value::Nil)
            }
            "set" => {
                if let Value::Object(id) = recv {
                    let key = args.first().cloned().unwrap_or(Value::Nil);
                    let val = args.get(1).cloned().unwrap_or(Value::Nil);
                    if let Ok(Object::Map(_)) = self.store.get(id) {
                        self.store.map_insert(id, key, val)?;
                        return Ok(Value::Nil);
                    }
                }
                Err(VmError::runtime("TYPE_ERROR", "set on non-map"))
            }
            "toUpperCase" => {
                let out = self.display_string(&recv).to_uppercase();
                self.charge_string_bytes(out.len())?;
                Ok(Value::String(out))
            }
            "toLowerCase" => {
                let out = self.display_string(&recv).to_lowercase();
                self.charge_string_bytes(out.len())?;
                Ok(Value::String(out))
            }
            "charAt" => {
                let s = self.display_string(&recv);
                let idx = args.first().map(|v| v.as_int()).unwrap_or(0);
                if idx < 0 {
                    return Ok(Value::String(String::new()));
                }
                let out: String = s.chars().nth(idx as usize).map(|c| c.to_string()).unwrap_or_default();
                self.charge_string_bytes(out.len())?;
                Ok(Value::String(out))
            }
            "substring" => {
                let s = self.display_string(&recv);
                let chars: Vec<char> = s.chars().collect();
                let a = args.first().map(|v| v.as_int()).unwrap_or(0).max(0) as usize;
                let b = args.get(1).map(|v| v.as_int()).unwrap_or(chars.len() as i32).max(0) as usize;
                let (start, end) = if a <= b { (a, b) } else { (b, a) };
                let start = start.min(chars.len());
                let end = end.min(chars.len());
                let out: String = chars[start..end].iter().collect();
                self.charge_string_bytes(out.len())?;
                Ok(Value::String(out))
            }
            "indexOf" => {
                let s = self.display_string(&recv);
                let needle = args.first().map(|v| self.display_string(v)).unwrap_or_default();
                let char_idx = match s.find(&needle) {
                    Some(pos) => s[..pos].chars().count() as i32,
                    None => -1,
                };
                Ok(Value::Int(char_idx))
            }
            "concat" => {
                let mut s = self.display_string(&recv);
                for a in args {
                    s.push_str(&self.display_string(a));
                }
                self.charge_string_bytes(s.len())?;
                Ok(Value::String(s))
            }
            _ => Err(VmError::runtime("UNKNOWN_METHOD", format!("unknown builtin method {}", name))),
        }
    }

    fn display_string(&self, v: &Value) -> String {
        match v {
            Value::String(s) | Value::Symbol(s) => s.clone(),
            other => self.store.display_value(other),
        }
    }

    // --- attribute/element/lvalue access ---

    pub fn attr_get(&mut self, target: &Value, name: &str, host: &mut dyn Host) -> VmResult<Value> {
        match target {
            Value::Object(id) => {
                let obj = self.store.get(*id)?.clone();
                match obj {
                    Object::Array(items) => {
                        if name == "length" || name == "size" {
                            return Ok(Value::Int(items.len() as i32));
                        }
                        if name == "iterator" {
                            let snapshot = items.clone();
                            let it = self.store.new_iterator(snapshot)?;
                            return Ok(Value::Object(it));
                        }
                        let b = self.store.new_builtin(name, Some(target.clone()))?;
                        Ok(Value::Object(b))
                    }
                    Object::Iterator { .. } => {
                        if name == "fetch_next" {
                            let fetched = if let Object::Iterator { items, next, current } =
                                self.store.get_mut(*id)?
                            {
                                if *next < items.len() {
                                    *current = Some(items[*next].clone());
                                    *next += 1;
                                    true
                                } else {
                                    false
                                }
                            } else {
                                false
                            };
                            return Ok(Value::Bool(fetched));
                        }
                        let b = self.store.new_builtin(name, Some(target.clone()))?;
                        Ok(Value::Object(b))
                    }
                    Object::Map(entries) => {
                        if name == "length" || name == "size" {
                            return Ok(Value::Int(entries.len() as i32));
                        }
                        // Attribute access on a map is field access (object literals
                        // compile to map constants and read fields with ATTRIBUTE_EVAL).
                        if let Some((_, value)) =
                            entries.iter().find(|(k, _)| matches!(k, Value::String(s) | Value::Symbol(s) if s == name))
                        {
                            return Ok(value.clone());
                        }
                        let b = self.store.new_builtin(name, Some(target.clone()))?;
                        Ok(Value::Object(b))
                    }
                    Object::Scope(scope) => {
                        if let Some((_, value)) = self.store.lookup_scope_chain(*id, name) {
                            return Ok(value);
                        }
                        if scope.kind != ScopeKind::Class
                            && matches!(name, "load" | "clearStatic" | "defined" | "defineStatic")
                        {
                            let b = self.store.new_builtin(name, Some(target.clone()))?;
                            return Ok(Value::Object(b));
                        }
                        let qualified = format!("{}::{}", scope.name, name);
                        if scope.kind != ScopeKind::Root {
                            if let Some(nid) = host.resolve_native_member(&scope.name, name) {
                                let obj = self.store.native_object(nid, &qualified)?;
                                return Ok(Value::Object(obj));
                            }
                        }
                        if let Some(nid) = host.resolve_native(name) {
                            let obj = self.store.native_object(nid, name)?;
                            return Ok(Value::Object(obj));
                        }
                        Ok(Value::Nil)
                    }
                    Object::Instance(inst) => {
                        if let Some((_, v)) = inst.fields.iter().find(|(k, _)| k == name) {
                            return self.maybe_bind_method(*id, v.clone());
                        }
                        if let Some(class) = inst.class {
                            if let Some((owner, v)) = self.store.lookup_scope_chain(class, name) {
                                let _ = owner;
                                return self.maybe_bind_method(*id, v);
                            }
                        }
                        if let Some(class_name) = inst.class_name.clone() {
                            if let Some(nid) = host.resolve_native_member(&class_name, name) {
                                let qualified = format!("{}::{}", class_name, name);
                                let bound = self.store.new_bound_native(target.clone(), nid, qualified)?;
                                return Ok(Value::Object(bound));
                            }
                        }
                        if let Some(nid) = host.resolve_native(name) {
                            let obj = self.store.native_object(nid, name)?;
                            return Ok(Value::Object(obj));
                        }
                        Ok(Value::Nil)
                    }
                    Object::Function(_) | Object::BoundMethod { .. } => {
                        let b = self.store.new_builtin(name, Some(target.clone()))?;
                        Ok(Value::Object(b))
                    }
                    Object::Native { name: native_name, .. } => {
                        // A native binding resolved for an imported module or
                        // native class acts as a namespace: attribute access
                        // resolves the exported qualified name through the host.
                        if let Some(nid) = host.resolve_native_member(&native_name, name) {
                            let qualified = format!("{}::{}", native_name, name);
                            let obj = self.store.native_object(nid, &qualified)?;
                            return Ok(Value::Object(obj));
                        }
                        if let Some(nid) = host.resolve_native(name) {
                            let obj = self.store.native_object(nid, name)?;
                            return Ok(Value::Object(obj));
                        }
                        let b = self.store.new_builtin(name, Some(target.clone()))?;
                        Ok(Value::Object(b))
                    }
                    Object::Builtin { .. } => {
                        let b = self.store.new_builtin(name, Some(target.clone()))?;
                        Ok(Value::Object(b))
                    }
                    _ => Ok(Value::Nil),
                }
            }
            Value::String(s) | Value::Symbol(s) => {
                if name == "length" {
                    return Ok(Value::Int(s.chars().count() as i32));
                }
                let b = self.store.new_builtin(name, Some(target.clone()))?;
                Ok(Value::Object(b))
            }
            Value::Nil => Err(VmError::assert_fault("HObject")),
            _ => {
                let b = self.store.new_builtin(name, Some(target.clone()))?;
                Ok(Value::Object(b))
            }
        }
    }

    fn maybe_bind_method(&mut self, receiver: ObjId, value: Value) -> VmResult<Value> {
        if let Value::Object(fid) = value {
            if let Ok(Object::Function(f)) = self.store.get(fid) {
                if f.is_method {
                    return Ok(Value::Object(self.store.new_bound_method(Value::Object(receiver), fid)?));
                }
            }
            Ok(Value::Object(fid))
        } else {
            Ok(value)
        }
    }

    pub fn attr_set(&mut self, target: &Value, name: &str, value: Value) -> VmResult<()> {
        match target {
            Value::Object(id) => match self.store.get(*id)? {
                Object::Scope(_) | Object::Instance(_) => self.store.set_attr(*id, name, value),
                Object::Map(_) => self.store.map_insert(*id, Value::String(name.to_string()), value),
                _ => Err(VmError::runtime("TYPE_ERROR", format!("attribute assignment on {}", self.store.kind_name(*id)))),
            },
            Value::Nil => Err(VmError::assert_fault("HObject")),
            other => Err(VmError::runtime("TYPE_ERROR", format!("attribute assignment on {}", other.type_name()))),
        }
    }

    pub(crate) fn read_lvalue(&mut self, th: &Thread, lv: &LValue, host: &mut dyn Host) -> VmResult<Value> {
        match lv {
            LValue::Slot(i) => th
                .stack
                .slots
                .get(*i)
                .cloned()
                .ok_or_else(|| VmError::runtime("BAD_SLOT", format!("slot {} out of range", i))),
            LValue::Member { target, name } => self.attr_get(target, name, host),
            LValue::Element { target, key } => self.store.element_get(target, key),
            LValue::Assert { symbol } => Err(VmError::assert_fault(symbol)),
        }
    }

    pub(crate) fn write_lvalue(&mut self, th: &mut Thread, lv: &LValue, value: Value) -> VmResult<()> {
        match lv {
            LValue::Slot(i) => {
                let slot = th
                    .stack
                    .slots
                    .get_mut(*i)
                    .ok_or_else(|| VmError::runtime("BAD_SLOT", format!("slot {} out of range", i)))?;
                *slot = value;
                Ok(())
            }
            LValue::Member { target, name } => {
                let t = target.clone();
                let n = name.clone();
                self.attr_set(&t, &n, value)
            }
            LValue::Element { target, key } => {
                let t = target.clone();
                let k = key.clone();
                self.store.element_set(&t, &k, value)
            }
            LValue::Assert { symbol } => Err(VmError::assert_fault(symbol)),
        }
    }

    /// Resolve a VARIABLE_PUSH multi-symbol target without synthesizing missing
    /// members/modules. Unresolved targets push a deferred assert-target accessor
    /// (`HValue`) that faults only when read/written at the using instruction.
    pub(crate) fn resolve_push_chain(
        &mut self,
        th: &Thread,
        path: &[String],
        host: &mut dyn Host,
    ) -> VmResult<LValue> {
        const UNRESOLVED: LValue = LValue::Assert { symbol: "HValue" };
        if path.is_empty() {
            return Ok(UNRESOLVED);
        }
        let scope = th.scope.unwrap_or(self.root_scope);
        let first = &path[0];
        let Some((owner, first_value)) = self.store.lookup_scope_chain(scope, first) else {
            return Ok(UNRESOLVED);
        };
        if path.len() == 1 {
            return Ok(LValue::Member { target: Value::Object(owner), name: first.clone() });
        }
        let mut value = first_value;
        for (i, seg) in path.iter().enumerate().skip(1) {
            let next_is_last = i == path.len() - 1;
            let current_obj = match &value {
                Value::Object(id) => *id,
                _ => return Ok(UNRESOLVED),
            };
            let exists = match self.store.get(current_obj)? {
                Object::Scope(s) => s.members.iter().any(|(k, _)| k == seg),
                Object::Instance(inst) => inst.fields.iter().any(|(k, _)| k == seg),
                Object::Map(_) => true,
                _ => false,
            };
            if !exists && !matches!(self.store.get(current_obj)?, Object::Map(_)) {
                // Native module fields (for example bootstrap's menu::ScreenWidth)
                // are assignable even when our shadow module scope has not yet
                // materialized the member.
                if next_is_last {
                    if let Ok(Object::Scope(s)) = self.store.get(current_obj) {
                        if s.kind == ScopeKind::Module
                            && host.resolve_native_member(&s.name, seg).is_some()
                        {
                            return Ok(LValue::Member {
                                target: Value::Object(current_obj),
                                name: seg.clone(),
                            });
                        }
                    }
                }
                return Ok(UNRESOLVED);
            }
            if next_is_last {
                return Ok(LValue::Member { target: Value::Object(current_obj), name: seg.clone() });
            }
            value = self.attr_get(&Value::Object(current_obj), seg, host)?;
        }
        Ok(UNRESOLVED)
    }

    pub(crate) fn read_stackval(&mut self, th: &Thread, sv: &StackVal, host: &mut dyn Host) -> VmResult<Value> {
        match sv {
            StackVal::Val(v) => Ok(v.clone()),
            StackVal::LValue(lv) => self.read_lvalue(th, lv, host),
        }
    }

    pub(crate) fn chain_path(syms: &[String]) -> Vec<String> {
        let mut best: Option<Vec<String>> = None;
        for sym in syms {
            if sym.contains("::") {
                let parts: Vec<String> = sym.split("::").filter(|s| !s.is_empty()).map(|s| s.to_string()).collect();
                if best.as_ref().map(|b| parts.len() > b.len()).unwrap_or(true) {
                    best = Some(parts);
                }
            }
        }
        if let Some(b) = best {
            return b;
        }
        let mut out = Vec::new();
        for sym in syms {
            if out.last() != Some(sym) {
                out.push(sym.clone());
            }
        }
        out
    }

    /// Resolve a multi-symbol chain to a member lvalue (or a host native value).
    /// `strict` is set for VARIABLE_EVAL: unresolved globals/qualified paths must
    /// report the EBOOT release assert (`HValue`) at this instruction instead of
    /// synthesizing nil members and continuing.
    pub(crate) fn resolve_chain(
        &mut self,
        th: &Thread,
        path: &[String],
        host: &mut dyn Host,
        strict: bool,
    ) -> VmResult<Result<LValue, Value>> {
        if path.is_empty() {
            return if strict {
                Err(VmError::assert_fault("HValue"))
            } else {
                Err(VmError::runtime("BAD_VARIABLE", "empty variable path"))
            };
        }
        let scope = th.scope.unwrap_or(self.root_scope);
        let first = &path[0];
        if path.len() == 1 && first == "__module__" {
            let module_scope = if matches!(self.store.get(scope), Ok(Object::Scope(_))) {
                scope
            } else {
                self.root_scope
            };
            return Ok(Err(Value::Object(module_scope)));
        }
        let found = self.store.lookup_scope_chain(scope, first);
        let mut found_by_name = false;
        let (mut owner, mut value) = if let Some((owner, value)) = found {
            (Some(owner), value)
        } else {
            // Maybe a module anywhere in the store with this name.
            match self.store.find_scope_by_name(first) {
                Some(id) => {
                    found_by_name = true;
                    (Some(id), Value::Object(id))
                }
                None => (None, Value::Nil),
            }
        };

        if path.len() == 1 && owner.is_none() {
            if let Some(nid) = host.resolve_native(first) {
                let obj = self.store.native_object(nid, first)?;
                return Ok(Err(Value::Object(obj)));
            }
            if strict {
                return Err(VmError::assert_fault("HValue"));
            }
            // Define the member on the current scope (module member spec default).
            let scope_obj = if matches!(self.store.get(scope), Ok(Object::Scope(_))) {
                scope
            } else {
                self.root_scope
            };
            self.store.define_scope_member(scope_obj, first, Value::Nil)?;
            return Ok(Ok(LValue::Member { target: Value::Object(scope_obj), name: first.clone() }));
        }

        if path.len() == 1 && strict && found_by_name {
            return Ok(Err(Value::Object(owner.unwrap())));
        }

        if path.len() == 1 {
            if let Some(owner_id) = owner {
                return Ok(Ok(LValue::Member { target: Value::Object(owner_id), name: first.clone() }));
            }
        }

        // Walk intermediate segments.
        for (i, seg) in path.iter().enumerate().skip(1) {
            let next_is_last = i == path.len() - 1;
            let current_obj = match &value {
                Value::Object(id) => *id,
                Value::Nil => {
                    if strict {
                        return Err(VmError::assert_fault("HValue"));
                    }
                    // Missing intermediate: create a nested module scope on the owner if we have one.
                    if let Some(owner_id) = owner {
                        let child = self.store.new_scope(ScopeKind::Module, seg.clone(), Some(owner_id))?;
                        self.store.define_scope_member(owner_id, seg, Value::Object(child))?;
                        owner = Some(child);
                        value = Value::Object(child);
                        if next_is_last {
                            return Ok(Ok(LValue::Member { target: value, name: seg.clone() }));
                        }
                        continue;
                    } else {
                        return Err(VmError::runtime("BAD_VARIABLE", format!("cannot resolve {}", path.join("::"))));
                    }
                }
                other => {
                    if strict {
                        return Err(VmError::assert_fault("HValue"));
                    }
                    return Err(VmError::runtime(
                        "TYPE_ERROR",
                        format!("cannot resolve {} on {}", seg, other.type_name()),
                    ))
                }
            };
            if next_is_last {
                let (exists, native_ns) = match self.store.get(current_obj)? {
                    Object::Scope(s) => (
                        s.members.iter().any(|(k, _)| k == seg),
                        Some(s.name.clone()),
                    ),
                    Object::Instance(inst) => (
                        inst.fields.iter().any(|(k, _)| k == seg),
                        inst.class_name.clone(),
                    ),
                    Object::Native { name, .. } => (false, Some(name.clone())),
                    _ => (false, None),
                };
                if !exists && strict {
                    if let Some(ns) = native_ns {
                        if let Some(nid) = host.resolve_native_member(&ns, seg) {
                            let qualified = format!("{}::{}", ns, seg);
                            let obj = self.store.native_object(nid, &qualified)?;
                            return Ok(Err(Value::Object(obj)));
                        }
                    }
                    // EBOOT VARIABLE_EVAL resolves the base module/scope and
                    // wraps a missing final member in a nil accessor; reading
                    // it yields Nil without asserting HValue (observed on
                    // menu::MRaceDisplayFace/menu::MRenderControl, which live
                    // in gtmenu and resolve to nil when registered via menu).
                    // Missing first/intermediate components still assert
                    // HValue below and above.
                }
                if !exists && !strict && matches!(self.store.get(current_obj)?, Object::Scope(_)) {
                    self.store.define_scope_member(current_obj, seg, Value::Nil)?;
                }
                return Ok(Ok(LValue::Member {
                    target: Value::Object(current_obj),
                    name: seg.clone(),
                }));
            }
            let next_val = self.attr_get(&Value::Object(current_obj), seg, host)?;
            owner = Some(current_obj);
            value = next_val;
        }
        if strict {
            Err(VmError::assert_fault("HValue"))
        } else {
            Err(VmError::runtime("BAD_VARIABLE", format!("cannot resolve {}", path.join("::"))))
        }
    }

    pub(crate) fn make_code(
        &mut self,
        th: &mut Thread,
        frame: Rc<FrameDef>,
        name: Option<String>,
        is_method: bool,
        host: &mut dyn Host,
        pop_captured: bool,
        pop_params: bool,
    ) -> VmResult<Rc<Code>> {
        let mut code = Code::new(frame.clone(), th.code.as_ref().and_then(|c| c.module));
        code.scope = th.scope;
        code.name = name;
        code.is_method = is_method;
        if pop_captured && !frame.captured.is_empty() {
            let block = th.stack.pop_block(frame.captured.len())?;
            let mut vals = Vec::with_capacity(block.len());
            for sv in &block {
                vals.push(self.read_stackval(th, sv, host)?);
            }
            code.captured_defaults = vals;
        }
        if pop_params && !frame.params.is_empty() {
            let block = th.stack.pop_block(frame.params.len())?;
            let mut vals = Vec::with_capacity(block.len());
            for sv in &block {
                vals.push(self.read_stackval(th, sv, host)?);
            }
            code.params_defaults = vals;
        }
        Ok(Rc::new(code))
    }

    pub(crate) fn state_event(&mut self, th: &Thread) {
        if !self.trace.enabled {
            return;
        }
        let state = th.state.name();
        self.trace.record(TraceEvent::State {
            thread: th.id,
            state,
            pc: th.pc,
            line: th.line,
            call_depth: th.call_depth,
            base_pc: th.base_pc,
            result: th.result.clone(),
        });
    }
}

impl Default for Vm {
    fn default() -> Self {
        Self::new()
    }
}

fn find_named_frame(root: &Rc<FrameDef>, name: &str) -> Option<(Rc<FrameDef>, bool)> {
    for instr in &root.instructions {
        if matches!(instr.op, Opcode::FunctionDefine | Opcode::MethodDefine) {
            if let crate::adc::Operands::Named(n) = &instr.operands {
                if n == name {
                    if let Some(child) = &instr.child {
                        return Some((child.clone(), instr.op == Opcode::MethodDefine));
                    }
                }
            }
        }
        if let Some(child) = &instr.child {
            if let Some(found) = find_named_frame(child, name) {
                return Some(found);
            }
        }
    }
    None
}

// --- HString::format (EBOOT 0x00268fc0 / formatter 0x0029a8e8) -----------------
// The game formatter is a small printf-like engine. Parsing follows the EBOOT
// handler: flags, width/`*`, precision/`.*`, length (`h`, `l`, `ll`, `L`) and
// conversions `d i u o x X p c s f e E g G t`; `%%` emits `%`; an unknown
// conversion drops only its `%` and rescans the remaining text literally.
// Arguments are read left to right; missing or nil arguments read as 0 / empty.

const FORMAT_FLAG_LEFT: u32 = 0x1;
const FORMAT_FLAG_PLUS: u32 = 0x2;
const FORMAT_FLAG_ZERO: u32 = 0x4;
const FORMAT_FLAG_SPACE: u32 = 0x8;
const FORMAT_FLAG_HASH: u32 = 0x10;

const FORMAT_MAX_FIELD: usize = 1024 * 1024;
const FORMAT_MAX_PRECISION: usize = 4096;

fn format_string(template: &str, args: &[Value], store: &ObjectStore) -> VmResult<String> {
    let bytes = template.as_bytes();
    let mut out = String::new();
    let mut pos = 0usize;
    let mut ai = 0usize;

    while pos < bytes.len() {
        let Some(rel) = bytes[pos..].iter().position(|&b| b == b'%') else {
            out.push_str(&template[pos..]);
            break;
        };
        let pct = pos + rel;
        out.push_str(&template[pos..pct]);
        if pct + 1 >= bytes.len() {
            // A trailing '%' is dropped (unknown conversion at end of string).
            break;
        }
        if bytes[pct + 1] == b'%' {
            out.push('%');
            pos = pct + 2;
            continue;
        }

        let spec_start = pct + 1;
        let mut j = spec_start;
        let mut flags = 0u32;
        while j < bytes.len() {
            match bytes[j] {
                b' ' => flags |= FORMAT_FLAG_SPACE,
                b'#' => flags |= FORMAT_FLAG_HASH,
                b'+' => flags |= FORMAT_FLAG_PLUS,
                b'-' => flags |= FORMAT_FLAG_LEFT,
                b'0' => flags |= FORMAT_FLAG_ZERO,
                _ => break,
            }
            j += 1;
        }

        let mut width = 0usize;
        if j < bytes.len() && bytes[j].is_ascii_digit() {
            let (w, next) = parse_format_uint(bytes, j, FORMAT_MAX_FIELD)?;
            width = w;
            j = next;
        } else if j < bytes.len() && bytes[j] == b'*' {
            let raw = fmt_to_u32(args.get(ai)) as i32;
            ai += 1;
            if raw < 0 {
                // EBOOT 0x0029aa8c sets the '+' flag (0x2), not '-', on negative `*` width.
                flags |= FORMAT_FLAG_PLUS;
                let mag = (raw as i64).unsigned_abs() as usize;
                if mag > FORMAT_MAX_FIELD {
                    return Err(VmError::runtime("BAD_FORMAT", "format width is too large"));
                }
                width = mag;
            } else {
                width = raw as usize;
            }
            j += 1;
        }

        let mut precision: Option<usize> = None;
        if j < bytes.len() && bytes[j] == b'.' {
            j += 1;
            if j < bytes.len() && bytes[j].is_ascii_digit() {
                let (p, next) = parse_format_uint(bytes, j, FORMAT_MAX_PRECISION)?;
                precision = Some(p);
                j = next;
            } else if j < bytes.len() && bytes[j] == b'*' {
                let raw = fmt_to_u32(args.get(ai)) as i32;
                ai += 1;
                precision = Some(if raw < 0 { 0 } else { raw as usize });
                j += 1;
            } else {
                precision = Some(0);
            }
        }

        let mut length = 0u8;
        if j < bytes.len() {
            match bytes[j] {
                b'L' => {
                    length = 3;
                    j += 1;
                }
                b'h' => {
                    length = 1;
                    j += 1;
                }
                b'l' => {
                    if j + 1 < bytes.len() && bytes[j + 1] == b'l' {
                        length = 3;
                        j += 2;
                    } else {
                        length = 2;
                        j += 1;
                    }
                }
                _ => {}
            }
        }

        if j >= bytes.len() {
            pos = spec_start;
            continue;
        }
        let conv = bytes[j];
        let next_pos = j + 1;
        let (rendered, consumed) = match conv {
            b'd' | b'i' => {
                let arg = args.get(ai);
                ai += 1;
                (render_decimal(arg, length, precision, width, flags), true)
            }
            b'u' => {
                let arg = args.get(ai);
                ai += 1;
                (render_unsigned_decimal(arg, length, precision, width, flags), true)
            }
            b'o' | b'x' | b'X' | b'p' => {
                let arg = args.get(ai);
                ai += 1;
                let rendered = if conv == b'p' {
                    flags |= FORMAT_FLAG_HASH;
                    render_radix(arg, 0, 16, b'x', precision, width, flags, true)
                } else {
                    let base = if conv == b'o' { 8 } else { 16 };
                    let upper = conv == b'X';
                    render_radix(arg, length, base, if upper { b'X' } else { b'x' }, precision, width, flags, false)
                };
                (rendered, true)
            }
            b'c' => {
                let arg = args.get(ai);
                ai += 1;
                let b = (fmt_to_u32(arg) & 0xff) as u8;
                (char::from(b).to_string(), true)
            }
            b's' => {
                let arg = args.get(ai);
                ai += 1;
                let mut s = format_to_string(arg, store);
                if let Some(p) = precision {
                    s = truncate_string_bytes(&s, p);
                }
                (pad_output(None, "", 0, &s, width, flags), true)
            }
            b't' => {
                let arg = args.get(ai);
                ai += 1;
                let s = match precision {
                    Some(p) if p >= 1 => render_fixed_t(arg, length, p, width, flags),
                    _ => render_decimal(arg, length, precision, width, flags),
                };
                (s, true)
            }
            b'f' => {
                let arg = args.get(ai);
                ai += 1;
                let v = fmt_to_f64(arg);
                let p = precision.unwrap_or(6);
                let mut body = format_fixed_abs(v.abs(), p);
                if p == 0 && (flags & FORMAT_FLAG_HASH) != 0 {
                    body.push('.');
                }
                (pad_output(float_sign(v, flags), "", 0, &body, width, flags), true)
            }
            b'e' | b'E' => {
                let arg = args.get(ai);
                ai += 1;
                let v = fmt_to_f64(arg);
                let p = precision.unwrap_or(6);
                let body = format_scientific_abs(v.abs(), p, conv == b'E', (flags & FORMAT_FLAG_HASH) != 0, false);
                (pad_output(float_sign(v, flags), "", 0, &body, width, flags), true)
            }
            b'g' | b'G' => {
                // EBOOT's `%g` stays in the fixed branch for ordinary values:
                // precision N means N fractional digits (like `%.Nf`), default 6.
                let arg = args.get(ai);
                ai += 1;
                let v = fmt_to_f64(arg);
                let p = match precision {
                    Some(p) if p >= 1 => p,
                    _ => 6,
                };
                let mut body = format_fixed_abs(v.abs(), p);
                if p == 0 && (flags & FORMAT_FLAG_HASH) != 0 {
                    body.push('.');
                }
                (pad_output(float_sign(v, flags), "", 0, &body, width, flags), true)
            }
            _ => {
                // Unknown conversion: the EBOOT formatter leaves the '%' out and
                // rescans the whole spec text after it as literal text.
                (String::new(), false)
            }
        };
        if consumed {
            out.push_str(&rendered);
            pos = next_pos;
        } else {
            pos = spec_start;
        }
    }
    Ok(out)
}

fn parse_format_uint(bytes: &[u8], mut j: usize, limit: usize) -> VmResult<(usize, usize)> {
    let mut v = 0usize;
    while j < bytes.len() && bytes[j].is_ascii_digit() {
        v = v.saturating_mul(10).saturating_add((bytes[j] - b'0') as usize);
        if v > limit {
            return Err(VmError::runtime("BAD_FORMAT", "format width/precision is too large"));
        }
        j += 1;
    }
    Ok((v, j))
}

fn truncate_string_bytes(s: &str, limit: usize) -> String {
    if s.len() <= limit {
        return s.to_string();
    }
    String::from_utf8_lossy(&s.as_bytes()[..limit]).into_owned()
}

fn pad_output(
    sign: Option<char>,
    prefix: &str,
    precision_zeros: usize,
    body: &str,
    width: usize,
    flags: u32,
) -> String {
    let sign_len = usize::from(sign.is_some());
    let total = sign_len + prefix.len() + precision_zeros + body.len();
    let mut zeros = precision_zeros;
    let mut left_spaces = 0usize;
    let mut right_spaces = 0usize;
    if width > total {
        let pad = width - total;
        if (flags & FORMAT_FLAG_ZERO) != 0 {
            zeros += pad;
        } else if (flags & FORMAT_FLAG_LEFT) != 0 {
            right_spaces = pad;
        } else {
            left_spaces = pad;
        }
    }
    let mut out = String::with_capacity(total + left_spaces + right_spaces);
    for _ in 0..left_spaces {
        out.push(' ');
    }
    if let Some(c) = sign {
        out.push(c);
    }
    out.push_str(prefix);
    for _ in 0..zeros {
        out.push('0');
    }
    out.push_str(body);
    for _ in 0..right_spaces {
        out.push(' ');
    }
    out
}

fn signed_and_unsigned(arg: Option<&Value>, length: u8) -> (i64, u64) {
    match length {
        0 => {
            let raw = fmt_to_u32(arg);
            (raw as i32 as i64, raw as u64)
        }
        1 => {
            let raw = fmt_to_u32(arg);
            (raw as i32 as i64, (raw & 0xffff) as u64)
        }
        _ => {
            let s = fmt_to_i64(arg);
            (s, s as u64)
        }
    }
}

fn sign_for_signed(negative: bool, flags: u32) -> Option<char> {
    if negative {
        Some('-')
    } else if (flags & FORMAT_FLAG_PLUS) != 0 {
        Some('+')
    } else if (flags & FORMAT_FLAG_SPACE) != 0 {
        Some(' ')
    } else {
        None
    }
}

fn render_decimal(
    arg: Option<&Value>,
    length: u8,
    precision: Option<usize>,
    width: usize,
    flags: u32,
) -> String {
    let (signed, unsigned_bits) = signed_and_unsigned(arg, length);
    let negative = signed < 0;
    let magnitude = if negative { signed.wrapping_neg() as u64 } else { unsigned_bits };
    let body = magnitude.to_string();
    let mut extra_zeros = 0usize;
    if let Some(p) = precision {
        if body.len() < p {
            extra_zeros = p - body.len();
        }
    }
    let sign = sign_for_signed(negative, flags);
    pad_output(sign, "", extra_zeros, &body, width, flags)
}

fn render_unsigned_decimal(
    arg: Option<&Value>,
    length: u8,
    precision: Option<usize>,
    width: usize,
    flags: u32,
) -> String {
    let (_, unsigned_bits) = signed_and_unsigned(arg, length);
    let body = unsigned_bits.to_string();
    let extra_zeros = precision.map(|p| p.saturating_sub(body.len())).unwrap_or(0);
    pad_output(None, "", extra_zeros, &body, width, flags)
}

fn render_radix(
    arg: Option<&Value>,
    length: u8,
    base: u32,
    letter: u8,
    precision: Option<usize>,
    width: usize,
    flags: u32,
    pointer: bool,
) -> String {
    let magnitude = if pointer {
        fmt_to_u32(arg) as u64
    } else {
        let (_, unsigned_bits) = signed_and_unsigned(arg, length);
        unsigned_bits
    };
    let body = radix_digits(magnitude, base, letter);
    let mut prefix = "";
    if (flags & FORMAT_FLAG_HASH) != 0 {
        if base == 16 {
            prefix = if letter == b'X' { "0X" } else { "0x" };
        } else if base == 8 {
            prefix = "0";
        }
    }
    let extra_zeros = precision.map(|p| p.saturating_sub(body.len())).unwrap_or(0);
    pad_output(None, prefix, extra_zeros, &body, width, flags)
}

fn radix_digits(mut value: u64, base: u32, letter: u8) -> String {
    if value == 0 {
        return "0".to_string();
    }
    let digits = if letter == b'X' {
        b"0123456789ABCDEF"
    } else {
        b"0123456789abcdef"
    };
    let mut buf = Vec::new();
    while value != 0 {
        let digit = (value % base as u64) as usize;
        buf.push(digits[digit]);
        value /= base as u64;
    }
    buf.reverse();
    String::from_utf8(buf).unwrap_or_default()
}

fn render_fixed_t(arg: Option<&Value>, length: u8, precision: usize, width: usize, flags: u32) -> String {
    let (signed, unsigned_bits) = signed_and_unsigned(arg, length);
    let negative = signed < 0;
    let magnitude = if negative { signed.wrapping_neg() as u64 } else { unsigned_bits };
    let mut digits = magnitude.to_string();
    let want_digits = precision.saturating_add(1);
    if digits.len() < want_digits {
        let mut padded = String::with_capacity(want_digits);
        for _ in 0..(want_digits - digits.len()) {
            padded.push('0');
        }
        padded.push_str(&digits);
        digits = padded;
    }
    let split = digits.len().saturating_sub(precision);
    let body = format!("{}.{}", &digits[..split], &digits[split..]);
    let sign = sign_for_signed(negative, flags);
    pad_output(sign, "", 0, &body, width, flags)
}

fn float_sign(v: f64, flags: u32) -> Option<char> {
    if v.is_sign_negative() {
        Some('-')
    } else if (flags & FORMAT_FLAG_PLUS) != 0 {
        Some('+')
    } else if (flags & FORMAT_FLAG_SPACE) != 0 {
        Some(' ')
    } else {
        None
    }
}

/// The EBOOT formatter's decimal power table (0x48fd10): 10^k as a double,
/// generated by repeated multiplication / division by 10 from 1.0. The
/// accumulated rounding in these entries is observable in the game's output
/// (for example `%.1t`/`%f` of 1.5 truncates through 1.499999...).
fn game_pow10(k: i32) -> f64 {
    if k >= 0 {
        let mut v = 1.0f64;
        for _ in 0..k {
            v *= 10.0;
        }
        v
    } else {
        let mut v = 1.0f64;
        for _ in 0..(-k) {
            v /= 10.0;
        }
        v
    }
}

/// Normalized (exponent, 53-bit mantissa) of a double's absolute value.
fn double_norm_mantissa(bits: u64) -> (i32, u64) {
    let exp_bits = ((bits >> 52) & 0x7ff) as i32;
    let frac = bits & ((1u64 << 52) - 1);
    let mant = if exp_bits == 0 { frac } else { (1u64 << 52) | frac };
    (exp_bits, mant)
}

/// Fixed-point rendering through the EBOOT 0x0029a8e8 digit loop:
/// 64-bit normalized mantissa division by the 10^k table. It deliberately
/// truncates and preserves the table's accumulated approximation error.
fn format_fixed_abs(x: f64, precision: usize) -> String {
    if x.is_nan() {
        return "nan".to_string();
    }
    if x.is_infinite() {
        return "inf".to_string();
    }
    if precision > FORMAT_MAX_PRECISION {
        return format!("{:.*}", precision, x);
    }
    if x == 0.0 {
        if precision == 0 {
            return "0".to_string();
        }
        let mut out = String::with_capacity(precision + 2);
        out.push_str("0.");
        for _ in 0..precision {
            out.push('0');
        }
        return out;
    }

    let bits = x.to_bits();
    let (mut exp_cur, mut rem) = double_norm_mantissa(bits);
    if rem == 0 {
        if precision == 0 {
            return "0".to_string();
        }
        let mut out = String::with_capacity(precision + 2);
        out.push_str("0.");
        for _ in 0..precision {
            out.push('0');
        }
        return out;
    }

    // Decimal exponent floor(log10(x)); the game finds it by binary-searching
    // the same power table.
    let sci = format!("{:e}", x);
    let mut exp10 = sci
        .rfind(['e', 'E'])
        .and_then(|p| sci[p + 1..].parse::<i32>().ok())
        .unwrap_or(0);
    // floor(log10) for values < 1 is negative (Rust's {:e} already formats as
    // 1.xxx e-1 etc., so the parsed exponent is the floor).
    let mut point_pos: usize;
    let digits_count: usize;
    if exp10 < 0 {
        exp10 = 0;
        point_pos = 1;
        digits_count = precision.saturating_add(1);
    } else {
        point_pos = (exp10 as usize).saturating_add(1);
        digits_count = precision.saturating_add(1).saturating_add(exp10 as usize);
    }
    if precision == 0 {
        // The game's trailing-zero arithmetic assumes a decimal point; handle
        // integer-only fixed output as all digits written before the point.
        point_pos = digits_count;
    }

    let mut table_10 = game_pow10(exp10);
    let mut bytes: Vec<u8> = Vec::with_capacity(digits_count + 1);
    let mut idx = 0usize;
    let mut last_sig = 0usize;
    for _ in 0..digits_count {
        let pbits = table_10.to_bits();
        let (d_exp, d_mant) = double_norm_mantissa(pbits);
        let mut q = 0u64;
        if d_mant != 0 {
            let diff = exp_cur - d_exp;
            if diff >= 0 {
                let shifted = if diff >= 128 { 0u128 } else { (rem as u128) << (diff as u32) };
                q = (shifted / d_mant as u128) as u64;
                rem = (shifted % d_mant as u128) as u64;
                exp_cur = d_exp;
                while rem != 0 && rem < (1u64 << 52) {
                    rem <<= 1;
                    exp_cur -= 1;
                }
            }
        }
        // EBOOT inserts the decimal point immediately before the digit whose
        // output index equals point_pos.
        if idx == point_pos {
            bytes.push(b'.');
            idx += 1;
            last_sig = point_pos;
        }
        bytes.push(b'0' + (q.min(15) as u8));
        idx += 1;
        if q != 0 {
            last_sig = idx;
        }
        table_10 /= 10.0;
    }

    let mut last = last_sig;
    if precision != 0 {
        if point_pos == last {
            last += 1;
        }
        let desired = precision + exp10 as usize + 2;
        let trailing = desired.saturating_sub(last);
        let mut out = String::with_capacity(last + trailing);
        if last > bytes.len() {
            out.push_str(&String::from_utf8_lossy(&bytes));
        } else {
            out.push_str(&String::from_utf8_lossy(&bytes[..last]));
        }
        for _ in 0..trailing {
            out.push('0');
        }
        out
    } else {
        let mut out = String::from_utf8_lossy(&bytes[..digits_count.min(bytes.len())]).into_owned();
        // Integer-only output: digits are already complete; strip a leading
        // zero that the loop emits for values below one (not reachable here).
        if out.len() > 1 && out.starts_with('0') {
            out.remove(0);
        }
        out
    }
}

fn format_fixed_signed(x: f64, precision: usize) -> String {
    let sign = if x.is_sign_negative() { "-" } else { "" };
    format!("{}{}", sign, format_fixed_abs(x.abs(), precision))
}

fn format_scientific_abs(
    x: f64,
    frac_digits: usize,
    upper: bool,
    hash: bool,
    strip_zeros: bool,
) -> String {
    if x.is_nan() {
        return "nan".to_string();
    }
    if x.is_infinite() {
        return "inf".to_string();
    }
    let mut exp10 = 0i32;
    if x != 0.0 {
        // Decimal exponent from the shortest scientific rendering (no log10 error).
        let sci = format!("{:e}", x);
        if let Some(ep) = sci.rfind(['e', 'E']) {
            exp10 = sci[ep + 1..].parse::<i32>().unwrap_or(0);
        }
    }
    let mut mantissa = if x == 0.0 {
        0.0
    } else {
        x / 10f64.powi(exp10)
    };
    if mantissa >= 10.0 {
        mantissa /= 10.0;
        exp10 += 1;
    } else if mantissa > 0.0 && mantissa < 1.0 {
        mantissa *= 10.0;
        exp10 -= 1;
    }
    let mut body = format_fixed_abs(mantissa, frac_digits);
    if strip_zeros && body.contains('.') {
        while body.ends_with('0') {
            body.pop();
        }
        if body.ends_with('.') && !hash {
            body.pop();
        }
    }
    if frac_digits == 0 && hash && !body.contains('.') {
        body.push('.');
    }
    let e = if upper { 'E' } else { 'e' };
    let sign = if exp10 < 0 { '-' } else { '+' };
    format!("{}{}{}{:02}", body, e, sign, exp10.unsigned_abs())
}


fn format_to_string(arg: Option<&Value>, store: &ObjectStore) -> String {
    match arg {
        None | Some(Value::Nil) | Some(Value::Void { .. }) => String::new(),
        Some(Value::Bool(b)) => if *b { "true".to_string() } else { "false".to_string() },
        Some(Value::Int(v)) => v.to_string(),
        Some(Value::UInt(v)) => v.to_string(),
        // The game's 64-bit value to_string uses "%llu" on the raw bits.
        Some(Value::Long(v)) => (*v as u64).to_string(),
        Some(Value::ULong(v)) => v.to_string(),
        Some(Value::Float(v)) => format_fixed_signed(*v as f64, 8),
        Some(Value::Double(v)) => format_fixed_signed(*v, 16),
        Some(Value::String(s)) | Some(Value::Symbol(s)) => s.clone(),
        Some(Value::Exception(msg)) => msg.clone(),
        Some(Value::Object(id)) => store.display_value(&Value::Object(*id)),
    }
}

fn fmt_to_u32(arg: Option<&Value>) -> u32 {
    match arg {
        None | Some(Value::Nil) | Some(Value::Void { .. }) | Some(Value::Exception(_)) | Some(Value::Object(_)) => 0,
        Some(Value::Bool(b)) => *b as u32,
        Some(Value::Int(v)) => *v as u32,
        Some(Value::UInt(v)) => *v,
        Some(Value::Long(v)) => *v as u32,
        Some(Value::ULong(v)) => *v as u32,
        Some(Value::Float(v)) => *v as i32 as u32,
        Some(Value::Double(v)) => *v as i32 as u32,
        Some(Value::String(s)) | Some(Value::Symbol(s)) => parse_eboot_i64(s) as i32 as u32,
    }
}

fn fmt_to_i64(arg: Option<&Value>) -> i64 {
    match arg {
        None | Some(Value::Nil) | Some(Value::Void { .. }) | Some(Value::Exception(_)) | Some(Value::Object(_)) => 0,
        Some(Value::Bool(b)) => *b as i64,
        Some(Value::Int(v)) => *v as i64,
        Some(Value::UInt(v)) => *v as i64,
        Some(Value::Long(v)) => *v,
        Some(Value::ULong(v)) => *v as i64,
        Some(Value::Float(v)) => *v as i64,
        Some(Value::Double(v)) => *v as i64,
        Some(Value::String(s)) | Some(Value::Symbol(s)) => parse_eboot_i64(s),
    }
}

fn fmt_to_f64(arg: Option<&Value>) -> f64 {
    match arg {
        None | Some(Value::Nil) | Some(Value::Void { .. }) | Some(Value::Exception(_)) | Some(Value::Object(_)) => 0.0,
        Some(Value::Bool(b)) => *b as u8 as f64,
        Some(Value::Int(v)) => *v as i32 as f64,
        Some(Value::UInt(v)) => *v as f64,
        Some(Value::Long(v)) => *v as f64,
        Some(Value::ULong(v)) => *v as f64,
        Some(Value::Float(v)) => *v as f64,
        Some(Value::Double(v)) => *v,
        Some(Value::String(s)) | Some(Value::Symbol(s)) => {
            let t = s.trim();
            t.parse::<f64>().unwrap_or_else(|_| parse_eboot_i64(s) as f64)
        }
    }
}

fn parse_eboot_i64(s: &str) -> i64 {
    let t = s.trim_start();
    let (neg, t) = if let Some(r) = t.strip_prefix('-') {
        (true, r)
    } else if let Some(r) = t.strip_prefix('+') {
        (false, r)
    } else {
        (false, t)
    };
    let bytes = t.as_bytes();
    let (base, rest) = if bytes.len() >= 2 && bytes[0] == b'0' && (bytes[1] == b'x' || bytes[1] == b'X') {
        (16u32, &bytes[2..])
    } else if bytes.len() >= 2 && bytes[0] == b'0' && (bytes[1] == b'b' || bytes[1] == b'B') {
        (2u32, &bytes[2..])
    } else if bytes.len() >= 2 && bytes[0] == b'0' && bytes[1].is_ascii_digit() && bytes[1] < b'8' {
        (8u32, &bytes[1..])
    } else {
        (10u32, bytes)
    };
    let mut value: u64 = 0;
    let mut any = false;
    for &b in rest {
        let digit = match b {
            b'0'..=b'9' => (b - b'0') as u32,
            b'a'..=b'f' => (b - b'a' + 10) as u32,
            b'A'..=b'F' => (b - b'A' + 10) as u32,
            _ => break,
        };
        if digit >= base {
            break;
        }
        any = true;
        value = value.wrapping_mul(base as u64).wrapping_add(digit as u64);
    }
    if !any {
        return 0;
    }
    let signed = value as i64;
    if neg {
        signed.wrapping_neg()
    } else {
        signed
    }
}
