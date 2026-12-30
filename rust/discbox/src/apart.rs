//! The box in a locked-in helper. The helper runs the module and passes each of its calls through its pipes to the
//! program, which checks them as [`run`](crate::run) does and alone holds the disc image and the output: the helper
//! opens no file. What a helper says is not believed: it may no longer be ours.
//!
//! Frames (`sandbox::write_frame`). Helper: `H` ready, `r` read, `f` file of the disc, `o` `s` `p` `c` the track,
//! `F` `d` `C` a file, `g` progress, `l` log, `R` done, `E` its fault. Program: `q` the request, `y` an answer.

use std::io::{self, Read, Write};

use sandbox::{Gone, Talk, read_body, read_frame, read_head, write_frame, write_parts};

use crate::limits::{Calls, Guard, MAX_CALL, MAX_MODULE, plain};
use crate::{Disc, Fault, Helper, Job, Limits, Made, Output, code, host};

/// The first argument of a program that is to be [`helper_main`] and nothing else.
pub const HELPER_MODE: &str = "disc-convert";

/// The largest frame of a helper: a call's bytes with their few numbers.
const MOST: u64 = MAX_CALL as u64 + 16;
/// The image goes through the pipe in pieces of at most this size.
const PIECE: usize = 4 << 20;
/// The faults a helper may report: those of the module and of the interpreter.
const FAULTS: [&str; 7] = [
    code::MODULE,
    code::ABI,
    code::RULE,
    code::FAILED,
    code::CRASHED,
    code::MEMORY,
    code::TIMEOUT,
];

fn gone() -> Fault {
    Fault::new(code::CRASHED, "The converter stopped with a fault.")
}

/// [`run`](crate::run) in a helper of its own. `helper.mode` is [`HELPER_MODE`].
pub fn run_apart(
    helper: &Helper,
    converter: &[u8],
    disc: &mut dyn Disc,
    out: &mut dyn Output,
    limits: &Limits,
    job: &Job,
) -> Result<Made, Fault> {
    if converter.len() > MAX_MODULE {
        return Err(Fault::new(
            code::MODULE,
            "This is not a converter of this version: it is larger than 16 MiB",
        ));
    }
    // The interpreter keeps the module's memory in one piece, which it copies as it grows.
    let process = sandbox::Limits {
        time: limits.time,
        memory: limits.memory.saturating_mul(2).saturating_add(512 << 20),
    };
    let stop = || job.check().is_err();
    let mut guard = Guard::new(disc, out, limits, job);
    let mut unlocked = false;
    let end = sandbox::run(helper, process, &stop, |input, output| {
        let mut ready = false;
        match serve(input, output, converter, limits, &mut guard, &mut ready, &mut unlocked) {
            Ok(end) => Talk::Done(end),
            Err(_) => Talk::Silent { ready },
        }
    });
    job.check()?;
    match end {
        Ok(Ok(())) => guard.finish().map(|made| Made { unlocked, ..made }),
        Ok(Err(fault)) => Err(fault),
        Err(Gone::Start(e)) => Err(Fault::new(
            code::HELPER,
            format!("The converter could not be started: {e}."),
        )),
        Err(Gone::OutOfTime) => Err(Fault::new(code::TIMEOUT, "The converter takes too long.")),
        // `Stopped` means cancelled, which was returned above.
        Err(Gone::Crashed | Gone::Stopped) => Err(gone()),
    }
}

fn number(data: &[u8], at: usize) -> io::Result<u32> {
    let bytes = data.get(at..at + 4).ok_or(io::ErrorKind::InvalidData)?;
    Ok(u32::from_le_bytes(bytes.try_into().expect("4 bytes")))
}

fn long(data: &[u8], at: usize) -> io::Result<u64> {
    Ok(u64::from(number(data, at)?) | u64::from(number(data, at + 4)?) << 32)
}

