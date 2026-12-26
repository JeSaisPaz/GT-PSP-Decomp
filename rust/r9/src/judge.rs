//! The equivalence relation: which differences between two runs count.
use crate::cpu::{End, Outcome, Regs, SP, STACK_WINDOW};
use crate::mem::{PAGE, RAM_BASE, RAM_SIZE, VRAM_SIZE, address, for_each_diff};
use crate::tables::{ArgKind, Call, Pointee, Tables, in_frame};
use std::collections::BTreeSet;
use std::fmt::Write;

const SAVED: [(u8, &str); 12] = [
    (16, "s0"),
    (17, "s1"),
    (18, "s2"),
    (19, "s3"),
    (20, "s4"),
    (21, "s5"),
    (22, "s6"),
    (23, "s7"),
    (28, "gp"),
    (29, "sp"),
    (30, "fp"),
    (31, "ra"),
];

/// Outputs of the original that follow undefined stack bytes (left by earlier calls), so have no
/// defined value.
#[derive(Default)]
pub struct Undefined {
    returns: [u32; 3],
    /// Image offsets.
    memory: BTreeSet<usize>,
    calls: Vec<CallMask>,
}

#[derive(Default, Clone)]
struct CallMask {
    args: u32,
    bytes: [Vec<usize>; 4],
}

impl CallMask {
    fn any(&self) -> bool {
        self.args != 0 || self.bytes.iter().any(|b| !b.is_empty())
    }
}

impl Undefined {
    pub fn byte_count(&self) -> usize {
        self.memory.len()
            + self
                .returns
                .iter()
                .map(|m| m.count_ones() as usize / 8)
                .sum::<usize>()
    }
    pub fn call_count(&self) -> usize {
        self.calls.iter().filter(|m| m.any()).count()
    }
}

fn returns(r: &Regs) -> [u32; 3] {
    [r.get(2), r.get(3), r.fpr[0]]
}

/// `break` keeps its code in bits 16..25 (GNU as) or 6..15 (the EBOOT's toolchain).
fn trap_code(word: u32) -> u32 {
    match word >> 16 & 0x3FF {
        0 => word >> 6 & 0x3FF,
        code => code,
    }
}

fn same_end(a: &End, b: &End) -> bool {
    match (a, b) {
        (End::Returned, End::Returned) => true,
        (
            &End::Trap { pc, word, own },
            &End::Trap {
                pc: pc2,
                word: word2,
                own: own2,
            },
        ) => trap_code(word) == trap_code(word2) && own == own2 && (own || pc == pc2),
        (End::Exit { stub }, End::Exit { stub: other }) => stub == other,
        _ => false,
    }
}

pub fn describe(end: &End) -> String {
    match end {
        End::Returned => "status=0".into(),
        End::Stopped(d) => format!("status=1 detail={d}"),
        End::Fault(d) => format!("status=2 detail={d}"),
        End::NoReturn { detail, .. } => format!("status=3 detail={detail}"),
        End::Trap { pc, word, own } => {
            let place = if *own { "own" } else { "shared EBOOT" };
            format!(
                "status=4 detail=trap: break code {} at 0x{pc:08X} ({place} code)",
                trap_code(*word)
            )
        }
        End::Exit { stub } => {
            format!("status=5 detail=exit: never-returning import at 0x{stub:08X}")
        }
    }
}

