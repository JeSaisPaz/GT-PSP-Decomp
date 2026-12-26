//! What the two sides pass to calls and store to memory on every path, compared without running them. A test only sees
//! the paths its contexts take; this sees the others, as far as values are sums of parameters, loaded words, call
//! results and constants. Anything else is unknown and never reported.
use crate::cpu::{Program, RA, SP, Unit};
use crate::decode::{K, LIKELY, LINK, Op, TRASH};
use crate::rewrite;
use std::collections::{BTreeMap, BTreeSet, HashMap};
use std::fmt;
use std::rc::Rc;

/// a0-a3, t0-t3, f12-f19: the order of `Call::args`.
const ARGUMENTS: usize = 16;
const F: usize = 33;
const REGISTERS: usize = F + 32;
/// A function whose states keep changing is given up.
const MAX_STEPS: usize = 200_000;

fn argument_register(i: usize) -> usize {
    if i < 8 { 4 + i } else { F + 12 + i - 8 }
}

#[derive(Clone, PartialEq, Eq, PartialOrd, Ord, Debug)]
enum Atom {
    /// Value of a register at entry.
    Entry(usize),
    Load(Sum, u32),
    /// What a call left in a result register.
    Result(Target, Returned),
}

#[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Debug)]
enum Returned {
    V0,
    /// Upper half of a 64-bit result: often the second of two pointers.
    V1,
    F0,
}

#[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Debug, Default)]
enum Certainty {
    #[default]
    Known,
    /// Kept on the stack over a call that may have changed it.
    Likely,
    /// This on one way here, something else on another.
    Mixed,
}

/// constant + sum of coefficient * atom, modulo 2^32.
#[derive(Clone, PartialEq, Eq, PartialOrd, Ord, Debug, Default)]
struct Sum {
    certainty: Certainty,
    constant: u32,
    terms: BTreeMap<Rc<Atom>, u32>,
}

type Value = Option<Sum>;

#[derive(Clone, PartialEq, Eq, PartialOrd, Ord, Debug)]
enum Target {
    Code(u32),
    Pointer(Sum),
}

impl Sum {
    fn constant(constant: u32) -> Sum {
        Sum {
            constant,
            ..Sum::default()
        }
    }
    /// Is this just what was loaded from `at`?
    fn is_load_of(&self, at: &Sum) -> bool {
        let mut terms = self.terms.iter();
        self.constant == 0
            && matches!(
                (terms.next(), terms.next()),
                (Some((atom, 1)), None) if matches!(&**atom, Atom::Load(a, _) if a == at)
            )
    }
    fn atom(atom: Atom) -> Sum {
        Sum {
            terms: BTreeMap::from([(Rc::new(atom), 1)]),
            ..Sum::default()
        }
    }
    fn with(&self, certainty: Certainty) -> Sum {
        Sum {
            certainty,
            ..self.clone()
        }
    }
    fn as_constant(&self) -> Option<u32> {
        (self.terms.is_empty() && self.certainty == Certainty::Known).then_some(self.constant)
    }
    /// self + other * factor
    fn plus(&self, other: &Sum, factor: u32) -> Sum {
        let mut out = self.clone();
        out.certainty = out.certainty.max(other.certainty);
        out.constant = out
            .constant
            .wrapping_add(other.constant.wrapping_mul(factor));
        for (atom, n) in &other.terms {
            let slot = out.terms.entry(atom.clone()).or_insert(0);
            *slot = slot.wrapping_add(n.wrapping_mul(factor));
            if *slot == 0 {
                out.terms.remove(atom);
            }
        }
        out
    }
    fn times(&self, factor: u32) -> Sum {
        Sum::default().plus(self, factor)
    }
    /// Offset from the entry stack pointer, when it is only that.
    fn frame_offset(&self) -> Option<u32> {
        let (atom, n) = self.terms.first_key_value()?;
        (self.certainty == Certainty::Known
            && self.terms.len() == 1
            && *n == 1
            && **atom == Atom::Entry(SP as usize))
        .then_some(self.constant)
    }
    fn in_frame(&self) -> bool {
        self.terms.keys().any(|a| **a == Atom::Entry(SP as usize))
    }
    /// Deep values are what compilers rearrange; they cost more than they tell.
    fn bounded(self) -> Value {
        fn size(s: &Sum) -> usize {
            let of = |a: &Rc<Atom>| match &**a {
                Atom::Load(s, _) | Atom::Result(Target::Pointer(s), _) => 1 + size(s),
                _ => 1,
            };
            s.terms.keys().map(of).sum::<usize>()
        }
        (size(&self) <= 12).then_some(self)
    }
}