/// Answer the helper until it is done. `Err`: it ended or talks nonsense.
fn serve(
    input: &mut dyn Write,
    output: &mut dyn Read,
    converter: &[u8],
    limits: &Limits,
    guard: &mut Guard<'_>,
    ready: &mut bool,
    unlocked: &mut bool,
) -> io::Result<Result<(), Fault>> {
    let (tag, lock) = read_frame(output, 2)?;
    if tag != b'H' || lock.len() != 2 {
        return Err(io::ErrorKind::InvalidData.into());
    }
    *ready = true;
    *unlocked = lock != [1, 1];
    let memory = limits.memory.to_le_bytes();
    let time = u64::try_from(limits.time.as_millis()).unwrap_or(u64::MAX).to_le_bytes();
    write_parts(
        input,
        b'q',
        &[&memory, &time, &guard.disc_size().to_le_bytes(), converter],
    )?;

    let (mut data, mut image) = (Vec::new(), Vec::new());
    loop {
        let (tag, length) = read_head(output)?;
        read_body(output, length, MOST, &mut data)?;
        let text = |from: usize| {
            std::str::from_utf8(data.get(from..).unwrap_or_default())
                .map_err(|_| io::Error::from(io::ErrorKind::InvalidData))
        };
        let done = match tag {
            b'r' => {
                let (at, len) = (long(&data, 0)?, number(&data, 8)? as usize);
                if len > PIECE {
                    return Err(io::ErrorKind::InvalidData.into());
                }
                image.resize(len, 0);
                match guard.disc_read(at, &mut image) {
                    Ok(read) => {
                        write_frame(input, b'y', &image[..read])?;
                        guard.stopped()
                    }
                    Err(fault) => Err(fault),
                }
            }
            b'f' => match guard.disc_file(text(0)?) {
                Ok(found) => {
                    match found {
                        Some((at, len)) => write_parts(input, b'y', &[&at.to_le_bytes(), &len.to_le_bytes()])?,
                        None => write_frame(input, b'y', &[])?,
                    }
                    guard.stopped()
                }
                Err(fault) => Err(fault),
            },
            b'o' => guard.track_open(text(0)?),
            b's' => guard.track_section(number(&data, 0)?, &data[4..]),
            b'p' => {
                let (kind, width, height) = (number(&data, 0)?, number(&data, 4)?, number(&data, 8)?);
                match guard.picture(kind, width, height, &data[12..]) {
                    Ok(n) => {
                        write_frame(input, b'y', &n.to_le_bytes())?;
                        Ok(())
                    }
                    Err(fault) => Err(fault),
                }
            }
            b'c' => guard.track_close(),
            b'F' => guard.file_open(number(&data, 0)?, text(4)?),
            b'd' => guard.file_write(&data),
            b'C' => guard.file_close(),
            b'g' => guard.progress(long(&data, 0)?, long(&data, 8)?),
            b'l' => guard.log(&plain(&data)),
            b'R' => return Ok(Ok(())),
            b'E' => {
                let (code, message) = data.split_at(data.iter().position(|&b| b == 0).unwrap_or(data.len()));
                let fault = match FAULTS.iter().find(|known| known.as_bytes() == code) {
                    Some(known) => Fault::new(known, plain(message.get(1..).unwrap_or_default())),
                    None => gone(),
                };
                return Ok(Err(fault));
            }
            _ => return Err(io::ErrorKind::InvalidData.into()),
        };
        if let Err(fault) = done {
            return Ok(Err(fault));
        }
    }
}

/// The helper's side of [`run_apart`]: `args` are those after [`HELPER_MODE`]. Returns the exit code. Call it first
/// thing in `main`, before the program starts threads or opens anything.
pub fn helper_main(args: &[String]) -> i32 {
    let lock = sandbox::lock_from(args);
    let mut pipe = Remote {
        input: io::stdin().lock(),
        output: io::stdout().lock(),
        size: 0,
    };
    match pipe.work([u8::from(lock.files), u8::from(lock.network)]) {
        Ok(()) => 0,
        // The program on the other side is gone.
        Err(_) => 1,
    }
}

