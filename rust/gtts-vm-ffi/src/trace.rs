//! Trace callback adaptation: core TraceEvent -> GttsTraceEvent, flushed in order.

use std::ffi::CString;
use std::os::raw::c_char;
use std::ptr;

use gtts_vm::{canonical_value, TraceEvent};

use crate::abi::{enter_callback, leave_callback, GttsHostAbi, GttsTraceEvent, GttsVm};
use crate::VmBox;

struct OwnedEvent {
    seq: u64,
    kind: u32,
    thread: u32,
    native_id: u32,
    opcode: u32,
    native_name: Option<CString>,
    args: CString,
    detail: CString,
}

fn cstring(text: &str) -> CString {
    CString::new(text.replace('\0', " ")).unwrap_or_default()
}

fn format_value(vm: &gtts_vm::Vm, value: &gtts_vm::Value) -> String {
    canonical_value(value, &vm.store)
}

pub(crate) unsafe fn flush_trace(vm_handle: *mut GttsVm, vb: *mut VmBox) {
    let cursor = unsafe { (*std::ptr::addr_of!((*vb).trace_cursor)).clone() };
    let events: Vec<TraceEvent> = {
        let vm = unsafe { &mut *std::ptr::addr_of_mut!((*vb).vm) };
        if !vm.trace.enabled {
            return;
        }
        if cursor >= vm.trace.events.len() {
            if cursor > 0 {
                vm.trace.events.clear();
                unsafe {
                    *std::ptr::addr_of_mut!((*vb).trace_cursor) = 0;
                }
            }
            return;
        }
        vm.trace.events[cursor..].to_vec()
    };
    let mut owned = Vec::with_capacity(events.len());
    {
        let vm = unsafe { &*std::ptr::addr_of!((*vb).vm) };
        let mut seq = cursor as u64 + 1;
        for ev in &events {
            let (kind, thread, native_id, opcode, native_name, args, detail) = match ev {
                TraceEvent::Instruction { thread, pc, line, opcode, stack_depth, module, frame } => (
                    1u32,
                    *thread as u32,
                    0u32,
                    *opcode as u32,
                    None,
                    cstring(&format!(
                        "depth={} pc={} line={} mod={} frame={}",
                        stack_depth, pc, line, module, frame
                    )),
                    cstring(opcode.name()),
                ),
                TraceEvent::State { thread, state, pc, line, call_depth, base_pc, result } => (
                    2u32,
                    *thread as u32,
                    0,
                    0,
                    None,
                    cstring(&format!("result={}", format_value(vm, result))),
                    cstring(&format!(
                        "state={} pc={} line={} call_depth={} base_pc={}",
                        state, pc, line, call_depth, base_pc
                    )),
                ),
                TraceEvent::NativeCall { thread, id, name, args, result } => {
                    let arg_text = args.iter().map(|a| format_value(vm, a)).collect::<Vec<_>>().join(",");
                    (
                        3u32,
                        *thread as u32,
                        *id,
                        0,
                        Some(cstring(name)),
                        cstring(&format!("args=[{}]", arg_text)),
                        cstring(&format!("result={}", format_value(vm, result))),
                    )
                }
                TraceEvent::ThreadTransition { thread, from, to } => (
                    4u32,
                    *thread as u32,
                    0,
                    0,
                    None,
                    cstring(&format!("{}->{}", from, to)),
                    cstring("thread_transition"),
                ),
                TraceEvent::Boundary { thread, kind } => (
                    5u32,
                    *thread as u32,
                    0,
                    0,
                    None,
                    cstring(kind),
                    cstring("boundary"),
                ),
                TraceEvent::Error { thread, code, message, caught, catch_pc } => (
                    6u32,
                    *thread as u32,
                    0,
                    0,
                    None,
                    cstring(&format!("caught={} catch_pc={:?}", caught, catch_pc)),
                    cstring(&format!("{}: {}", code, message)),
                ),
                TraceEvent::ObjectGraph { snapshot } => (
                    7u32,
                    0,
                    0,
                    0,
                    None,
                    cstring(snapshot),
                    cstring("object_graph"),
                ),
            };
            owned.push(OwnedEvent { seq, kind, thread, native_id, opcode, native_name, args, detail });
            seq += 1;
        }
    }
    let abi: GttsHostAbi = unsafe { (*std::ptr::addr_of!((*vb).host)).abi };
    if let Some(cb) = abi.trace {
        for ev in &owned {
            let c_event = GttsTraceEvent {
                seq: ev.seq,
                kind: ev.kind,
                thread: ev.thread,
                native_id: ev.native_id,
                opcode: ev.opcode,
                native_name: ev.native_name.as_ref().map(|s| s.as_ptr() as *const c_char).unwrap_or(ptr::null()),
                args: ev.args.as_ptr(),
                detail: ev.detail.as_ptr(),
            };
            enter_callback();
            (cb)(abi.user, vm_handle, &c_event);
            leave_callback();
        }
    }
    let consumed = owned.len();
    unsafe {
        let vm = &mut *std::ptr::addr_of_mut!((*vb).vm);
        if consumed > 0 {
            if consumed >= vm.trace.events.len() {
                vm.trace.events.clear();
            } else {
                vm.trace.events.drain(0..consumed);
            }
        }
        *std::ptr::addr_of_mut!((*vb).trace_cursor) = 0;
    }
}