/// Bytes that differ outside the function's own frame, as (image offset, a, b).
fn memory_diff(base: &[u8], a: &Outcome, b: &Outcome, sp: u32, mut f: impl FnMut(usize, u8, u8)) {
    let ram = |addr: u32| (addr - RAM_BASE + VRAM_SIZE) as usize;
    let stack = if (RAM_BASE..=RAM_BASE + RAM_SIZE).contains(&sp) {
        ram((sp - STACK_WINDOW).max(RAM_BASE))..ram(sp)
    } else {
        0..0
    };
    for_each_diff(base, &a.pages, &b.pages, |at, pa, pb| {
        if stack.contains(&at) {
            return;
        }
        // Pointers into the frame can escape (an intrusive list node left in .bss): both sides
        // storing one in the same word is the same value, wherever each frame put the object.
        let word = (at % PAGE) & !3;
        let value = |p: &[u8; PAGE]| u32::from_le_bytes(p[word..word + 4].try_into().unwrap());
        if at >= VRAM_SIZE as usize
            && !stack.is_empty()
            && in_frame(value(pa), sp)
            && in_frame(value(pb), sp)
        {
            return;
        }
        f(at, pa[at % PAGE], pb[at % PAGE]);
    });
}

/// Compares the original with a second run whose undefined stack bytes were flipped. What
/// changed is undefined; `Err` when the change reaches control flow or a callee-saved register.
pub fn undefined_outputs(
    base: &[u8],
    a: &Outcome,
    b: &Outcome,
    sp: u32,
    tables: &Tables,
) -> Result<Undefined, String> {
    if !same_end(&a.end, &b.end) {
        return Err(format!("end state: {}", describe(&b.end)));
    }
    if a.calls.len() != b.calls.len() {
        return Err("call count".into());
    }
    let mut u = Undefined::default();
    for (i, (x, y)) in a.calls.iter().zip(&b.calls).enumerate() {
        if tables.canonical(x.target) != tables.canonical(y.target) {
            return Err(format!("call {i} target"));
        }
        u.calls.push(match compare_call(tables, x, y, sp) {
            CallMatch::Different => call_mask(x, y, sp),
            _ => CallMask::default(),
        });
    }
    let returned = matches!(a.end, End::Returned);
    if returned && let Some((r, _)) = SAVED.iter().find(|(r, _)| a.regs.get(*r) != b.regs.get(*r)) {
        return Err(format!("callee-saved gpr{r}"));
    }
    memory_diff(base, a, b, sp, |at, _, _| {
        u.memory.insert(at);
    });
    if returned {
        let (x, y) = (returns(&a.regs), returns(&b.regs));
        u.returns = std::array::from_fn(|i| {
            let changed = (x[i] ^ y[i])
                .to_le_bytes()
                .map(|b| if b == 0 { 0 } else { 0xFF });
            u32::from_le_bytes(changed)
        });
    }
    Ok(u)
}

fn call_mask(a: &Call, b: &Call, sp: u32) -> CallMask {
    let mut m = CallMask::default();
    for i in 0..16 {
        let (x, y) = (a.args[i], b.args[i]);
        if x != y && !(i < 8 && in_frame(x, sp) && in_frame(y, sp)) {
            m.args |= 1 << i;
        }
    }
    for (i, bytes) in m.bytes.iter_mut().enumerate() {
        if let (Some(Pointee::Bytes(x)), Some(Pointee::Bytes(y))) = (a.pointee(i), b.pointee(i)) {
            *bytes = (0..x.len().max(y.len()))
                .filter(|&k| x.get(k) != y.get(k))
                .collect();
        }
    }
    m
}

#[derive(PartialEq, Debug)]
enum CallMatch {
    Same,
    /// Equal as far as can be told: argument i points into the frame at data of unknown extent.
    Unchecked(usize),
    Different,
}

