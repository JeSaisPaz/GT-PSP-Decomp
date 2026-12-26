//! GTTS Adhoc v12 VM C ABI and object bridge (G2).
//!
//! This is the only unsafe Rust crate in the VM stack. The safe core lives in `gtts-vm`.
//! Every `unsafe` block here is an explicit ABI boundary: raw C pointers passed by the runtime
//! bridge, callback function pointers, and the re-entrant native-call context.

#![deny(unsafe_op_in_unsafe_fn)]

pub mod abi;
pub mod objects;
pub mod trace;

use std::ffi::{CStr, CString};
use std::os::raw::c_char;
use std::ptr;
use std::sync::LazyLock;

use gtts_vm::cost::{CostCounts, CostModel};
use gtts_vm::{
    binary_operator, decode_module, Host, Operands, Opcode, ThreadState, TraceEvent, Value, Vm, VmConfig,
    VmError, VmResult,
};

use crate::abi::{
    active_call_for, c_to_value, c_thread_state, callback_depth, cstr_to_string, enter_callback,
    leave_callback, raw_bytes_to_string, to_cerror, value_to_c, FfiHost, GttsCostCounts,
    GttsCostEstimate, GttsCostModel, GttsError, GttsHostAbi, GttsModuleId, GttsNativeId,
    GttsNativeSpec, GttsObjectId, GttsThreadId, GttsValue, GttsVm, GttsVmConfig, OwnedStrings,
    ABI_VERSION_NUMBER,
};
use crate::objects::{graph_json, require_object, token_for_object};

pub struct VmBox {
    pub vm: Vm,
    pub host: FfiHost,
    pub trace_cursor: usize,
    pub last_error: Option<VmError>,
    pub owned_strings: OwnedStrings,
    pub budget: u32,
    pub registered_natives: Vec<(String, u32, i32)>,
}

const EXPORTED_OPERATIONS: &[&str] = &[
    "gtts_vm_abi_version",
    "gtts_vm_abi_version_number",
    "gtts_vm_exported_operations",
    "gtts_vm_create",
    "gtts_vm_destroy",
    "gtts_vm_set_trace_options",
    "gtts_vm_set_budget",
    "gtts_vm_set_host_abi",
    "gtts_vm_last_error",
    "gtts_vm_clear_error",
    "gtts_vm_flush_trace",
    "gtts_vm_instruction_count",
    "gtts_vm_step_count",
    "gtts_vm_native_call_count",
    "gtts_vm_allocation_count",
    "gtts_vm_reset_stats",
    "gtts_vm_load_module_bytes",
    "gtts_vm_load_module_file",
    "gtts_vm_module_find_entry",
    "gtts_vm_thread_create_root",
    "gtts_vm_thread_create_entry",
    "gtts_vm_thread_step",
    "gtts_vm_thread_run",
    "gtts_vm_thread_get_state",
    "gtts_vm_thread_get_result",
    "gtts_vm_thread_source",
    "gtts_vm_thread_is_alive",
    "gtts_vm_thread_get_error",
    "gtts_vm_thread_resume",
    "gtts_vm_thread_notify_boundary",
    "gtts_vm_run_group",
    "gtts_vm_call_method",
    "gtts_vm_call_function",
    "gtts_vm_call_frame",
    "gtts_vm_value_new_nil",
    "gtts_vm_value_new_bool",
    "gtts_vm_value_new_int",
    "gtts_vm_value_new_uint",
    "gtts_vm_value_new_long",
    "gtts_vm_value_new_ulong",
    "gtts_vm_value_new_float",
    "gtts_vm_value_new_double",
    "gtts_vm_value_new_string",
    "gtts_vm_value_new_symbol",
    "gtts_vm_value_to_bool",
    "gtts_vm_value_to_int",
    "gtts_vm_value_to_long",
    "gtts_vm_value_to_double",
    "gtts_vm_value_to_string",
    "gtts_vm_value_equal",
    "gtts_vm_new_array",
    "gtts_vm_new_map",
    "gtts_vm_new_object",
    "gtts_vm_new_scope",
    "gtts_vm_object_kind",
    "gtts_vm_object_native_id",
    "gtts_vm_object_retain",
    "gtts_vm_object_release",
    "gtts_vm_object_weak",
    "gtts_vm_object_upgrade",
    "gtts_vm_object_array_count",
    "gtts_vm_object_array_get",
    "gtts_vm_object_array_set",
    "gtts_vm_object_array_push",
    "gtts_vm_object_map_count",
    "gtts_vm_object_map_get",
    "gtts_vm_object_map_insert",
    "gtts_vm_object_get_attr",
    "gtts_vm_object_set_attr",
    "gtts_vm_object_graph",
    "gtts_vm_resolve_native",
    "gtts_vm_invoke_native",
    "gtts_vm_register_curated_native",
    "gtts_vm_validate_native_spec",
    "gtts_vm_enumerate_natives",
    "gtts_cost_model_parse",
    "gtts_cost_model_load_file",
    "gtts_cost_model_destroy",
    "gtts_cost_model_estimate",
    "gtts_vm_cost_counts",
];

static ABI_VERSION_CSTRING: LazyLock<CString> = LazyLock::new(|| {
    CString::new(format!("{}.{}.{}", abi::ABI_VERSION_MAJOR, abi::ABI_VERSION_MINOR, abi::ABI_VERSION_PATCH))
        .unwrap_or_default()
});

static EXPORTED_OPS_CSTRING: LazyLock<CString> =
    LazyLock::new(|| CString::new(EXPORTED_OPERATIONS.join(";")).unwrap_or_default());

// ---- raw pointer helpers ---------------------------------------------------

fn vb_ptr(vm: *mut GttsVm) -> *mut VmBox {
    vm as *mut VmBox
}

unsafe fn parts(vm: *mut GttsVm) -> Option<(*mut Vm, *mut FfiHost)> {
    if vm.is_null() {
        return None;
    }
    if let Some((_, vm_p, host_p)) = active_call_for(vm) {
        return Some((vm_p, host_p));
    }
    let vb = vb_ptr(vm);
    Some((unsafe { std::ptr::addr_of_mut!((*vb).vm) }, unsafe {
        std::ptr::addr_of_mut!((*vb).host)
    }))
}

unsafe fn write_out_error(out_error: *mut GttsError, err: &VmError, thread_id: u32) {
    if !out_error.is_null() {
        unsafe {
            *out_error = to_cerror(err, thread_id);
        }
    }
}

