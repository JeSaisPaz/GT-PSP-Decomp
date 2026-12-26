//! G2 ABI contract: the header, version macro, and every exported operation agree;
//! basic handle, value and object operations work through the C ABI.

use std::collections::BTreeSet;
use std::ffi::{CStr, CString};
use std::ptr;

use gtts_vm_ffi::abi::{
    ABI_VERSION_MAJOR, ABI_VERSION_MINOR, ABI_VERSION_NUMBER, ABI_VERSION_PATCH, GttsError, GttsValue,
    GttsVmConfig,
};

fn header_text() -> &'static str {
    include_str!("../include/gtts_vm.h")
}

fn cstr(ptr: *const std::os::raw::c_char) -> String {
    if ptr.is_null() {
        String::new()
    } else {
        unsafe { CStr::from_ptr(ptr) }.to_string_lossy().into_owned()
    }
}

fn c_error_code(err: &GttsError) -> String {
    let end = err.code.iter().position(|b| *b == 0).unwrap_or(err.code.len());
    String::from_utf8_lossy(&err.code[..end]).to_string()
}

fn c_error_frame(err: &GttsError) -> String {
    let end = err.frame.iter().position(|b| *b == 0).unwrap_or(err.frame.len());
    String::from_utf8_lossy(&err.frame[..end]).to_string()
}

fn header_function_names(header: &str) -> BTreeSet<String> {
    let mut names = BTreeSet::new();
    let bytes = header.as_bytes();
    for needle in ["gtts_vm_", "gtts_cost_"] {
        let mut offset = 0usize;
        while let Some(rel) = header[offset..].find(needle) {
            let start = offset + rel;
            let mut end = start + needle.len();
            while end < bytes.len() && (bytes[end].is_ascii_alphanumeric() || bytes[end] == b'_') {
                end += 1;
            }
            let name = &header[start..end];
            if header[end..].starts_with('(') {
                names.insert(name.to_string());
            }
            offset = end;
        }
    }
    names
}

fn exported_operations_list() -> Vec<String> {
    let ptr = gtts_vm_ffi::gtts_vm_exported_operations();
    cstr(ptr).split(';').map(|s| s.to_string()).collect()
}

#[test]
fn version_and_header_agree() {
    let header = header_text();
    assert!(header.contains(&format!("#define GTTS_VM_ABI_VERSION_MAJOR {}u", ABI_VERSION_MAJOR)));
    assert!(header.contains(&format!("#define GTTS_VM_ABI_VERSION_MINOR {}u", ABI_VERSION_MINOR)));
    assert!(header.contains(&format!("#define GTTS_VM_ABI_VERSION_PATCH {}u", ABI_VERSION_PATCH)));
    let expected_number = (ABI_VERSION_MAJOR << 16) | (ABI_VERSION_MINOR << 8) | ABI_VERSION_PATCH;
    assert_eq!(ABI_VERSION_NUMBER, expected_number);
    assert_eq!(gtts_vm_ffi::gtts_vm_abi_version_number(), expected_number);
    assert_eq!(
        cstr(gtts_vm_ffi::gtts_vm_abi_version()),
        format!("{}.{}.{}", ABI_VERSION_MAJOR, ABI_VERSION_MINOR, ABI_VERSION_PATCH)
    );
}

#[test]
fn every_header_function_is_exported_and_listed() {
    let header = header_text();
    let header_names = header_function_names(header);
    let exported: BTreeSet<String> = exported_operations_list().into_iter().collect();
    for name in &header_names {
        assert!(exported.contains(name), "header function `{name}` missing from exported operation list");
    }
    for name in &exported {
        assert!(header_names.contains(name), "exported operation `{name}` missing from gtts_vm.h");
    }
    // Header declares every operation category fixed in note 55.
    for required in [
        "gtts_vm_create",
        "gtts_vm_destroy",
        "gtts_vm_load_module_bytes",
        "gtts_vm_thread_create_root",
        "gtts_vm_thread_step",
        "gtts_vm_run_group",
        "gtts_vm_call_frame",
        "gtts_vm_object_array_get",
        "gtts_vm_object_map_insert",
        "gtts_vm_object_graph",
        "gtts_vm_resolve_native",
        "gtts_vm_invoke_native",
        "gtts_vm_register_curated_native",
        "gtts_vm_validate_native_spec",
        "gtts_vm_enumerate_natives",
        "gtts_vm_step_count",
        "gtts_cost_model_estimate",
    ] {
        assert!(header_names.contains(required), "required operation {required} missing from header");
        assert!(exported.contains(required), "required operation {required} missing from export list");
    }
    // Callback table and value tags are spelled out in the header.
    for field in [
        "resolve_native",
        "invoke_native",
        "load_module",
        "free_bytes",
        "trace",
        "error",
        "register_native",
    ] {
        assert!(header.contains(field), "host ABI callback {field} missing from header");
    }
    for tag in [
        "GTTS_VALUE_NIL",
        "GTTS_VALUE_VOID",
        "GTTS_VALUE_BOOL",
        "GTTS_VALUE_INT",
        "GTTS_VALUE_UINT",
        "GTTS_VALUE_LONG",
        "GTTS_VALUE_ULONG",
        "GTTS_VALUE_FLOAT",
        "GTTS_VALUE_DOUBLE",
        "GTTS_VALUE_STRING",
        "GTTS_VALUE_SYMBOL",
        "GTTS_VALUE_OBJECT",
        "GTTS_VALUE_EXCEPTION",
    ] {
        assert!(header.contains(tag), "value tag {tag} missing from header");
    }
}

