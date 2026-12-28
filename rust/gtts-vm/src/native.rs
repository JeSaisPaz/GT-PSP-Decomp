//! Host boundary: native resolution/invocation, module loading and native out-mutation.

use crate::error::{VmError, VmResult};
use crate::frame::Thread;
use crate::thread::Vm;
use crate::value::{NativeId, Value};

/// The host provides native functions (game natives / curated GTTS natives) and loaded modules.
/// The C ABI later implements this trait; tests use fake hosts.
///
/// `invoke_native` receives the VM itself so a native may re-enter script code
/// (`Vm::call_method_sync`, `Vm::call_function_sync`) on the same object store, preserving
/// object identity and scopes.
pub trait Host {
    /// Resolve a native name to its runtime native id.
    fn resolve_native(&mut self, _name: &str) -> Option<NativeId> {
        None
    }

    /// Invoke a native with the game's 4-argument ABI semantics: a return slot (the returned
    /// Value), the context (the VM), argc and argv. Natives may mutate argument objects through
    /// the VM/object store; returning Err raises a VM error/exception.
    fn invoke_native(
        &mut self,
        _id: NativeId,
        _name: &str,
        _args: &mut [Value],
        _vm: &mut Vm,
    ) -> VmResult<Value> {
        Err(VmError::runtime("UNKNOWN_NATIVE", format!("native {} is not callable", _id)))
    }

    /// Resolve a member on a native/global module or class namespace. The default
    /// asks the host resolver for the qualified `module::member` name.
    fn resolve_native_member(&mut self, module: &str, name: &str) -> Option<NativeId> {
        self.resolve_native(&format!("{}::{}", module, name))
    }

    /// True when a REQUIRE path names a host-provided native/global module
    /// (for example EBOOT's pre-registered `pdistd`) rather than an `.adc` file.
    fn native_module_exists(&mut self, path: &str) -> bool {
        self.resolve_native(path).is_some()
    }

    /// Invoke a bound native method. The default passes the receiver as the
    /// first native argument so hosts can adapt it to their 4-arg ABI.
    fn invoke_native_bound(
        &mut self,
        id: NativeId,
        name: &str,
        receiver: Value,
        args: &mut [Value],
        vm: &mut Vm,
    ) -> VmResult<Value> {
        let mut all = Vec::with_capacity(args.len() + 1);
        all.push(receiver);
        all.extend_from_slice(args);
        self.invoke_native(id, name, &mut all, vm)
    }

    /// Load a script module by path (REQUIRE). Returning None means the module is unavailable.
    fn load_module(&mut self, _path: &str) -> Option<Vec<u8>> {
        None
    }

    /// `thread` is about to run the line of a breakpoint (`Vm::set_breakpoint`).
    /// Return true to stop before that instruction, or false to continue.
    /// A re-entrant script call reports BREAKPOINT_REENTRANT instead of losing its temporary thread.
    fn on_breakpoint(&mut self, _id: u32, _thread: &Thread, _vm: &mut Vm) -> bool { false }

    /// Optional error sink callback (the VM also records its own trace).
    fn on_error(&mut self, _error: &VmError) {}
}

/// Default host: no natives, no module loader.
pub struct NoopHost;

impl Host for NoopHost {}