impl fmt::Display for Sum {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        let mut first = true;
        for (atom, &n) in &self.terms {
            let n = n as i32;
            let sign = match (first, n < 0) {
                (true, false) => "",
                (false, false) => "+",
                (_, true) => "-",
            };
            write!(f, "{sign}")?;
            if n.unsigned_abs() != 1 {
                write!(f, "{:#x}*", n.unsigned_abs())?;
            }
            match &**atom {
                Atom::Entry(r @ 4..=11) => write!(f, "arg{}", r - 4)?,
                Atom::Entry(r) if *r == SP as usize => write!(f, "sp")?,
                Atom::Entry(r) if *r >= F => write!(f, "farg{}", (*r - F) as i32 - 12)?,
                Atom::Entry(r) => write!(f, "r{r}")?,
                Atom::Load(a, 4) => write!(f, "[{a}]")?,
                Atom::Load(a, size) => write!(f, "[{a}]:{size}")?,
                Atom::Result(t, Returned::V0) => write!(f, "{t}()")?,
                Atom::Result(t, Returned::V1) => write!(f, "{t}().high")?,
                Atom::Result(t, Returned::F0) => write!(f, "{t}().f")?,
            }
            first = false;
        }
        match self.constant as i32 {
            0 if !first => Ok(()),
            c if first => write!(f, "{c:#x}"),
            c if c < 0 => write!(f, "-{:#x}", c.unsigned_abs()),
            c => write!(f, "+{c:#x}"),
        }
    }
}

impl fmt::Display for Target {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        match self {
            Target::Code(a) => write!(f, "{:#x}", a.wrapping_sub(crate::eboot::LOAD)),
            Target::Pointer(s) => write!(f, "(*{s})"),
        }
    }
}

#[derive(Clone, PartialEq)]
struct State {
    registers: Vec<Value>,
    /// Words of the frame, by offset from the entry stack pointer.
    frame: BTreeMap<u32, Sum>,
    /// Addresses stored to on some way here: a later load may differ from what a register kept.
    stored: BTreeSet<Sum>,
    product: Value,
}

fn mix(a: &mut Value, b: &Value) {
    // Mixed stays as it is: every value changes at most twice.
    if a == b || a.as_ref().is_some_and(|a| a.certainty == Certainty::Mixed) {
        return;
    }
    let same = matches!((&*a, b), (Some(a), Some(b)) if a.with(Certainty::Known) == b.with(Certainty::Known));
    let certainty = if same {
        Certainty::Likely
    } else {
        Certainty::Mixed
    };
    *a = a.take().or_else(|| b.clone()).map(|v| v.with(certainty));
}

impl State {
    fn entry() -> State {
        let known =
            |r: &usize| (4..12).contains(r) || *r == SP as usize || (F + 12..F + 20).contains(r);
        let mut registers: Vec<Value> = (0..REGISTERS)
            .map(|r| known(&r).then(|| Sum::atom(Atom::Entry(r))))
            .collect();
        registers[0] = Some(Sum::constant(0));
        State {
            registers,
            frame: BTreeMap::new(),
            stored: BTreeSet::new(),
            product: None,
        }
    }

    /// Whether anything became less known.
    fn join(&mut self, other: &State) -> bool {
        let before = self.clone();
        for (a, b) in self.registers.iter_mut().zip(&other.registers) {
            mix(a, b);
        }
        self.frame.retain(|at, _| other.frame.contains_key(at));
        for (at, v) in &mut self.frame {
            let mut value = Some(v.clone());
            mix(&mut value, &other.frame.get(at).cloned());
            *v = value.expect("two known values");
        }
        self.stored.extend(other.stored.iter().cloned());
        if self.product != other.product {
            self.product = None;
        }
        *self != before
    }