fn compare_call(tables: &Tables, a: &Call, b: &Call, sp: u32) -> CallMatch {
    if tables.canonical(a.target) != tables.canonical(b.target) {
        return CallMatch::Different;
    }
    // Frame pointers match as tokens; None when both are one.
    let equal = |i: usize| {
        let (x, y) = (a.args[i], b.args[i]);
        match (i < 8 && in_frame(x, sp), i < 8 && in_frame(y, sp)) {
            (true, true) => None,
            (false, false) => Some(x == y),
            _ => Some(false),
        }
    };
    let Some(kinds) = tables.import_args(a.target) else {
        let mask = tables.argument_mask(a.target);
        let same = (0..16).all(|i| mask >> i & 1 == 0 || equal(i) != Some(false));
        return if same {
            CallMatch::Same
        } else {
            CallMatch::Different
        };
    };
    let mut result = CallMatch::Same;
    for (i, kind) in kinds.iter().enumerate() {
        if *kind == ArgKind::Ignore {
            continue;
        }
        match equal(i) {
            Some(true) => {}
            Some(false) => return CallMatch::Different,
            None if *kind == ArgKind::Value => {}
            None => match (a.pointee(i), b.pointee(i)) {
                (Some(Pointee::Bytes(x)), Some(Pointee::Bytes(y))) => {
                    if x != y {
                        return CallMatch::Different;
                    }
                }
                _ => result = CallMatch::Unchecked(i),
            },
        }
    }
    result
}

/// The rewrite's call with the original's values wherever those are undefined.
fn unmask(original: &Call, mut rewrite: Call, mask: &CallMask) -> Call {
    for i in (0..16).filter(|i| mask.args >> i & 1 != 0) {
        rewrite.args[i] = original.args[i];
    }
    for (i, offsets) in mask.bytes.iter().enumerate() {
        let from = original.pointee(i);
        let to = rewrite.pointees.as_mut().and_then(|p| p[i].as_mut());
        if let (Some(Pointee::Bytes(from)), Some(Pointee::Bytes(to))) = (from, to) {
            for &k in offsets {
                if let (Some(&from), Some(to)) = (from.get(k), to.get_mut(k)) {
                    *to = from;
                }
            }
        }
    }
    rewrite
}

pub struct Verdict {
    pub clauses: Vec<&'static str>,
    pub detail: String,
    pub unchecked: Option<String>,
}

impl Verdict {
    fn fail(&mut self, clause: &'static str, why: &str) {
        self.clauses.push(clause);
        if !self.detail.is_empty() {
            self.detail += "; ";
        }
        self.detail += clause;
        self.detail += ": ";
        self.detail += why;
    }
}

