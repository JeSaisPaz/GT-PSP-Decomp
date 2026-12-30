//! The box for a mod's converter (`docs/specs/2026-12-30-disc-images-design.md`, "The box"): a WebAssembly module
//! that sees one disc image and writes only the mod's own converted files. No network, no clock, no chance, no
//! threads. [`run`] runs it in this process; [`run_apart`] in a locked-in helper (`sandbox`), which is how a
//! stranger's converter is run: the interpreter is one wall, the helper the second.
//!
//! # The calls
//!
//! The module imports from `gt` what it uses of the list below, and nothing else; it exports its `memory`,
//! `abi() -> i32` (1) and `convert()`. Pointers and lengths are `i32`, places in the image and sizes `i64`.
//! Breaking a rule ends the conversion.
//!
//! | Call | Does |
//! |---|---|
//! | `disc_size() -> i64` | the image's bytes |
//! | `disc_read(at: i64, ptr, len) -> i32` | how many bytes were read: fewer than `len` only at the image's end |
//! | `disc_file(name, len, out) -> i32` | 1 if the disc's file system has the file: its place and length, two `i64`, at `out` |
//! | `track_open(id, len)` | a track; id of 2 to 40 of `a-z 0-9 -`, a letter first |
//! | `track_section(kind, ptr, len)` | bytes of that section of the open track; calls of one kind add up |
//! | `picture(ptr, width, height, kind) -> i32` | RGBA of a picture of the open track; 0 colour, 1 normals, 2 surface; sides to 4096. Its number in the track |
//! | `track_close()` | |
//! | `file_open(kind, name, len)` | 0 a picture `<name>.png`, 1 a sound `<name>.wav`; name of 1 to 32 of `a-z 0-9 _ . -` |
//! | `file_write(ptr, len)`, `file_close()` | |
//! | `progress(done: i64, total: i64)` | |
//! | `log(ptr, len)` | a line; the first [`MAX_LOG_LINES`] are kept, each cut to 300 characters |
//! | `fail(ptr, len)` | ends it, with this sentence for the player |
//!
//! One call hands over at most 64 MiB. SIMD, threads, a second memory and a start function are refused.

use std::io;

mod apart;
mod folder;
mod host;
mod iso;
mod limits;

pub use apart::{HELPER_MODE, helper_main, run_apart};
pub use folder::Folder;
pub use gtcar::{Picture, PictureFormat};
pub use gtcore::CoreError as Fault;
pub use gtcore::job::{E_CANCELLED, Job};
pub use iso::IsoDisc;
pub use limits::{Limits, MAX_CALL, MAX_FILE, MAX_LOG_LINES, MAX_MODULE, MAX_OUTPUTS, MAX_SPACE, Makes};
pub use sandbox::Helper;

/// The version of the calls, what a module's `abi()` returns.
pub const ABI: i32 = 1;

/// The codes of [`Fault`]s; besides these, [`E_CANCELLED`] and whatever the [`Output`] says.
pub mod code {
    /// Not a converter of this box.
    pub const MODULE: &str = "E_CONVERT_MODULE";
    /// Made for another version of the box.
    pub const ABI: &str = "E_CONVERT_ABI";
    /// It did what a converter may not.
    pub const RULE: &str = "E_CONVERT_RULE";
    /// It said why itself (`fail`).
    pub const FAILED: &str = "E_CONVERT_FAILED";
    pub const CRASHED: &str = "E_CONVERT_CRASHED";
    pub const MEMORY: &str = "E_CONVERT_MEMORY";
    pub const TIMEOUT: &str = "E_CONVERT_TIMEOUT";
    pub const SPACE: &str = "E_CONVERT_SPACE";
    /// The image could not be read.
    pub const DISC: &str = "E_CONVERT_DISC";
    /// The helper could not be started.
    pub const HELPER: &str = "E_CONVERT_HELPER";
    /// A converted file could not be written: of [`crate::Folder`].
    pub const IO: &str = "E_CONVERT_IO";
    /// The converter's results are not what the game could use: of [`crate::Folder`].
    pub const OUTPUT: &str = "E_CONVERT_OUTPUT";
}

/// The image the player picked.
pub trait Disc {
    fn size(&self) -> u64;

    /// Fills `buf` with the bytes at `at`, as many as the image has there, and returns their number.
    fn read(&mut self, at: u64, buf: &mut [u8]) -> io::Result<usize>;

    /// Where a file of the disc's file system lies: its place and length in the image.
    fn file(&mut self, name: &str) -> Option<(u64, u64)>;
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum FileKind {
    Picture,
    Sound,
}

/// Where the converted files go. The box has checked the order of the calls, the names (they are safe as file
/// names, on Windows too, and new), the kinds the mod lists and the room; it does not look into the bytes. What it
/// all is good for is for the reader of each format to say afterwards.
pub trait Output {
    fn track_open(&mut self, id: &str) -> Result<(), Fault>;
    /// More bytes of section `kind` of the open track.
    fn track_section(&mut self, kind: u32, bytes: &[u8]) -> Result<(), Fault>;
    /// The next picture of the open track: its number is the count of those before it.
    fn track_picture(&mut self, picture: Picture) -> Result<(), Fault>;
    fn track_close(&mut self) -> Result<(), Fault>;
    fn file_open(&mut self, kind: FileKind, name: &str) -> Result<(), Fault>;
    fn file_write(&mut self, bytes: &[u8]) -> Result<(), Fault>;
    fn file_close(&mut self) -> Result<(), Fault>;
    /// A line of the converter, plain text.
    fn log(&mut self, line: &str) {
        let _ = line;
    }
}

/// What a conversion that ended well has made.
#[derive(Debug, Clone, PartialEq, Eq, Default)]
pub struct Made {
    /// The tracks' ids.
    pub tracks: Vec<String>,
    pub files: Vec<(FileKind, String)>,
    /// Of the sections, pictures and files.
    pub bytes: u64,
    /// [`run_apart`]: this system could not lock the helper in completely.
    pub unlocked: bool,
}

/// Run `converter` on `disc` in this process. `job` hears the converter's progress and can cancel it. On any
/// fault, what `out` was given so far is to be thrown away.
pub fn run(
    converter: &[u8],
    disc: &mut dyn Disc,
    out: &mut dyn Output,
    limits: &Limits,
    job: &Job,
) -> Result<Made, Fault> {
    let mut guard = limits::Guard::new(disc, out, limits, job);
    host::drive(converter, &mut guard, limits.memory)?;
    guard.finish()
}
