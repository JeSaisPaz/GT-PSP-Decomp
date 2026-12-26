//! Trace hooks and deterministic trace hashing (inert unless enabled).

use crate::object::ObjectStore;
use crate::opcodes::Opcode;
use crate::value::{NativeId, Value};

#[derive(Debug, Clone, PartialEq)]
pub enum TraceEvent {
    Instruction {
        thread: usize,
        pc: usize,
        line: u32,
        opcode: Opcode,
        stack_depth: usize,
        /// Rust module id and pre-order frame index within that module (for route traces).
        module: usize,
        frame: u32,
    },
    State {
        thread: usize,
        state: &'static str,
        pc: usize,
        line: u32,
        call_depth: u32,
        base_pc: usize,
        result: Value,
    },
    NativeCall {
        thread: usize,
        id: NativeId,
        name: String,
        args: Vec<Value>,
        result: Value,
    },
    ThreadTransition {
        thread: usize,
        from: &'static str,
        to: &'static str,
    },
    Boundary {
        thread: usize,
        kind: &'static str,
    },
    Error {
        thread: usize,
        code: String,
        message: String,
        caught: bool,
        catch_pc: Option<usize>,
    },
    ObjectGraph {
        snapshot: String,
    },
}

pub const DEFAULT_MAX_TRACE_EVENTS: usize = 65_536;

#[derive(Debug, Clone)]
pub struct Trace {
    pub enabled: bool,
    pub trace_objects: bool,
    pub events: Vec<TraceEvent>,
    pub seq: u64,
    pub max_events: usize,
}

impl Default for Trace {
    fn default() -> Self {
        Trace {
            enabled: false,
            trace_objects: false,
            events: Vec::new(),
            seq: 0,
            max_events: DEFAULT_MAX_TRACE_EVENTS,
        }
    }
}

impl Trace {
    pub fn record(&mut self, event: TraceEvent) {
        if !self.enabled {
            return;
        }
        if self.events.len() >= self.max_events {
            return;
        }
        self.seq += 1;
        self.events.push(event);
    }

    pub fn clear(&mut self) {
        self.events.clear();
        self.seq = 0;
    }

    pub fn event_count(&self) -> usize {
        self.events.len()
    }

    /// Deterministic 64-bit FNV-1a hash of all trace events and values.
    pub fn hash(&self, store: &ObjectStore) -> u64 {
        let text = self.canonical_text(store);
        let mut h: u64 = 0xcbf29ce484222325;
        for b in text.as_bytes() {
            h ^= *b as u64;
            h = h.wrapping_mul(0x100000001b3);
        }
        h
    }

    pub fn canonical_text(&self, store: &ObjectStore) -> String {
        let mut out = String::new();
        for (i, event) in self.events.iter().enumerate() {
            out.push_str(&format!("#{} ", i));
            match event {
                TraceEvent::Instruction { thread, pc, line, opcode, stack_depth, module, frame } => {
                    out.push_str(&format!(
                        "instr t{} m{} f{} pc{} l{} {} depth{}\n",
                        thread,
                        module,
                        frame,
                        pc,
                        line,
                        opcode.name(),
                        stack_depth
                    ));
                }
                TraceEvent::State { thread, state, pc, line, call_depth, base_pc, result } => {
                    out.push_str(&format!(
                        "state t{} {} pc{} l{} cd{} bp{} r={}\n",
                        thread,
                        state,
                        pc,
                        line,
                        call_depth,
                        base_pc,
                        canonical_value(result, store)
                    ));
                }
                TraceEvent::NativeCall { thread, id, name, args, result } => {
                    out.push_str(&format!("native t{} id{} {} argc{}", thread, id, name, args.len()));
                    for a in args {
                        out.push(' ');
                        out.push_str(&canonical_value(a, store));
                    }
                    out.push_str(" -> ");
                    out.push_str(&canonical_value(result, store));
                    out.push('\n');
                }
                TraceEvent::ThreadTransition { thread, from, to } => {
                    out.push_str(&format!("thread t{} {}->{}\n", thread, from, to));
                }
                TraceEvent::Boundary { thread, kind } => {
                    out.push_str(&format!("boundary t{} {}\n", thread, kind));
                }
                TraceEvent::Error { thread, code, message, caught, catch_pc } => {
                    out.push_str(&format!(
                        "error t{} {} caught={} catch={} {}\n",
                        thread,
                        code,
                        caught,
                        catch_pc.map(|v| v.to_string()).unwrap_or_else(|| "-".to_string()),
                        message
                    ));
                }
                TraceEvent::ObjectGraph { snapshot } => {
                    out.push_str("graph ");
                    out.push_str(snapshot);
                    out.push('\n');
                }
            }
        }
        out
    }
}

