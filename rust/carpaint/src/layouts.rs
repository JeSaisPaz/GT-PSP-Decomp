//! Laying out the paint of a stranger's model, in a program of its own: the time it takes grows with the square of the
//! triangles for some shapes, a file may have two million, and nothing but the end of its process stops the library.

use std::io::{self, Read, Write};
use std::path::PathBuf;
use std::process::{Command, Stdio};
use std::sync::mpsc::{RecvTimeoutError, channel};
use std::sync::{Mutex, OnceLock};
use std::thread;
use std::time::{Duration, Instant};

use gtcore::job::Job;

use crate::{Problem, unwrap};

/// A model whose paint is laid out, and the number of its new layout.
type LaidOut = (Vec<u8>, usize);

/// The one argument of a program that is to do [`lay_out_for_another`] and nothing else.
pub const LAY_OUT: &str = "lay-out-paint";

/// The model takes too long on this PC.
pub const E_LAYOUT_SLOW: &str = "E_LAYOUT_SLOW";
/// The program that laid it out ended without an answer: by the model, or because the PC had no memory left for it.
pub const E_LAYOUT_FAILED: &str = "E_LAYOUT_FAILED";
/// The time for all cars together is over.
pub const E_LAYOUT_LATER: &str = "E_LAYOUT_LATER";

/// Lays out the paint of mods' cars: a new one for each start of the game.
pub struct Layouts {
    /// Has [`LAY_OUT`]. `None`: in this process, where nothing can stop it.
    program: Option<PathBuf>,
    /// For all surfaces of one car.
    pub(crate) one: Duration,
    /// For all cars, from the first one on.
    all: Duration,
    started: OnceLock<Instant>,
    /// Held by a car that needs much memory.
    pub(crate) turn: Mutex<()>,
}

impl Layouts {
    /// `program` calls [`lay_out_for_another`] first thing when its argument is [`LAY_OUT`].
    pub fn by(program: impl Into<PathBuf>) -> Self {
        Self { program: Some(program.into()), ..Self::here() }
    }

    /// The program that runs now is one that does that.
    pub fn by_this_program() -> Self {
        // Without its name no car of a mod is painted, and each livery says so.
        Self::by(std::env::current_exe().unwrap_or_default())
    }

    /// In this process and without an end: for tests with models of their own.
    pub fn here() -> Self {
        Self { program: None, one: Duration::from_secs(60), all: Duration::from_secs(180), started: OnceLock::new(), turn: Mutex::new(()) }
    }

    /// With other limits: 60 seconds for one car, 180 for all.
    pub fn within(self, one: Duration, all: Duration) -> Self {
        Self { one, all, ..self }
    }

    /// [`unwrap`] for a car that has `left` of its time. Stops when `job` is cancelled.
    pub(crate) fn lay_out(&self, glb: &[u8], left: &mut Duration, job: &Job) -> Result<LaidOut, Vec<Problem>> {
        let Some(program) = &self.program else { return unwrap(glb).map(|laid| (laid.model, laid.uv_set)) };
        let now = Instant::now();
        let end = *self.started.get_or_init(|| now) + self.all;
        let until = end.min(now + *left);
        let answer = if now < end { ask(Command::new(program).arg(LAY_OUT), glb, until, job) } else { Err(Stopped::OutOfTime) };
        *left = left.saturating_sub(now.elapsed());
        match answer.map(|bytes| read(&bytes)) {
            Ok(Some(answer)) => answer,
            Ok(None) => Err(Problem::new(E_LAYOUT_FAILED, "The program that lays out the paint of this car stopped without an answer.").into()),
            Err(Stopped::Cancelled(e)) => Err(Problem::from(e).into()),
            Err(Stopped::Io(e)) => Err(Problem::io(program.display(), e).into()),
            Err(Stopped::OutOfTime) if until == end => Err(Problem::new(E_LAYOUT_LATER, "There was no time left to paint this car.").into()),
            Err(Stopped::OutOfTime) => {
                Err(Problem::new(E_LAYOUT_SLOW, format!("Laying out the paint of this car takes longer than {} seconds.", self.one.as_secs())).into())
            }
        }
    }
}

