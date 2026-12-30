//! The box itself: what a converter can do in it, and what it cannot.

mod common;

use std::sync::Arc;
use std::sync::Mutex;
use std::sync::atomic::{AtomicBool, Ordering};
use std::thread;
use std::time::{Duration, Instant};

use common::{MemDisc, Recorder, converter, every_call, limits, module};
use discbox::{Fault, FileKind, IsoDisc, Job, Limits, Made, Makes, code};

fn run_with(converter: &[u8], limits: &Limits, job: &Job) -> (Result<Made, Fault>, Recorder) {
    let mut out = Recorder::default();
    let mut disc = MemDisc::new(vec![7; 64 << 10]);
    let made = discbox::run(converter, &mut disc, &mut out, limits, job);
    (made, out)
}

fn run(converter: &[u8]) -> Result<Made, Fault> {
    run_with(converter, &limits(), &Job::default()).0
}

fn refused(converter: &[u8]) -> Fault {
    run(converter).unwrap_err()
}

#[test]
fn every_call_does_what_it_says() {
    let (converter, mut disc) = every_call();
    let mut out = Recorder::default();
    let progress = Arc::new(Mutex::new(Vec::new()));
    let seen = progress.clone();
    let job = Job::new(move |done, total| seen.lock().unwrap().push((done, total)));
    let made = discbox::run(&converter, &mut disc, &mut out, &limits(), &job).unwrap();
    common::check_every_call(&out);
    assert_eq!(made.tracks, ["ring"]);
    assert_eq!(
        made.files,
        [
            (FileKind::Picture, "map.png".to_string()),
            (FileKind::Sound, "horn.wav".to_string())
        ]
    );
    // The sections and files, and the two pictures with their smaller sizes: 3 and 4 blocks of 16 bytes.
    assert_eq!(made.bytes, 32 + 8 + 8 + 8 + 2 + 2 + 3 * 16 + 5 * 16);
    assert_eq!(*progress.lock().unwrap(), [(1, 2)]);
}

#[test]
fn the_same_input_gives_the_same_bytes() {
    let once = || {
        let (converter, mut disc) = every_call();
        let mut out = Recorder::default();
        discbox::run(&converter, &mut disc, &mut out, &limits(), &Job::default()).unwrap();
        out
    };
    assert_eq!(once(), once());
}

#[test]
fn a_read_outside_the_image_gives_what_there_is() {
    // Says how many bytes came: `fail` with a text made of them.
    let got = |at: i64, len: i32| {
        let body = format!(
            "(i32.store8 (i32.const 100) (i32.add (i32.const 48) (call $disc_read (i64.const {at}) (i32.const 200) (i32.const {len}))))
             (call $fail (i32.const 100) (i32.const 1))"
        );
        refused(&converter(&[], &body))
    };
    let size = 64 << 10;
    for (at, len, came) in [
        (size - 2, 8, "2"),
        (size, 8, "0"),
        (size + 5, 8, "0"),
        (-1, 8, "0"),
        (i64::MAX, 8, "0"),
        (0, 0, "0"),
    ] {
        let fault = got(at, len);
        assert_eq!(
            (fault.code.as_str(), fault.message.as_str()),
            (code::FAILED, came),
            "at {at}"
        );
    }
    // Memory the converter does not have.
    assert_eq!(got(0, -1).code, code::RULE);
    let outside = converter(
        &[],
        "(drop (call $disc_read (i64.const 0) (i32.const 131070) (i32.const 3)))",
    );
    assert_eq!(refused(&outside).code, code::RULE);
    let outside = converter(&[], "(call $track_open (i32.const -1) (i32.const 2))");
    assert_eq!(refused(&outside).code, code::RULE);
}