    /// On the side of a branch where two registers are equal, a compiler may use either.
    fn made_equal(&mut self, a: u8, b: u8) {
        for v in [
            self.registers[a as usize].clone(),
            self.registers[b as usize].clone(),
        ] {
            if v.is_some() && v.as_ref().is_some_and(|v| !v.terms.is_empty()) {
                self.registers
                    .iter_mut()
                    .filter(|r| **r == v)
                    .for_each(|r| *r = None);
                self.frame.retain(|_, w| Some(&*w) != v.as_ref());
            }
        }
    }
}

type Arguments = [Value; ARGUMENTS];

#[derive(Clone, PartialEq, Eq, PartialOrd, Ord, Debug)]
enum Byte {
    Unknown,
    Constant(u8),
    /// The n-th byte of a value.
    Of(Sum, u32),
}

impl Byte {
    fn new(value: &Value, n: u32) -> Byte {
        let Some(v) = value.as_ref().filter(|v| v.certainty == Certainty::Known) else {
            return Byte::Unknown;
        };
        if let Some(c) = v.as_constant() {
            return Byte::Constant(c.to_le_bytes()[n as usize]);
        }
        // Byte n of a loaded word is the byte at its address + n.
        if v.constant == 0
            && v.terms.len() == 1
            && let Some((atom, 1)) = v.terms.first_key_value()
            && let Atom::Load(at, size) = &**atom
            && n < *size
        {
            let at = at.plus(&Sum::constant(n), 1);
            return Byte::Of(Sum::atom(Atom::Load(at, 1)), 0);
        }
        Byte::Of(v.clone(), n)
    }
    fn agrees(&self, other: &Byte, own: &std::ops::Range<u32>) -> bool {
        match (self, other) {
            (Byte::Of(a, n), Byte::Of(b, m)) if n == m => {
                agree(&Some(a.clone()), &Some(b.clone()), own)
            }
            // Sign or zero bits of something narrower.
            (Byte::Of(..), Byte::Of(..)) => false,
            (Byte::Unknown, _) | (_, Byte::Unknown) => true,
            _ => self == other,
        }
    }
}

impl fmt::Display for Byte {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        match self {
            Byte::Unknown => write!(f, "?"),
            Byte::Constant(c) => write!(f, "{c:#x}"),
            Byte::Of(v, 0) => write!(f, "{v}"),
            Byte::Of(v, n) => write!(f, "{v}#{n}"),
        }
    }
}

/// What one side does, on any path.
#[derive(Default)]
pub struct Effects {
    calls: BTreeMap<Target, Vec<Arguments>>,
    /// Address and value of each byte: compilers join and split stores.
    stores: BTreeSet<(Value, Byte)>,
    /// Address and size of each store and each load.
    stored: BTreeSet<(Sum, u32)>,
    loaded: BTreeSet<(Sum, u32)>,
    /// Values turned from integer into float.
    converted: BTreeSet<Sum>,
    /// Calls through a pointer nothing is known about.
    any_pointer: bool,
    /// Calls a helper of its own that the compiler kept.
    helpers: bool,
}

struct Side<'a> {
    unit: &'a Unit,
    prog: &'a Program<'a>,
    entry: u32,
    own_data: std::ops::Range<u32>,
    states: HashMap<usize, State>,
    waiting: Vec<usize>,
    /// Pointers into the frame leave the function: calls may write there.
    frame_escapes: bool,
}