/// `return_mask` selects the live return registers (bit 0 v0, 1 v1, 2 f0).
pub fn compare(
    base: &[u8],
    entry: &Regs,
    original: &Outcome,
    undefined: &Undefined,
    rewrite: &Outcome,
    return_mask: u32,
    tables: &Tables,
) -> Verdict {
    let mut v = Verdict {
        clauses: Vec::new(),
        detail: String::new(),
        unchecked: None,
    };
    if !same_end(&original.end, &rewrite.end) {
        v.fail(
            "execution",
            &format!(
                "orig {}; rw {}",
                describe(&original.end),
                describe(&rewrite.end)
            ),
        );
        return v;
    }
    let sp = entry.get(SP);
    let (mut count, mut first) = (0, String::new());
    memory_diff(base, original, rewrite, sp, |at, x, y| {
        if !undefined.memory.contains(&at) {
            count += 1;
            if count <= 8 {
                let _ = write!(first, " 0x{:08X} orig=0x{x:02X} rw=0x{y:02X}", address(at));
            }
        }
    });
    if count != 0 {
        v.fail(
            "clause1_memory",
            &format!("{count} differing bytes; first:{first}"),
        );
    }
    // A trap or exit stops mid-function: registers have no meaning there.
    if matches!(original.end, End::Returned) {
        let (x, y) = (returns(&original.regs), returns(&rewrite.regs));
        if (0..3).any(|i| return_mask >> i & 1 != 0 && (x[i] ^ y[i]) & !undefined.returns[i] != 0) {
            let pairs = ["v0", "v1", "f0"].iter().zip(x).zip(y);
            let list: Vec<String> = pairs
                .map(|((n, x), y)| format!("{n} 0x{x:08X}/0x{y:08X}"))
                .collect();
            v.fail("clause2_return_regs", &list.join(" "));
        }
        let mut saved = String::new();
        for (r, name) in SAVED {
            let (x, y) = (original.regs.get(r), rewrite.regs.get(r));
            if x != y {
                let _ = write!(
                    saved,
                    " {name} orig 0x{x:08X} rw 0x{y:08X} (entry 0x{:08X})",
                    entry.get(r)
                );
            }
        }
        if !saved.is_empty() {
            v.fail(
                "clause3_callee_saved",
                &format!("callee-saved mismatch{saved}"),
            );
        }
    }
    let (calls, others) = (&original.calls, &rewrite.calls);
    let difference = (0..calls.len().max(others.len())).find(|&i| {
        let (Some(a), Some(b)) = (calls.get(i), others.get(i)) else {
            return true;
        };
        let matched = match undefined.calls.get(i) {
            Some(mask) if mask.any() => compare_call(tables, a, &unmask(a, b.clone(), mask), sp),
            _ => compare_call(tables, a, b, sp),
        };
        if let CallMatch::Unchecked(arg) = matched {
            v.unchecked.get_or_insert_with(|| {
                format!(
                    "import-arg-unchecked: call 0x{:08X} arg {arg} has unknown/unreadable pointee",
                    a.target
                )
            });
        }
        matched == CallMatch::Different
    });
    if let Some(i) = difference {
        let show = |c: Option<&Call>| match c {
            Some(c) => format!(
                "0x{:08X}(0x{:08X},0x{:08X},0x{:08X},0x{:08X})",
                c.target, c.args[0], c.args[1], c.args[2], c.args[3]
            ),
            None => "<none>".into(),
        };
        let (a, b) = (show(calls.get(i)), show(others.get(i)));
        let mut why = format!(
            "call sequence differs: orig={} rw={} first_diff@{i} orig={a} rw={b}",
            calls.len(),
            others.len()
        );
        // Arguments beyond the four shown: t0-t3, then f12-f19.
        if let (Some(c), Some(o)) = (calls.get(i), others.get(i))
            && c.target == o.target
        {
            for n in (4..16).filter(|&n| c.args[n] != o.args[n]) {
                let (kind, number) = if n < 8 { ('t', n - 4) } else { ('f', n + 4) };
                why += &format!(" {kind}{number} 0x{:08X}/0x{:08X}", c.args[n], o.args[n]);
            }
        }
        v.fail("clause4_calls", &why);
    }
    v
}

