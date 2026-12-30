//! Checked little-endian reads: a file is input, and an offset in it is a claim.

use crate::Error;

#[derive(Clone, Copy)]
pub struct Bytes<'a>(pub &'a [u8]);

impl<'a> Bytes<'a> {
    pub fn slice(self, at: usize, len: usize) -> Result<&'a [u8], Error> {
        at.checked_add(len)
            .and_then(|end| self.0.get(at..end))
            .ok_or_else(|| Error::damaged(format!("{len} bytes at {at:#x} are past the end")))
    }

    fn array<const N: usize>(self, at: usize) -> Result<[u8; N], Error> {
        Ok(self.slice(at, N)?.try_into().expect("slice has N bytes"))
    }

    pub fn u8(self, at: usize) -> Result<u8, Error> {
        Ok(self.array::<1>(at)?[0])
    }

    pub fn u16(self, at: usize) -> Result<u16, Error> {
        self.array(at).map(u16::from_le_bytes)
    }

    pub fn i16(self, at: usize) -> Result<i16, Error> {
        self.array(at).map(i16::from_le_bytes)
    }

    pub fn u32(self, at: usize) -> Result<u32, Error> {
        self.array(at).map(u32::from_le_bytes)
    }

    /// An offset or a count, as an index.
    pub fn at(self, at: usize) -> Result<usize, Error> {
        self.u32(at).map(|v| v as usize)
    }

    pub fn f32(self, at: usize) -> Result<f32, Error> {
        let value = f32::from_bits(self.u32(at)?);
        if value.is_finite() { Ok(value) } else { Err(Error::damaged(format!("no number at {at:#x}"))) }
    }

    pub fn floats<const N: usize>(self, at: usize) -> Result<[f32; N], Error> {
        self.slice(at, 4 * N)?;
        let mut out = [0.0; N];
        for (i, value) in out.iter_mut().enumerate() {
            *value = self.f32(at + 4 * i)?;
        }
        Ok(out)
    }
}
