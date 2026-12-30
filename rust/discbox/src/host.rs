//! The module in the interpreter. A call of the box leaves the module as a trap that carries what is asked; the loop
//! in [`drive`] answers and resumes. So the module also stops between slices of work, to look at Cancel and the time.

use std::fmt;
use std::panic::{self, AssertUnwindSafe};

use wasmi::errors::{HostError, LimiterError};
use wasmi::{
    Caller, CompilationMode, Config, Engine, Linker, Memory, Module, ResourceLimiter, Store, TypedResumableCall, Val,
};

use crate::limits::{Calls, MAX_CALL, MAX_MODULE, plain, rule};
use crate::{ABI, Fault, code};

/// So many instructions between two looks at Cancel and the clock: a few milliseconds.
const SLICE: u64 = 5_000_000;
/// For setting up the module and for `abi`.
const SETUP: u64 = 50_000_000;
/// The image is read in pieces of this size.
const PIECE: usize = 4 << 20;

/// A call of the box, with the module's numbers.
#[derive(Debug, Clone, Copy)]
enum Ask {
    DiscSize,
    DiscRead {
        at: u64,
        ptr: u32,
        len: u32,
    },
    DiscFile {
        name: u32,
        len: u32,
        out: u32,
    },
    TrackOpen {
        ptr: u32,
        len: u32,
    },
    TrackSection {
        kind: u32,
        ptr: u32,
        len: u32,
    },
    Picture {
        ptr: u32,
        width: u32,
        height: u32,
        kind: u32,
    },
    TrackClose,
    FileOpen {
        kind: u32,
        ptr: u32,
        len: u32,
    },
    FileWrite {
        ptr: u32,
        len: u32,
    },
    FileClose,
    Progress {
        done: u64,
        total: u64,
    },
    Log {
        ptr: u32,
        len: u32,
    },
    Fail {
        ptr: u32,
        len: u32,
    },
}

impl fmt::Display for Ask {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        fmt::Debug::fmt(self, f)
    }
}

impl HostError for Ask {}

/// Keeps the module's memory and tables small, and notes that it asked for more.
struct Cap {
    memory: u64,
    refused: bool,
}

impl ResourceLimiter for Cap {
    fn memory_growing(&mut self, _: usize, desired: usize, _: Option<usize>) -> Result<bool, LimiterError> {
        let room = desired as u64 <= self.memory;
        self.refused |= !room;
        Ok(room)
    }

    fn table_growing(&mut self, _: usize, desired: usize, _: Option<usize>) -> Result<bool, LimiterError> {
        Ok(desired <= 100_000)
    }

    fn instances(&self) -> usize {
        1
    }

    fn tables(&self) -> usize {
        8
    }

    fn memories(&self) -> usize {
        1
    }
}

