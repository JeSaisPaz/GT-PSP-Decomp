//! Made-up converters (WebAssembly text), a made-up disc and an output that remembers all it was given.
#![allow(dead_code)] // each test program uses its part

use std::collections::BTreeMap;
use std::fmt::Write as _;
use std::io;
use std::time::Duration;

use discbox::{Disc, Fault, FileKind, Limits, Makes, Output, Picture};

/// A converter whose `convert` is `body`, with `texts` written into its memory (2 pages, so 128 KiB).
pub fn converter(texts: &[(u32, &str)], body: &str) -> Vec<u8> {
    module(2, 1, texts, body)
}

pub fn module(pages: u32, abi: i32, texts: &[(u32, &str)], body: &str) -> Vec<u8> {
    let mut data = String::new();
    for (at, text) in texts {
        let bytes = text.bytes().fold(String::new(), |mut s, b| {
            let _ = write!(s, "\\{b:02x}");
            s
        });
        let _ = write!(data, "(data (i32.const {at}) \"{bytes}\")");
    }
    let wat = format!(
        r#"(module
  (import "gt" "disc_size" (func $disc_size (result i64)))
  (import "gt" "disc_read" (func $disc_read (param i64 i32 i32) (result i32)))
  (import "gt" "disc_file" (func $disc_file (param i32 i32 i32) (result i32)))
  (import "gt" "track_open" (func $track_open (param i32 i32)))
  (import "gt" "track_section" (func $track_section (param i32 i32 i32)))
  (import "gt" "track_close" (func $track_close))
  (import "gt" "picture" (func $picture (param i32 i32 i32 i32) (result i32)))
  (import "gt" "file_open" (func $file_open (param i32 i32 i32)))
  (import "gt" "file_write" (func $file_write (param i32 i32)))
  (import "gt" "file_close" (func $file_close))
  (import "gt" "progress" (func $progress (param i64 i64)))
  (import "gt" "log" (func $log (param i32 i32)))
  (import "gt" "fail" (func $fail (param i32 i32)))
  (memory (export "memory") {pages})
  {data}
  (func (export "abi") (result i32) i32.const {abi})
  (func (export "convert") (local $i i32) (local $n i32) (local $at i64)
    {body}))"#
    );
    wat::parse_str(wat).unwrap()
}

pub struct MemDisc {
    pub bytes: Vec<u8>,
    pub files: BTreeMap<String, (u64, u64)>,
}

impl MemDisc {
    pub fn new(bytes: impl Into<Vec<u8>>) -> Self {
        Self {
            bytes: bytes.into(),
            files: BTreeMap::new(),
        }
    }
}

impl Disc for MemDisc {
    fn size(&self) -> u64 {
        self.bytes.len() as u64
    }

    fn read(&mut self, at: u64, buf: &mut [u8]) -> io::Result<usize> {
        let from = self
            .bytes
            .get(usize::try_from(at).unwrap_or(usize::MAX)..)
            .unwrap_or_default();
        let n = from.len().min(buf.len());
        buf[..n].copy_from_slice(&from[..n]);
        Ok(n)
    }

    fn file(&mut self, name: &str) -> Option<(u64, u64)> {
        self.files.get(name).copied()
    }
}

/// Every call, as a line.
#[derive(Default, Debug, PartialEq)]
pub struct Recorder {
    pub calls: Vec<String>,
    pub files: BTreeMap<String, Vec<u8>>,
    pub pictures: Vec<Picture>,
    pub logs: Vec<String>,
    pub open: String,
    /// Says no to everything, as a full disk would.
    pub full: bool,
}

impl Recorder {
    fn note(&mut self, line: String) -> Result<(), Fault> {
        if self.full {
            return Err(Fault::new("E_TEST_FULL", "no room"));
        }
        self.calls.push(line);
        Ok(())
    }
}

impl Output for Recorder {
    fn track_open(&mut self, id: &str) -> Result<(), Fault> {
        self.open = format!("tracks/{id}");
        self.note(format!("track_open {id}"))
    }

    fn track_section(&mut self, kind: u32, bytes: &[u8]) -> Result<(), Fault> {
        self.files
            .entry(format!("{}#{kind}", self.open))
            .or_default()
            .extend_from_slice(bytes);
        self.note(format!("track_section {kind} {}", bytes.len()))
    }

    fn track_picture(&mut self, picture: Picture) -> Result<(), Fault> {
        let line = format!(
            "track_picture {:?} {}x{}",
            picture.format, picture.width, picture.height
        );
        self.pictures.push(picture);
        self.note(line)
    }