unsafe fn record_error(vm: *mut GttsVm, thread_id: u32, err: &VmError) {
    if vm.is_null() {
        return;
    }
    let vb = vb_ptr(vm);
    unsafe {
        *std::ptr::addr_of_mut!((*vb).last_error) = Some(err.clone());
    }
    let c_err = to_cerror(err, thread_id);
    let abi: GttsHostAbi = unsafe { (*std::ptr::addr_of!((*vb).host)).abi };
    if let Some(cb) = abi.error {
        enter_callback();
        (cb)(abi.user, vm, thread_id, &c_err);
        leave_callback();
    }
}

unsafe fn fail(vm: *mut GttsVm, out_error: *mut GttsError, err: VmError, thread_id: u32) -> i32 {
    unsafe {
        write_out_error(out_error, &err, thread_id);
        record_error(vm, thread_id, &err);
    }
    -1
}

unsafe fn flush(vm: *mut GttsVm) {
    let vb = vb_ptr(vm);
    unsafe { trace::flush_trace(vm, vb) };
}

unsafe fn write_value(vm: *mut GttsVm, out: *mut GttsValue, value: &Value) {
    if out.is_null() {
        return;
    }
    let vb = vb_ptr(vm);
    unsafe {
        let owned = &mut *std::ptr::addr_of_mut!((*vb).owned_strings);
        *out = value_to_c(value, owned);
    }
}

unsafe fn read_values(argv: *const GttsValue, argc: u32) -> VmResult<Vec<Value>> {
    if argc == 0 {
        return Ok(Vec::new());
    }
    if argv.is_null() {
        return Err(VmError::runtime("NULL_ARGS", "null argv with nonzero argc"));
    }
    let slice = unsafe { std::slice::from_raw_parts(argv, argc as usize) };
    slice.iter().map(c_to_value).collect()
}

unsafe fn read_value(value: *const GttsValue) -> VmResult<Value> {
    if value.is_null() {
        return Err(VmError::runtime("NULL_VALUE", "null GttsValue pointer"));
    }
    let v = unsafe { *value };
    c_to_value(&v)
}

unsafe fn write_cbuf(out_buf: *mut c_char, cap: u32, out_len: *mut u32, text: &str) {
    let bytes = text.as_bytes();
    if !out_len.is_null() {
        unsafe {
            *out_len = bytes.len() as u32;
        }
    }
    if out_buf.is_null() || cap == 0 {
        return;
    }
    let n = bytes.len().min((cap as usize).saturating_sub(1));
    unsafe {
        ptr::copy_nonoverlapping(bytes.as_ptr(), out_buf as *mut u8, n);
        *(out_buf.add(n)) = 0;
    }
}