#[test]
fn only_what_the_mod_makes_is_allowed() {
    let texts = [(0, "ring"), (16, "a.png"), (32, "a.wav")];
    let track = converter(
        &texts,
        "(call $track_open (i32.const 0) (i32.const 4)) (call $track_close)",
    );
    let picture = converter(
        &texts,
        "(call $file_open (i32.const 0) (i32.const 16) (i32.const 5)) (call $file_close)",
    );
    let sound = converter(
        &texts,
        "(call $file_open (i32.const 1) (i32.const 32) (i32.const 5)) (call $file_close)",
    );
    let only = |tracks, pictures, sounds| Limits {
        makes: Makes {
            tracks,
            pictures,
            sounds,
        },
        ..limits()
    };
    for (converter, allowed) in [
        (&track, only(true, false, false)),
        (&picture, only(false, true, false)),
        (&sound, only(false, false, true)),
    ] {
        run_with(converter, &allowed, &Job::default()).0.unwrap();
        let others = Limits {
            makes: Makes {
                tracks: !allowed.makes.tracks,
                pictures: !allowed.makes.pictures,
                sounds: !allowed.makes.sounds,
            },
            ..limits()
        };
        let (made, out) = run_with(converter, &others, &Job::default());
        assert_eq!(made.unwrap_err().code, code::RULE);
        assert!(out.calls.is_empty(), "{:?}", out.calls);
    }
}

#[test]
fn a_name_cannot_leave_its_place() {
    let name = |kind: i32, name: &str| {
        let body = format!(
            "(call $file_open (i32.const {kind}) (i32.const 0) (i32.const {})) (call $file_close)",
            name.len()
        );
        run(&converter(&[(0, name)], &body))
    };
    for good in ["map.png", "a_b-c.2.png", "0.png", &format!("{}.png", "a".repeat(32))] {
        name(0, good).unwrap_or_else(|e| panic!("{good}: {e}"));
    }
    name(1, "horn.wav").unwrap();
    for bad in [
        "",
        ".png",
        "../a.png",
        "a/b.png",
        "a\\b.png",
        "c:x.png",
        "/a.png",
        "a..png",
        "a.png.",
        "a.png ",
        "A.png",
        "con.png",
        "nul.png",
        "com1.png",
        "lpt9.png",
        "aux.x.png",
        "a.exe",
        "a.svg",
        "a",
        "mod.toml",
        "a.wav",
        "a.ogg",
        "a\u{0}.png",
        "ä.png",
        &format!("{}.png", "a".repeat(33)),
    ] {
        assert_eq!(name(0, bad).unwrap_err().code, code::RULE, "{bad:?}");
    }
    assert_eq!(name(1, "horn.png").unwrap_err().code, code::RULE);
    assert_eq!(name(7, "map.png").unwrap_err().code, code::RULE);
    let track = |id: &str| {
        let body = format!(
            "(call $track_open (i32.const 0) (i32.const {})) (call $track_close)",
            id.len()
        );
        run(&converter(&[(0, id)], &body))
    };
    track("ring-2").unwrap();
    for bad in [
        "",
        "a",
        "Ring",
        "../x",
        "a/b",
        "mod:ring",
        "r_ring",
        "1ring",
        "con",
        "nul",
        &"a".repeat(41),
    ] {
        assert_eq!(track(bad).unwrap_err().code, code::RULE, "{bad:?}");
    }
}

#[test]
fn calls_out_of_order_and_names_used_twice_are_refused() {
    let texts = [(0, "ring"), (16, "a.png")];
    for body in [
        "(call $track_close)",
        "(call $file_close)",
        "(call $file_write (i32.const 0) (i32.const 1))",
        "(call $track_section (i32.const 1) (i32.const 0) (i32.const 1))",
        "(drop (call $picture (i32.const 0) (i32.const 1) (i32.const 1) (i32.const 0)))",
        "(call $track_open (i32.const 0) (i32.const 4)) (call $track_open (i32.const 0) (i32.const 4))",
        "(call $track_open (i32.const 0) (i32.const 4)) (call $file_open (i32.const 0) (i32.const 16) (i32.const 5))",
        "(call $track_open (i32.const 0) (i32.const 4)) (call $file_close)",
        "(call $track_open (i32.const 0) (i32.const 4))",
        "(call $file_open (i32.const 0) (i32.const 16) (i32.const 5))",
        "(call $track_open (i32.const 0) (i32.const 4)) (call $track_close) (call $track_open (i32.const 0) (i32.const 4)) (call $track_close)",
    ] {
        assert_eq!(refused(&converter(&texts, body)).code, code::RULE, "{body}");
    }
    for body in [
        // A picture of no kind, no size, or larger than a card takes.
        "(drop (call $picture (i32.const 0) (i32.const 1) (i32.const 1) (i32.const 3)))",
        "(drop (call $picture (i32.const 0) (i32.const 0) (i32.const 1) (i32.const 0)))",
        "(drop (call $picture (i32.const 0) (i32.const 4097) (i32.const 1) (i32.const 0)))",
        "(drop (call $picture (i32.const 0) (i32.const 4096) (i32.const 4096) (i32.const 0)))",
    ] {
        let body = format!("(call $track_open (i32.const 0) (i32.const 4)) {body}");
        assert_eq!(refused(&converter(&texts, &body)).code, code::RULE, "{body}");
    }
}