/// Runs a side has completed in a way that can be compared.
pub fn ended(end: &End) -> bool {
    matches!(end, End::Returned | End::Trap { .. } | End::Exit { .. })
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::cpu::RA;
    use crate::mem::{IMAGE_SIZE, Page};

    const ENTRY_SP: u32 = 0x09DE_1100;
    const TARGET: u32 = 0x08A0_0000;

    fn outcome() -> Outcome {
        let mut regs = Regs::ZERO;
        regs.set(SP, ENTRY_SP);
        regs.set(16, 0x100);
        regs.set(RA, 0x0890_0000);
        Outcome {
            end: End::Returned,
            regs,
            pages: Vec::new(),
            calls: Vec::new(),
            hit: Vec::new(),
            path_hash: 0,
            taint: None,
            transfers: 0,
            reads: Default::default(),
        }
    }

    fn call(target: u32, args: &[(usize, u32)]) -> Call {
        let mut c = Call {
            target,
            args: [0; 16],
            pointees: None,
        };
        args.iter().for_each(|&(i, v)| c.args[i] = v);
        c
    }

    fn with_bytes(mut c: Call, s: &[u8]) -> Call {
        c.pointees = Some(Box::new([
            Some(Pointee::Bytes(s.to_vec())),
            None,
            None,
            None,
        ]));
        c
    }

    fn page_with(at: u32, bytes: &[u8]) -> Vec<(u32, Page)> {
        let offset = (at - RAM_BASE + VRAM_SIZE) as usize;
        let mut page = Box::new([0; PAGE]);
        page[offset % PAGE..offset % PAGE + bytes.len()].copy_from_slice(bytes);
        vec![((offset / PAGE) as u32, page)]
    }

    fn clauses(
        a: &Outcome,
        b: &Outcome,
        undefined: &Undefined,
        mask: u32,
        tables: &Tables,
    ) -> Vec<&'static str> {
        let base = vec![0u8; IMAGE_SIZE];
        compare(&base, &outcome().regs, a, undefined, b, mask, tables).clauses
    }

    fn check(a: &Outcome, b: &Outcome, mask: u32) -> Vec<&'static str> {
        clauses(a, b, &Undefined::default(), mask, &Tables::default())
    }

    #[test]
    fn callee_saved_compares_the_two_sides_not_the_entry_value() {
        let (mut a, mut b) = (outcome(), outcome());
        a.regs.set(16, 3);
        b.regs.set(16, 3);
        assert!(check(&a, &b, 0).is_empty());
        b.regs.set(16, 4);
        assert_eq!(check(&a, &b, 0), ["clause3_callee_saved"]);
    }

    #[test]
    fn only_live_return_registers_count() {
        let (mut a, mut b) = (outcome(), outcome());
        a.regs.set(3, 1);
        b.regs.fpr[0] = 1;
        assert!(check(&a, &b, 1).is_empty());
        assert_eq!(check(&a, &b, 2), ["clause2_return_regs"]);
        assert_eq!(check(&a, &b, 4), ["clause2_return_regs"]);
    }

    #[test]
    fn frame_pointers_are_tokens_in_calls_and_memory() {
        let t = Tables::default();
        let same = |x, y| {
            compare_call(
                &t,
                &call(TARGET, &[(0, x)]),
                &call(TARGET, &[(0, y)]),
                ENTRY_SP,
            ) == CallMatch::Same
        };
        assert!(same(ENTRY_SP - 0x100, ENTRY_SP - 0x80));
        assert!(!same(ENTRY_SP - 0x100, 0x08CF_0000));
        assert!(!same(
            ENTRY_SP - STACK_WINDOW - 4,
            ENTRY_SP - STACK_WINDOW - 8
        ));

        let (mut a, mut b) = (outcome(), outcome());
        a.pages = page_with(0x0800_1000, &(ENTRY_SP - 0x100).to_le_bytes());
        b.pages = page_with(0x0800_1000, &(ENTRY_SP - 0x80).to_le_bytes());
        assert!(check(&a, &b, 0).is_empty());
        b.pages = page_with(0x0800_1000, &0x08C0_0000u32.to_le_bytes());
        assert_eq!(check(&a, &b, 0), ["clause1_memory"]);
        // The frame itself is not output, the word above it is.
        b.pages = page_with(ENTRY_SP - 4, &[1]);
        a.pages.clear();
        assert!(check(&a, &b, 0).is_empty());
        b.pages = page_with(ENTRY_SP, &[1]);
        assert_eq!(check(&a, &b, 0), ["clause1_memory"]);
    }

    #[test]
    fn masks_select_the_arguments_a_callee_reads() {
        let t = Tables::with_argument_mask(TARGET, 0b1101); // a1 is padding
        let base = call(TARGET, &[]);
        let same =
            |i| compare_call(&t, &base, &call(TARGET, &[(i, 7)]), ENTRY_SP) == CallMatch::Same;
        assert!(same(1) && same(4) && same(8));
        assert!(!same(0) && !same(2) && !same(3));
        // Unknown callee: everything is read.
        let t = Tables::default();
        assert_eq!(
            compare_call(&t, &base, &call(TARGET, &[(9, 7)]), ENTRY_SP),
            CallMatch::Different
        );
    }

    #[test]
    fn imports_compare_what_frame_pointers_point_at() {
        let t = Tables::with_import(TARGET, &[ArgKind::CString]);
        let a = with_bytes(call(TARGET, &[(0, ENTRY_SP - 0x100)]), b"game:a\0");
        let b = call(TARGET, &[(0, ENTRY_SP - 0x80)]);
        assert_eq!(
            compare_call(&t, &a, &with_bytes(b.clone(), b"game:a\0"), ENTRY_SP),
            CallMatch::Same
        );
        assert_eq!(
            compare_call(&t, &a, &with_bytes(b.clone(), b"game:b\0"), ENTRY_SP),
            CallMatch::Different
        );
        assert_eq!(compare_call(&t, &a, &b, ENTRY_SP), CallMatch::Unchecked(0));
        let t = Tables::with_import(TARGET, &[ArgKind::Value, ArgKind::Ignore, ArgKind::Value]);
        let same = |i| {
            compare_call(&t, &call(TARGET, &[]), &call(TARGET, &[(i, 7)]), ENTRY_SP)
                == CallMatch::Same
        };
        assert!(same(1) && !same(2));
    }

    #[test]
    fn outputs_that_follow_never_written_stack_are_excluded() {
        let base = vec![0u8; IMAGE_SIZE];
        let t = Tables::default();
        let (mut a, mut flipped) = (outcome(), outcome());
        a.calls.push(call(TARGET, &[]));
        flipped.calls.push(call(TARGET, &[(0, 5)]));
        flipped.regs.set(3, 0xFFFF_FF00);
        flipped.pages = page_with(0x0800_0004, &[1]);
        let u = undefined_outputs(&base, &a, &flipped, ENTRY_SP, &t).unwrap();
        assert_eq!((u.byte_count(), u.call_count()), (4, 1));

        let mut rw = outcome();
        rw.calls.push(call(TARGET, &[(0, 9)]));
        rw.regs.set(3, 0xAABB_CC00);
        rw.pages = page_with(0x0800_0004, &[9]);
        assert!(clauses(&a, &rw, &u, 7, &t).is_empty());
        rw.regs.set(3, 1);
        rw.pages = page_with(0x0800_0005, &[9]);
        rw.calls[0].args[1] = 7;
        assert_eq!(
            clauses(&a, &rw, &u, 7, &t),
            ["clause1_memory", "clause2_return_regs", "clause4_calls"]
        );

        // Control flow or callee-saved registers that follow them invalidate the test.
        flipped.regs.set(16, 1);
        assert!(undefined_outputs(&base, &a, &flipped, ENTRY_SP, &t).is_err());
        flipped = outcome();
        flipped.calls.push(call(TARGET + 0x100, &[]));
        assert!(undefined_outputs(&base, &a, &flipped, ENTRY_SP, &t).is_err());
    }

    #[test]
    fn traps_and_exits_end_a_run_comparably() {
        let trap = |pc, word, own| {
            let mut o = outcome();
            o.end = End::Trap { pc, word, own };
            o
        };
        let shared = trap(0x08B3_5530, 0x0D, false);
        let mut other = trap(0x08B3_5530, 0x0D, false);
        other.regs.set(16, 0x5678);
        assert!(
            check(&shared, &other, 7).is_empty(),
            "registers have no meaning at a trap"
        );
        assert_eq!(
            check(&shared, &trap(0x08B3_5534, 0x0D, false), 0),
            ["execution"]
        );
        // `break 7` in both toolchains' encodings, each in its side's own code.
        let own = trap(0x08AE_CF44, 0x1CD, true);
        assert!(check(&own, &trap(0x0920_0010, 0x0007_000D, true), 0).is_empty());
        assert_eq!(
            check(&own, &trap(0x0920_0010, 0x0006_000D, true), 0),
            ["execution"]
        );
        assert_eq!(
            check(&own, &trap(0x08AE_CF44, 0x1CD, false), 0),
            ["execution"]
        );
        assert_eq!(check(&own, &outcome(), 0), ["execution"]);
        other.pages = page_with(0x0800_0100, &[1]);
        assert_eq!(check(&shared, &other, 0), ["clause1_memory"]);
    }
}