impl Side<'_> {
    fn effects(mut self) -> Option<Effects> {
        let ops = &self.unit.ops;
        let mut starts: BTreeSet<usize> = (0..self.unit.len)
            .filter(|&i| ops[i].k.is_branch() || ops[i].k == K::J)
            .filter_map(|i| self.index(ops[i].imm))
            .collect();
        let cases: Vec<usize> = (self.unit.side == Some(crate::cpu::Side::Original))
            .then(|| {
                let end = self.unit.base + 4 * self.unit.len as u32;
                self.prog.eboot.pointers_into(self.unit.base + 4, end)
            })
            .into_iter()
            .flatten()
            .filter_map(|&p| self.index(p))
            .collect();
        starts.extend(&cases);
        let first = self.index(self.entry)?;
        self.states.insert(first, State::entry());
        self.waiting.push(first);
        let mut steps = 0;
        while let Some(at) = self.waiting.pop() {
            let mut state = self.states[&at].clone();
            let mut i = at;
            loop {
                steps += 1;
                if steps > MAX_STEPS {
                    return None;
                }
                let op = self.unit.ops[i];
                if op.k.is_control() {
                    self.transfer(i, op, &mut state, &cases, None);
                    break;
                }
                self.step(op, &mut state, None);
                i += 1;
                if i >= self.unit.len {
                    break;
                }
                if starts.contains(&i) {
                    self.reach(i, &state);
                    break;
                }
            }
        }
        // Everything has settled: collect once per block.
        let mut out = Effects::default();
        let blocks: Vec<(usize, State)> =
            self.states.iter().map(|(&i, s)| (i, s.clone())).collect();
        for (at, mut state) in blocks {
            for i in at..self.unit.len {
                if i != at && starts.contains(&i) {
                    break;
                }
                let op = self.unit.ops[i];
                if op.k.is_control() {
                    self.transfer(i, op, &mut state, &cases, Some(&mut out));
                    break;
                }
                self.step(op, &mut state, Some(&mut out));
            }
        }
        Some(out)
    }

    fn index(&self, pc: u32) -> Option<usize> {
        let i = pc.wrapping_sub(self.unit.base) as usize >> 2;
        (i < self.unit.len).then_some(i)
    }

    fn reach(&mut self, i: usize, state: &State) {
        if i >= self.unit.len {
            return;
        }
        let changed = match self.states.get_mut(&i) {
            Some(old) => old.join(state),
            None => {
                self.states.insert(i, state.clone());
                true
            }
        };
        if changed && !self.waiting.contains(&i) {
            self.waiting.push(i);
        }
    }

    fn transfer(
        &mut self,
        i: usize,
        op: Op,
        state: &mut State,
        cases: &[usize],
        mut out: Option<&mut Effects>,
    ) {
        let slot = self
            .unit
            .ops
            .get(i + 1)
            .copied()
            .unwrap_or(crate::decode::NOP);
        let pointer = state.registers[op.b as usize].clone();
        if op.k.is_branch() {
            let mut skipped = state.clone();
            self.step(slot, state, out);
            if op.c & LIKELY == 0 {
                skipped = state.clone();
            }
            // The delay slot may have changed the registers the branch compared; then nothing is learnt.
            if slot.a != op.a && slot.a != op.b {
                match op.k {
                    K::Beq => state.made_equal(op.a, op.b),
                    K::Bne => skipped.made_equal(op.a, op.b),
                    _ => {}
                }
            }
            if op.c & LINK == 0 || !matches!(op.k, K::Bltz | K::Bgez) {
                if let Some(t) = self.index(op.imm) {
                    self.reach(t, state);
                }
            }
            self.reach(i + 2, &skipped);
            return;
        }
        self.step(slot, state, out.as_deref_mut());
        match op.k {
            K::J if self.index(op.imm).is_some() => {
                let t = self.index(op.imm).unwrap();
                self.reach(t, state);
            }
            K::J => self.call(Some(Target::Code(op.imm)), state, out),
            K::Jal => {
                self.call(Some(Target::Code(op.imm)), state, out);
                self.reach(i + 2, state);
            }
            K::Jalr => {
                self.call(pointer.map(Target::Pointer), state, out);
                self.reach(i + 2, state);
            }
            K::Jr if op.b != RA => {
                let mut jump = pointer.clone().map(Target::Pointer);
                if cases.is_empty() {
                    self.call(jump, state, out);
                } else {
                    cases.iter().for_each(|&c| self.reach(c, state));
                    if pointer.is_some() {
                        self.call(jump.take(), state, out);
                    }
                }
            }
            _ => {}
        }
    }

    fn call(&mut self, target: Option<Target>, state: &mut State, out: Option<&mut Effects>) {
        let target = target.map(|t| match t {
            Target::Pointer(s) if s.as_constant().is_some() => Target::Code(s.constant),
            t => t,
        });
        let target =
            target.filter(|t| !matches!(t, Target::Pointer(s) if s.certainty != Certainty::Known));
        let target = match target {
            Some(Target::Code(a)) => {
                let a = self.prog.eboot.follow_jump_thunks(a);
                Some(Target::Code(self.prog.tables.canonical(a)))
            }
            t => t,
        };
        if let Some(out) = out {
            match &target {
                None => out.any_pointer = true,
                Some(Target::Code(a)) if self.own_data.contains(a) => out.helpers = true,
                Some(t) => out
                    .calls
                    .entry(t.clone())
                    .or_default()
                    .push(std::array::from_fn(|i| {
                        state.registers[argument_register(i)].clone()
                    })),
            }
        }
        for r in (1..16).chain(24..26).chain([RA as usize]).chain(F..F + 20) {
            state.registers[r] = None;
        }
        if let Some(t) = target {
            for (r, part) in [(2, Returned::V0), (3, Returned::V1), (F, Returned::F0)] {
                state.registers[r] = Sum::atom(Atom::Result(t.clone(), part)).bounded();
            }
        }
        state.product = None;
        if self.frame_escapes {
            for v in state.frame.values_mut() {
                v.certainty = v.certainty.max(Certainty::Likely);
            }
        }
    }

    fn load(&self, address: &Value, size: u32, state: &State) -> Value {
        let a = address.as_ref()?;
        if let Some(at) = a.frame_offset() {
            return state.frame.get(&at).filter(|_| size == 4).cloned();
        }
        if a.in_frame() || state.stored.contains(a) {
            return None;
        }
        if let Some(at) = a.as_constant() {
            if self.own_data.contains(&at) {
                return None;
            }
            // Constants: a rewrite may hold their values itself.
            if self.prog.eboot.is_constant(at) {
                return None;
            }
        }
        let known = a.with(Certainty::Known);
        Sum::atom(Atom::Load(known, size))
            .with(a.certainty)
            .bounded()
    }

    fn step(&mut self, op: Op, s: &mut State, out: Option<&mut Effects>) {
        let get = |s: &State, r: u8| s.registers[r as usize].clone();
        let float = |s: &State, r: u8| s.registers[F + r as usize].clone();
        let address = |s: &State| get(s, op.b).map(|b| b.plus(&Sum::constant(op.imm), 1));
        let two = |s: &State, f: &dyn Fn(Sum, Sum) -> Value| {
            get(s, op.b).zip(get(s, op.c)).and_then(|(a, b)| f(a, b))
        };
        let folded = |s: &State, f: &dyn Fn(u32) -> u32| {
            get(s, op.b)
                .and_then(|v| v.as_constant())
                .map(|v| Sum::constant(f(v)))
        };
        let out = out.map(|out| {
            let size = match op.k {
                K::Lw | K::Lwc1 => 4,
                K::Lh | K::Lhu => 2,
                K::Lb | K::Lbu => 1,
                _ => 0,
            };
            let at = if size > 0 { address(s) } else { None };
            if let Some(a) = at.filter(|a| a.certainty == Certainty::Known) {
                out.loaded.insert((a, size));
            }
            out
        });
        if op.k == K::CvtSW {
            let value = float(s, op.b).filter(|v| v.certainty == Certainty::Known);
            if let Some((out, v)) = out.zip(value) {
                out.converted.insert(v);
            }
            s.registers[F + op.a as usize] = None;
            return;
        }
        let value = match op.k {
            K::Addi | K::Addiu => address(s).and_then(Sum::bounded),
            K::Lui => Some(Sum::constant(op.imm)),
            K::Ori if op.b == 0 => Some(Sum::constant(op.imm)),
            K::Ori => folded(s, &|v| v | op.imm),
            K::Xori => folded(s, &|v| v ^ op.imm),
            K::Andi => folded(s, &|v| v & op.imm),
            K::Add | K::Addu => two(s, &|a, b| a.plus(&b, 1).bounded()),
            K::Or if op.b == 0 || op.c == 0 => get(s, op.b.max(op.c)),
            K::Sub | K::Subu => two(s, &|a, b| a.plus(&b, u32::MAX).bounded()),
            K::Sll => get(s, op.c).map(|v| v.times(1 << op.imm)),
            K::Lw => self.load(&address(s), 4, s),
            K::Lh | K::Lhu => self.load(&address(s), 2, s),
            K::Lb | K::Lbu => self.load(&address(s), 1, s),
            K::Mfc1 => float(s, op.b),
            K::Mflo => s.product.clone(),
            K::Mult | K::Multu => {
                s.product = two(s, &|a, b| match (a.as_constant(), b.as_constant()) {
                    (_, Some(n)) => Some(a.times(n)),
                    (Some(n), _) => Some(b.times(n)),
                    _ => None,
                });
                return;
            }
            K::Mtc1 => {
                s.registers[F + op.a as usize] = get(s, op.b);
                return;
            }
            K::MovS => {
                s.registers[F + op.a as usize] = float(s, op.b);
                return;
            }
            K::Lwc1 => {
                s.registers[F + op.a as usize] = self.load(&address(s), 4, s);
                return;
            }
            K::AddS | K::SubS | K::MulS | K::DivS | K::SqrtS | K::AbsS | K::NegS | K::ToWord => {
                s.registers[F + op.a as usize] = None;
                return;
            }
            K::Sw => return self.store(address(s), 4, get(s, op.c), s, out),
            K::Swc1 => return self.store(address(s), 4, float(s, op.c), s, out),
            K::Sh => return self.store(address(s), 2, get(s, op.c), s, out),
            K::Sb => return self.store(address(s), 1, get(s, op.c), s, out),
            K::Sc => {
                self.store(address(s), 4, None, s, out);
                s.registers[op.c as usize] = None;
                return;
            }
            K::Swl | K::Swr | K::SvS | K::SvQ | K::SvL | K::SvR => {
                let words = if matches!(op.k, K::SvQ | K::SvL | K::SvR) {
                    4
                } else {
                    1
                };
                for w in 0..words {
                    let at = address(s).map(|a| a.plus(&Sum::constant(4 * w), 1));
                    // Which bytes and what value: not followed.
                    self.store(at, 0, None, s, None);
                }
                if let Some(out) = out {
                    out.stores.insert((None, Byte::Unknown));
                }
                return;
            }
            K::Nop
            | K::CmpS
            | K::Mthi
            | K::Mtlo
            | K::Ctc1
            | K::Mtv
            | K::Mtvc
            | K::Vfpu
            | K::LvS
            | K::LvQ
            | K::LvL
            | K::LvR
            | K::Break
            | K::Unsupported => return,
            K::Div | K::Divu | K::Madd | K::Maddu | K::Msub | K::Msubu => {
                s.product = None;
                return;
            }
            _ => None,
        };
        if op.a != TRASH && op.a != 0 {
            s.registers[op.a as usize] = value;
        }
    }

    fn store(
        &mut self,
        address: Value,
        size: u32,
        value: Value,
        s: &mut State,
        out: Option<&mut Effects>,
    ) {
        if let Some(a) = &address {
            if a.in_frame() {
                match (a.frame_offset(), value) {
                    (Some(at), Some(v)) if size == 4 => {
                        s.frame.insert(at, v);
                    }
                    (Some(at), _) => {
                        s.frame.remove(&(at & !3));
                    }
                    (None, _) => s.frame.clear(),
                }
                return;
            }
            s.stored.insert(a.clone());
        }
        if let Some(out) = out {
            if let Some(a) = address.as_ref().filter(|a| a.certainty == Certainty::Known) {
                out.stored.insert((a.clone(), size));
            }
            for n in 0..size {
                let at = address.as_ref().map(|a| a.plus(&Sum::constant(n), 1));
                out.stores.insert((at, Byte::new(&value, n)));
            }
        }
    }
}

