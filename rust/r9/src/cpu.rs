//! Allegrex interpreter for one side of a test: the original function or its rewrite, with the
//! original EBOOT code as every callee and deterministic stubs as imports.
use crate::decode::{K, LIKELY, LINK, Op};
use crate::eboot::Eboot;
use crate::hle::Hle;
use crate::mem::{Mem, Page};
use crate::tables::{Call, Pointee, Tables};
use std::collections::BTreeMap;
use std::convert::Infallible;
use std::sync::LazyLock;

/// Stack bytes below the entry `$sp` that belong to the function and its callees.
pub const STACK_WINDOW: u32 = 0x20000;
/// Block entries of the function under test before a run counts as never returning.
const STEP_BUDGET: u32 = 1_000_000;
/// Control transfers (own code and callees) before a run counts as never returning.
pub const TRANSFER_BUDGET: u64 = 100_000_000;
/// Control transfers between two looks for a repeated machine state.
const CHECKPOINT: u64 = 1 << 14;
/// Transfers an import counts for: polling loops repeat within a few calls, and stubs that
/// search memory are slow.
const IMPORT_COST: u64 = 256;
const MEMSET: u32 = crate::eboot::LOAD + 0x0033_2018;

unsafe extern "C" {
    fn r9_fpu_add(a: u32, b: u32, fcr: *mut u32) -> u32;
    fn r9_fpu_sub(a: u32, b: u32, fcr: *mut u32) -> u32;
    fn r9_fpu_mul(a: u32, b: u32, fcr: *mut u32) -> u32;
    fn r9_fpu_div(a: u32, b: u32, fcr: *mut u32) -> u32;
    fn r9_fpu_sqrt(a: u32, fcr: *mut u32) -> u32;
    fn r9_fpu_abs(a: u32, fcr: *mut u32) -> u32;
    fn r9_fpu_neg(a: u32, fcr: *mut u32) -> u32;
    fn r9_fpu_to_word(a: u32, mode: u32, fcr: *mut u32) -> u32;
    fn r9_fpu_from_word(a: u32, fcr: *mut u32) -> u32;
    fn r9_vfpu_exec(reg: *mut u32, ctrl: *mut u32, word: u32) -> bool;
    fn r9_vfpu_quad_lane(field: u32, lane: u32) -> u32;
}

/// Register slots of the four lanes of every quad operand field.
static QUAD_LANES: LazyLock<[[u8; 4]; 64]> = LazyLock::new(|| {
    std::array::from_fn(|field| {
        std::array::from_fn(|lane| unsafe { r9_vfpu_quad_lane(field as u32, lane as u32) as u8 })
    })
});

#[derive(Clone, PartialEq)]
#[repr(C, align(16))]
pub struct Regs {
    /// 0-31 plus the slot that swallows writes to `$zero`.
    gpr: [u32; 64],
    pub fpr: [u32; 32],
    pub vfpu: [u32; 128],
    pub vfpu_ctrl: [u32; 16],
    pub hi: u32,
    pub lo: u32,
    pub fcr31: u32,
    pub pc: u32,
}

impl Regs {
    pub const ZERO: Regs = Regs {
        gpr: [0; 64],
        fpr: [0; 32],
        vfpu: [0; 128],
        vfpu_ctrl: [0; 16],
        hi: 0,
        lo: 0,
        fcr31: 0,
        pc: 0,
    };
    #[inline(always)]
    pub fn get(&self, r: u8) -> u32 {
        self.gpr[(r & 63) as usize]
    }
    #[inline(always)]
    pub fn set(&mut self, r: u8, v: u32) {
        self.gpr[(r & 63) as usize] = v;
    }
    /// Equal but for what `$zero` writes left behind.
    pub fn same_values(&self, other: &Regs) -> bool {
        let mut other = other.clone();
        other.gpr[32..].copy_from_slice(&self.gpr[32..]);
        *self == other
    }
    fn acc(&self) -> u64 {
        (self.hi as u64) << 32 | self.lo as u64
    }
    fn set_acc(&mut self, v: u64) {
        self.hi = (v >> 32) as u32;
        self.lo = v as u32;
    }
}

const K0: u8 = 26;
pub const SP: u8 = 29;
pub const RA: u8 = 31;

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Side {
    Original,
    Rewrite,
}

/// Code whose calls and blocks are observed.
#[derive(Clone)]
pub struct Unit {
    pub side: Option<Side>,
    pub base: u32,
    /// Instructions belonging to the unit; `ops` may hold one more, the last delay slot.
    pub len: usize,
    pub ops: Vec<Op>,
    /// Block entries (own units only), as long as `ops`.
    pub labels: Vec<bool>,
}

impl Unit {
    #[inline(always)]
    fn index(&self, canonical: u32) -> Option<usize> {
        let i = canonical.wrapping_sub(self.base) as usize >> 2;
        (i < self.len).then_some(i)
    }
    pub fn contains(&self, pc: u32) -> bool {
        self.index(pc).is_some()
    }
    pub fn block_count(&self) -> usize {
        self.labels.iter().filter(|&&l| l).count()
    }
}

pub struct Program<'a> {
    pub eboot: &'a Eboot,
    pub tables: &'a Tables,
    pub original: Unit,
    pub rewrite: Unit,
}

#[derive(Clone, Debug)]
pub enum End {
    Returned,
    /// An instruction the engine does not execute, or an arithmetic trap.
    Stopped(String),
    Fault(String),
    NoReturn {
        detail: String,
        proven: bool,
    },
    /// `break`; `own` when it sits in the side's own code.
    Trap {
        pc: u32,
        word: u32,
        own: bool,
    },
    /// Import that never returns on hardware.
    Exit {
        stub: u32,
    },
}

type Step<T = ()> = Result<T, Box<End>>;

/// Which bytes of the stack window a run has written.
#[derive(Clone)]
pub struct Taint {
    pub base: u32,
    pub hi: u32,
    written: Box<[u64]>,
    /// Written, and the frame they were written in still exists. What a returned function leaves
    /// below `$sp` has no defined value: it depends on where each side's frames lie.
    live: Box<[u64]>,
    /// Last plain load that touched a never-written byte.
    pub flagged: Option<(u32, u32)>,
    /// Any read (merging loads, import arguments) of a byte no existing frame wrote.
    pub any: bool,
    /// Invert what returning functions leave behind (the run that shows what follows it).
    pub flip_dead: bool,
}