/// Writes 64 KiB files for ever, each of its own name.
const FILL: &str = "(loop $l
    (i32.store8 (i32.const 0) (i32.add (i32.const 97) (i32.rem_u (local.get $i) (i32.const 26))))
    (i32.store8 (i32.const 1) (i32.add (i32.const 97) (i32.rem_u (i32.div_u (local.get $i) (i32.const 26)) (i32.const 26))))
    (i32.store8 (i32.const 2) (i32.add (i32.const 97) (i32.rem_u (i32.div_u (local.get $i) (i32.const 676)) (i32.const 26))))
    (call $file_open (i32.const 0) (i32.const 0) (i32.const 7))
    (call $file_write (i32.const 0) (i32.const 65536))
    (call $file_close)
    (local.set $i (i32.add (local.get $i) (i32.const 1)))
    (br $l))";

#[test]
fn no_more_room_is_taken_than_the_mod_asked_for() {
    let fill = converter(&[(3, ".png")], FILL);
    let small = Limits {
        space: 1 << 20,
        ..limits()
    };
    let (made, out) = run_with(&fill, &small, &Job::default());
    assert_eq!(made.unwrap_err().code, code::SPACE);
    assert_eq!(out.files.values().map(Vec::len).sum::<usize>(), 1 << 20);
    // Pictures count as what they become: 1 MiB holds no 1024 x 1024.
    let large = module(
        100,
        1,
        &[(0, "ring")],
        "(call $track_open (i32.const 0) (i32.const 4))
         (drop (call $picture (i32.const 1024) (i32.const 1024) (i32.const 1024) (i32.const 0)))
         (call $track_close)",
    );
    let (made, out) = run_with(&large, &small, &Job::default());
    assert_eq!(made.unwrap_err().code, code::SPACE);
    assert!(out.pictures.is_empty());
}

#[test]
fn empty_files_without_end_are_refused_too() {
    let many = converter(
        &[(3, ".png")],
        &FILL.replace("(call $file_write (i32.const 0) (i32.const 65536))", ""),
    );
    let (made, out) = run_with(&many, &limits(), &Job::default());
    assert_eq!(made.unwrap_err().code, code::RULE);
    assert!(out.calls.len() <= 2 * discbox::MAX_OUTPUTS, "{}", out.calls.len());
}

#[test]
fn what_the_output_refuses_ends_the_conversion_with_its_words() {
    let (converter, mut disc) = every_call();
    let mut out = Recorder {
        full: true,
        ..Recorder::default()
    };
    let fault = discbox::run(&converter, &mut disc, &mut out, &limits(), &Job::default()).unwrap_err();
    assert_eq!(fault.code, "E_TEST_FULL");
}

#[test]
fn a_converter_that_fails_is_quoted_briefly_and_as_plain_text() {
    let text = format!("bad\u{1b}[31m disc\n{}", "x".repeat(2000));
    let body = format!("(call $fail (i32.const 0) (i32.const {}))", text.len());
    let fault = refused(&converter(&[(0, &text)], &body));
    assert_eq!(fault.code, code::FAILED);
    assert!(fault.message.starts_with("bad [31m disc x"), "{}", fault.message);
    assert_eq!(fault.message.chars().count(), 300);
}

#[test]
fn a_converter_that_crashes_is_named_so() {
    for body in [
        "unreachable",
        "(drop (i32.div_u (i32.const 1) (i32.const 0)))",
        "(call 14)",
    ] {
        // Call 14 is `convert` itself: the stack runs out.
        assert_eq!(refused(&converter(&[], body)).code, code::CRASHED, "{body}");
    }
}

