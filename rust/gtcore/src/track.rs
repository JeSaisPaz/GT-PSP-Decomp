//! A race track in a mod: `tracks/<id>.gttrack`. It may be far larger than any other file of a mod, so it is never held
//! in memory: whoever scans, packs or unpacks one goes through [`read`].

use std::io::{self, Read};

use crate::archive::MAX_MOD_BYTES;

/// The first version of the library with tracks. Only a mod whose `api` asks for it may be larger than others.
pub const SINCE: (u64, u64) = (1, 8);
pub const FOLDER: &str = "tracks/";
/// The most one track file may hold, and the most a mod with a track, unpacked and as a package.
pub const MAX_TRACK_BYTES: u64 = 2 << 30;
pub const MAX_TRACK_MOD_BYTES: u64 = 5 << 30;
/// The most tracks one mod may hold, at the scan and before a start.
pub const MAX_TRACKS: usize = 256;
/// What is kept of a track's start to tell a program from it.
const HEAD: usize = 64 * 1024;

const _: () = assert!(MAX_MOD_BYTES < MAX_TRACK_MOD_BYTES);

/// The id of the track that the mod file `path` holds.
pub fn id(path: &str) -> Option<&str> {
    let id = path.strip_prefix(FOLDER)?.strip_suffix(".gttrack")?;
    let fits = (2..=40).contains(&id.len())
        && id.starts_with(|c: char| c.is_ascii_lowercase())
        && id.bytes().all(|b| matches!(b, b'a'..=b'z' | b'0'..=b'9' | b'-'));
    fits.then_some(id)
}

/// What is wrong with the content of a track file, which is read once from its start and may be left where it is wrong.
/// The Workshop, `gtmod` and every installation ask here and nowhere else.
fn check(file: &mut dyn Read) -> Result<(), String> {
    gttrack::check_stream(file, &gttrack::Job::default()).map(|_| ()).map_err(|fault| fault.to_string())
}

/// A track file that was read to its end.
pub struct Seen {
    pub bytes: u64,
    /// Its first bytes.
    pub head: Vec<u8>,
    /// What is wrong with it.
    pub checked: Result<(), String>,
}

/// Reads and checks a track file, each piece of it handed to `sink` on the way.
pub fn read(file: &mut dyn Read, sink: &mut dyn FnMut(&[u8]) -> io::Result<()>) -> io::Result<Seen> {
    let mut tee = Tee { file, sink, bytes: 0, head: Vec::new(), failed: None };
    let checked = check(&mut tee);
    if let Some(e) = tee.failed.take() {
        return Err(e);
    }
    let mut piece = vec![0; HEAD];
    while tee.read(&mut piece)? > 0 {}
    Ok(Seen { bytes: tee.bytes, head: tee.head, checked })
}

struct Tee<'a> {
    file: &'a mut dyn Read,
    sink: &'a mut dyn FnMut(&[u8]) -> io::Result<()>,
    bytes: u64,
    head: Vec<u8>,
    /// Why reading stopped: `check` can only say it in words.
    failed: Option<io::Error>,
}

impl Read for Tee<'_> {
    fn read(&mut self, buf: &mut [u8]) -> io::Result<usize> {
        let read = loop {
            match self.file.read(buf) {
                Err(e) if e.kind() == io::ErrorKind::Interrupted => {}
                read => break read,
            }
        };
        let read = read.and_then(|n| (self.sink)(&buf[..n]).map(|()| n)).map_err(|e| {
            let told = io::Error::new(e.kind(), e.to_string());
            self.failed = Some(e);
            told
        })?;
        self.bytes += read as u64;
        let more = read.min(HEAD - self.head.len());
        self.head.extend_from_slice(&buf[..more]);
        Ok(read)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_track_has_a_plain_id_and_one_place() {
        assert_eq!(id("tracks/harbour-2.gttrack"), Some("harbour-2"));
        for no in ["tracks/a.gttrack", "tracks/A1.gttrack", "tracks/2a.gttrack", "tracks/a/bc.gttrack", "track/ab.gttrack", "tracks/ab.gtcar", "Tracks/ab.gttrack"] {
            assert_eq!(id(no), None, "{no}");
        }
    }

    #[test]
    fn every_byte_reaches_the_sink_once_and_a_failure_is_no_verdict() {
        let bytes: Vec<u8> = (0..200_000u32).map(|n| n as u8).collect();
        let mut there = Vec::new();
        let seen = read(&mut &bytes[..], &mut |piece| {
            there.extend_from_slice(piece);
            Ok(())
        })
        .unwrap();
        assert!(there == bytes && seen.head == bytes[..HEAD] && seen.bytes == 200_000 && seen.checked.is_err());
        assert!(read(&mut io::empty(), &mut |_| Ok(())).unwrap().checked.is_err());
        // A full disk while the check itself reads.
        let full = read(&mut &bytes[..], &mut |_| Err(io::ErrorKind::StorageFull.into()));
        assert_eq!(full.err().unwrap().kind(), io::ErrorKind::StorageFull);
    }
}
