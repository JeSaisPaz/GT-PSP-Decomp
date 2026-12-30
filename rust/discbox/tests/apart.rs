//! The box in its helper: this program is also the helper, and a helper that lies.

mod common;

use std::sync::Arc;
use std::sync::atomic::{AtomicBool, Ordering};
use std::thread;
use std::time::{Duration, Instant};

use common::{MemDisc, Recorder, converter, every_call, limits, module};
use discbox::{Disc, Fault, HELPER_MODE, Helper, IsoDisc, Job, Limits, Made, code};
use sandbox::{read_frame, write_frame, write_parts};

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    match args.first().map(String::as_str) {
        Some(HELPER_MODE) => std::process::exit(discbox::helper_main(&args[1..])),
        Some(mode) if mode.starts_with("rogue-") => std::process::exit(rogue(mode, &args[1..])),
        _ => {}
    }
    type Test = (&'static str, fn());
    let tests: &[Test] = &[
        ("every_call_gives_the_same_apart", every_call_gives_the_same_apart),
        (
            "faults_of_the_converter_come_through",
            faults_of_the_converter_come_through,
        ),
        (
            "cancel_is_heard_within_a_second_apart",
            cancel_is_heard_within_a_second_apart,
        ),
        ("a_helper_that_lies_is_not_believed", a_helper_that_lies_is_not_believed),
        ("four_gib_through_the_pipe", four_gib_through_the_pipe),
        ("a_real_disc_is_read", a_real_disc_is_read),
    ];
    for (name, test) in tests {
        test();
        println!("test {name} ... ok");
    }
}

fn helper(mode: &str) -> Helper {
    Helper {
        program: std::env::current_exe().unwrap(),
        mode: mode.into(),
        container: "GTBeyond.DiscboxTest".into(),
    }
}

fn run_apart(converter: &[u8], limits: &Limits, job: &Job) -> (Result<Made, Fault>, Recorder) {
    let mut out = Recorder::default();
    let mut disc = MemDisc::new(vec![7; 64 << 10]);
    let made = discbox::run_apart(&helper(HELPER_MODE), converter, &mut disc, &mut out, limits, job);
    (made, out)
}

fn every_call_gives_the_same_apart() {
    let (converter, mut disc) = every_call();
    let mut here = Recorder::default();
    let made_here = discbox::run(&converter, &mut disc, &mut here, &limits(), &Job::default()).unwrap();
    let mut apart = Recorder::default();
    let made = discbox::run_apart(
        &helper(HELPER_MODE),
        &converter,
        &mut disc,
        &mut apart,
        &limits(),
        &Job::default(),
    )
    .unwrap();
    common::check_every_call(&apart);
    assert_eq!(apart, here);
    assert_eq!(made, made_here);
    assert!(!made.unlocked, "this system did not lock the helper in");
}

fn faults_of_the_converter_come_through() {
    let fails = converter(&[(0, "not a game")], "(call $fail (i32.const 0) (i32.const 10))");
    let fault = run_apart(&fails, &limits(), &Job::default()).0.unwrap_err();
    assert_eq!((fault.code.as_str(), fault.message.as_str()), (code::FAILED, "not a game"));
    let short = Limits {
        time: Duration::from_millis(700),
        ..limits()
    };
    let small = Limits {
        memory: 4 << 20,
        ..limits()
    };
    for (converter, limits, expected) in [
        (converter(&[], "unreachable"), limits(), code::CRASHED),
        (converter(&[], "(call $track_close)"), limits(), code::RULE),
        (module(1, 2, &[], ""), limits(), code::ABI),
        (b"junk".to_vec(), limits(), code::MODULE),
        (module(1000, 1, &[], ""), small, code::MEMORY),
        (converter(&[], "(loop $l (br $l))"), short, code::TIMEOUT),
    ] {
        let fault = run_apart(&converter, &limits, &Job::default()).0.unwrap_err();
        assert_eq!(fault.code, expected, "{fault}");
    }
    // An error of the output is the program's own and keeps its code.
    let (converter, mut disc) = every_call();
    let mut out = Recorder {
        full: true,
        ..Recorder::default()
    };
    let fault = discbox::run_apart(
        &helper(HELPER_MODE),
        &converter,
        &mut disc,
        &mut out,
        &limits(),
        &Job::default(),
    )
    .unwrap_err();
    assert_eq!(fault.code, "E_TEST_FULL");
}