#[test]
fn a_memory_hog_is_stopped() {
    let small = Limits {
        memory: 4 << 20,
        ..limits()
    };
    // Grows until refused, then gives up as a program without memory does.
    let grows = converter(
        &[],
        "(loop $l (br_if $l (i32.ne (memory.grow (i32.const 1)) (i32.const -1)))) unreachable",
    );
    assert_eq!(
        run_with(&grows, &small, &Job::default()).0.unwrap_err().code,
        code::MEMORY
    );
    let born_large = module(1000, 1, &[], "");
    assert_eq!(
        run_with(&born_large, &small, &Job::default()).0.unwrap_err().code,
        code::MEMORY
    );
    // Within the limit, growing is fine.
    let grows = converter(
        &[],
        "(if (i32.eq (memory.grow (i32.const 30)) (i32.const -1)) (then unreachable))",
    );
    run_with(&grows, &small, &Job::default()).0.unwrap();
}

#[test]
fn a_loop_without_end_runs_out_of_time() {
    let endless = converter(&[], "(loop $l (br $l))");
    let short = Limits {
        time: Duration::from_millis(300),
        ..limits()
    };
    let start = Instant::now();
    assert_eq!(
        run_with(&endless, &short, &Job::default()).0.unwrap_err().code,
        code::TIMEOUT
    );
    assert!(start.elapsed() < Duration::from_millis(1300), "{:?}", start.elapsed());
}

#[test]
fn a_log_without_end_is_kept_short() {
    let chatty = converter(
        &[(0, "again and again")],
        "(loop $l (call $log (i32.const 0) (i32.const 15)) (br $l))",
    );
    let short = Limits {
        time: Duration::from_millis(500),
        ..limits()
    };
    let (made, out) = run_with(&chatty, &short, &Job::default());
    assert_eq!(made.unwrap_err().code, code::TIMEOUT);
    assert_eq!(out.logs.len(), discbox::MAX_LOG_LINES);
}

#[test]
fn cancel_is_heard_within_a_second() {
    let texts = [(0, "ring")];
    let endless = converter(&texts, "(loop $l (br $l))");
    let reading = converter(
        &texts,
        "(loop $l (drop (call $disc_read (i64.const 0) (i32.const 0) (i32.const 65536))) (br $l))",
    );
    // 4096 x 4096, again and again: each takes seconds to make.
    let pictures = module(
        1025,
        1,
        &texts,
        "(call $track_open (i32.const 0) (i32.const 4))
         (loop $l (drop (call $picture (i32.const 1024) (i32.const 4096) (i32.const 4096) (i32.const 0))) (br $l))",
    );
    for (converter, what) in [(endless, "a loop"), (reading, "reading"), (pictures, "a long picture")] {
        let limits_memory = Limits {
            memory: 128 << 20,
            space: 4 << 30,
            ..limits()
        };
        let cancel = Arc::new(AtomicBool::new(false));
        let job = Job::with_cancel(cancel.clone(), |_, _| {});
        let asked = thread::spawn(move || {
            thread::sleep(Duration::from_millis(400));
            cancel.store(true, Ordering::Relaxed);
            Instant::now()
        });
        let fault = run_with(&converter, &limits_memory, &job).0.unwrap_err();
        let done = Instant::now();
        let late = done.saturating_duration_since(asked.join().unwrap());
        assert_eq!(fault.code, discbox::E_CANCELLED, "{what}");
        assert!(late < Duration::from_secs(1), "{what}: {late:?}");
        println!("Cancel heard after {late:?}: {what}");
    }
}

