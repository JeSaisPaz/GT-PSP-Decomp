//! C ABI types and value/error/host-callback conversion.

use std::cell::{Cell, RefCell};
use std::collections::VecDeque;
use std::ffi::{CStr, CString};
use std::os::raw::{c_char, c_void};
use std::ptr;

use gtts_vm::{
    Host, NativeId, Object, ThreadState, TraceEvent, Value, VmError, VmResult,
};

pub const ABI_VERSION_MAJOR: u32 = 1;
pub const ABI_VERSION_MINOR: u32 = 0;
pub const ABI_VERSION_PATCH: u32 = 0;
pub const ABI_VERSION_NUMBER: u32 =
    (ABI_VERSION_MAJOR << 16) | (ABI_VERSION_MINOR << 8) | ABI_VERSION_PATCH;

pub const ERROR_CODE_MAX: usize = 32;
pub const ERROR_MESSAGE_MAX: usize = 256;
pub const ERROR_FRAME_MAX: usize = 128;
/// Bound on retained C string bytes returned through the C ABI. Pointers stay
/// valid until enough further string-producing results evict old entries; C
/// consumers should copy string bytes before retaining long-term.
pub const MAX_OWNED_STRING_BYTES: usize = 1 << 20;

#[derive(Default)]
pub struct OwnedStrings {
    entries: VecDeque<CString>,
    bytes: usize,
}

impl OwnedStrings {
    pub fn store(&mut self, bytes: &[u8]) -> (*const c_char, u32) {
        let clean: Vec<u8> = bytes.iter().copied().filter(|b| *b != 0).collect();
        let c = CString::new(clean).unwrap_or_default();
        let len = c.as_bytes().len() as u32;
        while !self.entries.is_empty() && self.bytes.saturating_add(len as usize) > MAX_OWNED_STRING_BYTES {
            if let Some(old) = self.entries.pop_front() {
                self.bytes = self.bytes.saturating_sub(old.as_bytes().len());
            }
        }
        let ptr = c.as_ptr();
        self.bytes = self.bytes.saturating_add(len as usize);
        self.entries.push_back(c);
        (ptr, len)
    }

    pub fn len_entries(&self) -> usize {
        self.entries.len()
    }

    pub fn retained_bytes(&self) -> usize {
        self.bytes
    }
}

thread_local! {
    static CALLBACK_DEPTH: Cell<u32> = const { Cell::new(0) };
}

pub fn callback_depth() -> u32 {
    CALLBACK_DEPTH.with(|d| d.get())
}

pub fn enter_callback() -> u32 {
    CALLBACK_DEPTH.with(|d| {
        let next = d.get().saturating_add(1);
        d.set(next);
        next
    })
}

pub fn leave_callback() {
    CALLBACK_DEPTH.with(|d| d.set(d.get().saturating_sub(1)));
}

#[repr(C)]
pub struct GttsVm {
    _private: [u8; 0],
}