// A call with one result reads `-> Result<(i64), _>` in the macro below.
#[allow(unused_parens)]
fn linker(engine: &Engine) -> Linker<Cap> {
    let mut linker = Linker::<Cap>::new(engine);
    fn ask(what: Ask) -> wasmi::Error {
        wasmi::Error::host(what)
    }
    macro_rules! call {
        ($name:literal, ($($arg:ident: $type:ty),*) $(-> $result:ty)?, $what:expr) => {
            linker
                .func_wrap("gt", $name, |_: Caller<'_, Cap>, $($arg: $type),*| -> Result<($($result)?), wasmi::Error> { Err(ask($what)) })
                .expect("each name once")
        };
    }
    use Ask::*;
    call!("disc_size", () -> i64, DiscSize);
    call!("disc_read", (at: i64, ptr: u32, len: u32) -> i32, DiscRead { at: at as u64, ptr, len });
    call!("disc_file", (name: u32, len: u32, out: u32) -> i32, DiscFile { name, len, out });
    call!("track_open", (ptr: u32, len: u32), TrackOpen { ptr, len });
    call!("track_section", (kind: u32, ptr: u32, len: u32), TrackSection { kind, ptr, len });
    call!("picture", (ptr: u32, width: u32, height: u32, kind: u32) -> i32, Picture { ptr, width, height, kind });
    call!("track_close", (), TrackClose);
    call!("file_open", (kind: u32, ptr: u32, len: u32), FileOpen { kind, ptr, len });
    call!("file_write", (ptr: u32, len: u32), FileWrite { ptr, len });
    call!("file_close", (), FileClose);
    call!("progress", (done: i64, total: i64), Progress { done: done as u64, total: total as u64 });
    call!("log", (ptr: u32, len: u32), Log { ptr, len });
    call!("fail", (ptr: u32, len: u32), Fail { ptr, len });
    linker
}

fn no_converter(why: impl fmt::Display) -> Fault {
    Fault::new(
        code::MODULE,
        plain(format!("This is not a converter of this version: {why}").as_bytes()),
    )
}

fn too_much_memory() -> Fault {
    Fault::new(code::MEMORY, "The converter wants more memory than it may have.")
}

fn crashed(error: wasmi::Error, cap: &Cap) -> Fault {
    if cap.refused {
        return too_much_memory();
    }
    Fault::new(
        code::CRASHED,
        plain(format!("The converter stopped with a fault: {error}.").as_bytes()),
    )
}

/// Run `converter`'s `convert()`, its calls answered by `calls`, with at most `memory` bytes.
pub(crate) fn drive(converter: &[u8], calls: &mut dyn Calls, memory: u64) -> Result<(), Fault> {
    // A panic of the interpreter is the converter's doing: 2.0.6 asserts, where debug assertions are on, at a
    // function with operators after its end. What `calls` was in the middle of is thrown away with the fault.
    panic::catch_unwind(AssertUnwindSafe(|| interpret(converter, calls, memory)))
        .unwrap_or_else(|_| Err(Fault::new(code::CRASHED, "The converter stopped with a fault.")))
}

fn interpret(converter: &[u8], calls: &mut dyn Calls, memory: u64) -> Result<(), Fault> {
    if converter.len() > MAX_MODULE {
        return Err(no_converter("it is larger than 16 MiB"));
    }
    let mut config = Config::default();
    config
        .consume_fuel(true)
        .allow_start_fn(false)
        .wasm_multi_memory(false)
        .wasm_custom_page_sizes(false)
        .compilation_mode(CompilationMode::Eager);
    let engine = Engine::new(&config);
    let module = Module::new(&engine, converter).map_err(no_converter)?;
    let mut store = Store::new(&engine, Cap { memory, refused: false });
    store.limiter(|cap| cap);
    store.set_fuel(SETUP).map_err(no_converter)?;
    let instance = linker(&engine)
        .instantiate_and_start(&mut store, &module)
        .map_err(|e| {
            if store.data().refused {
                too_much_memory()
            } else {
                no_converter(e)
            }
        })?;
    let memory = instance
        .get_memory(&store, "memory")
        .ok_or_else(|| no_converter("it has no memory to show"))?;
    let abi = instance
        .get_typed_func::<(), i32>(&store, "abi")
        .map_err(|_| no_converter("it has no abi()"))?;
    let convert = instance
        .get_typed_func::<(), ()>(&store, "convert")
        .map_err(|_| no_converter("it has no convert()"))?;
    let version = abi.call(&mut store, ()).map_err(no_converter)?;
    if version != ABI {
        return Err(Fault::new(
            code::ABI,
            format!("The converter was made for version {version} of the converter's box, not {ABI}."),
        ));
    }

    store.set_fuel(SLICE).map_err(no_converter)?;
    let mut call = convert
        .call_resumable(&mut store, ())
        .map_err(|e| crashed(e, store.data()))?;
    loop {
        call = match call {
            TypedResumableCall::Finished(()) => return Ok(()),
            TypedResumableCall::OutOfFuel(paused) => {
                calls.stopped()?;
                store
                    .set_fuel(SLICE.max(paused.required_fuel()))
                    .map_err(no_converter)?;
                paused.resume(&mut store).map_err(|e| crashed(e, store.data()))?
            }
            TypedResumableCall::HostTrap(paused) => {
                let ask = *paused
                    .host_error()
                    .downcast_ref::<Ask>()
                    .expect("the calls of the box are the only ones");
                let result = answer(ask, memory, &mut store, calls)?;
                calls.stopped()?;
                paused
                    .resume(&mut store, result.as_slice())
                    .map_err(|e| crashed(e, store.data()))?
            }
        }
    }
}

/// The bytes of the module's memory that a call names.
fn part(data: &mut [u8], ptr: u32, len: u32) -> Result<&mut [u8], Fault> {
    data.get_mut(ptr as usize..)
        .and_then(|from| from.get_mut(..len as usize))
        .ok_or_else(|| rule("The converter named memory it does not have."))
}

/// As [`part`], for what one call hands over.
fn handed(data: &mut [u8], ptr: u32, len: u32) -> Result<&[u8], Fault> {
    if len as usize > MAX_CALL {
        return Err(rule("The converter hands over more than 64 MiB at once."));
    }
    part(data, ptr, len).map(|bytes| &*bytes)
}

fn name(data: &mut [u8], ptr: u32, len: u32) -> Result<&str, Fault> {
    let not_a_name = || rule("The converter gave a name that is none.");
    if len > 1024 {
        return Err(not_a_name());
    }
    std::str::from_utf8(part(data, ptr, len)?).map_err(|_| not_a_name())
}

fn answer(ask: Ask, memory: Memory, store: &mut Store<Cap>, calls: &mut dyn Calls) -> Result<Option<Val>, Fault> {
    let data = memory.data_mut(&mut *store);
    Ok(match ask {
        Ask::DiscSize => Some(Val::I64(calls.disc_size() as i64)),
        Ask::DiscRead { at, ptr, len } => {
            let into = part(data, ptr, len)?;
            let mut done = 0;
            for piece in into.chunks_mut(PIECE) {
                calls.stopped()?;
                // A place past the end of all numbers holds nothing.
                let Some(from) = at.checked_add(done as u64) else {
                    break;
                };
                let read = calls.disc_read(from, piece)?;
                done += read;
                if read < piece.len() {
                    break;
                }
            }
            Some(Val::I32(done as i32))
        }
        Ask::DiscFile { name: ptr, len, out } => {
            let found = calls.disc_file(name(data, ptr, len)?)?;
            if let Some((at, length)) = found {
                let out = part(data, out, 16)?;
                out[..8].copy_from_slice(&at.to_le_bytes());
                out[8..].copy_from_slice(&length.to_le_bytes());
            }
            Some(Val::I32(i32::from(found.is_some())))
        }
        Ask::TrackOpen { ptr, len } => {
            calls.track_open(name(data, ptr, len)?)?;
            None
        }
        Ask::TrackSection { kind, ptr, len } => {
            calls.track_section(kind, handed(data, ptr, len)?)?;
            None
        }
        Ask::Picture {
            ptr,
            width,
            height,
            kind,
        } => {
            let sides = 1..=gtcar::MAX_PICTURE_SIDE;
            if !sides.contains(&width) || !sides.contains(&height) {
                return Err(rule(format!("A picture of {width} x {height} pixels cannot be made.")));
            }
            let rgba = handed(data, ptr, width * height * 4)?;
            Some(Val::I32(calls.picture(kind, width, height, rgba)? as i32))
        }
        Ask::TrackClose => {
            calls.track_close()?;
            None
        }
        Ask::FileOpen { kind, ptr, len } => {
            calls.file_open(kind, name(data, ptr, len)?)?;
            None
        }
        Ask::FileWrite { ptr, len } => {
            calls.file_write(handed(data, ptr, len)?)?;
            None
        }
        Ask::FileClose => {
            calls.file_close()?;
            None
        }
        Ask::Progress { done, total } => {
            calls.progress(done, total)?;
            None
        }
        Ask::Log { ptr, len } => {
            calls.log(&plain(part(data, ptr, len)?))?;
            None
        }
        Ask::Fail { ptr, len } => {
            return Err(Fault::new(code::FAILED, plain(part(data, ptr, len)?)));
        }
    })
}
