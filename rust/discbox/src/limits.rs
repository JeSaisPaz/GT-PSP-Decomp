//! What a converter may do, checked here for both ways of running it: in this process, and in a helper whose word
//! counts for nothing.

use std::collections::HashSet;
use std::time::{Duration, Instant};

use gtcar::{Picture, Source};
use gtcore::job::Job;

use crate::{Disc, Fault, FileKind, Made, Output, code};

/// The module's own bytes.
pub const MAX_MODULE: usize = 16 << 20;
/// All that one mod may write, whatever it asks for.
pub const MAX_SPACE: u64 = 5 << 30;
/// One track or file.
pub const MAX_FILE: u64 = 2 << 30;
/// What one call hands over.
pub const MAX_CALL: usize = 64 << 20;
/// Tracks and files; and pictures of one track.
pub const MAX_OUTPUTS: usize = 4096;
pub const MAX_LOG_LINES: usize = 200;

/// The kinds of output the mod lists (`makes`).
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub struct Makes {
    pub tracks: bool,
    pub pictures: bool,
    pub sounds: bool,
}

#[derive(Debug, Clone, Copy)]
pub struct Limits {
    /// Bytes of the converter's own memory.
    pub memory: u64,
    pub time: Duration,
    /// Bytes it may write; never more than [`MAX_SPACE`].
    pub space: u64,
    pub makes: Makes,
}

impl Limits {
    /// 512 MiB of memory and 20 minutes.
    pub fn new(makes: Makes, space: u64) -> Self {
        Self {
            memory: 512 << 20,
            time: Duration::from_secs(20 * 60),
            space,
            makes,
        }
    }
}

/// The calls of the box as they come out of the module; kinds are still the module's numbers.
pub(crate) trait Calls {
    fn disc_size(&mut self) -> u64;
    fn disc_read(&mut self, at: u64, into: &mut [u8]) -> Result<usize, Fault>;
    fn disc_file(&mut self, name: &str) -> Result<Option<(u64, u64)>, Fault>;
    fn track_open(&mut self, id: &str) -> Result<(), Fault>;
    fn track_section(&mut self, kind: u32, bytes: &[u8]) -> Result<(), Fault>;
    fn picture(&mut self, kind: u32, width: u32, height: u32, rgba: &[u8]) -> Result<u32, Fault>;
    fn track_close(&mut self) -> Result<(), Fault>;
    fn file_open(&mut self, kind: u32, name: &str) -> Result<(), Fault>;
    fn file_write(&mut self, bytes: &[u8]) -> Result<(), Fault>;
    fn file_close(&mut self) -> Result<(), Fault>;
    fn progress(&mut self, done: u64, total: u64) -> Result<(), Fault>;
    fn log(&mut self, line: &str) -> Result<(), Fault>;
    /// Why to stop now, if there is a reason: asked between slices of work.
    fn stopped(&self) -> Result<(), Fault>;
}

pub(crate) fn rule(what: impl Into<String>) -> Fault {
    Fault::new(code::RULE, what)
}

/// A converter's words as they may be shown: plain text on one line, 300 characters at most.
pub(crate) fn plain(bytes: &[u8]) -> String {
    // Controls, and what turns the order of the letters around.
    let hidden = |c: char| {
        c.is_control() || matches!(c, '\u{200b}'..='\u{200f}' | '\u{202a}'..='\u{202e}' | '\u{2066}'..='\u{2069}')
    };
    let text = String::from_utf8_lossy(&bytes[..bytes.len().min(1204)])
        .chars()
        .map(|c| if hidden(c) { ' ' } else { c })
        .collect();
    gtcore::shortened(text)
}

/// Names that Windows gives to devices, whatever follows their first dot.
fn device(name: &str) -> bool {
    let stem = name.split('.').next().unwrap_or_default();
    matches!(stem, "con" | "prn" | "aux" | "nul")
        || stem.len() == 4
            && (stem.starts_with("com") || stem.starts_with("lpt"))
            && stem.ends_with(|c: char| c.is_ascii_digit())
}