#[repr(C)]
pub struct GttsCostModel {
    _private: [u8; 0],
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct GttsCostCounts {
    pub instructions: u64,
    pub steps: u64,
    pub native_calls: u64,
    pub allocations: u64,
    pub calls: u64,
    pub binary_ops: u64,
    pub attr_ops: u64,
    pub string_bytes: u64,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct GttsCostEstimate {
    pub script_us: f64,
    pub native_body_us: f64,
    pub total_us: f64,
    pub instructions_us: f64,
    pub steps_us: f64,
    pub native_calls_us: f64,
    pub allocations_us: f64,
    pub calls_us: f64,
    pub binary_ops_us: f64,
    pub attr_ops_us: f64,
    pub string_bytes_us: f64,
    pub base_us: f64,
    pub budget_us: f64,
    pub has_budget: i32,
    pub over_budget: i32,
    pub native_body_included: i32,
    pub note: *const c_char,
}

pub type GttsModuleId = i32;
pub type GttsThreadId = u32;
pub type GttsObjectId = u64;
pub type GttsNativeId = u32;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct GttsValue {
    pub tag: i32,
    pub flags: u32,
    pub bits: u64,
    pub string_ptr: *const c_char,
    pub string_len: u32,
    pub reserved0: u32,
    pub object: GttsObjectId,
}

pub const TAG_NIL: i32 = 0;
pub const TAG_VOID: i32 = 1;
pub const TAG_BOOL: i32 = 2;
pub const TAG_INT: i32 = 3;
pub const TAG_UINT: i32 = 4;
pub const TAG_LONG: i32 = 5;
pub const TAG_ULONG: i32 = 6;
pub const TAG_FLOAT: i32 = 7;
pub const TAG_DOUBLE: i32 = 8;
pub const TAG_STRING: i32 = 9;
pub const TAG_SYMBOL: i32 = 10;
pub const TAG_OBJECT: i32 = 11;
pub const TAG_EXCEPTION: i32 = 12;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct GttsError {
    pub code: [u8; ERROR_CODE_MAX],
    pub message: [u8; ERROR_MESSAGE_MAX],
    pub frame: [u8; ERROR_FRAME_MAX],
    pub thread_id: u32,
    pub pc: u32,
    pub line: u32,
    pub caught: u32,
}

impl Default for GttsError {
    fn default() -> Self {
        GttsError {
            code: [0; ERROR_CODE_MAX],
            message: [0; ERROR_MESSAGE_MAX],
            frame: [0; ERROR_FRAME_MAX],
            thread_id: 0,
            pc: 0,
            line: 0,
            caught: 0,
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct GttsTraceEvent {
    pub seq: u64,
    pub kind: u32,
    pub thread: u32,
    pub native_id: u32,
    pub opcode: u32,
    pub native_name: *const c_char,
    pub args: *const c_char,
    pub detail: *const c_char,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct GttsHostAbi {
    pub abi_version: u32,
    pub struct_size: u32,
    pub user: *mut c_void,
    pub resolve_native: Option<
        extern "C" fn(user: *mut c_void, vm: *mut GttsVm, name: *const c_char, out_id: *mut GttsNativeId) -> i32,
    >,
    pub invoke_native: Option<
        extern "C" fn(
            user: *mut c_void,
            vm: *mut GttsVm,
            thread_id: u32,
            native_id: GttsNativeId,
            name: *const c_char,
            out: *mut GttsValue,
            argc: i32,
            argv: *const GttsValue,
            out_error: *mut GttsError,
        ) -> i32,
    >,
    pub load_module: Option<
        extern "C" fn(
            user: *mut c_void,
            vm: *mut GttsVm,
            path: *const c_char,
            out_bytes: *mut *mut u8,
            out_len: *mut u32,
            out_error: *mut GttsError,
        ) -> i32,
    >,
    pub free_bytes: Option<extern "C" fn(user: *mut c_void, bytes: *mut u8, len: u32)>,
    pub trace: Option<extern "C" fn(user: *mut c_void, vm: *mut GttsVm, event: *const GttsTraceEvent)>,
    pub error: Option<extern "C" fn(user: *mut c_void, vm: *mut GttsVm, thread_id: u32, error: *const GttsError)>,
    pub register_native:
        Option<extern "C" fn(user: *mut c_void, vm: *mut GttsVm, name: *const c_char, native_id: u32) -> i32>,
}

impl Default for GttsHostAbi {
    fn default() -> Self {
        GttsHostAbi {
            abi_version: ABI_VERSION_NUMBER,
            struct_size: std::mem::size_of::<GttsHostAbi>() as u32,
            user: ptr::null_mut(),
            resolve_native: None,
            invoke_native: None,
            load_module: None,
            free_bytes: None,
            trace: None,
            error: None,
            register_native: None,
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct GttsVmConfig {
    pub struct_size: u32,
    pub trace_enabled: u32,
    pub trace_objects: u32,
    pub max_instructions_per_step: u32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct GttsNativeSpec {
    pub abi_version: u32,
    pub name: *const c_char,
    pub native_id: u32,
    pub argc: i32,
    pub flags: u32,
}

/// Active outer call context for re-entrant C ABI calls from a native callback.
pub struct ActiveCall {
    pub vm_handle: usize,
    pub vm: *mut gtts_vm::Vm,
    pub host: *mut FfiHost,
}

thread_local! {
    static ACTIVE_CALL: RefCell<Option<ActiveCall>> = const { RefCell::new(None) };
}

pub struct FfiHost {
    pub abi: GttsHostAbi,
    pub has_abi: bool,
    pub vm_handle: *mut GttsVm,
}

impl FfiHost {
    pub fn new(abi: GttsHostAbi) -> Self {
        FfiHost { abi, has_abi: true, vm_handle: ptr::null_mut() }
    }

    pub fn null() -> Self {
        FfiHost { abi: GttsHostAbi::default(), has_abi: false, vm_handle: ptr::null_mut() }
    }
}

pub fn set_active_call(ctx: ActiveCall) -> Option<ActiveCall> {
    ACTIVE_CALL.with(|slot| slot.borrow_mut().replace(ctx))
}

pub fn restore_active_call(prev: Option<ActiveCall>) {
    ACTIVE_CALL.with(|slot| *slot.borrow_mut() = prev);
}

pub fn active_call_for(vm_handle: *mut GttsVm) -> Option<(usize, *mut gtts_vm::Vm, *mut FfiHost)> {
    ACTIVE_CALL.with(|slot| {
        slot.borrow().as_ref().and_then(|a| {
            if a.vm_handle == vm_handle as usize {
                Some((a.vm_handle, a.vm, a.host))
            } else {
                None
            }
        })
    })
}

pub fn value_token(id: usize) -> GttsObjectId {
    id as u64 + 1
}

pub fn token_object(token: GttsObjectId) -> Option<usize> {
    if token == 0 {
        None
    } else {
        Some((token - 1) as usize)
    }
}

pub fn cstr_to_string(ptr: *const c_char) -> VmResult<String> {
    if ptr.is_null() {
        return Err(VmError::runtime("NULL_STRING", "null C string pointer"));
    }
    unsafe { CStr::from_ptr(ptr) }
        .to_str()
        .map(|s| s.to_string())
        .map_err(|_| VmError::runtime("BAD_UTF8", "C string is not valid UTF-8"))
}

pub fn raw_bytes_to_string(ptr: *const c_char, len: u32) -> VmResult<String> {
    if len == 0 {
        return Ok(String::new());
    }
    if ptr.is_null() {
        return Err(VmError::runtime("NULL_STRING", "null string pointer with nonzero length"));
    }
    let bytes = unsafe { std::slice::from_raw_parts(ptr as *const u8, len as usize) };
    String::from_utf8(bytes.to_vec()).map_err(|_| VmError::runtime("BAD_UTF8", "string value is not valid UTF-8"))
}

pub fn value_to_c(value: &Value, owned: &mut OwnedStrings) -> GttsValue {
    let mut out = GttsValue { tag: TAG_NIL, flags: 0, bits: 0, string_ptr: ptr::null(), string_len: 0, reserved0: 0, object: 0 };
    match value {
        Value::Nil => out.tag = TAG_NIL,
        Value::Void { source, line } => {
            out.tag = TAG_VOID;
            out.bits = *line as u64;
            let (p, l) = owned.store(source.as_bytes());
            out.string_ptr = p;
            out.string_len = l;
        }
        Value::Bool(b) => {
            out.tag = TAG_BOOL;
            out.bits = *b as u64;
        }
        Value::Int(v) => {
            out.tag = TAG_INT;
            out.bits = (*v as u32) as u64;
        }
        Value::UInt(v) => {
            out.tag = TAG_UINT;
            out.bits = *v as u64;
        }
        Value::Long(v) => {
            out.tag = TAG_LONG;
            out.bits = *v as u64;
        }
        Value::ULong(v) => {
            out.tag = TAG_ULONG;
            out.bits = *v;
        }
        Value::Float(v) => {
            out.tag = TAG_FLOAT;
            out.bits = v.to_bits() as u64;
        }
        Value::Double(v) => {
            out.tag = TAG_DOUBLE;
            out.bits = v.to_bits();
        }
        Value::String(s) => {
            out.tag = TAG_STRING;
            let (p, l) = owned.store(s.as_bytes());
            out.string_ptr = p;
            out.string_len = l;
        }
        Value::Symbol(s) => {
            out.tag = TAG_SYMBOL;
            let (p, l) = owned.store(s.as_bytes());
            out.string_ptr = p;
            out.string_len = l;
        }
        Value::Object(id) => {
            out.tag = TAG_OBJECT;
            out.object = value_token(*id);
        }
        Value::Exception(msg) => {
            out.tag = TAG_EXCEPTION;
            let (p, l) = owned.store(msg.as_bytes());
            out.string_ptr = p;
            out.string_len = l;
        }
    }
    out
}

pub fn c_to_value(value: &GttsValue) -> VmResult<Value> {
    match value.tag {
        TAG_NIL => Ok(Value::Nil),
        TAG_VOID => {
            let source = raw_bytes_to_string(value.string_ptr, value.string_len)?;
            Ok(Value::Void { source, line: value.bits as u32 })
        }
        TAG_BOOL => Ok(Value::Bool(value.bits != 0)),
        TAG_INT => Ok(Value::Int((value.bits as u32) as i32)),
        TAG_UINT => Ok(Value::UInt(value.bits as u32)),
        TAG_LONG => Ok(Value::Long(value.bits as i64)),
        TAG_ULONG => Ok(Value::ULong(value.bits)),
        TAG_FLOAT => Ok(Value::Float(f32::from_bits(value.bits as u32))),
        TAG_DOUBLE => Ok(Value::Double(f64::from_bits(value.bits))),
        TAG_STRING => Ok(Value::String(raw_bytes_to_string(value.string_ptr, value.string_len)?)),
        TAG_SYMBOL => Ok(Value::Symbol(raw_bytes_to_string(value.string_ptr, value.string_len)?)),
        TAG_OBJECT => {
            let id = token_object(value.object)
                .ok_or_else(|| VmError::runtime("BAD_OBJECT", "OBJECT value has null object token"))?;
            Ok(Value::Object(id))
        }
        TAG_EXCEPTION => Ok(Value::Exception(raw_bytes_to_string(value.string_ptr, value.string_len)?)),
        other => Err(VmError::runtime("BAD_VALUE_TAG", format!("unknown GttsValue tag {}", other))),
    }
}

pub fn write_cstr_field<const N: usize>(dst: &mut [u8; N], text: &str) {
    dst.fill(0);
    let bytes = text.as_bytes();
    let n = bytes.len().min(N.saturating_sub(1));
    dst[..n].copy_from_slice(&bytes[..n]);
}

pub fn to_cerror(err: &VmError, thread_id: u32) -> GttsError {
    let mut out = GttsError::default();
    write_cstr_field(&mut out.code, err.code());
    write_cstr_field(&mut out.message, &err.message());
    out.thread_id = thread_id;
    if let VmError::Runtime(r) = err {
        out.pc = r.pc.unwrap_or(0) as u32;
        out.line = r.line.unwrap_or(0);
        if let Some(frame) = &r.frame {
            write_cstr_field(&mut out.frame, frame);
        }
    }
    out
}

pub fn error_from_cerror(err: &GttsError, default_code: &str, default_msg: &str) -> VmError {
    let code = c_array_to_string(&err.code);
    let message = c_array_to_string(&err.message);
    if code.is_empty() && message.is_empty() {
        VmError::runtime(default_code, default_msg)
    } else {
        let msg = if message.is_empty() { code.clone() } else { message };
        VmError::runtime(code, msg)
    }
}

fn c_array_to_string<const N: usize>(arr: &[u8; N]) -> String {
    let end = arr.iter().position(|b| *b == 0).unwrap_or(N);
    String::from_utf8_lossy(&arr[..end]).to_string()
}

fn state_name(state: ThreadState) -> &'static str {
    state.name()
}

impl Host for FfiHost {
    fn resolve_native(&mut self, name: &str) -> Option<NativeId> {
        if !self.has_abi || self.vm_handle.is_null() {
            return None;
        }
        let abi = self.abi;
        let cb = abi.resolve_native?;
        let cname = CString::new(name).ok()?;
        let mut id: GttsNativeId = 0;
        enter_callback();
        let rc = (cb)(abi.user, self.vm_handle, cname.as_ptr(), &mut id);
        leave_callback();
        if rc == 1 {
            Some(id)
        } else {
            None
        }
    }

    fn invoke_native(
        &mut self,
        id: NativeId,
        name: &str,
        args: &mut [Value],
        vm: &mut gtts_vm::Vm,
    ) -> VmResult<Value> {
        if !self.has_abi {
            return Err(VmError::native(id, name, "no host ABI set"));
        }
        let abi = self.abi;
        let cb = abi.invoke_native.ok_or_else(|| VmError::native(id, name, "host has no invoke_native callback"))?;
        let mut owned_args = OwnedStrings::default();
        let c_args: Vec<GttsValue> = args.iter().map(|v| value_to_c(v, &mut owned_args)).collect();
        let cname = CString::new(name).unwrap_or_default();
        let mut out = GttsValue::default();
        let mut err = GttsError::default();
        let thread_id = vm.current_thread_id();
        let vm_handle = self.vm_handle;
        // Transfer the exclusive borrows to raw pointers for the duration of
        // the C callback. All reads of `self`/`vm` happen before this point and
        // neither is touched again until the callback (and any nested re-entry)
        // has returned and restored the active context. This avoids forming a
        // second live `&mut` while the outer reference is suspended.
        let vm_ptr: *mut gtts_vm::Vm = vm;
        let host_ptr: *mut FfiHost = self;
        let prev = set_active_call(ActiveCall {
            vm_handle: vm_handle as usize,
            vm: vm_ptr,
            host: host_ptr,
        });
        enter_callback();
        let rc = (cb)(
            abi.user,
            vm_handle,
            thread_id,
            id,
            cname.as_ptr(),
            &mut out,
            args.len() as i32,
            c_args.as_ptr(),
            &mut err,
        );
        leave_callback();
        restore_active_call(prev);
        if rc != 0 {
            return Err(error_from_cerror(&err, "NATIVE_ERROR", &format!("native {} failed", name)));
        }
        c_to_value(&out)
    }

    fn load_module(&mut self, path: &str) -> Option<Vec<u8>> {
        if !self.has_abi {
            return None;
        }
        let abi = self.abi;
        let cb = abi.load_module?;
        let cpath = CString::new(path).ok()?;
        let mut bytes: *mut u8 = ptr::null_mut();
        let mut len: u32 = 0;
        let mut err = GttsError::default();
        let vm_handle = self.vm_handle;
        enter_callback();
        let rc = (cb)(abi.user, vm_handle, cpath.as_ptr(), &mut bytes, &mut len, &mut err);
        leave_callback();
        if rc != 1 || bytes.is_null() {
            return None;
        }
        let result = unsafe { std::slice::from_raw_parts(bytes, len as usize) }.to_vec();
        if let Some(free) = abi.free_bytes {
            enter_callback();
            (free)(abi.user, bytes, len);
            leave_callback();
        }
        Some(result)
    }

    fn on_error(&mut self, _error: &VmError) {}
}

impl FfiHost {
    pub fn trace_event(&mut self, vm: *mut GttsVm, event: &GttsTraceEvent) {
        if self.has_abi {
            if let Some(cb) = self.abi.trace {
                (cb)(self.abi.user, vm, event);
            }
        }
    }

    pub fn error_event(&mut self, vm: *mut GttsVm, thread_id: u32, error: &GttsError) {
        if self.has_abi {
            if let Some(cb) = self.abi.error {
                (cb)(self.abi.user, vm, thread_id, error);
            }
        }
    }
}

/// Helper to convert a core thread state into the C enum value.
pub fn c_thread_state(state: ThreadState) -> i32 {
    match state {
        ThreadState::Done => 0,
        ThreadState::Returned => 1,
        // The game sets no breakpoints; to it a thread held at one is a waiting one.
        ThreadState::Yielded | ThreadState::Breakpoint => 2,
        ThreadState::Running => 3,
        ThreadState::Ready => 4,
        ThreadState::Error => 5,
    }
}

pub fn object_kind_code(object: &Object) -> u32 {
    match object {
        Object::Array(_) => 1,
        Object::Map(_) => 2,
        Object::Scope(_) => 3,
        Object::Instance(_) => 4,
        Object::Function(_) => 5,
        Object::BoundMethod { .. } => 6,
        Object::Builtin { .. } => 7,
        Object::Native { .. } => 8,
        Object::ElementPair { .. } => 9,
        Object::Weak(_) => 10,
        Object::BoundNative { .. } => 11,
        Object::Iterator { .. } => 12,
    }
}

pub fn trace_event_kind(event: &TraceEvent) -> u32 {
    match event {
        TraceEvent::Instruction { .. } => 1,
        TraceEvent::State { .. } => 2,
        TraceEvent::NativeCall { .. } => 3,
        TraceEvent::ThreadTransition { .. } => 4,
        TraceEvent::Boundary { .. } => 5,
        TraceEvent::Error { .. } => 6,
        TraceEvent::ObjectGraph { .. } => 7,
    }
}

pub fn trace_state_name(state: ThreadState) -> &'static str {
    state_name(state)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn owned_strings_are_bounded_and_keep_latest_pointer_valid() {
        let mut owned = OwnedStrings::default();
        let chunk = "x".repeat(4096);
        let mut last_ptr = ptr::null();
        let mut last_text = String::new();
        let mut last_len = 0u32;
        for i in 0..(MAX_OWNED_STRING_BYTES / chunk.len() + 16) {
            let text = format!("{}-{}", i, chunk);
            let (p, len) = owned.store(text.as_bytes());
            assert_eq!(len as usize, text.len());
            assert!(owned.retained_bytes() <= MAX_OWNED_STRING_BYTES);
            last_ptr = p;
            last_text = text;
            last_len = len;
        }
        assert!(!last_ptr.is_null());
        let bytes = unsafe { std::slice::from_raw_parts(last_ptr as *const u8, last_len as usize) };
        assert_eq!(bytes, last_text.as_bytes());
        assert!(owned.len_entries() <= MAX_OWNED_STRING_BYTES / 4 + 2);
    }
}