#[test]
fn lifecycle_values_and_objects_round_trip() {
    let config = GttsVmConfig { struct_size: std::mem::size_of::<GttsVmConfig>() as u32, trace_enabled: 0, trace_objects: 0, max_instructions_per_step: 0 };
    let vm = gtts_vm_ffi::gtts_vm_create(&config, ptr::null());
    assert!(!vm.is_null());
    let mut err = GttsError::default();

    // Array/object operations.
    let mut array = GttsValue::default();
    assert_eq!(gtts_vm_ffi::gtts_vm_new_array(vm, &mut array, &mut err), 0);
    assert_eq!(array.tag, gtts_vm_ffi::abi::TAG_OBJECT);
    let token = array.object;
    let mut kind = 0u32;
    assert_eq!(gtts_vm_ffi::gtts_vm_object_kind(vm, token, &mut kind, &mut err), 0);
    assert_eq!(kind, 1);
    let mut five = GttsValue::default();
    gtts_vm_ffi::gtts_vm_value_new_int(&mut five, 5);
    assert_eq!(gtts_vm_ffi::gtts_vm_object_array_push(vm, token, &five, &mut err), 0);
    let mut count = 0u32;
    assert_eq!(gtts_vm_ffi::gtts_vm_object_array_count(vm, token, &mut count, &mut err), 0);
    assert_eq!(count, 1);
    let mut got = GttsValue::default();
    assert_eq!(gtts_vm_ffi::gtts_vm_object_array_get(vm, token, 0, &mut got, &mut err), 0);
    let mut out_i = 0i32;
    assert_eq!(gtts_vm_ffi::gtts_vm_value_to_int(vm, &got, &mut out_i, &mut err), 0);
    assert_eq!(out_i, 5);

    // Map with string key.
    let mut map = GttsValue::default();
    assert_eq!(gtts_vm_ffi::gtts_vm_new_map(vm, &mut map, &mut err), 0);
    let key_text = CString::new("answer").unwrap();
    let mut key = GttsValue::default();
    assert_eq!(
        gtts_vm_ffi::gtts_vm_value_new_string(vm, key_text.as_ptr(), key_text.as_bytes().len() as u32, &mut key, &mut err),
        0
    );
    assert_eq!(gtts_vm_ffi::gtts_vm_object_map_insert(vm, map.object, &key, &five, &mut err), 0);
    let mut found = 0i32;
    let mut map_out = GttsValue::default();
    assert_eq!(
        gtts_vm_ffi::gtts_vm_object_map_get(vm, map.object, &key, &mut map_out, &mut found, &mut err),
        0
    );
    assert_eq!(found, 1);
    assert_eq!(gtts_vm_ffi::gtts_vm_value_to_int(vm, &map_out, &mut out_i, &mut err), 0);
    assert_eq!(out_i, 5);

    // String conversion.
    let mut text_buf = [0i8; 64];
    let mut len = 0u32;
    assert_eq!(
        gtts_vm_ffi::gtts_vm_value_to_string(vm, &key, text_buf.as_mut_ptr(), 64, &mut len, &mut err),
        0
    );
    assert_eq!(unsafe { CStr::from_ptr(text_buf.as_ptr()) }.to_str().unwrap(), "answer");

    // Canonical graph.
    let mut graph_len = 0u32;
    assert_eq!(
        gtts_vm_ffi::gtts_vm_object_graph(vm, &array, 1, ptr::null_mut(), 0, &mut graph_len, &mut err),
        0
    );
    assert!(graph_len > 0);
    let mut graph_buf = vec![0i8; graph_len as usize + 1];
    assert_eq!(
        gtts_vm_ffi::gtts_vm_object_graph(vm, &array, 1, graph_buf.as_mut_ptr(), graph_buf.len() as u32, &mut graph_len, &mut err),
        0
    );
    let graph = unsafe { CStr::from_ptr(graph_buf.as_ptr()) }.to_str().unwrap();
    assert!(graph.contains("array") && graph.contains("int:5"), "graph was {graph}");

    // Weak handle upgrade while alive.
    let mut weak = 0u64;
    assert_eq!(gtts_vm_ffi::gtts_vm_object_weak(vm, token, &mut weak, &mut err), 0);
    let mut upgraded = 0u64;
    let mut alive = 0i32;
    assert_eq!(gtts_vm_ffi::gtts_vm_object_upgrade(vm, weak, &mut upgraded, &mut alive, &mut err), 0);
    assert_eq!(alive, 1);
    assert_eq!(upgraded, token);

    // Invalid module bytes produce a typed error, not a panic.
    let bad = [0u8; 8];
    let mut module = 0i32;
    let rc = gtts_vm_ffi::gtts_vm_load_module_bytes(vm, bad.as_ptr(), bad.len() as u32, &mut module, &mut err);
    assert_eq!(rc, -1);
    assert!(!c_error_code(&err).is_empty());
    let mut last = GttsError::default();
    assert_eq!(gtts_vm_ffi::gtts_vm_last_error(vm, &mut last), 1);
    assert_eq!(c_error_code(&last), c_error_code(&err));
    let _ = c_error_frame(&err);
    gtts_vm_ffi::gtts_vm_clear_error(vm);
    assert_eq!(gtts_vm_ffi::gtts_vm_last_error(vm, &mut last), 0);

    gtts_vm_ffi::gtts_vm_destroy(vm);
}

