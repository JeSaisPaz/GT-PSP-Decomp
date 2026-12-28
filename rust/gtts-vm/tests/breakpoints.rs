//! Breakpoints on a script built by `gtmod build`: fixtures/breakpoints, two files joined into main.adc.
mod common;

use common::TestHost;
use gtts_vm::{Host, ModuleId, NativeId, Thread, ThreadState, Value, Vm, VmConfig, VmResult};

const SCRIPT: &[u8] = include_bytes!("fixtures/breakpoints/main.adc");
// As the build names them: the script itself by its name, what it imports by its path in the mod.
const MAIN: &str = "main.ts";
const NUMBERS: &str = "scripts/lib/numbers.ts";

/// Notes each hit, with the depth of its call. Its native runs `sum` inside itself.
#[derive(Default)]
struct Debugger {
    inner: TestHost,
    hits: Vec<(u32, u32)>,
    clear_after: Option<usize>,
    stop: bool,
}

impl Host for Debugger {
    fn resolve_native(&mut self, name: &str) -> Option<NativeId> {
        self.inner.resolve_native(name)
    }

    fn invoke_native(&mut self, _: NativeId, _: &str, _: &mut [Value], vm: &mut Vm) -> VmResult<Value> {
        vm.call_function_sync(self, 0, "sum", None, &[])
    }

    fn on_breakpoint(&mut self, id: u32, thread: &Thread, vm: &mut Vm) -> bool {
        self.hits.push((id, thread.call_depth));
        if self.clear_after == Some(self.hits.len()) {
            assert!(vm.clear_breakpoint(id));
        }
        self.stop
    }
}

/// The script with its top level run.
fn loaded(host: &mut dyn Host) -> (Vm, ModuleId) {
    let mut vm = Vm::with_config(VmConfig { trace: true, trace_objects: false });
    let module = vm.decode_and_load(SCRIPT).unwrap();
    let top = vm.create_root_thread(module).unwrap();
    vm.run_thread(top, host).unwrap();
    (vm, module)
}

fn sum(vm: &mut Vm, module: ModuleId, host: &mut dyn Host) -> Value {
    let thread = vm.create_function_thread(module, "sum", &[]).unwrap();
    vm.run_thread(thread, host).unwrap()
}

#[test]
fn a_line_is_told_each_time_the_run_comes_to_it() {
    let mut host = Debugger::default();
    let (mut vm, module) = loaded(&mut host);
    let start = vm.set_breakpoint(module, MAIN, 6).unwrap();
    let body = vm.set_breakpoint(module, MAIN, 9).unwrap();
    // In another file, on a line that has code in the first one, too.
    let part = vm.set_breakpoint(module, NUMBERS, 2).unwrap();
    assert_eq!(sum(&mut vm, module, &mut host).as_int(), 6);
    let ids: Vec<u32> = host.hits.iter().map(|hit| hit.0).collect();
    assert_eq!(ids, [start, body, part, body, part, body, part]);
    assert!(host.hits[2].1 > host.hits[1].1, "the called function is deeper: {:?}", host.hits);
}

#[test]
fn a_breakpoint_is_cleared_listed_and_set_once() {
    let mut host = Debugger { clear_after: Some(2), ..Default::default() };
    let (mut vm, module) = loaded(&mut host);
    let body = vm.set_breakpoint(module, MAIN, 9).unwrap();
    assert_eq!(vm.set_breakpoint(module, MAIN, 9).unwrap(), body);
    let other = vm.set_breakpoint(module, MAIN, 12).unwrap();
    assert_eq!(vm.breakpoints().iter().map(|b| (b.id, b.line)).collect::<Vec<_>>(), [(body, 9), (other, 12)]);
    // Cleared from inside its second hit.
    sum(&mut vm, module, &mut host);
    assert_eq!(host.hits.iter().map(|hit| hit.0).collect::<Vec<_>>(), [body, body, other]);
    assert_eq!(vm.breakpoints().len(), 1);
    assert!(!vm.clear_breakpoint(body));
}

#[test]
fn a_line_without_code_and_an_unknown_file_are_refused() {
    let mut host = Debugger::default();
    let (mut vm, module) = loaded(&mut host);
    for (source, line) in [(MAIN, 2), (MAIN, 99), ("scripts/other.ts", 6), (NUMBERS, 6)] {
        assert_eq!(vm.set_breakpoint(module, source, line).unwrap_err().code(), "NO_CODE_ON_LINE", "{source}:{line}");
    }
    assert!(vm.set_breakpoint(module + 1, MAIN, 6).is_err());
    assert!(vm.breakpoints().is_empty());
}

#[test]
fn a_script_run_inside_a_native_is_told_too() {
    let mut host = Debugger::default();
    let (mut vm, module) = loaded(&mut host);
    let body = vm.set_breakpoint(module, MAIN, 9).unwrap();
    let result = host.invoke_native(1, "again", &mut [], &mut vm).unwrap();
    assert_eq!((result.as_int(), host.hits.len(), host.hits[0].0), (6, 3, body));
}

#[test]
fn a_host_can_stop_before_the_breakpoint_instruction() {
    let mut host = Debugger { stop: true, ..Default::default() };
    let (mut vm, module) = loaded(&mut host);
    vm.set_breakpoint(module, MAIN, 6).unwrap();
    let thread = vm.create_function_thread(module, "sum", &[]).unwrap();
    let before = vm.instructions_executed;

    let state = vm.step_thread(thread, 1000, &mut host).unwrap();
    assert_eq!(state, ThreadState::Breakpoint);
    assert_eq!(vm.instructions_executed, before);
    assert_eq!(vm.thread(thread).unwrap().instructions, 0);
    assert_eq!(vm.thread(thread).unwrap().pc, 0);
    assert_eq!(host.hits.len(), 1);

    host.stop = false;
    vm.resume_thread(thread).unwrap();
    assert_eq!(vm.run_thread(thread, &mut host).unwrap().as_int(), 6);
}

#[test]
fn a_reentrant_stop_is_an_error_instead_of_losing_the_thread() {
    let mut host = Debugger { stop: true, ..Default::default() };
    let (mut vm, module) = loaded(&mut host);
    vm.set_breakpoint(module, MAIN, 6).unwrap();
    let error = host.invoke_native(1, "again", &mut [], &mut vm).unwrap_err();
    assert_eq!(error.code(), "BREAKPOINT_REENTRANT");
}

#[test]
fn breakpoints_change_nothing_of_the_run() {
    let run = |lines: &[u32]| {
        let mut host = Debugger::default();
        let (mut vm, module) = loaded(&mut host);
        for line in lines {
            vm.set_breakpoint(module, MAIN, *line).unwrap();
        }
        let result = sum(&mut vm, module, &mut host).as_int();
        (result, vm.instructions_executed, format!("{:?}", vm.trace))
    };
    assert_eq!(run(&[]), run(&[6, 8, 9, 10, 12]));
}