/// Lowest address of the running thread's stack. The kernel leaves the thread's uid there, and
/// both in the thread's context, where `$k0` points. Below lie other threads' stacks.
fn stack_bottom(regs: &Regs, mem: &Mem) -> Option<u32> {
    let context = regs.get(K0);
    let bottom = mem.load32(context.wrapping_add(0xC8))?;
    let uid = mem.load32(context.wrapping_add(0xC0))?;
    (bottom < regs.get(SP) && uid != 0 && mem.load32(bottom)? == uid).then_some(bottom)
}

impl Taint {
    pub fn new(regs: &Regs, mem: &Mem) -> Option<Taint> {
        use crate::mem::{RAM_BASE, RAM_SIZE};
        let entry_sp = regs.get(SP);
        (entry_sp > RAM_BASE && entry_sp <= RAM_BASE + RAM_SIZE).then(|| Taint {
            base: (entry_sp - STACK_WINDOW)
                .max(RAM_BASE)
                .max(stack_bottom(regs, mem).unwrap_or(0)),
            hi: entry_sp,
            written: vec![0; STACK_WINDOW as usize / 64 + 1].into(),
            live: vec![0; STACK_WINDOW as usize / 64 + 1].into(),
            flagged: None,
            any: false,
            flip_dead: false,
        })
    }
    #[inline(always)]
    fn bits(&self, addr: u32, size: u32) -> Option<(usize, u32, u64)> {
        let off = addr.wrapping_sub(self.base);
        (off < self.hi - self.base).then_some((off as usize >> 6, off & 63, (1u64 << size) - 1))
    }
    #[inline(always)]
    pub fn wrote(&mut self, addr: u32, size: u32) {
        if let Some((w, shift, mask)) = self.bits(addr, size) {
            for bits in [&mut self.written, &mut self.live] {
                bits[w] |= mask << shift;
                if shift + size > 64 {
                    bits[w + 1] |= mask >> (64 - shift);
                }
            }
        }
    }
    #[inline(always)]
    fn misses(&self, set: &[u64], addr: u32, size: u32) -> bool {
        self.bits(addr, size).is_some_and(|(w, shift, mask)| {
            let mut missing = !set[w] & mask << shift;
            if shift + size > 64 {
                missing |= !set[w + 1] & mask >> (64 - shift);
            }
            missing != 0
        })
    }
    #[inline(always)]
    pub fn is_unwritten(&self, addr: u32, size: u32) -> bool {
        self.misses(&self.written, addr, size)
    }
    /// No existing frame wrote all of these bytes.
    #[inline(always)]
    pub fn is_undefined(&self, addr: u32, size: u32) -> bool {
        self.misses(&self.live, addr, size)
    }
    /// `$sp` rose from `from` to `to`: the frames between them are gone.
    fn release(&mut self, from: u32, to: u32, mem: &mut Mem) {
        for a in from.max(self.base)..to.min(self.hi) {
            let off = a - self.base;
            let (w, bit) = (off as usize >> 6, 1 << (off & 63));
            if self.live[w] & bit != 0 {
                self.live[w] &= !bit;
                if self.flip_dead
                    && let Some([v]) = mem.load(a)
                {
                    let stored = mem.store(a, [!v]);
                    debug_assert!(stored);
                }
            }
        }
    }
}

/// How the function's own code reads a global or an object field.
#[derive(Clone, Copy)]
pub struct Read {
    pub size: u32,
    pub float: bool,
}
/// Words beyond these are not looked at.
const MAX_READS: usize = 256;

#[derive(Clone)]
/// Outcome of one side. Memory is the set of pages that differ from the start image.
pub struct Outcome {
    pub end: End,
    pub regs: Regs,
    pub pages: Vec<(u32, Page)>,
    pub calls: Vec<Call>,
    pub hit: Vec<bool>,
    pub path_hash: u64,
    pub taint: Option<Taint>,
    pub transfers: u64,
    /// Globals and object fields the unit itself read (`Stack::Track` runs only), by address.
    pub reads: BTreeMap<u32, Read>,
}

/// What a run does about stack bytes that have no defined value.
#[derive(Clone, Copy, PartialEq, Eq)]
pub enum Stack {
    Ignore,
    /// Record reads of them, and what the function reads elsewhere.
    Track,
    /// Invert the ones returned functions leave behind.
    FlipDead,
}

struct Snapshot {
    regs: Regs,
    hle: Hle,
    pages: Vec<(u32, Page)>,
}

struct Machine<'a> {
    prog: &'a Program<'a>,
    mem: &'a mut Mem,
    r: Regs,
    hle: Hle,
    side: Side,
    expected_ra: u32,
    entry_sp: u32,
    calls: Vec<Call>,
    hit: Vec<bool>,
    path_hash: u64,
    steps: u32,
    taint: Option<Taint>,
    reads: BTreeMap<u32, Read>,
    transfers: u64,
    budget: u64,
    next_checkpoint: u64,
    snapshot: Option<Snapshot>,
    /// Checkpoints left before the next snapshot, and how many the last one waited.
    snapshot_in: u64,
    snapshot_period: u64,
}

fn stop<T>(end: End) -> Step<T> {
    Err(Box::new(end))
}

pub fn run(
    prog: &Program,
    mem: &mut Mem,
    regs: Regs,
    entry: u32,
    side: Side,
    stack: Stack,
    budget: u64,
) -> Outcome {
    let unit = match side {
        Side::Original => &prog.original,
        Side::Rewrite => &prog.rewrite,
    };
    let entry_sp = regs.get(SP);
    let taint = match stack {
        Stack::Ignore => None,
        _ => Taint::new(&regs, mem).map(|t| Taint {
            flip_dead: stack == Stack::FlipDead,
            ..t
        }),
    };
    let mut m = Machine {
        prog,
        expected_ra: regs.get(RA),
        entry_sp,
        r: regs,
        hle: Hle::new(entry_sp),
        side,
        calls: Vec::new(),
        hit: vec![false; unit.labels.len()],
        path_hash: 1469598103934665603,
        steps: 0,
        taint,
        reads: BTreeMap::new(),
        transfers: 0,
        budget,
        next_checkpoint: CHECKPOINT,
        snapshot: None,
        snapshot_in: 1,
        snapshot_period: 1,
        mem,
    };
    let Err(end) = if m.taint.is_some() {
        m.go::<true>(entry)
    } else {
        m.go::<false>(entry)
    };
    Outcome {
        end: *end,
        regs: m.r,
        pages: m.mem.finish_run(),
        calls: m.calls,
        hit: m.hit,
        path_hash: m.path_hash,
        taint: m.taint,
        transfers: m.transfers,
        reads: m.reads,
    }
}