fn cancel_is_heard_within_a_second_apart() {
    let texts = [(0, "ring")];
    let endless = converter(&texts, "(loop $l (br $l))");
    let reading = converter(
        &texts,
        "(loop $l (drop (call $disc_read (i64.const 0) (i32.const 0) (i32.const 65536))) (br $l))",
    );
    let pictures = module(
        1025,
        1,
        &texts,
        "(call $track_open (i32.const 0) (i32.const 4))
         (loop $l (drop (call $picture (i32.const 1024) (i32.const 4096) (i32.const 4096) (i32.const 0))) (br $l))",
    );
    for (converter, what) in [(endless, "a loop"), (reading, "reading"), (pictures, "a long picture")] {
        let limits = Limits {
            memory: 128 << 20,
            space: 4 << 30,
            ..limits()
        };
        let cancel = Arc::new(AtomicBool::new(false));
        let job = Job::with_cancel(cancel.clone(), |_, _| {});
        // Long enough for a 4096 x 4096 picture to be on its way.
        let asked = thread::spawn(move || {
            thread::sleep(Duration::from_millis(1500));
            cancel.store(true, Ordering::Relaxed);
            Instant::now()
        });
        let fault = run_apart(&converter, &limits, &job).0.unwrap_err();
        let done = Instant::now();
        let late = done.saturating_duration_since(asked.join().unwrap());
        assert_eq!(fault.code, discbox::E_CANCELLED, "{what}: {fault}");
        assert!(late < Duration::from_secs(1), "{what}: {late:?}");
        println!("Cancel heard after {late:?}: {what}, apart");
    }
}

/// Says it is a converter's helper, then what none would.
fn rogue(mode: &str, args: &[String]) -> i32 {
    let lock = sandbox::lock_from(args);
    let mut out = std::io::stdout().lock();
    let mut input = std::io::stdin().lock();
    write_frame(&mut out, b'H', &[u8::from(lock.files), u8::from(lock.network)]).unwrap();
    let _ = read_frame(&mut input, 32 << 20);
    let number = |n: u32| n.to_le_bytes();
    let _ = match mode {
        "rogue-name" => write_parts(&mut out, b'F', &[&number(0), b"../../evil.png"]),
        "rogue-kind" => write_parts(&mut out, b'F', &[&number(1), b"horn.wav"]),
        "rogue-track" => write_frame(&mut out, b'o', b"../evil"),
        "rogue-order" => write_frame(&mut out, b'd', b"loose bytes"),
        "rogue-picture" => write_frame(&mut out, b'o', b"ring").and_then(|()| {
            write_parts(
                &mut out,
                b'p',
                &[&number(0), &number(4096), &number(4096), b"far too few"],
            )
        }),
        "rogue-fault" => write_frame(&mut out, b'E', b"E_PATH_ESCAPE\0trust me"),
        "rogue-read" => write_parts(&mut out, b'r', &[&[0; 8], &number(u32::MAX)]),
        "rogue-length" => std::io::Write::write_all(&mut out, &[b'd', 0xff, 0xff, 0xff, 0xff]),
        "rogue-short" => write_frame(&mut out, b'r', &[1, 2]),
        _ => write_frame(&mut out, b'?', &[]),
    };
    let _ = std::io::Write::flush(&mut out);
    0
}

fn a_helper_that_lies_is_not_believed() {
    let only_pictures = Limits {
        makes: discbox::Makes {
            tracks: true,
            pictures: true,
            sounds: false,
        },
        ..limits()
    };
    for (mode, expected) in [
        ("rogue-name", code::RULE),
        ("rogue-kind", code::RULE),
        ("rogue-track", code::RULE),
        ("rogue-order", code::RULE),
        ("rogue-picture", code::RULE),
        ("rogue-fault", code::CRASHED),
        ("rogue-read", code::CRASHED),
        ("rogue-length", code::CRASHED),
        ("rogue-short", code::CRASHED),
        ("rogue-tag", code::CRASHED),
    ] {
        let mut out = Recorder::default();
        let mut disc = MemDisc::new(vec![7; 16]);
        let fault =
            discbox::run_apart(&helper(mode), b"", &mut disc, &mut out, &only_pictures, &Job::default()).unwrap_err();
        assert_eq!(fault.code, expected, "{mode}: {fault}");
        assert!(
            out.files.is_empty() && out.pictures.is_empty(),
            "{mode}: {:?}",
            out.calls
        );
    }
}