/// The calls of the box, as the helper passes them on.
struct Remote<'a> {
    input: io::StdinLock<'a>,
    output: io::StdoutLock<'a>,
    size: u64,
}

impl Remote<'_> {
    fn work(&mut self, lock: [u8; 2]) -> io::Result<()> {
        write_frame(&mut self.output, b'H', &lock)?;
        let (_, request) = read_frame(&mut self.input, MAX_MODULE as u64 + 24)?;
        let memory = long(&request, 0)?;
        self.size = long(&request, 16)?;
        // Cancel and the time are the program's to watch: it ends this process.
        match host::drive(request.get(24..).unwrap_or_default(), self, memory) {
            Ok(()) => write_frame(&mut self.output, b'R', &[]),
            Err(fault) => write_parts(
                &mut self.output,
                b'E',
                &[fault.code.as_bytes(), &[0], fault.message.as_bytes()],
            ),
        }
    }

    fn say(&mut self, tag: u8, parts: &[&[u8]]) -> Result<(), Fault> {
        write_parts(&mut self.output, tag, parts).map_err(|_| gone())
    }

    /// The program's answer, into `into`; how long it is.
    fn answer(&mut self, into: &mut [u8]) -> Result<usize, Fault> {
        let mut read = || -> io::Result<usize> {
            let (tag, length) = read_head(&mut self.input)?;
            let into = into
                .get_mut(..length as usize)
                .filter(|_| tag == b'y')
                .ok_or(io::ErrorKind::InvalidData)?;
            self.input.read_exact(into)?;
            Ok(into.len())
        };
        read().map_err(|_| gone())
    }
}

impl Calls for Remote<'_> {
    fn disc_size(&mut self) -> u64 {
        self.size
    }

    fn disc_read(&mut self, at: u64, into: &mut [u8]) -> Result<usize, Fault> {
        self.say(b'r', &[&at.to_le_bytes(), &(into.len() as u32).to_le_bytes()])?;
        self.answer(into)
    }

    fn disc_file(&mut self, name: &str) -> Result<Option<(u64, u64)>, Fault> {
        self.say(b'f', &[name.as_bytes()])?;
        let mut found = [0; 16];
        match self.answer(&mut found)? {
            0 => Ok(None),
            _ => Ok(Some((
                long(&found, 0).map_err(|_| gone())?,
                long(&found, 8).map_err(|_| gone())?,
            ))),
        }
    }

    fn track_open(&mut self, id: &str) -> Result<(), Fault> {
        self.say(b'o', &[id.as_bytes()])
    }

    fn track_section(&mut self, kind: u32, bytes: &[u8]) -> Result<(), Fault> {
        self.say(b's', &[&kind.to_le_bytes(), bytes])
    }

    fn picture(&mut self, kind: u32, width: u32, height: u32, rgba: &[u8]) -> Result<u32, Fault> {
        self.say(
            b'p',
            &[&kind.to_le_bytes(), &width.to_le_bytes(), &height.to_le_bytes(), rgba],
        )?;
        let mut n = [0; 4];
        self.answer(&mut n)?;
        Ok(u32::from_le_bytes(n))
    }

    fn track_close(&mut self) -> Result<(), Fault> {
        self.say(b'c', &[])
    }

    fn file_open(&mut self, kind: u32, name: &str) -> Result<(), Fault> {
        self.say(b'F', &[&kind.to_le_bytes(), name.as_bytes()])
    }

    fn file_write(&mut self, bytes: &[u8]) -> Result<(), Fault> {
        self.say(b'd', &[bytes])
    }

    fn file_close(&mut self) -> Result<(), Fault> {
        self.say(b'C', &[])
    }

    fn progress(&mut self, done: u64, total: u64) -> Result<(), Fault> {
        self.say(b'g', &[&done.to_le_bytes(), &total.to_le_bytes()])
    }

    fn log(&mut self, line: &str) -> Result<(), Fault> {
        self.say(b'l', &[line.as_bytes()])
    }

    fn stopped(&self) -> Result<(), Fault> {
        Ok(())
    }
}