impl<'a> Machine<'a> {
    fn fault<T>(&self, addr: u32, pc: u32) -> Step<T> {
        stop(End::Fault(format!(
            "Guest memory access outside PSP RAM/EDRAM at 0x{addr:08X}, pc 0x{pc:08X}"
        )))
    }

    fn locate(&self, pc: u32) -> Step<(&'a Unit, usize)> {
        let canonical = pc & 0x1FFF_FFFF;
        let prog = self.prog;
        if pc & 3 == 0 {
            for unit in [&prog.original, &prog.rewrite, &prog.eboot.code] {
                if let Some(i) = unit.index(canonical) {
                    return Ok((unit, i));
                }
            }
        }
        stop(End::Fault(format!("jump to non-code address 0x{pc:08X}")))
    }

    fn go<const T: bool>(&mut self, entry: u32) -> Step<Infallible> {
        let (mut unit, mut i) = self.locate(entry)?;
        loop {
            let Some(&op) = unit.ops.get(i) else {
                (unit, i) = self.locate(unit.base + i as u32 * 4)?;
                continue;
            };
            let own = unit.side.is_some();
            if own && unit.labels[i] {
                self.enter_block(unit, i)?;
            }
            if !op.k.is_control() {
                self.exec::<T>(op, unit, i)?;
                i += 1;
                continue;
            }
            let pc = unit.base + i as u32 * 4;
            let slot = || unit.ops.get(i + 1).copied();
            let target = match op.k {
                K::J | K::Jal => {
                    if op.k == K::Jal {
                        self.r.set(RA, pc + 8);
                    }
                    self.exec::<T>(slot().unwrap_or(crate::decode::NOP), unit, i + 1)?;
                    if own && !unit.contains(op.imm) {
                        self.record_call(op.imm);
                    }
                    op.imm
                }
                K::Jr => {
                    let target = self.r.get(op.b);
                    self.exec::<T>(slot().unwrap_or(crate::decode::NOP), unit, i + 1)?;
                    self.check_return(target)?;
                    // A call through a pointer as the last thing: `jr $t9`.
                    if own && op.b != RA && !unit.contains(target) {
                        self.record_call(target);
                    }
                    target
                }
                K::Jalr => {
                    let target = self.r.get(op.b);
                    self.r.set(op.a, pc + 8);
                    self.exec::<T>(slot().unwrap_or(crate::decode::NOP), unit, i + 1)?;
                    if own {
                        self.record_call(target);
                    }
                    target
                }
                K::Import => {
                    let import = &self.prog.eboot.imports[op.imm as usize];
                    self.hle
                        .call(import, &mut self.r, self.mem, self.taint.as_mut(), pc)?;
                    self.transfers += IMPORT_COST;
                    let target = self.r.get(RA);
                    self.check_return(target)?;
                    target
                }
                K::BadSlot => {
                    let detail = format!(
                        "Unsupported Allegrex instruction at 0x{pc:08X}: control flow in delay slot"
                    );
                    return stop(End::Stopped(detail));
                }
                _ => {
                    if op.c & LINK != 0 {
                        self.r.set(RA, pc + 8);
                    }
                    let taken = self.condition(op);
                    if taken || op.c & LIKELY == 0 {
                        self.exec::<T>(slot().unwrap_or(crate::decode::NOP), unit, i + 1)?;
                    }
                    let target = if taken { op.imm } else { pc + 8 };
                    if own && !unit.contains(target) {
                        self.record_call(target);
                    } else if !taken {
                        i += 2;
                        continue;
                    }
                    target
                }
            };
            self.transfers += 1;
            if self.transfers >= self.next_checkpoint {
                self.checkpoint(target)?;
            }
            (unit, i) = self.locate(target)?;
        }
    }

    #[inline(always)]
    fn condition(&self, op: Op) -> bool {
        let r = &self.r;
        match op.k {
            K::Beq => r.get(op.a) == r.get(op.b),
            K::Bne => r.get(op.a) != r.get(op.b),
            K::Blez => r.get(op.a) as i32 <= 0,
            K::Bgtz => r.get(op.a) as i32 > 0,
            K::Bltz => (r.get(op.a) as i32) < 0,
            K::Bgez => r.get(op.a) as i32 >= 0,
            K::Bc1 => r.fcr31 >> 23 & 1 == op.a as u32,
            _ => r.vfpu_ctrl[3] >> op.b & 1 == op.a as u32, // Bv
        }
    }

    /// The function under test has returned once control is back at the caller with its stack.
    #[inline(always)]
    fn check_return(&self, target: u32) -> Step {
        if target == self.expected_ra && self.r.get(SP) == self.entry_sp {
            return stop(End::Returned);
        }
        Ok(())
    }

    fn enter_block(&mut self, unit: &Unit, i: usize) -> Step {
        if unit.side != Some(self.side) {
            return Ok(());
        }
        if self.steps == STEP_BUDGET {
            let pc = unit.base + i as u32 * 4;
            let mut detail = format!(
                "no-return step budget exhausted after {STEP_BUDGET} blocks at pc 0x{pc:08X}"
            );
            let grew = self.entry_sp.saturating_sub(self.r.get(SP));
            if grew > STACK_WINDOW {
                detail += &format!(
                    ", stack grew 0x{grew:08X} bytes below entry sp (unbounded recursion)"
                );
            }
            return stop(End::NoReturn {
                detail,
                proven: false,
            });
        }
        self.steps += 1;
        if !self.hit[i] {
            self.hit[i] = true;
            self.path_hash =
                (self.path_hash ^ (unit.base as u64 + i as u64 * 4)).wrapping_mul(1099511628211);
        }
        Ok(())
    }