/// The frame's own set-up (`addiu sp`) does not let pointers out; any other sum with sp may.
fn frame_escapes(unit: &Unit) -> bool {
    unit.ops[..unit.len].iter().any(|o| match o.k {
        K::Addiu => o.b == SP && o.a != SP,
        K::Addu | K::Or => (o.b == SP || o.c == SP) && o.a != SP,
        _ => false,
    })
}

fn effects(
    prog: &Program,
    unit: &Unit,
    entry: u32,
    own_data: std::ops::Range<u32>,
) -> Option<Effects> {
    Side {
        unit,
        prog,
        entry,
        own_data,
        states: HashMap::new(),
        waiting: Vec::new(),
        frame_escapes: frame_escapes(unit),
    }
    .effects()
}

/// Whether the two can be the same value. A constant the rewrite keeps in its own data can be any.
fn agree(a: &Value, b: &Value, own: &std::ops::Range<u32>) -> bool {
    let (Some(a), Some(b)) = (a, b) else {
        return true;
    };
    a == b
        || a.certainty.max(b.certainty) != Certainty::Known
        || a.in_frame() && b.in_frame()
        || mentions(a, own)
        || mentions(b, own)
}

fn mentions(s: &Sum, own: &std::ops::Range<u32>) -> bool {
    own.contains(&s.constant)
        || s.terms.keys().any(|a| match &**a {
            Atom::Load(s, _) | Atom::Result(Target::Pointer(s), _) => mentions(s, own),
            Atom::Result(Target::Code(a), _) => own.contains(a),
            Atom::Entry(_) => false,
        })
}