fn track_id(id: &str) -> bool {
    (2..=40).contains(&id.len())
        && id.starts_with(|c: char| c.is_ascii_lowercase())
        && id
            .bytes()
            .all(|b| b.is_ascii_lowercase() || b.is_ascii_digit() || b == b'-')
        && !device(id)
}

fn file_name(kind: FileKind, name: &str) -> bool {
    let endings: &[&str] = match kind {
        FileKind::Picture => &[".png"],
        // Only what we can mark as made from a disc.
        FileKind::Sound => &[".wav"],
    };
    let stem = endings.iter().find_map(|end| name.strip_suffix(end));
    // `valid_name` has no separators, spaces or capitals.
    stem.is_some_and(|stem| gtcore::picture::valid_name(stem) && !stem.contains("..") && !stem.ends_with('.'))
        && !device(name)
}

enum Open {
    Nothing,
    Track { pictures: u32 },
    File,
}

/// Stands between a converter and the disc and the output: every rule of the box is here.
pub(crate) struct Guard<'a> {
    disc: &'a mut dyn Disc,
    out: &'a mut dyn Output,
    limits: &'a Limits,
    job: &'a Job,
    deadline: Instant,
    open: Open,
    /// Bytes of the open track or file.
    size: u64,
    made: Made,
    names: HashSet<(u32, String)>,
    lines: usize,
    permille: u64,
    last_report: Option<Instant>,
}

impl<'a> Guard<'a> {
    pub(crate) fn new(disc: &'a mut dyn Disc, out: &'a mut dyn Output, limits: &'a Limits, job: &'a Job) -> Self {
        let deadline = Instant::now() + limits.time;
        Self {
            disc,
            out,
            limits,
            job,
            deadline,
            open: Open::Nothing,
            size: 0,
            made: Made::default(),
            names: HashSet::new(),
            lines: 0,
            permille: u64::MAX,
            last_report: None,
        }
    }

    /// What the converter made, once it has returned.
    pub(crate) fn finish(self) -> Result<Made, Fault> {
        match self.open {
            Open::Nothing => Ok(self.made),
            _ => Err(rule("The converter ended with a track or file still open.")),
        }
    }

    /// `bytes` more of the open track or file.
    fn take(&mut self, bytes: usize) -> Result<(), Fault> {
        self.size += bytes as u64;
        self.made.bytes += bytes as u64;
        if self.made.bytes > self.limits.space.min(MAX_SPACE) || self.size > MAX_FILE {
            return Err(Fault::new(
                code::SPACE,
                "The converter writes more than the mod said it needs.",
            ));
        }
        Ok(())
    }

    fn new_output(&mut self, allowed: bool, space: u32, name: &str) -> Result<(), Fault> {
        if !matches!(self.open, Open::Nothing) {
            return Err(rule("The converter opened a track or file while another was open."));
        }
        if !allowed {
            return Err(rule("The converter writes a kind of file that the mod does not list."));
        }
        if self.names.len() >= MAX_OUTPUTS {
            return Err(rule("The converter writes too many files."));
        }
        if !self.names.insert((space, name.to_string())) {
            return Err(rule(format!("The converter writes {name} twice.")));
        }
        self.size = 0;
        Ok(())
    }
}