#[test]
fn what_is_no_converter_of_this_box_is_refused() {
    assert_eq!(refused(b"MZ not a module").code, code::MODULE);
    assert_eq!(refused(&module(1, 2, &[], "")).code, code::ABI);
    let wat = |text: &str| wat::parse_str(text).unwrap();
    for (what, text) in [
        (
            "no abi",
            r#"(module (memory (export "memory") 1) (func (export "convert")))"#,
        ),
        (
            "no convert",
            r#"(module (memory (export "memory") 1) (func (export "abi") (result i32) i32.const 1))"#,
        ),
        (
            "no memory",
            r#"(module (func (export "abi") (result i32) i32.const 1) (func (export "convert")))"#,
        ),
        (
            "a clock",
            r#"(module (import "wasi_snapshot_preview1" "clock_time_get" (func (param i32 i64 i32) (result i32)))
                       (memory (export "memory") 1) (func (export "abi") (result i32) i32.const 1) (func (export "convert")))"#,
        ),
        (
            "a start function",
            r#"(module (memory (export "memory") 1) (func $s (loop $l (br $l))) (start $s)
                       (func (export "abi") (result i32) i32.const 1) (func (export "convert")))"#,
        ),
        (
            "two memories",
            r#"(module (memory (export "memory") 1) (memory 1)
                       (func (export "abi") (result i32) i32.const 1) (func (export "convert")))"#,
        ),
        (
            "threads",
            r#"(module (memory (export "memory") 1 1 shared)
                       (func (export "abi") (result i32) i32.const 1) (func (export "convert")))"#,
        ),
    ] {
        let fault = refused(&wat(text));
        assert_eq!(fault.code, code::MODULE, "{what}: {fault}");
        if what == "a clock" {
            assert!(fault.message.contains("clock_time_get"), "{fault}");
        }
    }
    let endless_abi = wat(r#"(module (memory (export "memory") 1)
        (func (export "abi") (result i32) (loop $l (br $l)) i32.const 1) (func (export "convert")))"#);
    assert_eq!(refused(&endless_abi).code, code::MODULE);
    let mut huge = converter(&[], "");
    huge.resize(discbox::MAX_MODULE + 1, 0);
    assert_eq!(refused(&huge).code, code::MODULE);
}

#[test]
fn a_disc_image_is_read_by_our_reader() {
    // A volume descriptor, the root folder at sector 18 and one file in it at sector 19.
    let mut iso = vec![0u8; 20 * 2048];
    let record = |sector: u32, length: u32, name: &str| {
        let mut r = vec![0u8; 33 + name.len() + (name.len() + 1) % 2];
        r[0] = r.len() as u8;
        r[2..6].copy_from_slice(&sector.to_le_bytes());
        r[10..14].copy_from_slice(&length.to_le_bytes());
        r[32] = name.len() as u8;
        r[33..33 + name.len()].copy_from_slice(name.as_bytes());
        r
    };
    iso[16 * 2048] = 1;
    iso[16 * 2048 + 1..16 * 2048 + 6].copy_from_slice(b"CD001");
    let root = record(18, 2048, "\0");
    iso[16 * 2048 + 156..16 * 2048 + 156 + root.len()].copy_from_slice(&root);
    let file = record(19, 5, "SYSTEM.CNF;1");
    iso[18 * 2048..18 * 2048 + file.len()].copy_from_slice(&file);
    iso[19 * 2048..19 * 2048 + 5].copy_from_slice(b"BOOT2");
    let dir = std::env::temp_dir().join(format!("discbox-iso-{}", std::process::id()));
    std::fs::create_dir_all(&dir).unwrap();
    let path = dir.join("made-up.iso");
    std::fs::write(&path, &iso).unwrap();

    let mut disc = IsoDisc::open(&path).unwrap();
    let mut out = Recorder::default();
    let body = r#"
      (drop (call $disc_file (i32.const 0) (i32.const 10) (i32.const 100)))
      (drop (call $disc_read (i64.load (i32.const 100)) (i32.const 200) (i32.wrap_i64 (i64.load (i32.const 108)))))
      (call $log (i32.const 200) (i32.wrap_i64 (i64.load (i32.const 108))))
    "#;
    discbox::run(
        &converter(&[(0, "SYSTEM.CNF")], body),
        &mut disc,
        &mut out,
        &limits(),
        &Job::default(),
    )
    .unwrap();
    assert_eq!(out.logs, ["BOOT2"]);
    assert!(IsoDisc::open(&dir).is_err(), "a folder is no image");
    std::fs::remove_dir_all(dir).unwrap();
}

/// A fixed walk through numbers that look random.
struct Dice(u64);