pub fn canonical_value(value: &Value, store: &ObjectStore) -> String {
    match value {
        Value::Nil => "nil".to_string(),
        Value::Void { source, line } => format!("void({}:{})", source, line),
        Value::Bool(b) => format!("bool:{}", b),
        Value::Int(v) => format!("int:{}", v),
        Value::UInt(v) => format!("uint:{}", v),
        Value::Long(v) => format!("long:{}", v),
        Value::ULong(v) => format!("ulong:{}", v),
        Value::Float(v) => format!("float:{:08x}", v.to_bits()),
        Value::Double(v) => format!("double:{:016x}", v.to_bits()),
        Value::String(s) => format!("string:{}", escape(s)),
        Value::Symbol(s) => format!("symbol:{}", escape(s)),
        Value::Object(id) => format!("ref:#{}({})", id, store.kind_name(*id)),
        Value::Exception(m) => format!("exception:{}", escape(m)),
    }
}

fn escape(s: &str) -> String {
    let mut out = String::new();
    for c in s.chars() {
        match c {
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            _ => out.push(c),
        }
    }
    out
}

/// Canonical object-graph snapshot (rooted traversal).
pub fn canonical_graph(store: &ObjectStore, roots: &[Value]) -> String {
    use crate::object::Object;
    let mut ids: Vec<usize> = Vec::new();
    fn visit(v: &Value, ids: &mut Vec<usize>) {
        if let Value::Object(id) = v {
            if !ids.contains(id) {
                ids.push(*id);
            }
        }
    }
    for r in roots {
        visit(r, &mut ids);
    }
    let mut i = 0;
    while i < ids.len() {
        let id = ids[i];
        if let Ok(obj) = store.get(id) {
            match obj {
                Object::Array(items) => {
                    for it in items {
                        visit(it, &mut ids);
                    }
                }
                Object::Iterator { items, current, .. } => {
                    for it in items {
                        visit(it, &mut ids);
                    }
                    if let Some(v) = current {
                        visit(v, &mut ids);
                    }
                }
                Object::Map(entries) => {
                    for (k, v) in entries {
                        visit(k, &mut ids);
                        visit(v, &mut ids);
                    }
                }
                Object::Scope(s) => {
                    for (_, v) in &s.members {
                        visit(v, &mut ids);
                    }
                }
                Object::Instance(inst) => {
                    for (_, v) in &inst.fields {
                        visit(v, &mut ids);
                    }
                }
                Object::BoundMethod { receiver, .. } => visit(receiver, &mut ids),
                Object::BoundNative { receiver, .. } => visit(receiver, &mut ids),
                Object::ElementPair { target, key } => {
                    visit(target, &mut ids);
                    visit(key, &mut ids);
                }
                _ => {}
            }
        }
        i += 1;
    }
    let mut out = String::new();
    for id in &ids {
        out.push_str(&format!("o{}:{}=[", id, store.kind_name(*id)));
        match store.get(*id) {
            Ok(Object::Array(items)) => {
                for it in items {
                    out.push_str(&canonical_value(it, store));
                    out.push(',');
                }
            }
            Ok(Object::Map(entries)) => {
                for (k, v) in entries {
                    out.push_str(&format!("{}:{},", canonical_value(k, store), canonical_value(v, store)));
                }
            }
            Ok(Object::Scope(s)) => {
                let mut members: Vec<String> = s
                    .members
                    .iter()
                    .map(|(k, v)| format!("{}={}", k, canonical_value(v, store)))
                    .collect();
                members.sort();
                out.push_str(&members.join(","));
            }
            Ok(Object::Instance(inst)) => {
                let mut fields: Vec<String> = inst
                    .fields
                    .iter()
                    .map(|(k, v)| format!("{}={}", k, canonical_value(v, store)))
                    .collect();
                fields.sort();
                out.push_str(&fields.join(","));
            }
            _ => {}
        }
        out.push_str("];");
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn trace_event_buffer_is_bounded_by_max_events() {
        let mut trace = Trace::default();
        trace.enabled = true;
        trace.max_events = 5;
        for i in 0..20 {
            trace.record(TraceEvent::Boundary { thread: i, kind: "test" });
        }
        assert_eq!(trace.events.len(), 5);
        assert_eq!(trace.seq, 5);
    }
}
