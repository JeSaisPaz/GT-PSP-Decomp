//! Files of the game, little-endian as all of them but two.

/// A file as it grows. Places written before their target is known are filled in later.
#[derive(Default)]
pub struct Bytes(pub Vec<u8>);

impl Bytes {
    pub fn zeros(n: usize) -> Self {
        Self(vec![0; n])
    }

    pub fn len(&self) -> usize {
        self.0.len()
    }

    /// Fills with zeros up to a multiple of `n`; what follows begins there.
    pub fn align(&mut self, n: usize) -> usize {
        self.0.resize(self.0.len().next_multiple_of(n), 0);
        self.0.len()
    }

    pub fn u16(&mut self, v: u16) -> &mut Self {
        self.0.extend(v.to_le_bytes());
        self
    }

    pub fn u32(&mut self, v: u32) -> &mut Self {
        self.0.extend(v.to_le_bytes());
        self
    }

    pub fn floats(&mut self, v: &[f32]) -> &mut Self {
        self.0.extend(v.iter().flat_map(|v| v.to_le_bytes()));
        self
    }

    pub fn put(&mut self, at: usize, v: &[u8]) {
        self.0[at..at + v.len()].copy_from_slice(v);
    }

    pub fn put_u16(&mut self, at: usize, v: &[u16]) {
        v.iter()
            .enumerate()
            .for_each(|(i, v)| self.put(at + 2 * i, &v.to_le_bytes()));
    }

    pub fn put_u32(&mut self, at: usize, v: &[u32]) {
        v.iter()
            .enumerate()
            .for_each(|(i, v)| self.put(at + 4 * i, &v.to_le_bytes()));
    }

    pub fn put_floats(&mut self, at: usize, v: &[f32]) {
        v.iter()
            .enumerate()
            .for_each(|(i, v)| self.put(at + 4 * i, &v.to_le_bytes()));
    }
}