#[test]
fn native_spec_validation_and_enumerate_contract() {
    let vm = gtts_vm_ffi::gtts_vm_create(ptr::null(), ptr::null());
    assert!(!vm.is_null());
    let mut err = GttsError::default();
    let name = CString::new("fixture_native").unwrap();
    let spec = gtts_vm_ffi::abi::GttsNativeSpec {
        abi_version: ABI_VERSION_NUMBER,
        name: name.as_ptr(),
        native_id: 42,
        argc: 2,
        flags: 0,
    };
    assert_eq!(gtts_vm_ffi::gtts_vm_validate_native_spec(&spec, &mut err), 0);
    let bad = gtts_vm_ffi::abi::GttsNativeSpec { abi_version: 0, ..spec };
    assert_eq!(gtts_vm_ffi::gtts_vm_validate_native_spec(&bad, &mut err), -1);
    assert_eq!(c_error_code(&err), "ABI_VERSION");

    let mut buf = [0i8; 128];
    let mut len = 0u32;
    assert_eq!(
        gtts_vm_ffi::gtts_vm_enumerate_natives(vm, buf.as_mut_ptr(), 128, &mut len, &mut err),
        0
    );
    assert_eq!(unsafe { CStr::from_ptr(buf.as_ptr()) }.to_str().unwrap(), "[]");
    gtts_vm_ffi::gtts_vm_destroy(vm);
}

// ---- execution through the C ABI with the test host bridge -----------------

use std::os::raw::c_void;
use std::sync::Mutex;

use gtts_vm_ffi::abi::{
    write_cstr_field, GttsHostAbi, GttsNativeId, GttsObjectId, GttsTraceEvent,
};

#[derive(Default)]
struct HostState {
    calls: Vec<(u32, String, Vec<i32>, Vec<String>, Vec<GttsObjectId>)>,
    traces: Vec<(u32, u32, u32, String, String, String)>,
    errors: Vec<(u32, String, String)>,
    array_tokens: Vec<GttsObjectId>,
    callback_guard_rcs: Vec<i32>,
    resolve_guard_rcs: Vec<i32>,
    load_guard_rcs: Vec<i32>,
}

static TEST_LOCK: Mutex<()> = Mutex::new(());

static STATE: Mutex<HostState> = Mutex::new(HostState {
    calls: Vec::new(),
    traces: Vec::new(),
    errors: Vec::new(),
    array_tokens: Vec::new(),
    callback_guard_rcs: Vec::new(),
    resolve_guard_rcs: Vec::new(),
    load_guard_rcs: Vec::new(),
});

fn state() -> std::sync::MutexGuard<'static, HostState> {
    STATE.lock().unwrap_or_else(|e| e.into_inner())
}

fn ptr_text(ptr: *const std::os::raw::c_char) -> String {
    if ptr.is_null() {
        String::new()
    } else {
        unsafe { CStr::from_ptr(ptr) }.to_string_lossy().into_owned()
    }
}