    fn track_close(&mut self) -> Result<(), Fault> {
        self.note("track_close".into())
    }

    fn file_open(&mut self, kind: FileKind, name: &str) -> Result<(), Fault> {
        self.open = name.to_string();
        self.files.entry(self.open.clone()).or_default();
        self.note(format!("file_open {kind:?} {name}"))
    }

    fn file_write(&mut self, bytes: &[u8]) -> Result<(), Fault> {
        self.files
            .entry(self.open.clone())
            .or_default()
            .extend_from_slice(bytes);
        self.note(format!("file_write {}", bytes.len()))
    }

    fn file_close(&mut self) -> Result<(), Fault> {
        self.note("file_close".into())
    }

    fn log(&mut self, line: &str) {
        self.logs.push(line.to_string());
    }
}

pub const ALL: Makes = Makes {
    tracks: true,
    pictures: true,
    sounds: true,
};

pub fn limits() -> Limits {
    Limits {
        memory: 64 << 20,
        time: Duration::from_secs(60),
        space: 64 << 20,
        makes: ALL,
    }
}

/// A converter that does every call once, and the disc it expects.
pub fn every_call() -> (Vec<u8>, MemDisc) {
    let mut disc = MemDisc::new(b"0123456789abcdef".to_vec());
    disc.files.insert("GAME.VOL".into(), (4, 8));
    let texts = [
        (0, "GAME.VOL"),
        (16, "ring"),
        (32, "map.png"),
        (48, "horn.wav"),
        (64, "half done"),
        (96, "NOPE"),
    ];
    // disc_file writes where and how long at 1000; reads go to 2000.
    let body = r#"
      ;; the size of the disc, written out as 8 bytes
      (i64.store (i32.const 1016) (call $disc_size))
      (drop (call $disc_file (i32.const 0) (i32.const 8) (i32.const 1000)))
      (i32.store (i32.const 1024) (call $disc_file (i32.const 96) (i32.const 4) (i32.const 1032)))
      (i32.store (i32.const 1028) (call $disc_read (i64.load (i32.const 1000)) (i32.const 2000)
                                  (i32.wrap_i64 (i64.load (i32.const 1008)))))
      (call $track_open (i32.const 16) (i32.const 4))
      (call $track_section (i32.const 3) (i32.const 1000) (i32.const 32))
      (call $track_section (i32.const 3) (i32.const 2000) (i32.const 8))
      (i32.store (i32.const 3000) (call $picture (i32.const 4096) (i32.const 4) (i32.const 4) (i32.const 0)))
      (i32.store (i32.const 3004) (call $picture (i32.const 4096) (i32.const 8) (i32.const 2) (i32.const 1)))
      (call $track_section (i32.const 4) (i32.const 3000) (i32.const 8))
      (call $track_close)
      (call $file_open (i32.const 0) (i32.const 32) (i32.const 7))
      (call $file_write (i32.const 2000) (i32.const 8))
      (call $file_close)
      (call $file_open (i32.const 1) (i32.const 48) (i32.const 8))
      (call $file_write (i32.const 2000) (i32.const 2))
      (call $file_write (i32.const 2002) (i32.const 2))
      (call $file_close)
      (call $progress (i64.const 1) (i64.const 2))
      (call $log (i32.const 64) (i32.const 9))
    "#;
    (converter(&texts, body), disc)
}

/// What [`every_call`] leaves in a [`Recorder`].
pub fn check_every_call(out: &Recorder) {
    assert_eq!(
        out.calls,
        [
            "track_open ring",
            "track_section 3 32",
            "track_section 3 8",
            "track_picture Colour 4x4",
            "track_picture Pair 8x2",
            "track_section 4 8",
            "track_close",
            "file_open Picture map.png",
            "file_write 8",
            "file_close",
            "file_open Sound horn.wav",
            "file_write 2",
            "file_write 2",
            "file_close",
        ]
    );
    assert_eq!(out.files["map.png"], b"456789ab");
    assert_eq!(out.files["horn.wav"], b"4567");
    let loose = &out.files["tracks/ring#3"];
    let number = |at: usize| u64::from_le_bytes(loose[at..at + 8].try_into().unwrap());
    // where, how long, the size, and: the other file was not found, 8 bytes were read.
    assert_eq!((number(0), number(8), number(16), number(24)), (4, 8, 16, 8 << 32));
    assert_eq!(&loose[32..], b"456789ab");
    // The pictures were numbered 0 and 1.
    assert_eq!(out.files["tracks/ring#4"], [0, 0, 0, 0, 1, 0, 0, 0]);
    assert_eq!(out.logs, ["half done"]);
}