    /// Brent cycle detection over the complete guest state. Imports are stubs whose own state is
    /// included, so a repeated state proves the run never returns.
    #[cold]
    fn checkpoint(&mut self, target: u32) -> Step {
        self.next_checkpoint = self.transfers + CHECKPOINT;
        self.r.pc = target;
        if let Some(s) = &self.snapshot
            && s.regs == self.r
            && s.hle == self.hle
            && self.mem.equals(&s.pages)
        {
            let detail = format!("proven infinite loop: guest state repeats at pc 0x{target:08X}");
            return stop(End::NoReturn {
                detail,
                proven: true,
            });
        }
        if self.transfers >= self.budget {
            let detail = format!(
                "transfer budget {} exhausted at pc 0x{target:08X}, no repeating state",
                self.budget
            );
            return stop(End::NoReturn {
                detail,
                proven: false,
            });
        }
        self.snapshot_in -= 1;
        if self.snapshot_in == 0 {
            self.snapshot_in = self.snapshot_period;
            self.snapshot_period *= 2;
            self.snapshot = Some(Snapshot {
                regs: self.r.clone(),
                hle: self.hle.clone(),
                pages: self.mem.dirty_pages(),
            });
        }
        Ok(())
    }

    fn record_call(&mut self, target: u32) {
        let tables = self.prog.tables;
        let target = self.prog.eboot.follow_jump_thunks(target);
        // Calling an empty function does nothing, and a tail jump into one is a return. An import stub looks the same.
        if tables.tail_stubs.contains(&target) && tables.import_args(target).is_none() {
            return;
        }
        // The compiler's way to clear a local; what matters of it shows in what the function does
        // with that local.
        if target == MEMSET && crate::tables::in_frame(self.r.get(4), self.entry_sp) {
            return;
        }
        let mut args = [0; 16];
        for i in 0..4 {
            args[i] = self.r.get(4 + i as u8);
            args[4 + i] = self.r.get(8 + i as u8);
        }
        args[8..].copy_from_slice(&self.r.fpr[12..20]);
        let mut pointees = None;
        for (i, kind) in tables.import_args(target).into_iter().flatten().enumerate() {
            if crate::tables::in_frame(args[i], self.entry_sp)
                && let Some(p) = Pointee::capture(*kind, args[i], self.mem)
            {
                if let (Pointee::Bytes(b), Some(t)) = (&p, &mut self.taint) {
                    t.any |= (args[i]..args[i] + b.len() as u32).any(|a| t.is_undefined(a, 1));
                }
                pointees.get_or_insert_with(Box::<[Option<Pointee>; 4]>::default)[i] = Some(p);
            }
        }
        self.calls.push(Call {
            target,
            args,
            pointees,
        });
    }

    #[inline(always)]
    fn load<const N: usize, const T: bool>(
        &mut self,
        addr: u32,
        pc: impl Fn() -> u32,
    ) -> Step<[u8; N]> {
        if T && let Some(t) = &mut self.taint
            && t.is_undefined(addr, N as u32)
        {
            t.any = true;
            if t.is_unwritten(addr, N as u32) {
                t.flagged = Some((addr, N as u32));
            }
        }
        match self.mem.load(addr) {
            Some(v) => Ok(v),
            None => self.fault(addr, pc()),
        }
    }

    #[inline(always)]
    fn store<const N: usize, const T: bool>(
        &mut self,
        addr: u32,
        v: [u8; N],
        pc: impl Fn() -> u32,
    ) -> Step {
        if T && let Some(t) = &mut self.taint {
            t.wrote(addr, N as u32);
        }
        if let Some(w) = watch() && addr <= *w && *w < addr + N as u32 {
            eprintln!("store {addr:08x} {v:02x?} pc {:06x} ra {:06x} sp {:08x} v0 {:08x} a {:08x?} s {:08x?}", pc().wrapping_sub(0x0880_4000), self.r.get(31).wrapping_sub(0x0880_4000), self.r.get(29), self.r.get(2), [4, 5, 6, 7].map(|r| self.r.get(r)), [16, 17, 18, 19].map(|r| self.r.get(r)));
        }
        if self.mem.store(addr, v) {
            Ok(())
        } else {
            self.fault(addr, pc())
        }
    }

    #[cold]
    fn note_read(&mut self, address: u32, size: u32, float: bool) {
        let own_frame = self
            .taint
            .as_ref()
            .is_some_and(|t| (t.base..t.hi).contains(&address));
        // The rewrite's own code sits in what would be free memory.
        let varies = !own_frame
            && !self.prog.rewrite.contains(address)
            && !self.prog.eboot.is_constant(address);
        if varies && self.reads.len() < MAX_READS {
            for a in (address..address + size).step_by(4) {
                let read = self.reads.entry(a).or_insert(Read {
                    size: size.min(4),
                    float,
                });
                read.float |= float;
                read.size = read.size.max(size.min(4));
            }
        }
    }