extern "C" fn test_resolve(
    _user: *mut c_void,
    vm: *mut gtts_vm_ffi::abi::GttsVm,
    name: *const std::os::raw::c_char,
    out_id: *mut GttsNativeId,
) -> i32 {
    let resolved_name = ptr_text(name);
    if resolved_name == "bridge_call" {
        // Lifecycle changes must also be refused while a resolve callback runs.
        let replacement = GttsHostAbi::default();
        let set_rc = gtts_vm_ffi::gtts_vm_set_host_abi(vm, &replacement);
        gtts_vm_ffi::gtts_vm_destroy(vm);
        state().resolve_guard_rcs.push(set_rc);
    }
    match resolved_name.as_str() {
        "bridge_call" => {
            unsafe {
                *out_id = 7;
            }
            1
        }
        "bridge_error" => {
            unsafe {
                *out_id = 8;
            }
            1
        }
        _ => 0,
    }
}

extern "C" fn test_invoke(
    _user: *mut c_void,
    vm: *mut gtts_vm_ffi::abi::GttsVm,
    thread_id: u32,
    native_id: GttsNativeId,
    name: *const std::os::raw::c_char,
    out: *mut GttsValue,
    argc: i32,
    argv: *const GttsValue,
    out_error: *mut GttsError,
) -> i32 {
    let name = ptr_text(name);
    let args: Vec<GttsValue> = if argc > 0 && !argv.is_null() {
        unsafe { std::slice::from_raw_parts(argv, argc as usize) }.to_vec()
    } else {
        Vec::new()
    };
    if name == "bridge_error" {
        if !out_error.is_null() {
            unsafe {
                (*out_error).code.fill(0);
                (*out_error).message.fill(0);
                write_cstr_field(&mut (*out_error).code, "E_BRIDGE");
                write_cstr_field(&mut (*out_error).message, "bridge native failure");
                (*out_error).thread_id = thread_id;
            }
        }
        return -1;
    }
    // avatar: arg0 instance, arg1 array, arg2 int, arg3 string.
    let ints: Vec<i32> = args
        .iter()
        .filter(|v| v.tag == gtts_vm_ffi::abi::TAG_INT)
        .map(|v| (v.bits as u32) as i32)
        .collect();
    let strings: Vec<String> = args
        .iter()
        .filter(|v| v.tag == gtts_vm_ffi::abi::TAG_STRING)
        .map(|v| {
            let bytes = if v.string_ptr.is_null() || v.string_len == 0 {
                &[][..]
            } else {
                unsafe { std::slice::from_raw_parts(v.string_ptr as *const u8, v.string_len as usize) }
            };
            String::from_utf8_lossy(bytes).into_owned()
        })
        .collect();
    let object_tokens: Vec<GttsObjectId> =
        args.iter().filter(|v| v.tag == gtts_vm_ffi::abi::TAG_OBJECT).map(|v| v.object).collect();
    {
        let mut st = state();
        st.calls.push((native_id, name.clone(), ints.clone(), strings.clone(), object_tokens.clone()));
    }
    if name == "bridge_call" {
        // Host ABI replacement and VM destruction must be refused while this
        // native callback is active; the VM must stay alive for the outer call.
        let replacement = GttsHostAbi::default();
        let set_rc = gtts_vm_ffi::gtts_vm_set_host_abi(vm, &replacement);
        gtts_vm_ffi::gtts_vm_destroy(vm);
        state().callback_guard_rcs.push(set_rc);
    }
    if args.len() < 3 || args[0].tag != gtts_vm_ffi::abi::TAG_OBJECT || args[1].tag != gtts_vm_ffi::abi::TAG_OBJECT {
        return -1;
    }
    // Re-enter the script method `twice` on arg0 with arg2.
    let recv = args[0];
    let arg = args[2];
    let mut method_out = GttsValue::default();
    let mut err = GttsError::default();
    let rc = gtts_vm_ffi::gtts_vm_call_method(
        vm,
        thread_id,
        &recv,
        CString::new("twice").unwrap().as_ptr(),
        1,
        &arg,
        &mut method_out,
        &mut err,
    );
    if rc != 0 {
        return -1;
    }
    // Mutate arg1 array through the shared object token.
    let array_token = args[1].object;
    let push_rc = gtts_vm_ffi::gtts_vm_object_array_push(vm, array_token, &method_out, &mut err);
    if push_rc != 0 {
        return -1;
    }
    {
        let mut st = state();
        st.array_tokens.push(array_token);
    }
    if !out.is_null() {
        unsafe {
            *out = method_out;
        }
    }
    0
}

