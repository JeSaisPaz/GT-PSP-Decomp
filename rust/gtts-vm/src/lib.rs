//! GTTS Adhoc v12 VM core.
//!
//! Safe Rust only (`#![forbid(unsafe_code)]`): no OS, runtime or C++ dependency. The host boundary
//! is the [`native::Host`] trait; ADCH012 decoding is in [`adc`], opcode execution in [`opcodes`].
//! Behavioural reference: `rewrite/adhoc` and notes 16/25.

#![forbid(unsafe_code)]

pub mod adc;
pub mod bench;
pub mod cost;
pub mod error;
pub mod frame;
pub mod native;
pub mod object;
pub mod opcodes;
pub mod scheduler;
pub mod thread;
pub mod trace;
pub mod value;

pub use adc::{decode_module, FrameDef, Instruction, Module, Operands, ParamDef};
pub use bench::{benchmark_file, benchmark_module, BenchConfig, BenchCounts, BenchResult};
pub use cost::{CostCounts, CostEstimate, CostModel};
pub use error::{DecodeError, NativeError, RuntimeError, VmError, VmResult};
pub use frame::{
    CallFrame, Code, ControlEntry, LValue, ModuleId, StackVal, Thread, ThreadId, ThreadState, ValueStack,
};
pub use native::{Host, NoopHost};
pub use object::{Object, ObjectStore, ScopeKind};
pub use opcodes::{Opcode, ALL_OPCODES, OPCODE_COUNT};
pub use scheduler::{GroupOutcome, Scheduler};
pub use thread::{Breakpoint, Vm, VmConfig};
pub use trace::{canonical_graph, canonical_value, Trace, TraceEvent};
pub use value::{binary_operator, step_value, unary_operator, NativeId, ObjId, Value};