    /// One non-control instruction; `unit`/`i` only locate it for fault messages.
    #[inline(always)]
    fn exec<const T: bool>(&mut self, op: Op, unit: &Unit, i: usize) -> Step {
        if T && unit.side.is_some()
            && let Some((size, float)) = op.k.loads()
        {
            self.note_read(self.r.get(op.b).wrapping_add(op.imm), size, float);
        }
        let pc = || unit.base + i as u32 * 4;
        let Op { a, b, c, imm, .. } = op;
        let sp = self.r.get(SP);
        let r = &mut self.r;
        let (s, t) = (r.get(b), r.get(c));
        let addr = s.wrapping_add(imm);
        match op.k {
            K::Nop => {}
            K::Addiu => r.set(a, addr),
            K::Slti => r.set(a, ((s as i32) < imm as i32) as u32),
            K::Sltiu => r.set(a, (s < imm) as u32),
            K::Andi => r.set(a, s & imm),
            K::Ori => r.set(a, s | imm),
            K::Xori => r.set(a, s ^ imm),
            K::Lui => r.set(a, imm),
            K::Addu => r.set(a, s.wrapping_add(t)),
            K::Subu => r.set(a, s.wrapping_sub(t)),
            K::Addi | K::Add | K::Sub => {
                let v = match op.k {
                    K::Addi => (s as i32).checked_add(imm as i32),
                    K::Add => (s as i32).checked_add(t as i32),
                    _ => (s as i32).checked_sub(t as i32),
                };
                match v {
                    Some(v) => r.set(a, v as u32),
                    None => {
                        return stop(End::Stopped(format!(
                            "Allegrex arithmetic overflow at 0x{:08X}",
                            pc()
                        )));
                    }
                }
            }
            K::And => r.set(a, s & t),
            K::Or => r.set(a, s | t),
            K::Xor => r.set(a, s ^ t),
            K::Nor => r.set(a, !(s | t)),
            K::Slt => r.set(a, ((s as i32) < t as i32) as u32),
            K::Sltu => r.set(a, (s < t) as u32),
            K::Max => r.set(a, (s as i32).max(t as i32) as u32),
            K::Min => r.set(a, (s as i32).min(t as i32) as u32),
            K::Movz => {
                if t == 0 {
                    r.set(a, s)
                }
            }
            K::Movn => {
                if t != 0 {
                    r.set(a, s)
                }
            }
            K::Sll => r.set(a, t << imm),
            K::Srl => r.set(a, t >> imm),
            K::Sra => r.set(a, (t as i32 >> imm) as u32),
            K::Rotr => r.set(a, t.rotate_right(imm)),
            K::Sllv => r.set(a, t << (s & 31)),
            K::Srlv => r.set(a, t >> (s & 31)),
            K::Srav => r.set(a, (t as i32 >> (s & 31)) as u32),
            K::Rotrv => r.set(a, t.rotate_right(s & 31)),
            K::Clz => r.set(a, s.leading_zeros()),
            K::Clo => r.set(a, s.leading_ones()),
            K::Ext => r.set(a, s >> c & imm),
            K::Ins => {
                // `$zero` as destination is the trash slot, never read back.
                let old = r.get(a);
                r.set(a, old & !(imm << c) | (s & imm) << c)
            }
            K::Seb => r.set(a, t as i8 as u32),
            K::Seh => r.set(a, t as i16 as u32),
            K::Bitrev => r.set(a, t.reverse_bits()),
            K::Wsbh => r.set(a, (t & 0x00FF_00FF) << 8 | (t & 0xFF00_FF00) >> 8),
            K::Wsbw => r.set(a, t.swap_bytes()),
            K::Mfhi => r.set(a, r.hi),
            K::Mflo => r.set(a, r.lo),
            K::Mthi => r.hi = s,
            K::Mtlo => r.lo = s,
            K::Mult => r.set_acc((s as i32 as i64 * t as i32 as i64) as u64),
            K::Multu => r.set_acc(s as u64 * t as u64),
            K::Madd => r.set_acc(
                r.acc()
                    .wrapping_add((s as i32 as i64 * t as i32 as i64) as u64),
            ),
            K::Maddu => r.set_acc(r.acc().wrapping_add(s as u64 * t as u64)),
            K::Msub => r.set_acc(
                r.acc()
                    .wrapping_sub((s as i32 as i64 * t as i32 as i64) as u64),
            ),
            K::Msubu => r.set_acc(r.acc().wrapping_sub(s as u64 * t as u64)),
            K::Div => {
                let (n, d) = (s as i32, t as i32);
                (r.lo, r.hi) = if d == 0 {
                    (if n >= 0 { u32::MAX } else { 1 }, s)
                } else {
                    (n.wrapping_div(d) as u32, n.wrapping_rem(d) as u32)
                };
            }
            K::Divu => {
                (r.lo, r.hi) = match s.checked_div(t) {
                    Some(q) => (q, s % t),
                    None => (u32::MAX, s),
                }
            }
            K::Lw => {
                let v = u32::from_le_bytes(self.load::<4, T>(addr, pc)?);
                self.r.set(a, v)
            }
            K::Lh => {
                let v = i16::from_le_bytes(self.load::<2, T>(addr, pc)?);
                self.r.set(a, v as u32)
            }
            K::Lhu => {
                let v = u16::from_le_bytes(self.load::<2, T>(addr, pc)?);
                self.r.set(a, v as u32)
            }
            K::Lb => {
                let v = self.load::<1, T>(addr, pc)?[0] as i8;
                self.r.set(a, v as u32)
            }
            K::Lbu => {
                let v = self.load::<1, T>(addr, pc)?[0];
                self.r.set(a, v as u32)
            }
            K::Sw => self.store::<4, T>(addr, t.to_le_bytes(), pc)?,
            K::Sh => self.store::<2, T>(addr, (t as u16).to_le_bytes(), pc)?,
            K::Sb => self.store::<1, T>(addr, [t as u8], pc)?,
            K::Sc => {
                self.store::<4, T>(addr, t.to_le_bytes(), pc)?;
                self.r.set(a, 1)
            }
            K::Lwl | K::Lwr | K::Swl | K::Swr => self.merge::<T>(op.k, a, addr, t, pc)?,
            K::Lwc1 => {
                let v = self.load::<4, T>(addr, pc)?;
                self.r.fpr[a as usize & 31] = u32::from_le_bytes(v)
            }
            K::Swc1 => {
                let v = r.fpr[c as usize & 31];
                self.store::<4, T>(addr, v.to_le_bytes(), pc)?
            }
            K::Mfc1 => r.set(a, r.fpr[b as usize & 31]),
            K::Mtc1 => r.fpr[a as usize & 31] = s,
            K::Cfc1 => r.set(a, r.fcr31),
            K::Ctc1 => r.fcr31 = s & 0x0181_FFFF,
            K::AddS
            | K::SubS
            | K::MulS
            | K::DivS
            | K::SqrtS
            | K::AbsS
            | K::MovS
            | K::NegS
            | K::ToWord
            | K::CvtSW => {
                let (fs, ft) = (r.fpr[b as usize & 31], r.fpr[c as usize & 31]);
                let fcr = &raw mut r.fcr31;
                // SAFETY: pure functions over their arguments and the FCR31 they are given.
                r.fpr[a as usize & 31] = unsafe {
                    match op.k {
                        K::AddS => r9_fpu_add(fs, ft, fcr),
                        K::SubS => r9_fpu_sub(fs, ft, fcr),
                        K::MulS => r9_fpu_mul(fs, ft, fcr),
                        K::DivS => r9_fpu_div(fs, ft, fcr),
                        K::SqrtS => r9_fpu_sqrt(fs, fcr),
                        K::AbsS => r9_fpu_abs(fs, fcr),
                        K::MovS => fs,
                        K::NegS => r9_fpu_neg(fs, fcr),
                        K::ToWord => r9_fpu_to_word(fs, c as u32, fcr),
                        _ => r9_fpu_from_word(fs, fcr),
                    }
                };
            }
            K::CmpS => {
                let (fs, ft) = (
                    f32::from_bits(r.fpr[b as usize & 31]),
                    f32::from_bits(r.fpr[c as usize & 31]),
                );
                let unordered = fs.is_nan() || ft.is_nan();
                let set = imm & 1 != 0 && unordered
                    || imm & 2 != 0 && fs == ft
                    || imm & 4 != 0 && fs < ft;
                r.fcr31 = r.fcr31 & !(1 << 23) | (set as u32) << 23;
            }
            K::Vfpu => {
                // SAFETY: the arrays have the 128 and 16 entries the function expects.
                if !unsafe { r9_vfpu_exec(r.vfpu.as_mut_ptr(), r.vfpu_ctrl.as_mut_ptr(), imm) } {
                    let detail = format!(
                        "Unsupported Allegrex instruction 0x{imm:08X} at 0x{:08X}: vfpu unhandled",
                        pc()
                    );
                    return stop(End::Stopped(detail));
                }
            }
            K::Mfv => r.set(a, r.vfpu[b as usize & 127]),
            K::Mfvc => r.set(a, r.vfpu_ctrl[b as usize & 15]),
            K::Mtv => r.vfpu[a as usize & 127] = s,
            K::Mtvc => match a {
                0..=2 => r.vfpu_ctrl[a as usize] = s & 0x000F_FFFF,
                3 => r.vfpu_ctrl[3] = s & 0x3F,
                4 => r.vfpu_ctrl[4] = s,
                8..=15 => r.vfpu_ctrl[a as usize] = s & 0x000F_FFFF | 0x3F80_0000,
                _ => {}
            },
            K::LvS => {
                let v = self.load::<4, T>(addr, pc)?;
                self.r.vfpu[a as usize & 127] = u32::from_le_bytes(v)
            }
            K::SvS => {
                let v = r.vfpu[a as usize & 127];
                self.store::<4, T>(addr, v.to_le_bytes(), pc)?
            }
            K::LvQ | K::SvQ | K::LvL | K::LvR | K::SvL | K::SvR => {
                self.quad::<T>(op.k, a, addr, pc)?
            }
            K::Break => {
                let own = unit.side == Some(self.side);
                return stop(End::Trap {
                    pc: pc(),
                    word: imm,
                    own,
                });
            }
            _ => {
                return stop(End::Stopped(format!(
                    "Unsupported Allegrex instruction 0x{imm:08X} at 0x{:08X}",
                    pc()
                )));
            }
        }
        if T && self.r.get(SP) > sp
            && let Some(t) = &mut self.taint
        {
            t.release(sp, self.r.get(SP), self.mem);
        }
        Ok(())
    }