extern "C" fn test_load_module(
    _user: *mut c_void,
    vm: *mut gtts_vm_ffi::abi::GttsVm,
    _path: *const std::os::raw::c_char,
    out_bytes: *mut *mut u8,
    out_len: *mut u32,
    _out_error: *mut GttsError,
) -> i32 {
    let replacement = GttsHostAbi::default();
    let set_rc = gtts_vm_ffi::gtts_vm_set_host_abi(vm, &replacement);
    gtts_vm_ffi::gtts_vm_destroy(vm);
    state().load_guard_rcs.push(set_rc);
    unsafe {
        if !out_bytes.is_null() {
            *out_bytes = ptr::null_mut();
        }
        if !out_len.is_null() {
            *out_len = 0;
        }
    }
    0
}

extern "C" fn test_trace(
    _user: *mut c_void,
    _vm: *mut gtts_vm_ffi::abi::GttsVm,
    event: *const GttsTraceEvent,
) {
    if event.is_null() {
        return;
    }
    let ev = unsafe { *event };
    let rec = (
        ev.kind,
        ev.native_id,
        ev.opcode,
        ptr_text(ev.native_name),
        ptr_text(ev.args),
        ptr_text(ev.detail),
    );
    state().traces.push(rec);
}

extern "C" fn test_error(
    _user: *mut c_void,
    _vm: *mut gtts_vm_ffi::abi::GttsVm,
    thread_id: u32,
    error: *const GttsError,
) {
    if error.is_null() {
        return;
    }
    let e = unsafe { *error };
    let end_c = e.code.iter().position(|b| *b == 0).unwrap_or(e.code.len());
    let end_m = e.message.iter().position(|b| *b == 0).unwrap_or(e.message.len());
    let code = String::from_utf8_lossy(&e.code[..end_c]).to_string();
    let message = String::from_utf8_lossy(&e.message[..end_m]).to_string();
    state().errors.push((thread_id, code, message));
}

fn fixture_path(name: &str) -> CString {
    let path = format!("{}/../../runtime/adhoc/tests/fixtures/{}", env!("CARGO_MANIFEST_DIR"), name);
    CString::new(path).unwrap()
}

#[test]
fn c_abi_script_run_native_reentry_mutation_and_trace() {
    let _test_guard = TEST_LOCK.lock().unwrap_or_else(|e| e.into_inner());
    {
        let mut st = state();
        *st = HostState::default();
    }
    let mut host = GttsHostAbi::default();
    host.user = 0x1234 as *mut c_void;
    host.resolve_native = Some(test_resolve);
    host.invoke_native = Some(test_invoke);
    host.trace = Some(test_trace);
    host.error = Some(test_error);
    let config = GttsVmConfig {
        struct_size: std::mem::size_of::<GttsVmConfig>() as u32,
        trace_enabled: 1,
        trace_objects: 0,
        max_instructions_per_step: 0,
    };
    let vm = gtts_vm_ffi::gtts_vm_create(&config, &host);
    assert!(!vm.is_null());
    let mut err = GttsError::default();
    let mut module = 0i32;
    let path = fixture_path("bridge_main.adc");
    assert_eq!(
        gtts_vm_ffi::gtts_vm_load_module_file(vm, path.as_ptr(), &mut module, &mut err),
        0,
        "load failed: {}",
        c_error_code(&err)
    );
    assert!(module >= 0);
    let mut found = 0i32;
    let entry = CString::new("twice").unwrap();
    assert_eq!(
        gtts_vm_ffi::gtts_vm_module_find_entry(vm, module, entry.as_ptr(), &mut found, &mut err),
        0
    );
    assert_eq!(found, 1);
    let mut negative_found = 0i32;
    assert_ne!(
        gtts_vm_ffi::gtts_vm_module_find_entry(vm, -1, entry.as_ptr(), &mut negative_found, &mut err),
        0,
        "negative module id must fail"
    );
    assert_eq!(c_error_code(&err), "BAD_MODULE");
    let mut tid = 0u32;
    assert_eq!(
        gtts_vm_ffi::gtts_vm_thread_create_root(vm, module, 0, ptr::null(), &mut tid, &mut err),
        0,
        "create failed: {}",
        c_error_code(&err)
    );
    let mut result = GttsValue::default();
    let mut state_out = -1i32;
    let rc = gtts_vm_ffi::gtts_vm_thread_run(vm, tid, &mut result, &mut state_out, &mut err);
    assert_eq!(
        rc,
        0,
        "run failed: {} / {} pc={} line={}",
        c_error_code(&err),
        c_error_frame(&err),
        err.pc,
        err.line
    );
    assert_eq!(state_out, 1);
    let mut int_result = 0i32;
    assert_eq!(gtts_vm_ffi::gtts_vm_value_to_int(vm, &result, &mut int_result, &mut err), 0);
    assert_eq!(int_result, 10, "script should return arr[1] pushed by native");

    let st = state();
    assert_eq!(st.calls.len(), 2, "two native calls expected");
    assert_eq!(st.calls[0].0, 7);
    assert_eq!(st.calls[0].2, vec![21]);
    assert_eq!(st.calls[0].3, vec!["hello".to_string()]);
    assert_eq!(st.calls[1].2, vec![5]);
    assert_eq!(st.calls[1].3, vec!["world".to_string()]);
    assert_eq!(st.calls[0].4.len(), 2);
    assert_eq!(st.calls[0].4[0], st.calls[1].4[0], "same receiver token");
    assert_eq!(st.calls[0].4[1], st.calls[1].4[1], "same array token");
    assert_eq!(st.array_tokens.len(), 2);
    assert_eq!(st.array_tokens[0], st.array_tokens[1]);
    assert_eq!(st.callback_guard_rcs, vec![-1, -1], "replacing host ABI inside a callback must be refused");
    assert!(!st.resolve_guard_rcs.is_empty(), "resolve callback guard must run");
    assert!(st.resolve_guard_rcs.iter().all(|rc| *rc == -1), "resolve callback must refuse host ABI replacement");

    let native_events: Vec<_> = st.traces.iter().filter(|e| e.0 == 3).collect();
    assert!(native_events.len() >= 2, "native trace events expected: {:?}", st.traces.len());
    assert_eq!(native_events[0].1, 7);
    assert_eq!(native_events[0].3, "bridge_call");
    assert!(native_events[0].4.contains("int:21"), "trace args: {}", native_events[0].4);
    assert!(native_events[1].4.contains("int:5"), "trace args: {}", native_events[1].4);
    assert!(st.traces.iter().any(|e| e.0 == 1), "instruction trace events expected");
    assert_eq!(gtts_vm_ffi::gtts_vm_native_call_count(vm), 2);
    assert!(gtts_vm_ffi::gtts_vm_instruction_count(vm) > 0);
    drop(st);
    gtts_vm_ffi::gtts_vm_destroy(vm);
}