enum Stopped {
    Cancelled(gtcore::CoreError),
    OutOfTime,
    Io(io::Error),
}

/// The program's answer to `glb`, all that it wrote.
fn ask(command: &mut Command, glb: &[u8], until: Instant, job: &Job) -> Result<Vec<u8>, Stopped> {
    #[cfg(windows)]
    std::os::windows::process::CommandExt::creation_flags(command, 0x0800_0000); // no console window
    let mut child = command.stdin(Stdio::piped()).stdout(Stdio::piped()).stderr(Stdio::null()).spawn().map_err(Stopped::Io)?;
    // Open to the end: the program ends itself when it closes, also when this one was killed.
    let mut input = child.stdin.take().expect("piped");
    let mut output = child.stdout.take().expect("piped");
    let (tell, told) = channel();
    let answer = thread::scope(|threads| {
        // A program that ended early says so by its answer.
        threads.spawn(|| input.write_all(&(glb.len() as u64).to_le_bytes()).and_then(|()| input.write_all(glb)).and_then(|()| input.flush()));
        threads.spawn(move || {
            let mut all = Vec::new();
            let _ = tell.send(output.read_to_end(&mut all).map(|_| all));
        });
        let answer = loop {
            match told.recv_timeout(Duration::from_millis(50)) {
                Ok(answer) => break answer.map_err(Stopped::Io),
                Err(RecvTimeoutError::Disconnected) => break Ok(Vec::new()),
                Err(RecvTimeoutError::Timeout) => {}
            }
            if let Err(e) = job.check() {
                break Err(Stopped::Cancelled(e));
            }
            if Instant::now() >= until {
                break Err(Stopped::OutOfTime);
            }
        };
        // Both threads end with it. One that has answered is done anyway.
        let _ = child.kill();
        answer
    });
    let _ = child.wait();
    answer
}

/// First byte 1: the length of the model, the number of its new layout, and the model. 0: the problems. `None` for anything else.
fn read(answer: &[u8]) -> Option<Result<LaidOut, Vec<Problem>>> {
    match answer.split_first()? {
        (0, problems) => serde_json::from_slice(problems).ok().map(Err),
        (1, rest) => {
            let ((length, rest), number) = (rest.split_first_chunk()?, |bytes| u64::from_le_bytes(bytes) as usize);
            let (uv_set, model) = rest.split_first_chunk()?;
            // The program may have ended while it wrote.
            (model.len() == number(*length)).then(|| Ok((model.to_vec(), number(*uv_set))))
        }
        _ => None,
    }
}

/// What the program does with the argument [`LAY_OUT`]: lays out the model on its stdin, answers on stdout and gives the
/// code to end with.
pub fn lay_out_for_another() -> i32 {
    let work = || -> io::Result<()> {
        let mut input = io::stdin();
        let mut length = [0; 8];
        input.read_exact(&mut length)?;
        let mut glb = vec![0; u64::from_le_bytes(length) as usize];
        input.read_exact(&mut glb)?;
        thread::spawn(move || {
            let _ = input.read(&mut [0]);
            // Nobody waits any more.
            std::process::exit(1);
        });
        let mut output = io::stdout().lock();
        match unwrap(&glb) {
            Ok(laid) => {
                output.write_all(&[1])?;
                for number in [laid.model.len(), laid.uv_set] {
                    output.write_all(&(number as u64).to_le_bytes())?;
                }
                output.write_all(&laid.model)?;
            }
            Err(problems) => {
                output.write_all(&[0])?;
                serde_json::to_writer(&mut output, &problems)?;
            }
        }
        output.flush()
    };
    i32::from(work().is_err())
}
