//! A helper process that is locked in, for what reads a stranger's bytes (moved from GT Beyond Studio's
//! `studio-import`). It gets no network, no files and no new programs: it can only talk to the program that
//! started it over its two pipes, in [frames](write_frame).
//!
//! Linux: Landlock takes the file system and TCP away (kernel 5.13 and later), a seccomp filter allows only the
//! few system calls such work needs, resource limits bound memory and processor time.
//! Windows: AppContainer (no capabilities: no network, none of the user's files) and a job object. If Windows
//! refuses the AppContainer, the helper runs in the job object at low integrity, and says that it is not locked in.
//!
//! The program calls [`run`]. The helper is a program (often the same one) that, when its first argument is
//! [`Helper::mode`], calls [`lock_from`] with the arguments after it, first thing in `main`, before it starts
//! threads, and then talks over stdin and stdout. It says it is ready before it is given anything.
//!
//! The helper is the untrusted side: it may have read something that took it over. Check all it says.

use std::io::{self, Read, Write};
use std::path::PathBuf;
use std::sync::Mutex;
use std::sync::atomic::{AtomicU8, Ordering};
use std::sync::mpsc::{RecvTimeoutError, channel};
use std::thread;
use std::time::{Duration, Instant};

#[cfg(unix)]
mod unix;
#[cfg(windows)]
mod windows;

#[cfg(unix)]
use unix::{ATTEMPTS, spawn};
#[cfg(windows)]
use windows::{ATTEMPTS, spawn};

/// What starts the helper.
#[derive(Debug, Clone)]
pub struct Helper {
    pub program: PathBuf,
    /// Its first argument; the limits follow.
    pub mode: String,
    /// Windows: the AppContainer's name, `Publisher.What` (made once for each user). A program that needs a DLL
    /// from its own folder cannot start in one: it would hang before `main`.
    pub container: String,
}

/// What the helper may use before it is ended.
#[derive(Debug, Clone, Copy)]
pub struct Limits {
    /// Wall clock, and as much processor time.
    pub time: Duration,
    /// Bytes of memory on top of what the program itself maps.
    pub memory: u64,
}

/// What the helper is actually kept away from.
#[derive(Debug, Clone, Copy)]
pub struct Confinement {
    pub files: bool,
    pub network: bool,
}

/// Why [`run`] has no answer.
#[derive(Debug)]
pub enum Gone {
    /// The helper could not be started.
    Start(io::Error),
    /// `stop` said so.
    Stopped,
    OutOfTime,
    /// It ended or talked nonsense.
    Crashed,
}

/// How a talk with the helper ended.
#[derive(Debug)]
pub enum Talk<T> {
    Done(T),
    /// It ended or talked nonsense; `ready` is false if it never said it was there, so that nothing was done yet.
    Silent {
        ready: bool,
    },
}

/// How the helper process ended, when it gave no answer.
#[derive(Debug, PartialEq)]
enum Ended {
    OutOfTime,
    Other,
}

type Pipes = (Box<dyn Write + Send>, Box<dyn Read + Send>);

/// The size asked for of each pipe.
const PIPE: u32 = 1 << 20;

/// Lock the helper in: `args` are those after [`Helper::mode`]. Call it while the process has one thread and
/// before it reads anything foreign.
pub fn lock_from(args: &[String]) -> Confinement {
    let number = |i: usize, or: u64| args.get(i).and_then(|a| a.parse::<u64>().ok()).unwrap_or(or);
    lock(number(0, 1 << 30), number(1, 60))
}

/// As [`lock_from`], with the limits given.
pub fn lock(memory: u64, cpu_seconds: u64) -> Confinement {
    #[cfg(unix)]
    return unix::lock(memory, cpu_seconds);
    #[cfg(windows)]
    return windows::lock(memory, cpu_seconds);
}

/// `[tag][u32 length, little-endian][bytes]`, flushed.
pub fn write_frame(to: &mut (impl Write + ?Sized), tag: u8, data: &[u8]) -> io::Result<()> {
    write_parts(to, tag, &[data])
}

/// A frame whose bytes are in several places.
pub fn write_parts(to: &mut (impl Write + ?Sized), tag: u8, parts: &[&[u8]]) -> io::Result<()> {
    let length = parts.iter().map(|part| part.len() as u64).sum::<u64>();
    let length = u32::try_from(length).map_err(|_| io::ErrorKind::InvalidData)?;
    let mut head = [tag, 0, 0, 0, 0];
    head[1..].copy_from_slice(&length.to_le_bytes());
    to.write_all(&head)?;
    for part in parts {
        to.write_all(part)?;
    }
    to.flush()
}