#[test]
fn c_abi_native_error_maps_to_thread_error_state() {
    let _test_guard = TEST_LOCK.lock().unwrap_or_else(|e| e.into_inner());
    {
        let mut st = state();
        *st = HostState::default();
    }
    let mut host = GttsHostAbi::default();
    host.user = 0x1234 as *mut c_void;
    host.resolve_native = Some(test_resolve);
    host.invoke_native = Some(test_invoke);
    host.trace = Some(test_trace);
    host.error = Some(test_error);
    let config = GttsVmConfig {
        struct_size: std::mem::size_of::<GttsVmConfig>() as u32,
        trace_enabled: 1,
        trace_objects: 0,
        max_instructions_per_step: 0,
    };
    let vm = gtts_vm_ffi::gtts_vm_create(&config, &host);
    assert!(!vm.is_null());
    let mut err = GttsError::default();
    let mut module = 0i32;
    let path = fixture_path("bridge_error.adc");
    assert_eq!(gtts_vm_ffi::gtts_vm_load_module_file(vm, path.as_ptr(), &mut module, &mut err), 0);
    let mut tid = 0u32;
    assert_eq!(
        gtts_vm_ffi::gtts_vm_thread_create_root(vm, module, 0, ptr::null(), &mut tid, &mut err),
        0
    );
    let mut result = GttsValue::default();
    let mut state_out = -1i32;
    let rc = gtts_vm_ffi::gtts_vm_thread_run(vm, tid, &mut result, &mut state_out, &mut err);
    assert_eq!(rc, -1);
    assert_eq!(state_out, 5, "error thread state");
    assert_eq!(c_error_code(&err), "E_BRIDGE");
    let mut thread_err = GttsError::default();
    assert_eq!(gtts_vm_ffi::gtts_vm_thread_get_error(vm, tid, &mut thread_err), 1);
    assert_eq!(c_error_code(&thread_err), "E_BRIDGE");
    let mut alive = -1i32;
    assert_eq!(gtts_vm_ffi::gtts_vm_thread_is_alive(vm, tid, &mut alive, &mut err), 0);
    assert_eq!(alive, 0);
    let st = state();
    assert_eq!(st.errors.len(), 1);
    assert_eq!(st.errors[0].1, "E_BRIDGE");
    assert!(st.errors[0].2.contains("bridge native failure"));
    assert!(st.traces.iter().any(|e| e.0 == 3 && e.1 == 8));
    drop(st);
    gtts_vm_ffi::gtts_vm_destroy(vm);
}