/// What the pipe costs when the whole image is read through it, against reading it in this process. By hand, in
/// release: `DISCBOX_BIG=1` makes 4 GiB of holes, which lie in memory, the hardest case; `DISCBOX_IMAGE=<file>` reads
/// that image instead, only reading (the owner's discs). The plan asks for less than 20 % more than directly: of a
/// drive that gives 500 MB/s that is 1.7 s for 4 GiB, which is the bar here. Against memory no pipe can be so close.
fn four_gib_through_the_pipe() {
    let real = std::env::var_os("DISCBOX_IMAGE").map(std::path::PathBuf::from);
    if real.is_none() && std::env::var_os("DISCBOX_BIG").is_none() {
        println!("skipped: set DISCBOX_BIG=1 or DISCBOX_IMAGE (and test in release)");
        return;
    }
    let made_up = real.is_none();
    let path = real.unwrap_or_else(|| {
        let path = std::env::temp_dir().join(format!("discbox-4gib-{}", std::process::id()));
        std::fs::File::create(&path).unwrap().set_len(4 << 30).unwrap();
        path
    });
    // The whole image in pieces of 1 MiB.
    let all = module(
        20,
        1,
        &[],
        "(loop $l
           (local.set $n (call $disc_read (local.get $at) (i32.const 65536) (i32.const 1048576)))
           (local.set $at (i64.add (local.get $at) (i64.extend_i32_u (local.get $n))))
           (br_if $l (local.get $n)))
         (if (i64.ne (local.get $at) (call $disc_size)) (then unreachable))",
    );
    let mut disc = IsoDisc::open(&path).unwrap();
    let mut time = |apart: bool| {
        let mut out = Recorder::default();
        let start = Instant::now();
        let made = if apart {
            discbox::run_apart(
                &helper(HELPER_MODE),
                &all,
                &mut disc,
                &mut out,
                &limits(),
                &Job::default(),
            )
        } else {
            discbox::run(&all, &mut disc, &mut out, &limits(), &Job::default())
        };
        made.unwrap();
        start.elapsed()
    };
    // Once before measuring: into the system's cache, as far as it goes.
    time(false);
    let (mut direct, mut piped) = (Duration::MAX, Duration::MAX);
    for _ in 0..3 {
        direct = direct.min(time(false));
        piped = piped.min(time(true));
    }
    let size = disc.size();
    if made_up {
        std::fs::remove_file(&path).unwrap();
    }
    let more = (piped.as_secs_f64() / direct.as_secs_f64() - 1.0) * 100.0;
    println!("{size} bytes: {direct:?} in the process, {piped:?} through the pipe ({more:+.0} %)");
    assert!(
        piped.saturating_sub(direct) < Duration::from_millis(1700),
        "the pipe has grown slow"
    );
}

/// By hand with a disc: the box finds its files through our reader, apart. Nothing of the disc is kept or shown.
fn a_real_disc_is_read() {
    let Some(path) = std::env::var_os("DISCBOX_IMAGE") else {
        println!("skipped: set DISCBOX_IMAGE to a disc image");
        return;
    };
    let mut disc = IsoDisc::open(std::path::Path::new(&path)).unwrap();
    let mut out = Recorder::default();
    // Says whether SYSTEM.CNF and a volume are there, and reads the first.
    let body = "
      (if (i32.eqz (call $disc_file (i32.const 0) (i32.const 10) (i32.const 100))) (then (call $fail (i32.const 0) (i32.const 10))))
      (if (i32.eqz (call $disc_file (i32.const 16) (i32.const 8) (i32.const 120)))
        (then (if (i32.eqz (call $disc_file (i32.const 32) (i32.const 9) (i32.const 120))) (then (call $fail (i32.const 16) (i32.const 8))))))
      (if (i32.ne (call $disc_read (i64.load (i32.const 100)) (i32.const 200) (i32.const 5)) (i32.const 5)) (then unreachable))
      (if (i32.ne (i32.load (i32.const 200)) (i32.const 0x544f4f42)) (then unreachable))";
    let converter = converter(&[(0, "SYSTEM.CNF"), (16, "GAME.VOL"), (32, "OTHER.VOL")], body);
    discbox::run_apart(
        &helper(HELPER_MODE),
        &converter,
        &mut disc,
        &mut out,
        &limits(),
        &Job::default(),
    )
    .unwrap();
}