fn shown(v: &Value) -> String {
    v.as_ref().map_or("?".to_owned(), Sum::to_string)
}

/// Differences between the two sides, one line each.
pub fn compare(prog: &Program, entry: u32, image_len: usize) -> Vec<String> {
    let own = rewrite::BASE..rewrite::BASE + image_len as u32;
    let original = effects(prog, &prog.original, prog.original.base, own.clone());
    let rewrite = effects(prog, &prog.rewrite, entry, own.clone());
    let (Some(original), Some(rewrite)) = (original, rewrite) else {
        return vec!["too large to follow".to_owned()];
    };
    let mut out = Vec::new();
    calls(prog, &original, &rewrite, &own, &mut out);
    widths("store", &original.stored, &rewrite.stored, &mut out);
    widths("load", &original.loaded, &rewrite.loaded, &mut out);
    let mut only = |side: &str, a: &Effects, b: &Effects| {
        for v in a.converted.difference(&b.converted) {
            let at = b.loaded.iter().find(|(at, _)| v.is_load_of(at));
            if let Some((at, _)) = at {
                out.push(format!(
                    "[{at}]: an integer turned into float only in the {side}"
                ));
            }
        }
    };
    only("original", &original, &rewrite);
    only("rewrite", &rewrite, &original);
    if !original.helpers && !rewrite.helpers {
        stores(&original, &rewrite, &own, &mut out);
    }
    out
}