impl Calls for Guard<'_> {
    fn disc_size(&mut self) -> u64 {
        self.disc.size()
    }

    fn disc_read(&mut self, at: u64, into: &mut [u8]) -> Result<usize, Fault> {
        self.disc
            .read(at, into)
            .map_err(|e| Fault::new(code::DISC, format!("The disc image cannot be read: {e}.")))
    }

    fn disc_file(&mut self, name: &str) -> Result<Option<(u64, u64)>, Fault> {
        Ok(self.disc.file(name))
    }

    fn track_open(&mut self, id: &str) -> Result<(), Fault> {
        if !track_id(id) {
            return Err(rule(format!("\"{}\" cannot be a track's id.", plain(id.as_bytes()))));
        }
        self.new_output(self.limits.makes.tracks, 0, id)?;
        self.open = Open::Track { pictures: 0 };
        self.made.tracks.push(id.to_string());
        self.out.track_open(id)
    }

    fn track_section(&mut self, kind: u32, bytes: &[u8]) -> Result<(), Fault> {
        if !matches!(self.open, Open::Track { .. }) {
            return Err(rule("The converter wrote a track's section without an open track."));
        }
        self.take(bytes.len())?;
        self.out.track_section(kind, bytes)
    }

    fn picture(&mut self, kind: u32, width: u32, height: u32, rgba: &[u8]) -> Result<u32, Fault> {
        let Open::Track { pictures } = self.open else {
            return Err(rule("The converter made a picture without an open track."));
        };
        if pictures as usize >= MAX_OUTPUTS {
            return Err(rule("The converter makes too many pictures."));
        }
        let source = match kind {
            0 => Source::Colour,
            1 => Source::Normals,
            2 => Source::Surface,
            _ => return Err(rule(format!("There is no picture of kind {kind}."))),
        };
        let (job, deadline) = (self.job, self.deadline);
        let stop = move || job.check().is_err() || Instant::now() >= deadline;
        let Some(picture) = Picture::unless(source, width, height, rgba, &stop).map_err(|e| rule(e.0))? else {
            self.stopped()?;
            return Err(Fault::new(code::TIMEOUT, "The converter takes too long."));
        };
        self.take(picture.blocks.len())?;
        self.out.track_picture(picture)?;
        self.open = Open::Track { pictures: pictures + 1 };
        Ok(pictures)
    }

    fn track_close(&mut self) -> Result<(), Fault> {
        if !matches!(self.open, Open::Track { .. }) {
            return Err(rule("The converter closed a track that is not open."));
        }
        self.open = Open::Nothing;
        self.out.track_close()
    }

    fn file_open(&mut self, kind: u32, name: &str) -> Result<(), Fault> {
        let (kind, allowed) = match kind {
            0 => (FileKind::Picture, self.limits.makes.pictures),
            1 => (FileKind::Sound, self.limits.makes.sounds),
            _ => return Err(rule(format!("There is no file of kind {kind}."))),
        };
        if !file_name(kind, name) {
            return Err(rule(format!(
                "\"{}\" cannot be the name of such a file.",
                plain(name.as_bytes())
            )));
        }
        self.new_output(allowed, 1 + kind as u32, name)?;
        self.open = Open::File;
        self.made.files.push((kind, name.to_string()));
        self.out.file_open(kind, name)
    }

    fn file_write(&mut self, bytes: &[u8]) -> Result<(), Fault> {
        if !matches!(self.open, Open::File) {
            return Err(rule("The converter wrote without an open file."));
        }
        self.take(bytes.len())?;
        self.out.file_write(bytes)
    }

    fn file_close(&mut self) -> Result<(), Fault> {
        if !matches!(self.open, Open::File) {
            return Err(rule("The converter closed a file that is not open."));
        }
        self.open = Open::Nothing;
        self.out.file_close()
    }

    fn progress(&mut self, done: u64, total: u64) -> Result<(), Fault> {
        // Only when it shows, and at most about ten times a second: a converter may say it millions of times.
        if total > 0 {
            let done = done.min(total);
            let permille = (u128::from(done) * 1000 / u128::from(total)) as u64;
            let now = Instant::now();
            let due = self.last_report.is_none_or(|last| now.saturating_duration_since(last) >= Duration::from_millis(100));
            if permille != self.permille && due {
                self.permille = permille;
                self.last_report = Some(now);
                self.job.report(done, total);
            }
        }
        Ok(())
    }

    fn log(&mut self, line: &str) -> Result<(), Fault> {
        if self.lines < MAX_LOG_LINES {
            self.lines += 1;
            self.out.log(&plain(line.as_bytes()));
        }
        Ok(())
    }

    fn stopped(&self) -> Result<(), Fault> {
        self.job.check()?;
        if Instant::now() >= self.deadline {
            return Err(Fault::new(code::TIMEOUT, "The converter takes too long."));
        }
        Ok(())
    }
}