    /// lwl/lwr/swl/swr: only the bytes on one side of `addr` in its word take part.
    fn merge<const T: bool>(
        &mut self,
        k: K,
        a: u8,
        addr: u32,
        reg: u32,
        pc: impl Fn() -> u32,
    ) -> Step {
        let word_addr = addr & !3;
        let n = addr & 3;
        let shift = n * 8;
        let Some(word) = self.mem.load32(word_addr) else {
            return self.fault(word_addr, pc());
        };
        let (first, size) = if matches!(k, K::Lwl | K::Swl) {
            (word_addr, n + 1)
        } else {
            (addr, 4 - n)
        };
        if T && let Some(t) = &mut self.taint {
            if matches!(k, K::Lwl | K::Lwr) {
                t.any |= t.is_undefined(first, size);
            } else {
                t.wrote(first, size);
            }
        }
        match k {
            K::Lwl => self
                .r
                .set(a, reg & 0x00FF_FFFF >> shift | word << (24 - shift)),
            K::Lwr => self
                .r
                .set(a, reg & 0xFFFF_FF00 << (24 - shift) | word >> shift),
            _ => {
                let v = if k == K::Swl {
                    reg >> (24 - shift) | word & 0xFFFF_FF00 << shift
                } else {
                    reg << shift | word & 0x00FF_FFFF >> (24 - shift)
                };
                let stored = self.mem.store(word_addr, v.to_le_bytes());
                debug_assert!(stored);
            }
        }
        Ok(())
    }

