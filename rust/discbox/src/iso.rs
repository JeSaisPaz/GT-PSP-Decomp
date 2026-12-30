//! A plain `.iso` image as a [`Disc`].

use std::fs::File;
use std::io::{self, Read, Seek, SeekFrom};
use std::path::Path;

use gtcore::converters::iso_lookup;

use crate::Disc;

pub struct IsoDisc {
    file: File,
    size: u64,
}

impl IsoDisc {
    pub fn open(path: &Path) -> io::Result<Self> {
        // A pipe or a device would block or never end.
        if !std::fs::metadata(path)?.is_file() {
            return Err(io::Error::other("it is not a file"));
        }
        let file = File::open(path)?;
        let size = file.metadata()?.len();
        Ok(Self { file, size })
    }
}

impl Disc for IsoDisc {
    fn size(&self) -> u64 {
        self.size
    }

    fn read(&mut self, at: u64, buf: &mut [u8]) -> io::Result<usize> {
        let there = self.size.saturating_sub(at).min(buf.len() as u64) as usize;
        if there > 0 {
            self.file.seek(SeekFrom::Start(at))?;
            self.file.read_exact(&mut buf[..there])?;
        }
        Ok(there)
    }

    fn file(&mut self, name: &str) -> Option<(u64, u64)> {
        let (sector, length) = iso_lookup(&mut self.file, name).ok()?;
        let (at, length) = (sector.checked_mul(2048)?, length as u64);
        (at.checked_add(length)? <= self.size).then_some((at, length))
    }
}