fn calls(
    prog: &Program,
    original: &Effects,
    rewrite: &Effects,
    own: &std::ops::Range<u32>,
    out: &mut Vec<String>,
) {
    // One side may inline a function; calling another one instead is different.
    let only = |a: &Effects, b: &Effects| -> Vec<String> {
        let own_code = |t: &Target| matches!(t, Target::Code(a) if own.contains(a));
        let without = a
            .calls
            .keys()
            .filter(|t| !b.calls.contains_key(t) && !own_code(t));
        without
            .filter(|t| matches!(t, Target::Code(_)))
            .map(Target::to_string)
            .collect()
    };
    let (a, b) = (only(original, rewrite), only(rewrite, original));
    if !a.is_empty() && !b.is_empty() {
        out.push(format!(
            "calls: only original {} only rewrite {}",
            a.join(" "),
            b.join(" ")
        ));
    }
    for (target, theirs) in &rewrite.calls {
        let Some(ours) = original.calls.get(target) else {
            if let Target::Pointer(_) = target
                && !original.any_pointer
                && !original.calls.is_empty()
            {
                out.push(format!("call {target}: only in the rewrite"));
            }
            continue;
        };
        let mask = match target {
            Target::Code(a) => match prog.tables.known_argument_mask(*a) {
                Some(m) => m,
                None => continue,
            },
            Target::Pointer(_) => 1,
        };
        let used = |i: &usize| mask >> i & 1 != 0;
        let same = |a: &Arguments, b: &Arguments| {
            (0..ARGUMENTS)
                .filter(used)
                .all(|i| agree(&a[i], &b[i], own))
        };
        let list = |a: &Arguments| {
            let each: Vec<String> = (0..ARGUMENTS).filter(used).map(|i| shown(&a[i])).collect();
            each.join(", ")
        };
        let missing = |from: &[Arguments], among: &[Arguments]| {
            let without = from.iter().filter(|a| !among.iter().any(|b| same(a, b)));
            without.map(&list).collect::<BTreeSet<String>>()
        };
        let (a, b) = (missing(ours, theirs), missing(theirs, ours));
        if !a.is_empty() || !b.is_empty() {
            let text = |s: BTreeSet<String>| {
                s.into_iter()
                    .map(|s| format!("({s})"))
                    .collect::<Vec<_>>()
                    .join(" ")
            };
            out.push(format!(
                "call {target}: original {} rewrite {}",
                text(a),
                text(b)
            ));
        }
        // A variable used for two things: the original always passes this value, the rewrite on one way only.
        for i in (0..ARGUMENTS).filter(used) {
            for v in theirs
                .iter()
                .filter_map(|a| a[i].as_ref())
                .filter(|v| v.certainty == Certainty::Mixed)
            {
                let right = v.with(Certainty::Known);
                let always = ours.iter().all(|a| {
                    a[i].as_ref().is_some_and(|w| {
                        w.certainty < Certainty::Mixed && w.with(Certainty::Known) == right
                    })
                });
                if always && !v.in_frame() {
                    out.push(format!(
                        "call {target}: argument {i} is {v} on one way only"
                    ));
                }
            }
        }
    }
}