    fn quad<const T: bool>(
        &mut self,
        k: K,
        field: u8,
        addr: u32,
        pc: impl Fn() -> u32 + Copy,
    ) -> Step {
        if matches!(k, K::LvQ | K::SvQ) && addr & 15 != 0 {
            let name = if k == K::LvQ { "lv.q" } else { "sv.q" };
            let detail = format!(
                "Guest address error: misaligned {name} address 0x{addr:08X} at 0x{:08X}",
                pc()
            );
            return stop(End::Fault(detail));
        }
        let word = addr & !3;
        let w = addr >> 2 & 3;
        // First lane, lane count and address of the first lane.
        let (lane, count, start) = match k {
            K::LvQ | K::SvQ => (0, 4, word),
            K::LvL | K::SvL => (3 - w, w + 1, word - 4 * w),
            _ => (0, 4 - w, word),
        };
        for n in 0..count {
            let slot = QUAD_LANES[field as usize & 63][(lane + n) as usize & 3] as usize;
            let at = start + 4 * n;
            if matches!(k, K::LvQ | K::LvL | K::LvR) {
                self.r.vfpu[slot & 127] = u32::from_le_bytes(self.load::<4, T>(at, pc)?);
            } else {
                self.store::<4, T>(at, self.r.vfpu[slot & 127].to_le_bytes(), pc)?;
            }
        }
        Ok(())
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::analysis::block_labels;
    use crate::decode::decode_all;
    use crate::eboot::LOAD;
    use crate::hle::Import;
    use crate::mem::{IMAGE_SIZE, VRAM_SIZE};

    const STACK: u32 = 0x09F0_0000;
    const DATA: u32 = 0x0900_0000;
    const CALLER: u32 = 0x08F0_0000;
    const JR_RA: u32 = 0x03E0_0008;
    const NOP: u32 = 0;
    const V0: u32 = 2;
    const A0: u32 = 4;
    const T0: u32 = 8;

    fn i(op: u32, rs: u32, rt: u32, imm: i32) -> u32 {
        op << 26 | rs << 21 | rt << 16 | imm as u32 & 0xFFFF
    }
    fn r(funct: u32, rs: u32, rt: u32, rd: u32, sa: u32) -> u32 {
        rs << 21 | rt << 16 | rd << 11 | sa << 6 | funct
    }
    fn jump(op: u32, word: u32) -> u32 {
        op << 26 | (LOAD + word * 4) >> 2 & 0x03FF_FFFF
    }
    const ADDIU: u32 = 9;
    const J: u32 = 2;
    const JAL: u32 = 3;

    struct Test {
        words: Vec<u32>,
        /// Leading words that are the function; the rest is other EBOOT code.
        own: usize,
        imports: Vec<(usize, Import)>,
        regs: Regs,
        data: Vec<u8>,
        stack: Stack,
    }

    fn test(words: &[u32]) -> Test {
        let mut regs = Regs::ZERO;
        regs.set(SP, STACK);
        regs.set(RA, CALLER);
        regs.set(A0 as u8, DATA);
        Test {
            words: words.to_vec(),
            own: words.len(),
            imports: Vec::new(),
            regs,
            data: Vec::new(),
            stack: Stack::Track,
        }
    }

    impl Test {
        fn run(self) -> Outcome {
            let eboot = Eboot::for_test(&self.words, &self.imports);
            let unit = |side| {
                let ops = decode_all(self.words[..self.own].iter().copied(), LOAD);
                let labels = block_labels(&ops, LOAD, LOAD, &[]);
                Unit {
                    side: Some(side),
                    base: LOAD,
                    len: self.own,
                    ops,
                    labels,
                }
            };
            let empty = Unit {
                side: None,
                base: 0,
                len: 0,
                ops: Vec::new(),
                labels: Vec::new(),
            };
            let tables = Tables::default();
            let prog = Program {
                eboot: &eboot,
                tables: &tables,
                original: unit(Side::Original),
                rewrite: empty,
            };
            let mut mem = Mem::default();
            mem.set_base(
                (DATA - crate::mem::RAM_BASE + VRAM_SIZE) as usize,
                &self.data,
            );
            assert!(mem.base.len() == IMAGE_SIZE);
            run(
                &prog,
                &mut mem,
                self.regs,
                LOAD,
                Side::Original,
                self.stack,
                TRANSFER_BUDGET,
            )
        }
        fn v0(self) -> u32 {
            let o = self.run();
            assert!(matches!(o.end, End::Returned), "{:?}", o.end);
            o.regs.get(V0 as u8)
        }
    }

    #[test]
    fn delay_slots_run_after_the_condition_and_target_are_read() {
        // bne a0,zero,+2 with a slot that clears a0; taken.
        let code = [
            i(5, A0, 0, 2),
            i(ADDIU, 0, A0, 0),
            i(ADDIU, 0, V0, 1),
            JR_RA,
            i(ADDIU, V0, V0, 5),
        ];
        assert_eq!(test(&code).v0(), 5);
        // bnel not taken: the slot is skipped.
        let code = [
            i(0x15, 0, 0, 2),
            i(ADDIU, 0, V0, 7),
            i(ADDIU, V0, V0, 1),
            JR_RA,
            NOP,
        ];
        assert_eq!(test(&code).v0(), 1);
    }

    #[test]
    fn unaligned_word_access_merges_bytes() {
        // swl/swr of a word at DATA+1, lwl/lwr back.
        let code = [
            i(0x0F, 0, T0, 0x1122),
            i(0x0D, T0, T0, 0x3344),
            i(0x2A, A0, T0, 4),
            i(0x2E, A0, T0, 1),
            i(0x22, A0, V0, 4),
            i(0x26, A0, V0, 1),
            JR_RA,
            NOP,
        ];
        let mut t = test(&code);
        t.data = vec![0xAA; 8];
        let o = t.run();
        assert_eq!(o.regs.get(2), 0x1122_3344);
        let page = &o.pages[0].1;
        assert_eq!(page[..8], [0xAA, 0x44, 0x33, 0x22, 0x11, 0xAA, 0xAA, 0xAA]);
    }

    #[test]
    fn division_by_zero_and_msub_follow_the_recompiler() {
        let div = |funct, rs: i32| {
            let code = [
                i(ADDIU, 0, T0, rs),
                r(funct, T0, 0, 0, 0),
                r(0x12, 0, 0, V0, 0),
                JR_RA,
                NOP,
            ];
            test(&code).v0()
        };
        assert_eq!(
            (div(0x1A, 5), div(0x1A, -5), div(0x1B, 5)),
            (u32::MAX, 1, u32::MAX)
        );
        // HI:LO = 0 - 3 * 4; the recompiler has no msub.
        let code = [
            i(ADDIU, 0, T0, 3),
            i(ADDIU, 0, 9, 4),
            r(0x2E, T0, 9, 0, 0),
            r(0x12, 0, 0, V0, 0),
            JR_RA,
            NOP,
        ];
        assert_eq!(test(&code).v0(), -12i32 as u32);
    }

    #[test]
    fn stops_name_what_ended_the_run() {
        let end = |code: &[u32]| test(code).run().end;
        assert!(matches!(
            end(&[0x0007_000D, JR_RA, NOP]),
            End::Trap {
                pc: LOAD,
                own: true,
                ..
            }
        ));
        assert!(matches!(
            end(&[i(0x23, 0, V0, 0), JR_RA, NOP]),
            End::Fault(_)
        ));
        assert!(
            matches!(end(&[r(8, 0, 0, 0, 0), NOP]), End::Fault(_)),
            "jump to null"
        );
        assert!(
            matches!(end(&[i(0x36, A0, 0, 4), JR_RA, NOP]), End::Fault(_)),
            "misaligned lv.q"
        );
        assert!(
            matches!(end(&[JR_RA, JR_RA]), End::Stopped(_)),
            "jump in a delay slot"
        );
    }

    #[test]
    fn a_tail_called_callee_returning_to_the_caller_ends_the_run() {
        // The caller follows the function in the same code: a return must not run into it.
        let mut t = test(&[
            jump(J, 4),
            NOP,
            i(ADDIU, 0, V0, 9),
            NOP,
            JR_RA,
            i(ADDIU, 0, V0, 1),
        ]);
        t.own = 2;
        t.regs.set(RA, LOAD + 8);
        let o = t.run();
        assert!(matches!(o.end, End::Returned));
        assert_eq!(
            (o.regs.get(2), o.calls.len(), o.calls[0].target),
            (1, 1, LOAD + 16)
        );
    }

    #[test]
    fn a_nested_return_to_the_same_address_is_not_the_end() {
        // f calls g with ra = the caller's return address and a deeper stack.
        let mut t = test(&[
            i(ADDIU, 29, 29, -16),
            r(0x21, 31, 0, T0, 0),
            jump(JAL, 8),
            NOP,
            i(ADDIU, 29, 29, 16),
            r(8, T0, 0, 0, 0),
            i(ADDIU, V0, V0, 1),
            NOP,
            JR_RA,
            i(ADDIU, 0, V0, 4),
        ]);
        t.own = 8;
        assert_eq!(t.v0(), 5);
    }

    #[test]
    fn a_tail_call_through_a_pointer_is_a_call() {
        let mut t = test(&[r(8, T0, 0, 0, 0), NOP, JR_RA, NOP, i(ADDIU, 0, V0, 7)]);
        t.own = 2;
        t.regs.set(T0 as u8, LOAD + 16);
        t.words.extend([JR_RA, NOP]);
        let o = t.run();
        assert!(matches!(o.end, End::Returned));
        assert_eq!(
            o.calls.iter().map(|c| c.target).collect::<Vec<_>>(),
            [LOAD + 16]
        );
    }

    #[test]
    fn calls_look_through_jump_thunks_only() {
        let call = |slot| {
            let mut t = test(&[jump(J, 2), NOP, jump(J, 4), slot, JR_RA, NOP]);
            t.own = 2;
            t.run().calls[0].target
        };
        assert_eq!(call(NOP), LOAD + 16);
        assert_eq!(
            call(i(ADDIU, A0, A0, 4)),
            LOAD + 8,
            "a thunk that changes arguments is a function"
        );
    }

    #[test]
    fn endless_runs_are_proven_or_cut() {
        // j self: the state repeats.
        let end = test(&[jump(J, 0), NOP]).run().end;
        assert!(matches!(end, End::NoReturn { proven: true, .. }), "{end:?}");
        // Counting in memory never repeats; the block budget ends it.
        let end = test(&[
            i(0x23, A0, T0, 0),
            i(ADDIU, T0, T0, 1),
            jump(J, 0),
            i(0x2B, A0, T0, 0),
        ])
        .run()
        .end;
        assert!(
            matches!(end, End::NoReturn { proven: false, .. }),
            "{end:?}"
        );
    }

    #[test]
    fn never_written_stack_reads_are_noticed() {
        let run = |code: &[u32]| {
            let t = test(code).run().taint.unwrap();
            (t.flagged, t.any)
        };
        let load = i(0x23, 29, V0, -8);
        assert_eq!(run(&[load, JR_RA, NOP]), (Some((STACK - 8, 4)), true));
        assert_eq!(run(&[i(0x2B, 29, 0, -8), load, JR_RA, NOP]), (None, false));
        // Three of the four bytes written.
        assert_eq!(
            run(&[i(0x29, 29, 0, -8), i(0x28, 29, 0, -6), load, JR_RA, NOP]),
            (Some((STACK - 8, 4)), true)
        );
        // lwl of the lowest byte alone; a merging load is noted but not flagged.
        assert_eq!(
            run(&[i(0x28, 29, 0, -8), i(0x22, 29, V0, -8), JR_RA, NOP]),
            (None, false)
        );
        assert_eq!(
            run(&[i(0x28, 29, 0, -8), i(0x22, 29, V0, -7), JR_RA, NOP]),
            (None, true)
        );
    }

    #[test]
    fn what_a_returned_function_leaves_in_its_frame_is_undefined() {
        let run = |stack, callee_reads: bool| {
            let mut t = test(&[
                r(0x21, 31, 0, T0, 0), // move t0, ra
                jump(JAL, 6),
                NOP,
                if callee_reads {
                    NOP
                } else {
                    i(0x23, 29, V0, -8)
                },
                r(8, T0, 0, 0, 0),
                NOP,
                i(ADDIU, 29, 29, -16),
                i(0x2B, 29, A0, 8),
                if callee_reads {
                    i(0x23, 29, V0, 8)
                } else {
                    NOP
                },
                JR_RA,
                i(ADDIU, 29, 29, 16),
            ]);
            t.own = 6;
            t.stack = stack;
            let o = t.run();
            assert!(matches!(o.end, End::Returned));
            let taint = o.taint.unwrap();
            assert_eq!(taint.flagged, None, "the byte was written once");
            (o.regs.get(V0 as u8), taint.any)
        };
        assert_eq!(run(Stack::Track, false), (DATA, true));
        assert_eq!(run(Stack::FlipDead, false).0, !DATA);
        // While the frame exists its contents are defined.
        assert_eq!(run(Stack::Track, true), (DATA, false));
        assert_eq!(run(Stack::FlipDead, true).0, DATA);
    }

    #[test]
    fn stateful_imports_remember_their_calls() {
        // suspend(); suspend() -> 1 then 0
        let code = [
            r(0x21, 31, 0, T0, 0),
            jump(JAL, 10),
            NOP,
            r(0x21, V0, 0, 16, 0),
            jump(JAL, 10),
            NOP,
            r(0, 0, 16, 16, 4),
            r(0x25, 16, V0, V0, 0),
            r(8, T0, 0, 0, 0),
            NOP,
            JR_RA,
            NOP,
        ];
        let mut t = test(&code);
        t.own = 10;
        t.imports = vec![(10, Import::SuspendIntr)];
        assert_eq!(t.v0(), 0x10);
        let mut t = test(&[jump(J, 2), NOP, JR_RA, NOP]);
        t.own = 2;
        t.imports = vec![(2, Import::Exit)];
        assert!(matches!(t.run().end, End::Exit { stub } if stub == LOAD + 8));
    }
}

/// Debug: `R9_WATCH=hex` prints every store to that address.
fn watch() -> &'static Option<u32> {
    static W: std::sync::OnceLock<Option<u32>> = std::sync::OnceLock::new();
    W.get_or_init(|| std::env::var("R9_WATCH").ok().and_then(|v| u32::from_str_radix(&v, 16).ok()))
}