impl Dice {
    fn next(&mut self) -> u64 {
        self.0 = self
            .0
            .wrapping_mul(6_364_136_223_846_793_005)
            .wrapping_add(1_442_695_040_888_963_407);
        self.0 >> 17
    }

    fn below(&mut self, n: u64) -> u64 {
        self.next() % n
    }
}

/// A fuzzer's converter: whatever stands in the image is a list of calls with their numbers.
#[test]
fn random_calls_never_get_past_the_box() {
    let a = "(i32.load (i32.const 40004))";
    let b = "(i32.load (i32.const 40008))";
    let c = "(i32.load (i32.const 40012))";
    let d = "(i32.load (i32.const 40016))";
    let cases = [
        "(drop (call $disc_size))".to_string(),
        format!("(drop (call $disc_read (i64.extend_i32_s {a}) {b} {c}))"),
        format!("(drop (call $disc_file {a} {b} {c}))"),
        format!("(call $track_open {a} {b})"),
        format!("(call $track_section {a} {b} {c})"),
        "(call $track_close)".to_string(),
        format!("(drop (call $picture {a} {b} {c} {d}))"),
        format!("(call $file_open {a} {b} {c})"),
        format!("(call $file_write {a} {b})"),
        "(call $file_close)".to_string(),
        format!("(call $progress (i64.extend_i32_s {a}) (i64.extend_i32_s {b}))"),
        format!("(call $log {a} {b})"),
    ];
    let mut blocks = format!(
        "(br_table {} (i32.load (i32.const 40000)))",
        (0..cases.len()).map(|n| format!("$b{n}")).collect::<Vec<_>>().join(" ")
    );
    for (n, body) in cases.iter().enumerate() {
        blocks = format!("(block $b{n} {blocks}) {body} (br $done)");
    }
    let body = format!(
        "(loop $next
           (if (i32.lt_u (call $disc_read (local.get $at) (i32.const 40000) (i32.const 20)) (i32.const 20)) (then (return)))
           (local.set $at (i64.add (local.get $at) (i64.const 20)))
           (block $done {blocks})
           (br $next))"
    );
    let texts = [(0, "ring"), (16, "a.png"), (32, "b.wav"), (48, "../x"), (64, "GAME.VOL")];
    let converter = converter(&texts, &body);
    // Mostly what a converter would do next, now and then with numbers near a rule: the names, small sizes, the
    // edges of the memory and of i32.
    let odd = |dice: &mut Dice| match dice.below(5) {
        0 => dice.below(3),
        1 => [0, 16, 32, 48, 64, 4, 5, 7, 8, 16, 64, 4096, 4097, 131_072 - 4, 131_072][dice.below(15) as usize],
        2 => u64::from(u32::MAX) - dice.below(3),
        3 => dice.below(1 << 17),
        _ => dice.next(),
    };
    let mut dice = Dice(1);
    let (mut outputs, mut whole, mut faults) = (0, 0, std::collections::BTreeSet::new());
    for _ in 0..4000 {
        // 0 nothing is open, 1 a track, 2 a file.
        let (mut calls, mut open) = (Vec::new(), 0usize);
        for _ in 0..dice.below(30) {
            let small = dice.below(64);
            let mut record: [u64; 5] = match (open, dice.below(4)) {
                (0, 0) => [3, 0, 4, 0, 0],
                (0, 1) => [7, 0, 16, 5, 0],
                (0, 2) => [7, 1, 32, 5, 0],
                (1, 0) => [4, small, small, small * 8, 0],
                (1, 1) => [6, small, 1 + small % 8, 1 + small % 5, small % 3],
                (1, 2) => [5, 0, 0, 0, 0],
                (2, 0..2) => [8, small, small * 3, 0, 0],
                (2, _) => [9, 0, 0, 0, 0],
                _ => [[0, 1, 2, 10, 11][dice.below(5) as usize], small, small, small, 0],
            };
            open = match record[0] {
                3 => 1,
                7 => 2,
                5 | 9 => 0,
                _ => open,
            };
            if dice.below(20) == 0 {
                let at = dice.below(5) as usize;
                record[at] = if at == 0 { dice.below(12) } else { odd(&mut dice) };
            }
            for n in record {
                calls.extend((n as u32).to_le_bytes());
            }
        }
        // What is open is closed, so that whole conversions happen.
        for n in [[5, 0, 0, 0, 0], [9, 0, 0, 0, 0]]
            .get(open.wrapping_sub(1))
            .into_iter()
            .flatten()
        {
            calls.extend((*n as u32).to_le_bytes());
        }
        let mut disc = MemDisc::new(calls);
        let mut out = Recorder::default();
        let made = discbox::run(
            &converter,
            &mut disc,
            &mut out,
            &Limits {
                space: 4096,
                ..limits()
            },
            &Job::default(),
        );
        outputs += usize::from(!out.calls.is_empty());
        whole += usize::from(made.is_ok() && !out.calls.is_empty());
        faults.extend(made.err().map(|fault| fault.code));
        assert!(out.files.values().map(Vec::len).sum::<usize>() <= 4096);
        for line in &out.calls {
            assert!(!line.contains(".."), "{line}");
        }
    }
    // The dice reach the output, often the whole way through, and into the walls.
    assert!(outputs > 2000 && whole > 200, "{outputs} {whole}");
    assert!(
        faults.contains(code::RULE) && faults.contains(code::SPACE) && !faults.contains(code::CRASHED),
        "{faults:?}"
    );
}

