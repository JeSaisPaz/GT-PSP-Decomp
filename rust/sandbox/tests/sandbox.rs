//! The lock, on this very system: this program is also the helper (and, for one test, the launcher that dies).

use std::io::{BufRead, BufReader, Write};
use std::net::{TcpListener, TcpStream, UdpSocket};
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};
use std::time::{Duration, Instant};

use sandbox::{Gone, Helper, Limits, Talk, read_frame, write_frame};

const MODE: &str = "sandbox-helper";

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    match args.first().map(String::as_str) {
        Some(MODE) => std::process::exit(helper(&args[1..])),
        Some("launcher") => return launcher(),
        _ => {}
    }
    type Test = (&'static str, fn(&Path));
    let tests: &[Test] = &[
        ("frames_pass_both_ways", frames_pass_both_ways),
        (
            "the_helper_cannot_open_a_file_a_socket_or_a_program",
            the_helper_cannot_open_a_file_a_socket_or_a_program,
        ),
        (
            "a_helper_over_its_limits_ends_alone",
            a_helper_over_its_limits_ends_alone,
        ),
        (
            "a_stopped_helper_is_gone_within_a_second",
            a_stopped_helper_is_gone_within_a_second,
        ),
        ("a_killed_launcher_ends_its_helper", a_killed_launcher_ends_its_helper),
    ];
    for (name, test) in tests {
        let dir = std::env::temp_dir().join(format!("sandbox-test-{}-{name}", std::process::id()));
        std::fs::create_dir_all(&dir).unwrap();
        test(&dir);
        std::fs::remove_dir_all(&dir).unwrap();
        println!("test {name} ... ok");
    }
}

fn this_program() -> Helper {
    Helper {
        program: std::env::current_exe().unwrap(),
        mode: MODE.into(),
        container: "GTBeyond.SandboxTest".into(),
    }
}

fn limits(seconds: u64) -> Limits {
    Limits {
        time: Duration::from_secs(seconds),
        memory: 256 << 20,
    }
}

/// Send `(tag, data)` to a new helper and hand back what it answers, with how it is locked in.
fn ask(tag: u8, data: &[u8], limits: Limits, stop: &(dyn Fn() -> bool + Sync)) -> Result<([u8; 2], Vec<u8>), Gone> {
    sandbox::run(&this_program(), limits, stop, |input, output| {
        let Ok((b'H', lock)) = read_frame(output, 2) else {
            return Talk::Silent { ready: false };
        };
        let said = write_frame(input, tag, data).and_then(|()| read_frame(output, 64 << 20));
        match said {
            Ok((b'R', answer)) => Talk::Done(([lock[0], lock[1]], answer)),
            _ => Talk::Silent { ready: true },
        }
    })
}

fn never() -> bool {
    false
}

fn helper(args: &[String]) -> i32 {
    let lock = sandbox::lock_from(args);
    let mut out = std::io::stdout().lock();
    let mut input = std::io::stdin().lock();
    write_frame(&mut out, b'H', &[u8::from(lock.files), u8::from(lock.network)]).unwrap();
    let Ok((tag, data)) = read_frame(&mut input, 64 << 20) else {
        return 1;
    };
    match tag {
        b'e' => write_frame(&mut out, b'R', &data).unwrap(),
        b'p' => write_frame(&mut out, b'R', probe(&String::from_utf8(data).unwrap()).as_bytes()).unwrap(),
        // Says who it is and never ends by itself.
        b's' => {
            write_frame(&mut out, b'R', std::process::id().to_string().as_bytes()).unwrap();
            loop {
                std::thread::sleep(Duration::from_secs(1));
            }
        }
        b'm' => {
            let mut kept = Vec::new();
            for _ in 0..64 {
                kept.push(vec![1u8; 16 << 20]);
            }
            write_frame(&mut out, b'R', &[kept.len() as u8]).unwrap();
        }
        _ => return 1,
    }
    0
}

/// Try what a helper must not do. `wanted`: a file of the user's, the port of a TCP listener, that of a UDP socket.
fn probe(wanted: &str) -> String {
    let mut lines = wanted.lines();
    let file = PathBuf::from(lines.next().unwrap());
    let tcp: u16 = lines.next().unwrap().parse().unwrap();
    let udp: u16 = lines.next().unwrap().parse().unwrap();
    let mut said = String::new();
    let mut say = |what: &str, result: std::io::Result<()>| {
        said += &match result {
            Ok(()) => format!("{what}: POSSIBLE\n"),
            Err(e) => format!("{what}: {:?}\n", e.kind()),
        };
    };
    say("read a file of the user", std::fs::read(&file).map(drop));
    say("list its folder", std::fs::read_dir(file.parent().unwrap()).map(drop));
    say("write a file", std::fs::write(file.with_extension("new"), "x"));
    say(
        "change the file",
        std::fs::OpenOptions::new().append(true).open(&file).map(drop),
    );
    say(
        "tcp connect",
        TcpStream::connect_timeout(&([127, 0, 0, 1], tcp).into(), Duration::from_secs(1)).map(drop),
    );
    // Whether it arrives is for the program to see.
    let _ = UdpSocket::bind("127.0.0.1:0").and_then(|socket| socket.send_to(b"out", ("127.0.0.1", udp)));
    #[cfg(unix)]
    {
        say("read /etc/passwd", std::fs::read("/etc/passwd").map(drop));
        say("tcp listen", TcpListener::bind("127.0.0.1:0").map(drop));
        say("udp", UdpSocket::bind("127.0.0.1:0").map(drop));
        say("unix socket", std::os::unix::net::UnixStream::pair().map(drop));
        say("start a program", Command::new("/bin/true").status().map(drop));
    }
    #[cfg(windows)]
    say(
        "start a program",
        Command::new(r"C:\Windows\System32\cmd.exe")
            .args(["/c", "exit"])
            .status()
            .map(drop),
    );
    said
}

