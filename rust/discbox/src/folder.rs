//! Writes what a converter makes into a folder: the launcher's converted files and `gtmod disc-run`'s.

use std::collections::BTreeMap;
use std::fs::{self, File};
use std::io::Write;
use std::path::{Path, PathBuf};
use std::sync::atomic::AtomicBool;

use gtcore::{CoreError, picture, sound, stamp};

use crate::{E_CANCELLED, Fault, FileKind, Output, Picture, code};

/// Sections of a track file that are made here, from the pictures handed over.
const PICT: u32 = 17;
const BLCK: u32 = 25;
const SECTIONS: u32 = 27;

fn io_error(path: &Path, e: impl std::fmt::Display) -> CoreError {
    CoreError::new(code::IO, format!("{}: {e}", path.display()))
}

/// The box's output, into a folder: `tracks/`, `pictures/` and `sounds/` as a mod has them, each file checked by the
/// reader of its format and marked as made from a disc. The box has checked names, kinds, order and room.
pub struct Folder<'a> {
    dir: &'a Path,
    cancel: &'a AtomicBool,
    track: Option<Track>,
    file: Option<(FileKind, String, File)>,
}

impl<'a> Folder<'a> {
    pub fn new(dir: &'a Path, cancel: &'a AtomicBool) -> Self {
        Self {
            dir,
            cancel,
            track: None,
            file: None,
        }
    }
}

struct Track {
    id: String,
    sections: BTreeMap<u32, PathBuf>,
    open: BTreeMap<u32, File>,
}

impl Folder<'_> {
    fn append(&mut self, kind: u32, parts: &[&[u8]]) -> std::result::Result<(), Fault> {
        let scratch = self.dir.join(".track");
        let track = self.track.as_mut().expect("the box keeps the order");
        let path = scratch.join(kind.to_string());
        let file = match track.open.entry(kind) {
            std::collections::btree_map::Entry::Occupied(open) => open.into_mut(),
            std::collections::btree_map::Entry::Vacant(new) => {
                track.sections.insert(kind, path.clone());
                new.insert(File::create(&path).map_err(|e| io_error(&path, e))?)
            }
        };
        parts
            .iter()
            .try_for_each(|bytes| file.write_all(bytes))
            .map_err(|e| io_error(&path, e))
    }
}

impl Output for Folder<'_> {
    fn track_open(&mut self, id: &str) -> std::result::Result<(), Fault> {
        let scratch = self.dir.join(".track");
        fs::create_dir_all(&scratch).map_err(|e| io_error(&scratch, e))?;
        self.track = Some(Track {
            id: id.into(),
            sections: BTreeMap::new(),
            open: BTreeMap::new(),
        });
        Ok(())
    }

    fn track_section(&mut self, kind: u32, bytes: &[u8]) -> std::result::Result<(), Fault> {
        if kind >= SECTIONS || kind == PICT || kind == BLCK {
            let why = format!("A converter writes no section {kind} of a track.");
            return Err(Fault::new(code::RULE, why));
        }
        self.append(kind, &[bytes])
    }

    fn track_picture(&mut self, picture: Picture) -> std::result::Result<(), Fault> {
        let record = [picture.format as u32, picture.width, picture.height]
            .map(u32::to_le_bytes)
            .concat();
        self.append(PICT, &[&record])?;
        self.append(BLCK, &[&picture.blocks])
    }

    fn track_close(&mut self) -> std::result::Result<(), Fault> {
        let track = self.track.take().expect("the box keeps the order");
        let folder = self.dir.join("tracks");
        fs::create_dir_all(&folder).map_err(|e| io_error(&folder, e))?;
        let path = folder.join(format!("{}.gttrack", track.id));
        // Closed before they are read: Windows.
        drop(track.open);
        let refused = |e: gttrack::Fault| match e {
            gttrack::Fault::Cancelled => CoreError::new(E_CANCELLED, "cancelled"),
            gttrack::Fault::Io(e) => io_error(&path, e),
            gttrack::Fault::Refused(why) => CoreError::new(
                code::OUTPUT,
                format!("The track {} it made cannot be used: {why}.", track.id),
            ),
        };
        let mut file = File::create(&path).map_err(|e| io_error(&path, e))?;
        gttrack::assemble_from_disc(&track.sections, &mut file, self.cancel).map_err(refused)?;
        drop(file);
        let job = gttrack::Job {
            cancel: self.cancel,
            progress: &|_, _| {},
        };
        gttrack::Reader::open(&path)
            .and_then(|reader| reader.check(&job))
            .map_err(refused)?;
        let _ = fs::remove_dir_all(self.dir.join(".track"));
        Ok(())
    }

    fn file_open(&mut self, kind: FileKind, name: &str) -> std::result::Result<(), Fault> {
        let folder = self.dir.join(match kind {
            FileKind::Picture => "pictures",
            FileKind::Sound => "sounds",
        });
        fs::create_dir_all(&folder).map_err(|e| io_error(&folder, e))?;
        let path = folder.join(name);
        let file = File::create_new(&path).map_err(|e| io_error(&path, e))?;
        self.file = Some((kind, name.into(), file));
        Ok(())
    }

    fn file_write(&mut self, bytes: &[u8]) -> std::result::Result<(), Fault> {
        let (_, name, file) = self.file.as_mut().expect("the box keeps the order");
        file.write_all(bytes).map_err(|e| io_error(Path::new(name), e))
    }

    fn file_close(&mut self) -> std::result::Result<(), Fault> {
        let (kind, name, file) = self.file.take().expect("the box keeps the order");
        drop(file);
        let (folder, most) = match kind {
            FileKind::Picture => ("pictures", picture::MAX_BYTES),
            FileKind::Sound => ("sounds", sound::MAX_BYTES),
        };
        let path = self.dir.join(folder).join(&name);
        let refused = |why: String| CoreError::new(code::OUTPUT, format!("{name}, which it made, cannot be used: {why}."));
        if fs::metadata(&path).map_err(|e| io_error(&path, e))?.len() > most as u64 {
            return Err(refused(format!("it is larger than {} MiB", most >> 20)));
        }
        let bytes = fs::read(&path).map_err(|e| io_error(&path, e))?;
        let marked = match kind {
            FileKind::Picture => {
                picture::check(name.trim_end_matches(".png"), &bytes).map_err(refused)?;
                stamp::png(&bytes)
            }
            FileKind::Sound => {
                sound::check(&name, &bytes).map_err(refused)?;
                stamp::wav(&bytes)
            }
        };
        let marked = marked.ok_or_else(|| refused("it is not of its kind".into()))?;
        if !stamp::marked(&marked) {
            return Err(refused("the mark could not be added".into()));
        }
        match kind {
            FileKind::Picture => picture::check(name.trim_end_matches(".png"), &marked).map_err(refused)?,
            FileKind::Sound => sound::check(&name, &marked).map_err(refused)?,
        }
        fs::write(&path, marked).map_err(|e| io_error(&path, e))
    }

    fn log(&mut self, line: &str) {
        eprintln!("gt-beyond: converter: {line}");
    }
}