#[test]
fn no_changed_module_makes_the_box_panic() {
    let (module, disc) = every_call();
    let short = Limits {
        memory: 1 << 20,
        time: Duration::from_millis(5),
        space: 1 << 16,
        ..limits()
    };
    let mut dice = Dice(7);
    let mut ran = 0;
    for _ in 0..20_000 {
        let mut changed = module.clone();
        for _ in 0..=dice.below(4) {
            if changed.is_empty() {
                break;
            }
            let at = dice.below(changed.len() as u64) as usize;
            match dice.below(5) {
                0 => changed[at] = dice.next() as u8,
                1 => changed[at] ^= 1 << dice.below(8),
                2 => {
                    changed.remove(at);
                }
                3 => changed.insert(at, dice.next() as u8),
                _ => changed.truncate(at + 1),
            }
        }
        let mut disc = MemDisc {
            bytes: disc.bytes.clone(),
            files: disc.files.clone(),
        };
        let made = discbox::run(&changed, &mut disc, &mut Recorder::default(), &short, &Job::default());
        ran += usize::from(!matches!(&made, Err(f) if f.code == code::MODULE));
    }
    assert!(ran > 500, "only {ran} changed modules got as far as running");
}

#[test]
fn progress_reports_are_rate_limited() {
    let converter = converter(
        &[],
        "(local $k i32) (loop $l (call $progress (i64.const 0) (i64.const 1)) (call $progress (i64.const 1) (i64.const 1)) \
         (local.set $k (i32.add (local.get $k) (i32.const 1))) (br_if $l (i32.lt_u (local.get $k) (i32.const 500000))))",
    );
    let count = Arc::new(Mutex::new(0u64));
    let seen = count.clone();
    let job = Job::new(move |_, _| *seen.lock().unwrap() += 1);
    let began = Instant::now();
    run_with(&converter, &limits(), &job).0.unwrap();
    let elapsed = began.elapsed();
    let reports = *count.lock().unwrap();
    assert!(
        reports <= (elapsed.as_secs_f64() * 10.0) as u64 + 2,
        "{reports} reports in {elapsed:?}"
    );
}

/// Found by the fuzzer: wasmi 2.0.6 asserts, where debug assertions are on, at operators after a function's end.
#[test]
fn operators_after_a_functions_end_are_a_fault_and_no_panic() {
    // One function `() -> ()` whose body is `end i32.const 0 end`.
    let module = b"\0asm\x01\0\0\0\x01\x04\x01\x60\0\0\x03\x02\x01\0\x0a\x07\x01\x05\0\x0b\x41\0\x0b";
    let (_, mut disc) = every_call();
    let fault = discbox::run(module, &mut disc, &mut Recorder::default(), &limits(), &Job::default()).unwrap_err();
    let expected = if cfg!(debug_assertions) { code::CRASHED } else { code::MODULE };
    assert_eq!(fault.code, expected, "{fault:?}");
}