/// The tag and length of the next frame, whose bytes are then to be read.
pub fn read_head(from: &mut (impl Read + ?Sized)) -> io::Result<(u8, u64)> {
    let mut head = [0; 5];
    from.read_exact(&mut head)?;
    Ok((
        head[0],
        u64::from(u32::from_le_bytes([head[1], head[2], head[3], head[4]])),
    ))
}

/// The bytes of a frame after its head into `data`; refused beyond `most`. `data` grows with what arrives, not
/// with what is claimed.
pub fn read_body(from: &mut (impl Read + ?Sized), length: u64, most: u64, data: &mut Vec<u8>) -> io::Result<()> {
    if length > most {
        return Err(io::ErrorKind::InvalidData.into());
    }
    data.clear();
    from.take(length).read_to_end(data)?;
    if data.len() as u64 != length {
        return Err(io::ErrorKind::UnexpectedEof.into());
    }
    Ok(())
}

/// The next frame, of at most `most` bytes.
pub fn read_frame(from: &mut (impl Read + ?Sized), most: u64) -> io::Result<(u8, Vec<u8>)> {
    let (tag, length) = read_head(from)?;
    let mut data = Vec::new();
    read_body(from, length, most, &mut data)?;
    Ok((tag, data))
}

const RUNNING: u8 = 0;
const STOPPED: u8 = 1;
const LATE: u8 = 2;

/// Start a helper and let `talk` speak with it (its input, its output) until it has an answer. `stop` is asked
/// every few milliseconds; when it says so, or `limits.time` is over, the helper is ended and `talk` sees its pipes
/// close. Both end only a talk that waits for the pipes: what `talk` does besides has to watch for itself.
///
/// `talk` is called again, with a helper that is locked in less, only after [`Talk::Silent`] with `ready: false`.
pub fn run<T>(
    helper: &Helper,
    limits: Limits,
    stop: &(dyn Fn() -> bool + Sync),
    mut talk: impl FnMut(&mut dyn Write, &mut dyn Read) -> Talk<T>,
) -> Result<T, Gone> {
    let deadline = Instant::now() + limits.time;
    // Windows: a second, less locked-in attempt if the first cannot even start.
    for (attempt, &locked) in ATTEMPTS.iter().enumerate() {
        let last = attempt + 1 == ATTEMPTS.len();
        let mut child = match spawn(helper, locked, limits) {
            Ok(child) => child,
            Err(_) if !last => continue,
            Err(e) => return Err(Gone::Start(e)),
        };
        let (mut input, mut output) = child.pipes();
        let child = Mutex::new(child);
        let why = AtomicU8::new(RUNNING);
        let answer = thread::scope(|scope| {
            let (done, over) = channel::<()>();
            let (child, why) = (&child, &why);
            scope.spawn(move || {
                while let Err(RecvTimeoutError::Timeout) = over.recv_timeout(Duration::from_millis(20)) {
                    let ended = if stop() {
                        STOPPED
                    } else if Instant::now() >= deadline {
                        LATE
                    } else {
                        continue;
                    };
                    why.store(ended, Ordering::SeqCst);
                    child.lock().expect("kill does not panic").kill();
                    break;
                }
            });
            let answer = talk(&mut input, &mut output);
            drop(done);
            answer
        });
        let mut child = child.into_inner().expect("kill does not panic");
        child.kill();
        let ended = child.wait();
        return match answer {
            Talk::Done(answer) => Ok(answer),
            Talk::Silent { ready } => match why.load(Ordering::SeqCst) {
                STOPPED => Err(Gone::Stopped),
                LATE => Err(Gone::OutOfTime),
                _ if !ready && !last => continue,
                _ if ended == Ended::OutOfTime => Err(Gone::OutOfTime),
                _ => Err(Gone::Crashed),
            },
        };
    }
    Err(Gone::Crashed)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_frame_comes_back_and_a_lying_or_cut_one_is_refused() {
        let mut said = Vec::new();
        write_parts(&mut said, b'x', &[b"ab", b"cd"]).unwrap();
        assert_eq!(read_frame(&mut said.as_slice(), 4).unwrap(), (b'x', b"abcd".to_vec()));
        assert_eq!(
            read_frame(&mut said.as_slice(), 3).unwrap_err().kind(),
            io::ErrorKind::InvalidData
        );
        assert_eq!(
            read_frame(&mut &said[..7], 4).unwrap_err().kind(),
            io::ErrorKind::UnexpectedEof
        );
        let claims = [b'x', 0xff, 0xff, 0xff, 0xff];
        assert!(read_frame(&mut claims.as_slice(), u64::from(u32::MAX)).is_err());
    }
}