fn frames_pass_both_ways(_: &Path) {
    let big: Vec<u8> = (0..5_000_000u32).map(|n| (n % 251) as u8).collect();
    let (_, back) = ask(b'e', &big, limits(30), &never).unwrap();
    assert!(back == big, "{} bytes came back", back.len());
}

fn the_helper_cannot_open_a_file_a_socket_or_a_program(dir: &Path) {
    let file = dir.join("given.txt");
    std::fs::write(&file, "x").unwrap();
    let tcp = TcpListener::bind("127.0.0.1:0").unwrap();
    tcp.set_nonblocking(true).unwrap();
    let udp = UdpSocket::bind("127.0.0.1:0").unwrap();
    udp.set_read_timeout(Some(Duration::from_millis(300))).unwrap();
    let wanted = format!(
        "{}\n{}\n{}",
        file.display(),
        tcp.local_addr().unwrap().port(),
        udp.local_addr().unwrap().port()
    );

    let (lock, said) = ask(b'p', wanted.as_bytes(), limits(30), &never).unwrap();
    let said = String::from_utf8(said).unwrap();
    print!("files locked {}, network locked {}\n{said}", lock[0] == 1, lock[1] == 1);
    assert_eq!(lock, [1, 1], "the helper says it is not locked in");
    assert!(!said.contains("POSSIBLE"), "{said}");
    assert!(tcp.accept().is_err(), "a connection arrived");
    assert!(udp.recv(&mut [0; 8]).is_err(), "a datagram arrived");
    assert!(!file.with_extension("new").exists());
    assert_eq!(std::fs::read(&file).unwrap(), b"x");
}

fn a_helper_over_its_limits_ends_alone(_: &Path) {
    let start = Instant::now();
    let gone = ask(b's', &[], limits(30), &never).map(|(_, pid)| pid);
    assert!(gone.is_ok(), "{gone:?}");
    let slow = sandbox::run(&this_program(), limits(1), &never, |input, output| -> Talk<()> {
        let _ = read_frame(output, 2);
        let _ = write_frame(input, b's', &[]);
        let _ = read_frame(output, 64);
        // It sleeps on: the next frame never comes.
        let _ = read_frame(output, 64);
        Talk::Silent { ready: true }
    });
    assert!(matches!(slow, Err(Gone::OutOfTime)), "{slow:?}");
    assert!(start.elapsed() < Duration::from_secs(10));
    let small = Limits {
        time: Duration::from_secs(30),
        memory: 64 << 20,
    };
    let hog = ask(b'm', &[], small, &never);
    assert!(matches!(hog, Err(Gone::Crashed)), "{hog:?}");
}

fn a_stopped_helper_is_gone_within_a_second(_: &Path) {
    let start = Instant::now();
    let stop = move || start.elapsed() > Duration::from_millis(300);
    let gone = sandbox::run(&this_program(), limits(60), &stop, |input, output| -> Talk<()> {
        let _ = read_frame(output, 2);
        let _ = write_frame(input, b's', &[]);
        let _ = read_frame(output, 64);
        let _ = read_frame(output, 64);
        Talk::Silent { ready: true }
    });
    assert!(matches!(gone, Err(Gone::Stopped)), "{gone:?}");
    assert!(start.elapsed() < Duration::from_millis(1300), "{:?}", start.elapsed());
}

/// Run by the test below in a process of its own: a launcher with a helper that never ends.
fn launcher() {
    let _ = sandbox::run(&this_program(), limits(60), &never, |input, output| -> Talk<()> {
        let _ = read_frame(output, 2);
        write_frame(input, b's', &[]).unwrap();
        let (_, pid) = read_frame(output, 64).unwrap();
        println!("{}", String::from_utf8(pid).unwrap());
        std::io::stdout().flush().unwrap();
        let _ = std::io::Read::read(output, &mut [0]);
        Talk::Silent { ready: true }
    });
}

#[cfg(unix)]
fn alive(pid: u32) -> bool {
    // A zombie has ended.
    std::fs::read_to_string(format!("/proc/{pid}/stat")).is_ok_and(|stat| {
        !stat
            .rsplit_once(')')
            .is_some_and(|(_, rest)| rest.trim_start().starts_with('Z'))
    })
}

#[cfg(windows)]
fn alive(pid: u32) -> bool {
    let list = Command::new("tasklist")
        .args(["/FI", &format!("PID eq {pid}"), "/NH", "/FO", "CSV"])
        .output()
        .unwrap();
    String::from_utf8_lossy(&list.stdout).contains(&format!("\"{pid}\""))
}

fn a_killed_launcher_ends_its_helper(_: &Path) {
    let mut launcher = Command::new(std::env::current_exe().unwrap())
        .arg("launcher")
        .stdout(Stdio::piped())
        .spawn()
        .unwrap();
    let mut line = String::new();
    BufReader::new(launcher.stdout.take().unwrap())
        .read_line(&mut line)
        .unwrap();
    let pid: u32 = line.trim().parse().unwrap();
    assert!(alive(pid), "the helper is not there");
    launcher.kill().unwrap();
    launcher.wait().unwrap();
    let start = Instant::now();
    while alive(pid) {
        assert!(start.elapsed() < Duration::from_secs(5), "the helper lives on");
        std::thread::sleep(Duration::from_millis(50));
    }
}
