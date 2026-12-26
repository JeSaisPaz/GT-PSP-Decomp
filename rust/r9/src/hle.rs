//! Imports as deterministic stubs: return 0, except the few whose results the game depends on.
use crate::cpu::{End, Regs, Taint};
use crate::mem::{Mem, PAGE, RAM_BASE, RAM_SIZE};
use std::collections::BTreeMap;

#[derive(Clone, Copy)]
pub enum Import {
    Zero,
    /// sceKernelExit*: never returns on hardware, so the run ends there.
    Exit,
    AllocBlock,
    BlockAddr,
    FreeBlock,
    SuspendIntr,
    ResumeIntr,
    /// Fills the `size` bytes argument `arg` points at with zeros and returns 0: left alone, the
    /// caller would go on with what its stack held.
    Clears {
        arg: u8,
        size: u32,
    },
}

impl Import {
    pub fn new(library: &str, nid: u32, name: &str) -> Import {
        let clears = |arg, size| Import::Clears { arg, size };
        match (library, nid) {
            _ if name == "sceRtcGetCurrentTick" => clears(0, 8),
            _ if name == "sceRtcConvertUtcToLocalTime" => clears(1, 8),
            _ if name == "sceRtcSetTick" => clears(0, 16),
            _ if name == "sceWlanGetEtherAddr" => clears(0, 8),
            _ if name == "sceFontFindOptimumFont" => clears(2, 4),
            _ if [
                "sceKernelExitGame",
                "sceKernelExitGameWithStatus",
                "sceKernelExitThread",
                "sceKernelExitDeleteThread",
            ]
            .contains(&name) =>
            {
                Import::Exit
            }
            ("SysMemUserForUser", 0xFE70_7FDF) => Import::AllocBlock,
            ("SysMemUserForUser", 0xDB83_A952) => Import::BlockAddr,
            ("SysMemUserForUser", 0x50F6_1D8A) => Import::FreeBlock,
            ("Kernel_Library", 0x0929_68F4) => Import::SuspendIntr,
            ("Kernel_Library", 0x5F10_D406) => Import::ResumeIntr,
            _ => Import::Zero,
        }
    }
}

/// What the stateful stubs remember; both sides start from the same state.
#[derive(Clone, PartialEq)]
pub struct Hle {
    /// uid -> (address, size)
    blocks: BTreeMap<u32, (u32, u32)>,
    next_uid: u32,
    entry_sp: u32,
    intr_suspended: bool,
}

const BAD_ARGUMENT: u32 = 0x8002_0190;

impl Hle {
    pub fn new(entry_sp: u32) -> Hle {
        Hle {
            blocks: BTreeMap::new(),
            next_uid: 0x1000,
            entry_sp,
            intr_suspended: false,
        }
    }

    pub fn call(
        &mut self,
        import: &Import,
        r: &mut Regs,
        mem: &mut Mem,
        taint: Option<&mut Taint>,
        stub: u32,
    ) -> Result<(), Box<End>> {
        let args = [r.get(4), r.get(5), r.get(6), r.get(7)];
        let result = match import {
            Import::Zero => 0,
            Import::Exit => return Err(Box::new(End::Exit { stub })),
            Import::AllocBlock => self.alloc(args, mem),
            Import::BlockAddr => {
                if let Some(&(addr, _)) = self.blocks.get(&args[0])
                    && args[1] != 0
                    && mem.store(args[1], addr.to_le_bytes())
                    && let Some(t) = taint
                {
                    t.wrote(args[1], 4);
                }
                0
            }
            &Import::Clears { arg, size } => {
                let at = args[arg as usize];
                if at != 0 && mem.slice(at, size).is_some() {
                    mem.zero(at, size);
                    if let Some(t) = taint {
                        (at..at + size).for_each(|a| t.wrote(a, 1));
                    }
                }
                0
            }
            Import::FreeBlock => {
                if self.blocks.remove(&args[0]).is_some() {
                    0
                } else {
                    0x8002_00CB
                }
            }
            Import::SuspendIntr => !std::mem::replace(&mut self.intr_suspended, true) as u32,
            Import::ResumeIntr => {
                self.intr_suspended = args[0] & 1 == 0;
                0
            }
        };
        r.set(2, result);
        r.set(3, 0);
        r.fpr[0] = 0;
        Ok(())
    }

    /// The recompiled build's argument checks and error codes (runtime/hle/sysmem.cpp).
    fn alloc(&mut self, [name, kind, size, params]: [u32; 4], mem: &mut Mem) -> u32 {
        if name == 0 || size == 0 || kind > 1 {
            return BAD_ARGUMENT;
        }
        if params != 0 && mem.load32(params).is_some_and(|size| size != 4) {
            return 0x8002_00D2;
        }
        let Some(size) = size.checked_next_multiple_of(16) else {
            return BAD_ARGUMENT;
        };
        let Some(addr) = self.find_block(size, mem) else {
            return BAD_ARGUMENT;
        };
        mem.zero(addr, size);
        let uid = self.next_uid;
        self.next_uid += 1;
        self.blocks.insert(uid, (addr, size));
        uid
    }

    /// Highest run of zero pages clear of the running stack and of live blocks.
    // shortcut: contexts do not record the game's free list, so zero pages stand in for free
    // memory; capture the free list if a block lands on live data.
    fn find_block(&self, size: u32, mem: &Mem) -> Option<u32> {
        const STEP: u32 = PAGE as u32;
        const USER: u32 = 0x0880_0000;
        let mut taken = vec![false; ((RAM_BASE + RAM_SIZE - USER) / STEP) as usize];
        let stack = (self.entry_sp.saturating_sub(0x10_0000), 0x11_0000);
        for &(addr, size) in self.blocks.values().chain([&stack]) {
            let first = addr.saturating_sub(USER) / STEP;
            let end = addr
                .saturating_add(size)
                .saturating_sub(USER)
                .div_ceil(STEP)
                .min(taken.len() as u32);
            (first..end).for_each(|p| taken[p as usize] = true);
        }
        let mut run = 0;
        for page in (0..taken.len() as u32).rev() {
            let free = !taken[page as usize]
                && mem
                    .slice(USER + page * STEP, STEP)
                    .is_some_and(|p| p.iter().all(|&b| b == 0));
            run = if free { run + 1 } else { 0 };
            if run == size.div_ceil(STEP) {
                return Some(USER + page * STEP);
            }
        }
        None
    }
}