// ---- version / exports -----------------------------------------------------

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_abi_version() -> *const c_char {
    ABI_VERSION_CSTRING.as_ptr()
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_abi_version_number() -> u32 {
    ABI_VERSION_NUMBER
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_exported_operations() -> *const c_char {
    EXPORTED_OPS_CSTRING.as_ptr()
}

// ---- lifecycle / options / diagnostics -------------------------------------

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_create(config: *const GttsVmConfig, host_abi: *const GttsHostAbi) -> *mut GttsVm {
    let mut cfg = VmConfig::default();
    let mut budget = 0u32;
    if !config.is_null() {
        let c = unsafe { *config };
        cfg.trace = c.trace_enabled != 0;
        cfg.trace_objects = c.trace_objects != 0;
        budget = c.max_instructions_per_step;
    }
    let host = if host_abi.is_null() {
        FfiHost::null()
    } else {
        FfiHost::new(unsafe { *host_abi })
    };
    let mut vm = Vm::with_config(cfg);
    vm.set_step_budget(budget);
    let mut vb = Box::new(VmBox {
        vm,
        host,
        trace_cursor: 0,
        last_error: None,
        owned_strings: OwnedStrings::default(),
        budget,
        registered_natives: Vec::new(),
    });
    let raw = &mut *vb as *mut VmBox as *mut GttsVm;
    vb.host.vm_handle = raw;
    Box::into_raw(vb) as *mut GttsVm
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_destroy(vm: *mut GttsVm) {
    if vm.is_null() {
        return;
    }
    // Refuse to free the VM while a host callback is active (destroy from a
    // native/trace/error callback would leave outer frames with a dangling
    // pointer). The owner can destroy it after the callback returns.
    if callback_depth() > 0 || active_call_for(vm).is_some() {
        return;
    }
    // SAFETY: vm came from Box::into_raw in gtts_vm_create and is destroyed once by the owner.
    unsafe {
        drop(Box::from_raw(vm as *mut VmBox));
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_set_trace_options(vm: *mut GttsVm, enabled: u32, trace_objects: u32) {
    if vm.is_null() {
        return;
    }
    let vb = vm as *mut VmBox;
    unsafe {
        let vm_ref = &mut *std::ptr::addr_of_mut!((*vb).vm);
        vm_ref.trace.enabled = enabled != 0;
        vm_ref.trace.trace_objects = trace_objects != 0;
        vm_ref.config.trace = enabled != 0;
        vm_ref.config.trace_objects = trace_objects != 0;
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_set_budget(vm: *mut GttsVm, max_instructions_per_step: u32) {
    if vm.is_null() {
        return;
    }
    let vb = vm as *mut VmBox;
    unsafe {
        *std::ptr::addr_of_mut!((*vb).budget) = max_instructions_per_step;
        let vm_ref = &mut *std::ptr::addr_of_mut!((*vb).vm);
        vm_ref.set_step_budget(max_instructions_per_step);
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_set_host_abi(vm: *mut GttsVm, host_abi: *const GttsHostAbi) -> i32 {
    if vm.is_null() || host_abi.is_null() {
        return -1;
    }
    if callback_depth() > 0 || active_call_for(vm).is_some() {
        unsafe {
            record_error(vm, 0, &VmError::runtime("BUSY", "cannot replace host ABI during a callback"));
        }
        return -1;
    }
    let vb = vm as *mut VmBox;
    unsafe {
        let host = &mut *std::ptr::addr_of_mut!((*vb).host);
        host.abi = *host_abi;
        host.has_abi = true;
        host.vm_handle = vm;
    }
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_last_error(vm: *mut GttsVm, out_error: *mut GttsError) -> i32 {
    if vm.is_null() || out_error.is_null() {
        return -1;
    }
    let vb = vm as *mut VmBox;
    let err = unsafe { (*std::ptr::addr_of!((*vb).last_error)).clone() };
    match err {
        Some(e) => {
            unsafe {
                *out_error = to_cerror(&e, 0);
            }
            1
        }
        None => {
            unsafe {
                *out_error = GttsError::default();
            }
            0
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_clear_error(vm: *mut GttsVm) {
    if vm.is_null() {
        return;
    }
    let vb = vm as *mut VmBox;
    unsafe {
        *std::ptr::addr_of_mut!((*vb).last_error) = None;
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_flush_trace(vm: *mut GttsVm) -> i32 {
    if vm.is_null() {
        return -1;
    }
    unsafe { flush(vm) };
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_instruction_count(vm: *mut GttsVm) -> u64 {
    if vm.is_null() {
        return 0;
    }
    let vb = vm as *mut VmBox;
    unsafe { (*std::ptr::addr_of!((*vb).vm)).instructions_executed }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_step_count(vm: *mut GttsVm) -> u64 {
    if vm.is_null() {
        return 0;
    }
    let vb = vb_ptr(vm);
    unsafe { (*std::ptr::addr_of!((*vb).vm)).steps }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_native_call_count(vm: *mut GttsVm) -> u64 {
    if vm.is_null() {
        return 0;
    }
    let vb = vm as *mut VmBox;
    unsafe { (*std::ptr::addr_of!((*vb).vm)).native_calls }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_allocation_count(vm: *mut GttsVm) -> u64 {
    if vm.is_null() {
        return 0;
    }
    let vb = vm as *mut VmBox;
    unsafe { (*std::ptr::addr_of!((*vb).vm)).allocations }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_reset_stats(vm: *mut GttsVm) {
    if vm.is_null() {
        return;
    }
    let vb = vm as *mut VmBox;
    unsafe {
        let vm_ref = &mut *std::ptr::addr_of_mut!((*vb).vm);
        vm_ref.instructions_executed = 0;
        vm_ref.steps = 0;
        vm_ref.native_calls = 0;
        vm_ref.allocations = 0;
        vm_ref.calls = 0;
        vm_ref.binary_ops = 0;
        vm_ref.attr_ops = 0;
        vm_ref.string_bytes = 0;
    }
}

// ---- modules ---------------------------------------------------------------

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_load_module_bytes(
    vm: *mut GttsVm,
    bytes: *const u8,
    len: u32,
    out_module: *mut GttsModuleId,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_module.is_null() || (bytes.is_null() && len != 0) {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null load_module argument"), 0) };
    }
    let data: Vec<u8> = if len == 0 {
        Vec::new()
    } else {
        unsafe { std::slice::from_raw_parts(bytes, len as usize) }.to_vec()
    };
    let module = match decode_module(&data) {
        Ok(m) => m,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else {
        return -1;
    };
    let id = unsafe { (&mut *vm_p).load_module(module) };
    unsafe {
        *out_module = id as GttsModuleId;
    }
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_load_module_file(
    vm: *mut GttsVm,
    path: *const c_char,
    out_module: *mut GttsModuleId,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_module.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null module file argument"), 0) };
    }
    let path_str = match cstr_to_string(path) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let bytes = match std::fs::read(&path_str) {
        Ok(b) => b,
        Err(e) => {
            return unsafe {
                fail(vm, out_error, VmError::runtime("MODULE_IO", format!("cannot read {}: {}", path_str, e)), 0)
            }
        }
    };
    gtts_vm_load_module_bytes(vm, bytes.as_ptr(), bytes.len() as u32, out_module, out_error)
}

fn frame_contains_entry(frame: &gtts_vm::FrameDef, name: &str) -> bool {
    for ins in &frame.instructions {
        if matches!(ins.op, Opcode::FunctionDefine | Opcode::MethodDefine) {
            if let Operands::Named(n) = &ins.operands {
                if n == name {
                    return true;
                }
            }
        }
        if let Some(child) = &ins.child {
            if frame_contains_entry(child, name) {
                return true;
            }
        }
    }
    false
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_module_find_entry(
    vm: *mut GttsVm,
    module: GttsModuleId,
    name: *const c_char,
    out_found: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_found.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null module_find_entry argument"), 0) };
    }
    let name_str = match cstr_to_string(name) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    if module < 0 {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_MODULE", "negative module id"), 0) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let module_ref = match vm_ref.module(module as usize) {
        Ok(m) => m,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let found = frame_contains_entry(&module_ref.root, &name_str);
    unsafe {
        *out_found = if found { 1 } else { 0 };
    }
    0
}

// ---- threads / group -------------------------------------------------------

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_create_root(
    vm: *mut GttsVm,
    module: GttsModuleId,
    argc: u32,
    argv: *const GttsValue,
    out_thread: *mut GttsThreadId,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_thread.is_null() || module < 0 {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "bad thread_create_root arg"), 0) };
    }
    let args = match unsafe { read_values(argv, argc) } {
        Ok(a) => a,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    match vm_ref.create_root_thread_with_args(module as usize, &args) {
        Ok(tid) => {
            unsafe {
                *out_thread = tid as GttsThreadId;
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_create_entry(
    vm: *mut GttsVm,
    module: GttsModuleId,
    entry: *const c_char,
    argc: u32,
    argv: *const GttsValue,
    out_thread: *mut GttsThreadId,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_thread.is_null() || module < 0 {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "bad thread_create_entry arg"), 0) };
    }
    let entry_str = match cstr_to_string(entry) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let args = match unsafe { read_values(argv, argc) } {
        Ok(a) => a,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    match vm_ref.create_function_thread(module as usize, &entry_str, &args) {
        Ok(tid) => {
            unsafe {
                *out_thread = tid as GttsThreadId;
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_step(
    vm: *mut GttsVm,
    thread: GttsThreadId,
    budget: u32,
    out_state: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    let Some((vm_p, host_p)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let host_ref = unsafe { &mut *host_p };
    let res = vm_ref.step_thread(thread as usize, budget, host_ref);
    unsafe { flush(vm) };
    match res {
        Ok(state) => {
            if !out_state.is_null() {
                unsafe {
                    *out_state = c_thread_state(state);
                }
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, thread) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_run(
    vm: *mut GttsVm,
    thread: GttsThreadId,
    out_result: *mut GttsValue,
    out_state: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    let Some((vm_p, host_p)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let host_ref = unsafe { &mut *host_p };
    let res = vm_ref.run_thread(thread as usize, host_ref);
    unsafe { flush(vm) };
    match res {
        Ok(value) => {
            unsafe { write_value(vm, out_result, &value) };
            if !out_state.is_null() {
                let state = vm_ref.thread_state(thread as usize).unwrap_or(ThreadState::Error);
                unsafe {
                    *out_state = c_thread_state(state);
                }
            }
            0
        }
        Err(e) => {
            if !out_state.is_null() {
                unsafe {
                    *out_state = c_thread_state(ThreadState::Error);
                }
            }
            unsafe { fail(vm, out_error, e, thread) }
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_get_state(
    vm: *mut GttsVm,
    thread: GttsThreadId,
    out_state: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_state.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null state arg"), thread) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    match vm_ref.thread_state(thread as usize) {
        Ok(state) => {
            unsafe {
                *out_state = c_thread_state(state);
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, thread) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_source(
    vm: *mut GttsVm,
    thread: GttsThreadId,
    out_buf: *mut c_char,
    cap: u32,
    out_len: *mut u32,
    out_error: *mut GttsError,
) -> i32 {
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &*vm_p };
    match vm_ref.thread_source(thread as usize) {
        Ok(source) => {
            let text = source.unwrap_or_default();
            unsafe { write_cbuf(out_buf, cap, out_len, &text) };
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, thread) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_get_result(
    vm: *mut GttsVm,
    thread: GttsThreadId,
    out_value: *mut GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_value.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null result arg"), thread) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    match vm_ref.thread_result(thread as usize) {
        Ok(value) => {
            unsafe { write_value(vm, out_value, &value) };
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, thread) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_is_alive(
    vm: *mut GttsVm,
    thread: GttsThreadId,
    out_alive: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_alive.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null alive arg"), thread) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    match vm_ref.thread(thread as usize) {
        Ok(th) => {
            unsafe {
                *out_alive = if th.is_alive() { 1 } else { 0 };
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, thread) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_get_error(
    vm: *mut GttsVm,
    thread: GttsThreadId,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_error.is_null() {
        return -1;
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    match vm_ref.thread(thread as usize) {
        Ok(th) => {
            if let Some(err) = th.error.clone() {
                unsafe {
                    *out_error = to_cerror(&err, thread);
                }
                1
            } else {
                unsafe {
                    *out_error = GttsError::default();
                }
                0
            }
        }
        Err(e) => {
            unsafe {
                *out_error = to_cerror(&e, thread);
            }
            -1
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_resume(vm: *mut GttsVm, thread: GttsThreadId, out_error: *mut GttsError) -> i32 {
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    match vm_ref.resume_thread(thread as usize) {
        Ok(()) => 0,
        Err(e) => unsafe { fail(vm, out_error, e, thread) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_thread_notify_boundary(
    vm: *mut GttsVm,
    thread: GttsThreadId,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() {
        return -1;
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    if vm_ref.thread(thread as usize).is_err() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_THREAD", "invalid thread"), thread) };
    }
    if vm_ref.trace.enabled {
        vm_ref.trace.record(TraceEvent::Boundary { thread: thread as usize, kind: "frame_boundary" });
    }
    unsafe { flush(vm) };
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_run_group(
    vm: *mut GttsVm,
    threads: *const GttsThreadId,
    count: u32,
    slice_budget: u32,
    max_slices: u32,
    out_result_threads: *mut GttsThreadId,
    out_results: *mut GttsValue,
    max_results: u32,
    out_result_count: *mut u32,
    out_pending_count: *mut u32,
    out_slices_used: *mut u32,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || (count > 0 && threads.is_null()) {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "bad run_group arg"), 0) };
    }
    let ids: Vec<usize> = if count == 0 {
        Vec::new()
    } else {
        unsafe { std::slice::from_raw_parts(threads, count as usize) }
            .iter()
            .map(|t| *t as usize)
            .collect()
    };
    let Some((vm_p, host_p)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let host_ref = unsafe { &mut *host_p };
    match vm_ref.run_group(&ids, slice_budget, max_slices, host_ref) {
        Ok(outcome) => {
            let mut written = 0u32;
            for (tid, value) in &outcome.results {
                if written < max_results {
                    if !out_result_threads.is_null() {
                        unsafe {
                            *out_result_threads.add(written as usize) = *tid as GttsThreadId;
                        }
                    }
                    if !out_results.is_null() {
                        unsafe { write_value(vm, out_results.add(written as usize), value) };
                    }
                    written += 1;
                }
            }
            if !out_result_count.is_null() {
                unsafe {
                    *out_result_count = written;
                }
            }
            if !out_pending_count.is_null() {
                unsafe {
                    *out_pending_count = outcome.pending.len() as u32;
                }
            }
            if !out_slices_used.is_null() {
                unsafe {
                    *out_slices_used = outcome.slices_used;
                }
            }
            unsafe { flush(vm) };
            0
        }
        Err(e) => {
            unsafe { flush(vm) };
            unsafe { fail(vm, out_error, e, 0) }
        }
    }
}

// ---- frame call helper / re-entry ------------------------------------------

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_call_method(
    vm: *mut GttsVm,
    thread_id: GttsThreadId,
    receiver: *const GttsValue,
    name: *const c_char,
    argc: u32,
    argv: *const GttsValue,
    out_value: *mut GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    let receiver_val = match unsafe { read_value(receiver) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, thread_id) },
    };
    let name_str = match cstr_to_string(name) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, thread_id) },
    };
    let args = match unsafe { read_values(argv, argc) } {
        Ok(a) => a,
        Err(e) => return unsafe { fail(vm, out_error, e, thread_id) },
    };
    let Some((vm_p, host_p)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let host_ref = unsafe { &mut *host_p };
    let res = vm_ref.call_method_sync(host_ref, receiver_val, &name_str, &args);
    unsafe { flush(vm) };
    match res {
        Ok(value) => {
            unsafe { write_value(vm, out_value, &value) };
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, thread_id) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_call_function(
    vm: *mut GttsVm,
    thread_id: GttsThreadId,
    module: GttsModuleId,
    name: *const c_char,
    argc: u32,
    argv: *const GttsValue,
    out_value: *mut GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    if module < 0 {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_MODULE", "negative module id"), thread_id) };
    }
    let name_str = match cstr_to_string(name) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, thread_id) },
    };
    let args = match unsafe { read_values(argv, argc) } {
        Ok(a) => a,
        Err(e) => return unsafe { fail(vm, out_error, e, thread_id) },
    };
    let Some((vm_p, host_p)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let host_ref = unsafe { &mut *host_p };
    let res = vm_ref.call_function_sync(host_ref, module as usize, &name_str, None, &args);
    unsafe { flush(vm) };
    match res {
        Ok(value) => {
            unsafe { write_value(vm, out_value, &value) };
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, thread_id) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_call_frame(
    vm: *mut GttsVm,
    thread_id: GttsThreadId,
    module: GttsModuleId,
    entry: *const c_char,
    receiver_or_null: *const GttsValue,
    argc: u32,
    argv: *const GttsValue,
    out_value: *mut GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    let entry_str = match cstr_to_string(entry) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, thread_id) },
    };
    let args = match unsafe { read_values(argv, argc) } {
        Ok(a) => a,
        Err(e) => return unsafe { fail(vm, out_error, e, thread_id) },
    };
    let receiver = if receiver_or_null.is_null() {
        None
    } else {
        match unsafe { read_value(receiver_or_null) } {
            Ok(v) => Some(v),
            Err(e) => return unsafe { fail(vm, out_error, e, thread_id) },
        }
    };
    let Some((vm_p, host_p)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let host_ref = unsafe { &mut *host_p };
    let res = if let Some(recv) = receiver {
        vm_ref.call_method_sync(host_ref, recv, &entry_str, &args)
    } else {
        if module < 0 {
            return unsafe { fail(vm, out_error, VmError::runtime("BAD_MODULE", "negative module id"), thread_id) };
        }
        vm_ref.call_function_sync(host_ref, module as usize, &entry_str, None, &args)
    };
    unsafe { flush(vm) };
    match res {
        Ok(value) => {
            unsafe { write_value(vm, out_value, &value) };
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, thread_id) },
    }
}

// ---- values ----------------------------------------------------------------

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_new_nil(out: *mut GttsValue) {
    if !out.is_null() {
        unsafe {
            *out = GttsValue::default();
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_new_bool(out: *mut GttsValue, value: i32) {
    if !out.is_null() {
        unsafe {
            *out = GttsValue { tag: abi::TAG_BOOL, bits: if value != 0 { 1 } else { 0 }, ..Default::default() };
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_new_int(out: *mut GttsValue, value: i32) {
    if !out.is_null() {
        unsafe {
            *out = GttsValue { tag: abi::TAG_INT, bits: (value as u32) as u64, ..Default::default() };
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_new_uint(out: *mut GttsValue, value: u32) {
    if !out.is_null() {
        unsafe {
            *out = GttsValue { tag: abi::TAG_UINT, bits: value as u64, ..Default::default() };
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_new_long(out: *mut GttsValue, value: i64) {
    if !out.is_null() {
        unsafe {
            *out = GttsValue { tag: abi::TAG_LONG, bits: value as u64, ..Default::default() };
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_new_ulong(out: *mut GttsValue, value: u64) {
    if !out.is_null() {
        unsafe {
            *out = GttsValue { tag: abi::TAG_ULONG, bits: value, ..Default::default() };
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_new_float(out: *mut GttsValue, value: f32) {
    if !out.is_null() {
        unsafe {
            *out = GttsValue { tag: abi::TAG_FLOAT, bits: value.to_bits() as u64, ..Default::default() };
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_new_double(out: *mut GttsValue, value: f64) {
    if !out.is_null() {
        unsafe {
            *out = GttsValue { tag: abi::TAG_DOUBLE, bits: value.to_bits(), ..Default::default() };
        }
    }
}

fn make_owned_string_value(vm: *mut GttsVm, utf8: *const c_char, len: u32, tag: i32, out: *mut GttsValue) -> VmResult<()> {
    if vm.is_null() || out.is_null() {
        return Err(VmError::runtime("BAD_ARG", "null string value arg"));
    }
    let s = raw_bytes_to_string(utf8, len)?;
    let value = if tag == abi::TAG_SYMBOL { Value::Symbol(s) } else { Value::String(s) };
    unsafe { write_value(vm, out, &value) };
    Ok(())
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_new_string(
    vm: *mut GttsVm,
    utf8: *const c_char,
    len: u32,
    out: *mut GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    match make_owned_string_value(vm, utf8, len, abi::TAG_STRING, out) {
        Ok(()) => 0,
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_new_symbol(
    vm: *mut GttsVm,
    utf8: *const c_char,
    len: u32,
    out: *mut GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    match make_owned_string_value(vm, utf8, len, abi::TAG_SYMBOL, out) {
        Ok(()) => 0,
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_to_bool(
    vm: *mut GttsVm,
    value: *const GttsValue,
    out_bool: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    if out_bool.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null out_bool"), 0) };
    }
    match unsafe { read_value(value) } {
        Ok(v) => {
            unsafe {
                *out_bool = if v.to_bool() { 1 } else { 0 };
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_to_int(
    vm: *mut GttsVm,
    value: *const GttsValue,
    out_int: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    if out_int.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null out_int"), 0) };
    }
    match unsafe { read_value(value) } {
        Ok(v) => {
            unsafe {
                *out_int = v.as_int();
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_to_long(
    vm: *mut GttsVm,
    value: *const GttsValue,
    out_long: *mut i64,
    out_error: *mut GttsError,
) -> i32 {
    if out_long.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null out_long"), 0) };
    }
    match unsafe { read_value(value) } {
        Ok(v) => {
            unsafe {
                *out_long = v.as_long();
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_to_double(
    vm: *mut GttsVm,
    value: *const GttsValue,
    out_double: *mut f64,
    out_error: *mut GttsError,
) -> i32 {
    if out_double.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null out_double"), 0) };
    }
    match unsafe { read_value(value) } {
        Ok(v) => {
            unsafe {
                *out_double = v.as_double();
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_to_string(
    vm: *mut GttsVm,
    value: *const GttsValue,
    out_buf: *mut c_char,
    cap: u32,
    out_len: *mut u32,
    out_error: *mut GttsError,
) -> i32 {
    let val = match unsafe { read_value(value) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &*vm_p };
    let text = match &val {
        Value::Object(_) => vm_ref.store.display_value(&val),
        Value::String(s) | Value::Symbol(s) => s.clone(),
        other => other.scalar_text(),
    };
    unsafe { write_cbuf(out_buf, cap, out_len, &text) };
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_value_equal(
    vm: *mut GttsVm,
    a: *const GttsValue,
    b: *const GttsValue,
    out_equal: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    if out_equal.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null out_equal"), 0) };
    }
    let va = match unsafe { read_value(a) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let vb = match unsafe { read_value(b) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    match binary_operator("__eq__", &va, &vb) {
        Ok(Value::Bool(eq)) => {
            unsafe {
                *out_equal = if eq { 1 } else { 0 };
            }
            0
        }
        Ok(_) => {
            unsafe {
                *out_equal = 0;
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

// ---- objects ---------------------------------------------------------------

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_new_array(vm: *mut GttsVm, out_value: *mut GttsValue, out_error: *mut GttsError) -> i32 {
    if vm.is_null() || out_value.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null new_array arg"), 0) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let id = match vm_ref.store.new_array(Vec::new()) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let value = Value::Object(id);
    unsafe { write_value(vm, out_value, &value) };
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_new_map(vm: *mut GttsVm, out_value: *mut GttsValue, out_error: *mut GttsError) -> i32 {
    if vm.is_null() || out_value.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null new_map arg"), 0) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let id = match vm_ref.store.new_map() {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let value = Value::Object(id);
    unsafe { write_value(vm, out_value, &value) };
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_new_object(
    vm: *mut GttsVm,
    class_name: *const c_char,
    out_value: *mut GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_value.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null new_object arg"), 0) };
    }
    let name_opt = if class_name.is_null() {
        None
    } else {
        match cstr_to_string(class_name) {
            Ok(s) => Some(s),
            Err(e) => return unsafe { fail(vm, out_error, e, 0) },
        }
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let id = match vm_ref.store.new_instance(None, name_opt, Vec::new()) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let value = Value::Object(id);
    unsafe { write_value(vm, out_value, &value) };
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_new_scope(
    vm: *mut GttsVm,
    name: *const c_char,
    out_value: *mut GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_value.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null new_scope arg"), 0) };
    }
    let name_str = match cstr_to_string(name) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let root = vm_ref.root_scope;
    let id = match vm_ref.store.new_scope(gtts_vm::ScopeKind::Module, name_str, Some(root)) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let value = Value::Object(id);
    unsafe { write_value(vm, out_value, &value) };
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_kind(
    vm: *mut GttsVm,
    object: GttsObjectId,
    out_kind: *mut u32,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_kind.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null object_kind arg"), 0) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &*vm_p };
    match objects::object_kind(&vm_ref.store, object) {
        Ok(kind) => {
            unsafe {
                *out_kind = kind;
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_native_id(
    vm: *mut GttsVm,
    object: GttsObjectId,
    out_id: *mut u32,
    out_bound: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_id.is_null() || out_bound.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null native_id arg"), 0) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &*vm_p };
    match objects::object_native_id(&vm_ref.store, object) {
        Ok((id, bound)) => {
            unsafe {
                *out_id = id;
                *out_bound = if bound { 1 } else { 0 };
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_retain(
    vm: *mut GttsVm,
    object: GttsObjectId,
    out_error: *mut GttsError,
) -> i32 {
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    if vm_ref.store.strong_count(id) == 0 {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_OBJECT", "object is not alive"), 0) };
    }
    vm_ref.store.retain(id);
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_release(
    vm: *mut GttsVm,
    object: GttsObjectId,
    out_disposed: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let disposed = vm_ref.store.release(id);
    if !out_disposed.is_null() {
        unsafe {
            *out_disposed = if disposed { 1 } else { 0 };
        }
    }
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_weak(
    vm: *mut GttsVm,
    object: GttsObjectId,
    out_weak: *mut GttsObjectId,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_weak.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null object_weak arg"), 0) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    if vm_ref.store.get(id).is_err() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_OBJECT", "object is not alive"), 0) };
    }
    let weak = match vm_ref.store.make_weak(id) {
        Ok(w) => w,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    unsafe {
        *out_weak = token_for_object(weak);
    }
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_upgrade(
    vm: *mut GttsVm,
    weak: GttsObjectId,
    out_object: *mut GttsObjectId,
    out_alive: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null object_upgrade arg"), 0) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let weak_id = match require_object(weak) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    if vm_ref.store.weak_target(weak_id).is_none() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_OBJECT", "object is not a weak handle"), 0) };
    }
    let upgraded = vm_ref.store.weak_upgrade(weak_id);
    if !out_alive.is_null() {
        unsafe {
            *out_alive = if upgraded.is_some() { 1 } else { 0 };
        }
    }
    if !out_object.is_null() {
        unsafe {
            *out_object = upgraded.map(token_for_object).unwrap_or(0);
        }
    }
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_array_count(
    vm: *mut GttsVm,
    object: GttsObjectId,
    out_count: *mut u32,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_count.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null array_count arg"), 0) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &*vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    match vm_ref.store.array_len(id) {
        Ok(n) => {
            unsafe {
                *out_count = n as u32;
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_array_get(
    vm: *mut GttsVm,
    object: GttsObjectId,
    index: u32,
    out_value: *mut GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_value.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null array_get arg"), 0) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &*vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    match vm_ref.store.array_get(id, index as usize) {
        Ok(v) => {
            unsafe { write_value(vm, out_value, &v) };
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_array_set(
    vm: *mut GttsVm,
    object: GttsObjectId,
    index: u32,
    value: *const GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    let val = match unsafe { read_value(value) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    match vm_ref.store.array_set(id, index as usize, val) {
        Ok(()) => 0,
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_array_push(
    vm: *mut GttsVm,
    object: GttsObjectId,
    value: *const GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    let val = match unsafe { read_value(value) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    match vm_ref.store.array_push(id, val) {
        Ok(()) => 0,
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_map_count(
    vm: *mut GttsVm,
    object: GttsObjectId,
    out_count: *mut u32,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_count.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null map_count arg"), 0) };
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &*vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    match vm_ref.store.map_len(id) {
        Ok(n) => {
            unsafe {
                *out_count = n as u32;
            }
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_map_get(
    vm: *mut GttsVm,
    object: GttsObjectId,
    key: *const GttsValue,
    out_value: *mut GttsValue,
    out_found: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    let key_val = match unsafe { read_value(key) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &*vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    match vm_ref.store.map_get(id, &key_val) {
        Ok(Some(v)) => {
            unsafe {
                if !out_found.is_null() {
                    *out_found = 1;
                }
            }
            unsafe { write_value(vm, out_value, &v) };
            0
        }
        Ok(None) => {
            unsafe {
                if !out_found.is_null() {
                    *out_found = 0;
                }
            }
            unsafe { write_value(vm, out_value, &Value::Nil) };
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_map_insert(
    vm: *mut GttsVm,
    object: GttsObjectId,
    key: *const GttsValue,
    value: *const GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    let key_val = match unsafe { read_value(key) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let value_val = match unsafe { read_value(value) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    match vm_ref.store.map_insert(id, key_val, value_val) {
        Ok(()) => 0,
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_get_attr(
    vm: *mut GttsVm,
    object: GttsObjectId,
    name: *const c_char,
    out_value: *mut GttsValue,
    out_found: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    let name_str = match cstr_to_string(name) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, host_p)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let host_ref = unsafe { &mut *host_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let raw_found = vm_ref.store.raw_attr(id, &name_str);
    let found = match &raw_found {
        Ok(Some(_)) => true,
        _ => false,
    };
    let value = match vm_ref.attr_get(&Value::Object(id), &name_str, host_ref) {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let found = found || !matches!(value, Value::Nil);
    if !out_found.is_null() {
        unsafe {
            *out_found = if found { 1 } else { 0 };
        }
    }
    unsafe { write_value(vm, out_value, &value) };
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_set_attr(
    vm: *mut GttsVm,
    object: GttsObjectId,
    name: *const c_char,
    value: *const GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    let name_str = match cstr_to_string(name) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let val = match unsafe { read_value(value) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let id = match require_object(object) {
        Ok(id) => id,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    match vm_ref.store.set_attr(id, &name_str, val) {
        Ok(()) => 0,
        Err(e) => unsafe { fail(vm, out_error, e, 0) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_object_graph(
    vm: *mut GttsVm,
    roots: *const GttsValue,
    root_count: u32,
    out_buf: *mut c_char,
    cap: u32,
    out_len: *mut u32,
    out_error: *mut GttsError,
) -> i32 {
    let root_vals = match unsafe { read_values(roots, root_count) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &*vm_p };
    let text = graph_json(vm_ref, &root_vals);
    unsafe { write_cbuf(out_buf, cap, out_len, &text) };
    0
}

// ---- natives ---------------------------------------------------------------

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_resolve_native(
    vm: *mut GttsVm,
    name: *const c_char,
    out_id: *mut GttsNativeId,
    out_found: *mut i32,
    out_error: *mut GttsError,
) -> i32 {
    let name_str = match cstr_to_string(name) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    let Some((_, host_p)) = (unsafe { parts(vm) }) else { return -1 };
    let host_ref = unsafe { &mut *host_p };
    let resolved = host_ref.resolve_native(&name_str);
    if let Some(id) = resolved {
        if !out_id.is_null() {
            unsafe {
                *out_id = id;
            }
        }
        if !out_found.is_null() {
            unsafe {
                *out_found = 1;
            }
        }
    } else if !out_found.is_null() {
        unsafe {
            *out_found = 0;
        }
    }
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_invoke_native(
    vm: *mut GttsVm,
    thread_id: GttsThreadId,
    native_id: GttsNativeId,
    name: *const c_char,
    argc: u32,
    argv: *const GttsValue,
    out_value: *mut GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    let name_str = match cstr_to_string(name) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, thread_id) },
    };
    let mut args = match unsafe { read_values(argv, argc) } {
        Ok(v) => v,
        Err(e) => return unsafe { fail(vm, out_error, e, thread_id) },
    };
    let Some((vm_p, host_p)) = (unsafe { parts(vm) }) else { return -1 };
    let vm_ref = unsafe { &mut *vm_p };
    let host_ref = unsafe { &mut *host_p };
    let args_trace = args.clone();
    let result = host_ref.invoke_native(native_id, &name_str, &mut args, vm_ref);
    if vm_ref.trace.enabled {
        let trace_result = result.clone().unwrap_or_else(|e| Value::Exception(e.message()));
        vm_ref.trace.record(TraceEvent::NativeCall {
            thread: thread_id as usize,
            id: native_id,
            name: name_str.clone(),
            args: args_trace,
            result: trace_result,
        });
    }
    unsafe { flush(vm) };
    match result {
        Ok(value) => {
            unsafe { write_value(vm, out_value, &value) };
            0
        }
        Err(e) => unsafe { fail(vm, out_error, e, thread_id) },
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_register_curated_native(
    vm: *mut GttsVm,
    spec: *const GttsNativeSpec,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || spec.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null native spec"), 0) };
    }
    let spec_val = unsafe { *spec };
    let name_str = match cstr_to_string(spec_val.name) {
        Ok(s) => s,
        Err(e) => return unsafe { fail(vm, out_error, e, 0) },
    };
    if spec_val.abi_version != ABI_VERSION_NUMBER {
        return unsafe {
            fail(vm, out_error, VmError::runtime("ABI_VERSION", "native spec ABI version mismatch"), 0)
        };
    }
    let vb = vb_ptr(vm);
    let abi: GttsHostAbi = unsafe { (*std::ptr::addr_of!((*vb).host)).abi };
    let Some(cb) = abi.register_native else {
        return unsafe { fail(vm, out_error, VmError::runtime("NO_REGISTER", "host has no register_native callback"), 0) };
    };
    let cname = match CString::new(name_str.clone()) {
        Ok(c) => c,
        Err(_) => return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "native name has NUL"), 0) },
    };
    enter_callback();
    let rc = (cb)(abi.user, vm, cname.as_ptr(), spec_val.native_id);
    leave_callback();
    if rc == 0 {
        let vb = vb_ptr(vm);
        unsafe {
            let list = &mut *std::ptr::addr_of_mut!((*vb).registered_natives);
            if let Some(existing) = list.iter_mut().find(|(n, _, _)| n == &name_str) {
                existing.1 = spec_val.native_id;
                existing.2 = spec_val.argc;
            } else {
                list.push((name_str, spec_val.native_id, spec_val.argc));
            }
        }
        0
    } else {
        unsafe { fail(vm, out_error, VmError::runtime("REGISTER_FAILED", "native table rejected registration"), 0) }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_enumerate_natives(
    vm: *mut GttsVm,
    out_buf: *mut c_char,
    cap: u32,
    out_len: *mut u32,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() {
        return unsafe { fail(vm, out_error, VmError::runtime("BAD_ARG", "null enumerate_natives vm"), 0) };
    }
    let vb = vb_ptr(vm);
    let list = unsafe { (*std::ptr::addr_of!((*vb).registered_natives)).clone() };
    let mut json = String::from("[");
    for (i, (name, id, argc)) in list.iter().enumerate() {
        if i > 0 {
            json.push(',');
        }
        let escaped = name.replace('\\', "\\\\").replace('"', "\\\"");
        json.push_str(&format!("{{\"name\":\"{}\",\"native_id\":{},\"argc\":{}}}", escaped, id, argc));
    }
    json.push(']');
    unsafe { write_cbuf(out_buf, cap, out_len, &json) };
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_validate_native_spec(spec: *const GttsNativeSpec, out_error: *mut GttsError) -> i32 {
    if spec.is_null() {
        unsafe { write_out_error(out_error, &VmError::runtime("BAD_ARG", "null native spec"), 0) };
        return -1;
    }
    let s = unsafe { *spec };
    if s.abi_version != ABI_VERSION_NUMBER {
        unsafe { write_out_error(out_error, &VmError::runtime("ABI_VERSION", "native spec ABI mismatch"), 0) };
        return -1;
    }
    if s.name.is_null() {
        unsafe { write_out_error(out_error, &VmError::runtime("BAD_ARG", "native spec name is null"), 0) };
        return -1;
    }
    let name = unsafe { CStr::from_ptr(s.name) };
    if name.to_bytes().is_empty() {
        unsafe { write_out_error(out_error, &VmError::runtime("BAD_ARG", "native spec name is empty"), 0) };
        return -1;
    }
    if s.argc < -1 {
        unsafe { write_out_error(out_error, &VmError::runtime("BAD_ARG", "native spec argc < -1"), 0) };
        return -1;
    }
    0
}

// ---- cost model / budget estimation (G5) ----------------------------------

#[unsafe(no_mangle)]
pub extern "C" fn gtts_cost_model_parse(json: *const c_char, out_error: *mut GttsError) -> *mut GttsCostModel {
    let text = match cstr_to_string(json) {
        Ok(s) => s,
        Err(e) => {
            unsafe { write_out_error(out_error, &e, 0) };
            return ptr::null_mut();
        }
    };
    match CostModel::from_json(&text) {
        Ok(model) => Box::into_raw(Box::new(model)) as *mut GttsCostModel,
        Err(msg) => {
            unsafe { write_out_error(out_error, &VmError::runtime("COST_MODEL", msg), 0) };
            ptr::null_mut()
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_cost_model_load_file(path: *const c_char, out_error: *mut GttsError) -> *mut GttsCostModel {
    let path_str = match cstr_to_string(path) {
        Ok(s) => s,
        Err(e) => {
            unsafe { write_out_error(out_error, &e, 0) };
            return ptr::null_mut();
        }
    };
    match CostModel::from_file(std::path::Path::new(&path_str)) {
        Ok(model) => Box::into_raw(Box::new(model)) as *mut GttsCostModel,
        Err(msg) => {
            unsafe { write_out_error(out_error, &VmError::runtime("COST_MODEL", msg), 0) };
            ptr::null_mut()
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_cost_model_destroy(model: *mut GttsCostModel) {
    if model.is_null() {
        return;
    }
    // SAFETY: model came from Box::into_raw in gtts_cost_model_parse/load_file and is destroyed once.
    unsafe {
        drop(Box::from_raw(model as *mut CostModel));
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_cost_model_estimate(
    model: *const GttsCostModel,
    counts: *const GttsCostCounts,
    budget_us: f64,
    has_budget: i32,
    out: *mut GttsCostEstimate,
    out_error: *mut GttsError,
) -> i32 {
    if model.is_null() || counts.is_null() || out.is_null() {
        unsafe {
            write_out_error(out_error, &VmError::runtime("BAD_ARG", "null cost estimate argument"), 0);
        }
        return -1;
    }
    if has_budget != 0 && (!budget_us.is_finite() || budget_us < 0.0) {
        unsafe {
            write_out_error(out_error, &VmError::runtime("BAD_ARG", "invalid budget_us"), 0);
        }
        return -1;
    }
    let model_ref = unsafe { &*(model as *const CostModel) };
    let c = unsafe { *counts };
    let counts_val = CostCounts::new(c.instructions, c.steps, c.native_calls, c.allocations)
        .with_diagnostics(c.calls, c.binary_ops, c.attr_ops, c.string_bytes);
    let budget = if has_budget != 0 { Some(budget_us) } else { None };
    let est = model_ref.estimate_with_budget(&counts_val, budget);
    let (over_budget, has_b) = match est.over_budget {
        Some(true) => (1, 1),
        Some(false) => (0, 1),
        None => (-1, 0),
    };
    let result = GttsCostEstimate {
        script_us: est.script_us,
        native_body_us: est.native_body_us,
        total_us: est.total_us,
        instructions_us: est.instructions_us,
        steps_us: est.steps_us,
        native_calls_us: est.native_calls_us,
        allocations_us: est.allocations_us,
        calls_us: est.calls_us,
        binary_ops_us: est.binary_ops_us,
        attr_ops_us: est.attr_ops_us,
        string_bytes_us: est.string_bytes_us,
        base_us: est.base_us,
        budget_us: if has_b == 1 { budget_us } else { 0.0 },
        has_budget: has_b,
        over_budget,
        native_body_included: if est.native_body_included { 1 } else { 0 },
        note: est.note.as_ptr() as *const c_char,
    };
    unsafe {
        *out = result;
    }
    0
}

#[unsafe(no_mangle)]
pub extern "C" fn gtts_vm_cost_counts(
    vm: *mut GttsVm,
    out_counts: *mut GttsCostCounts,
    out_error: *mut GttsError,
) -> i32 {
    if vm.is_null() || out_counts.is_null() {
        unsafe {
            write_out_error(out_error, &VmError::runtime("BAD_ARG", "null cost counts argument"), 0);
        }
        return -1;
    }
    let Some((vm_p, _)) = (unsafe { parts(vm) }) else {
        return -1;
    };
    let vm_ref = unsafe { &*vm_p };
    let c = vm_ref.cost_counts();
    unsafe {
        *out_counts = GttsCostCounts {
            instructions: c.instructions,
            steps: c.steps,
            native_calls: c.native_calls,
            allocations: c.allocations,
            calls: c.calls,
            binary_ops: c.binary_ops,
            attr_ops: c.attr_ops,
            string_bytes: c.string_bytes,
        };
    }
    0
}
