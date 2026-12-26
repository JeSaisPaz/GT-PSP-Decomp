//! Guest memory: one flat VRAM + RAM image per worker, with the pages a run dirties tracked so
//! results are page diffs and undoing a run costs only what it touched.

pub const PAGE: usize = 4096;
pub const VRAM_BASE: u32 = 0x0400_0000;
pub const VRAM_SIZE: u32 = 2 << 20;
pub const RAM_BASE: u32 = 0x0800_0000;
pub const RAM_SIZE: u32 = 32 << 20;
pub const IMAGE_SIZE: usize = (VRAM_SIZE + RAM_SIZE) as usize;
/// EDRAM is visible four times.
const VRAM_SPAN: u32 = VRAM_SIZE * 4;

pub type Page = Box<[u8; PAGE]>;

/// Offset of a guest address in the flat image, for an access of `size` bytes.
#[inline(always)]
pub fn offset(addr: u32, size: u32) -> Option<usize> {
    let c = addr & 0x1FFF_FFFF;
    let ram = c.wrapping_sub(RAM_BASE);
    if ram <= RAM_SIZE - size {
        return Some((VRAM_SIZE + ram) as usize);
    }
    let vram = c.wrapping_sub(VRAM_BASE);
    let wrapped = vram & (VRAM_SIZE - 1);
    (vram < VRAM_SPAN && wrapped <= VRAM_SIZE - size).then_some(wrapped as usize)
}

/// Guest address of an image offset.
pub fn address(offset: usize) -> u32 {
    let o = offset as u32;
    if o < VRAM_SIZE {
        VRAM_BASE + o
    } else {
        RAM_BASE + (o - VRAM_SIZE)
    }
}

pub struct Mem {
    pub data: Box<[u8]>,
    /// Image every run starts from (context + rewrite sections + fuzz mutation).
    pub base: Box<[u8]>,
    is_dirty: Box<[bool]>,
    dirty: Vec<u32>,
}

fn zeroed() -> Box<[u8]> {
    vec![0u8; IMAGE_SIZE].into_boxed_slice()
}

impl Default for Mem {
    fn default() -> Self {
        Mem {
            data: zeroed(),
            base: zeroed(),
            is_dirty: vec![false; IMAGE_SIZE / PAGE].into(),
            dirty: Vec::new(),
        }
    }
}

impl Mem {
    /// Writes into both the start image and the live one.
    pub fn set_base(&mut self, at: usize, bytes: &[u8]) {
        self.base[at..at + bytes.len()].copy_from_slice(bytes);
        self.data[at..at + bytes.len()].copy_from_slice(bytes);
    }

    #[inline(always)]
    fn touch(&mut self, at: usize, size: usize) {
        for page in [at / PAGE, (at + size - 1) / PAGE] {
            if !self.is_dirty[page] {
                self.is_dirty[page] = true;
                self.dirty.push(page as u32);
            }
        }
    }

    #[inline(always)]
    pub fn load<const N: usize>(&self, addr: u32) -> Option<[u8; N]> {
        let at = offset(addr, N as u32)?;
        Some(self.data[at..at + N].try_into().unwrap())
    }

    #[inline(always)]
    #[must_use]
    pub fn store<const N: usize>(&mut self, addr: u32, bytes: [u8; N]) -> bool {
        let Some(at) = offset(addr, N as u32) else {
            return false;
        };
        self.touch(at, N);
        self.data[at..at + N].copy_from_slice(&bytes);
        true
    }

    pub fn load32(&self, addr: u32) -> Option<u32> {
        self.load(addr).map(u32::from_le_bytes)
    }

    pub fn slice(&self, addr: u32, len: u32) -> Option<&[u8]> {
        let at = offset(addr, len)?;
        Some(&self.data[at..at + len as usize])
    }

    pub fn zero(&mut self, addr: u32, len: u32) {
        let at = offset(addr, len).expect("range checked by the caller");
        for p in (at..at + len as usize)
            .step_by(PAGE)
            .chain([at + len as usize - 1])
        {
            self.touch(p, 1);
        }
        self.data[at..at + len as usize].fill(0);
    }

    fn page(image: &[u8], page: u32) -> &[u8; PAGE] {
        let at = page as usize * PAGE;
        image[at..at + PAGE].try_into().unwrap()
    }

    pub fn dirty_pages(&self) -> Vec<(u32, Page)> {
        let mut pages: Vec<_> = self
            .dirty
            .iter()
            .map(|&p| (p, Box::new(*Self::page(&self.data, p))))
            .collect();
        pages.sort_unstable_by_key(|&(p, _)| p);
        pages
    }

    /// Whether memory now equals an earlier `dirty_pages` state of the same run.
    pub fn equals(&self, earlier: &[(u32, Page)]) -> bool {
        self.dirty.iter().all(|&p| {
            let was = match earlier.binary_search_by_key(&p, |&(q, _)| q) {
                Ok(i) => &earlier[i].1,
                Err(_) => Self::page(&self.base, p),
            };
            Self::page(&self.data, p) == was
        })
    }

    /// Takes the pages this run changed and returns to the start image.
    pub fn finish_run(&mut self) -> Vec<(u32, Page)> {
        let pages = self.dirty_pages();
        self.reset();
        pages
    }

    pub fn reset(&mut self) {
        for p in self.dirty.drain(..) {
            let at = p as usize * PAGE;
            self.data[at..at + PAGE].copy_from_slice(&self.base[at..at + PAGE]);
            self.is_dirty[p as usize] = false;
        }
    }
}

/// Calls `f(address, a, b)` for every byte that differs between two runs from the same start
/// image, in ascending image order.
pub fn for_each_diff(
    base: &[u8],
    a: &[(u32, Page)],
    b: &[(u32, Page)],
    mut f: impl FnMut(usize, &[u8; PAGE], &[u8; PAGE]),
) {
    let (mut i, mut j) = (0, 0);
    while i < a.len() || j < b.len() {
        let page = a
            .get(i)
            .map_or(u32::MAX, |p| p.0)
            .min(b.get(j).map_or(u32::MAX, |p| p.0));
        let side = |pages: &[(u32, Page)], n: &mut usize| -> [u8; PAGE] {
            match pages.get(*n) {
                Some((p, data)) if *p == page => {
                    *n += 1;
                    **data
                }
                _ => *Mem::page(base, page),
            }
        };
        let (pa, pb) = (side(a, &mut i), side(b, &mut j));
        if pa != pb {
            (0..PAGE)
                .filter(|&k| pa[k] != pb[k])
                .for_each(|k| f(page as usize * PAGE + k, &pa, &pb));
        }
    }
}