/// A field one side accesses only in part: holds whatever else the function does.
fn widths(
    what: &str,
    original: &BTreeSet<(Sum, u32)>,
    rewrite: &BTreeSet<(Sum, u32)>,
    out: &mut Vec<String>,
) {
    let covers = |among: &BTreeSet<(Sum, u32)>, at: &Sum, n: u32| {
        (0..4).any(|back| {
            let from = at.plus(&Sum::constant(n.wrapping_sub(back)), 1);
            among.iter().any(|(a, size)| *a == from && *size > back)
        })
    };
    let mut part = |side: &str, whole: &BTreeSet<(Sum, u32)>, other: &BTreeSet<(Sum, u32)>| {
        for (at, size) in whole {
            // A frame's layout is the compiler's; only values reached through pointers are compared.
            if at.in_frame() {
                continue;
            }
            let missing = (0..*size).filter(|n| !covers(other, at, *n)).count() as u32;
            if missing > 0 && missing < *size {
                out.push(format!(
                    "{what} [{at}]: {size} bytes, {missing} fewer in the {side}"
                ));
            }
        }
    };
    part("rewrite", original, rewrite);
    part("original", rewrite, original);
}

fn stores(
    original: &Effects,
    rewrite: &Effects,
    own: &std::ops::Range<u32>,
    out: &mut Vec<String>,
) {
    let unknown = |e: &Effects| e.stores.iter().any(|(a, ..)| a.is_none());
    if unknown(original) || unknown(rewrite) {
        return;
    }
    let missing = |from: &Effects, among: &Effects| -> Vec<String> {
        let same =
            |a: &(Value, Byte), b: &(Value, Byte)| agree(&a.0, &b.0, own) && a.1.agrees(&b.1, own);
        // Through a null pointer: a way both sides rule out, one of them later.
        let null = |at: &Value| {
            at.as_ref()
                .is_some_and(|a| a.terms.is_empty() && a.constant < 1 << 16)
        };
        let without = from
            .stores
            .iter()
            .filter(|(at, _)| !null(at))
            .filter(|a| !among.stores.iter().any(|b| same(a, b)));
        without
            .map(|(at, v)| format!("[{}]={v}", shown(at)))
            .collect()
    };
    let (a, b) = (missing(original, rewrite), missing(rewrite, original));
    if !a.is_empty() || !b.is_empty() {
        out.push(format!(
            "stores: original {} rewrite {}",
            a.join(" "),
            b.join(" ")
        ));
    }
}