#[test]
fn c_abi_thread_step_yield_resume_boundary_and_group() {
    let config = GttsVmConfig {
        struct_size: std::mem::size_of::<GttsVmConfig>() as u32,
        trace_enabled: 1,
        trace_objects: 0,
        max_instructions_per_step: 0,
    };
    let vm = gtts_vm_ffi::gtts_vm_create(&config, ptr::null());
    let mut err = GttsError::default();
    let mut module = 0i32;
    let path = fixture_path("bridge_yield.adc");
    assert_eq!(gtts_vm_ffi::gtts_vm_load_module_file(vm, path.as_ptr(), &mut module, &mut err), 0);
    let mut tid = 0u32;
    assert_eq!(
        gtts_vm_ffi::gtts_vm_thread_create_root(vm, module, 0, ptr::null(), &mut tid, &mut err),
        0
    );
    let mut state_out = -1i32;
    assert_eq!(gtts_vm_ffi::gtts_vm_thread_step(vm, tid, 2, &mut state_out, &mut err), 0);
    assert_eq!(state_out, 2, "yielded after two instructions");
    assert!(gtts_vm_ffi::gtts_vm_step_count(vm) >= 1);
    assert!(gtts_vm_ffi::gtts_vm_instruction_count(vm) >= 2);
    let mut result = GttsValue::default();
    assert_eq!(gtts_vm_ffi::gtts_vm_thread_get_result(vm, tid, &mut result, &mut err), 0);
    let mut ival = 0i32;
    assert_eq!(gtts_vm_ffi::gtts_vm_value_to_int(vm, &result, &mut ival, &mut err), 0);
    assert_eq!(ival, 7);
    assert_eq!(gtts_vm_ffi::gtts_vm_thread_notify_boundary(vm, tid, &mut err), 0);
    assert_eq!(gtts_vm_ffi::gtts_vm_thread_resume(vm, tid, &mut err), 0);
    let mut state_after = -1i32;
    assert_eq!(
        gtts_vm_ffi::gtts_vm_thread_run(vm, tid, &mut result, &mut state_after, &mut err),
        0
    );
    assert_eq!(state_after, 1);
    assert_eq!(gtts_vm_ffi::gtts_vm_value_to_int(vm, &result, &mut ival, &mut err), 0);
    assert_eq!(ival, 9);

    // Group run on two fresh yield threads: deterministic round-robin with pending count.
    let mut t1 = 0u32;
    let mut t2 = 0u32;
    assert_eq!(gtts_vm_ffi::gtts_vm_thread_create_root(vm, module, 0, ptr::null(), &mut t1, &mut err), 0);
    assert_eq!(gtts_vm_ffi::gtts_vm_thread_create_root(vm, module, 0, ptr::null(), &mut t2, &mut err), 0);
    let threads = [t1, t2];
    let mut out_threads = [0u32; 4];
    let mut out_values: [GttsValue; 4] = [GttsValue::default(); 4];
    let mut result_count = 0u32;
    let mut pending = 0u32;
    let mut slices = 0u32;
    assert_eq!(
        gtts_vm_ffi::gtts_vm_run_group(
            vm,
            threads.as_ptr(),
            2,
            2,
            10,
            out_threads.as_mut_ptr(),
            out_values.as_mut_ptr(),
            4,
            &mut result_count,
            &mut pending,
            &mut slices,
            &mut err,
        ),
        0
    );
    assert_eq!(result_count, 2);
    assert_eq!(pending, 0);
    assert!(slices >= 2);
    assert_eq!(out_threads[0], t1);
    assert_eq!(out_threads[1], t2);
    let mut v0 = 0i32;
    let mut v1 = 0i32;
    assert_eq!(gtts_vm_ffi::gtts_vm_value_to_int(vm, &out_values[0], &mut v0, &mut err), 0);
    assert_eq!(gtts_vm_ffi::gtts_vm_value_to_int(vm, &out_values[1], &mut v1, &mut err), 0);
    assert_eq!(v0, 9);
    assert_eq!(v1, 9);
    gtts_vm_ffi::gtts_vm_destroy(vm);
}

#[test]
fn load_module_callback_guard_refuses_lifecycle_changes() {
    let _test_guard = TEST_LOCK.lock().unwrap_or_else(|e| e.into_inner());
    {
        let mut st = state();
        *st = HostState::default();
    }
    let mut host = GttsHostAbi::default();
    host.user = 0x5678 as *mut c_void;
    host.load_module = Some(test_load_module);
    let config = GttsVmConfig {
        struct_size: std::mem::size_of::<GttsVmConfig>() as u32,
        trace_enabled: 0,
        trace_objects: 0,
        max_instructions_per_step: 0,
    };
    let vm = gtts_vm_ffi::gtts_vm_create(&config, &host);
    assert!(!vm.is_null());
    let mut err = GttsError::default();
    let mut module = 0i32;
    let path = fixture_path("bridge_require_rel.adc");
    assert_eq!(gtts_vm_ffi::gtts_vm_load_module_file(vm, path.as_ptr(), &mut module, &mut err), 0);
    assert!(module >= 0);
    let mut tid = 0u32;
    assert_eq!(
        gtts_vm_ffi::gtts_vm_thread_create_root(vm, module, 0, ptr::null(), &mut tid, &mut err),
        0
    );
    let mut result = GttsValue::default();
    let mut state_out = -1i32;
    let rc = gtts_vm_ffi::gtts_vm_thread_run(vm, tid, &mut result, &mut state_out, &mut err);
    assert_ne!(rc, 0, "missing host module must fail");
    assert_eq!(c_error_code(&err), "MODULE_NOT_FOUND");
    {
        let st = state();
        assert!(!st.load_guard_rcs.is_empty(), "load_module callback guard must run");
        assert!(st.load_guard_rcs.iter().all(|r| *r == -1), "load_module callback must refuse host ABI replacement");
    }
    // The VM survived the attempted destroy from the callback and remains usable.
    let mut array = GttsValue::default();
    assert_eq!(gtts_vm_ffi::gtts_vm_new_array(vm, &mut array, &mut err), 0);
    gtts_vm_ffi::gtts_vm_destroy(vm);
}

#[test]
fn cost_model_c_abi_and_budget_estimation() {
    let model_path = CString::new(format!("{}/../../runtime/bench/cost_model.json", env!("CARGO_MANIFEST_DIR"))).unwrap();
    let mut err = GttsError::default();
    let model = gtts_vm_ffi::gtts_cost_model_load_file(model_path.as_ptr(), &mut err);
    assert!(!model.is_null(), "cost model load failed: {}", c_error_code(&err));
    let counts = gtts_vm_ffi::abi::GttsCostCounts { instructions: 288, steps: 1, native_calls: 0, allocations: 0, ..Default::default() };
    let mut over = gtts_vm_ffi::abi::GttsCostEstimate {
        script_us: 0.0,
        native_body_us: 0.0,
        total_us: 0.0,
        instructions_us: 0.0,
        steps_us: 0.0,
        native_calls_us: 0.0,
        allocations_us: 0.0,
        calls_us: 0.0,
        binary_ops_us: 0.0,
        attr_ops_us: 0.0,
        string_bytes_us: 0.0,
        base_us: 0.0,
        budget_us: 0.0,
        has_budget: 0,
        over_budget: 0,
        native_body_included: 0,
        note: ptr::null(),
    };
    assert_eq!(
        gtts_vm_ffi::gtts_cost_model_estimate(model, &counts, 10.0, 1, &mut over, &mut err),
        0
    );
    assert_eq!(over.has_budget, 1);
    assert_eq!(over.over_budget, 1);
    assert!(over.script_us > 10.0);
    assert_eq!(over.native_body_us, 0.0);
    assert_eq!(over.native_body_included, 0);
    assert_eq!(over.budget_us, 10.0);
    assert!(!over.note.is_null());

    let mut under = over;
    assert_eq!(
        gtts_vm_ffi::gtts_cost_model_estimate(model, &counts, 100000.0, 1, &mut under, &mut err),
        0
    );
    assert_eq!(under.over_budget, 0);
    assert_eq!(under.has_budget, 1);
    assert_eq!(under.over_budget, 0);
    let mut unbounded = over;
    assert_eq!(
        gtts_vm_ffi::gtts_cost_model_estimate(model, &counts, 0.0, 0, &mut unbounded, &mut err),
        0
    );
    assert_eq!(unbounded.has_budget, 0);
    assert_eq!(unbounded.over_budget, -1);
    assert_eq!(unbounded.budget_us, 0.0);

    gtts_vm_ffi::gtts_cost_model_destroy(model);
    let bad = CString::new("{not json").unwrap();
    let none = gtts_vm_ffi::gtts_cost_model_parse(bad.as_ptr(), &mut err);
    assert!(none.is_null());
    assert_eq!(c_error_code(&err), "COST_MODEL");
}

