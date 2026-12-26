//! How much a PASS proves: change one instruction a passing rewrite executed and see whether the
//! comparison notices.
use crate::context::Rng;
use crate::cpu::{Outcome, SP, Unit};
use crate::decode::{K, LIKELY, decode};
use crate::eboot::{Res, u32_at};
use crate::function::{Entry, Shared, Subject, Tested, Tests, Worker, row};
use crate::mem::{PAGE, address};
use crate::rewrite;
use crate::tables::{ArgKind, in_frame};
use serde::Serialize;

#[derive(Serialize)]
pub struct Mutation {
    pub addr: String,
    pub source: String,
    /// Verdict of the unchanged rewrite.
    pub status: String,
    pub pc: String,
    pub word: String,
    pub mutated: String,
    /// What changed: immediate, register, branch, or a skipped store, call or jump.
    pub kind: &'static str,
    pub instruction: String,
    pub caught: bool,
    pub clauses: Vec<String>,
    /// Why a surviving change was not noticed.
    #[serde(skip_serializing_if = "Option::is_none")]
    pub cause: Option<&'static str>,
}

/// Instructions some valid test ran: from each entered block to its end.
fn executed(unit: &Unit, tests: &Tests) -> Vec<usize> {
    let mut hit = vec![false; unit.ops.len()];
    for (_, _, t) in tests {
        if let Tested::Valid { rewrite, .. } = t {
            hit.iter_mut().zip(&rewrite.hit).for_each(|(a, b)| *a |= b);
        }
    }
    executed_blocks(unit, &hit)
}

fn executed_blocks(unit: &Unit, hit: &[bool]) -> Vec<usize> {
    let mut out = Vec::new();
    for start in (0..unit.len).filter(|&i| hit[i]) {
        for i in start..unit.len {
            if i != start && unit.labels[i] {
                break;
            }
            out.push(i);
            let op = unit.ops[i];
            if op.k.is_control() {
                if i + 1 < unit.len && !(op.k.is_branch() && op.c & LIKELY != 0) {
                    out.push(i + 1);
                }
                break;
            }
        }
    }
    out.sort_unstable();
    out.dedup();
    out
}

/// Single changes of an instruction: (kind, new word).
fn changes(word: u32) -> Vec<(&'static str, u32)> {
    const NOP: u32 = 0;
    const JR_RA: u32 = 0x03E0_0008;
    const RS: u32 = 1 << 21;
    let register = ("register", word ^ RS);
    match decode(word, 0).k {
        K::Sw | K::Sh | K::Sb | K::Swl | K::Swr | K::Swc1 | K::SvS | K::SvQ => {
            vec![("skipped store", NOP), ("immediate", word ^ 4)]
        }
        K::Lw | K::Lh | K::Lhu | K::Lb | K::Lbu | K::Lwc1 | K::LvS => {
            vec![("immediate", word ^ 4), register]
        }
        K::Addiu | K::Slti | K::Sltiu | K::Andi | K::Ori | K::Xori => {
            vec![("immediate", word ^ 1), register]
        }
        K::Lui => vec![("immediate", word ^ 1)],
        // fs is where integer instructions have rd.
        K::AddS | K::SubS | K::MulS | K::DivS | K::MovS | K::NegS | K::CmpS => {
            vec![("register", word ^ 1 << 11)]
        }
        K::Beq | K::Bne | K::Blez | K::Bgtz => vec![("branch", word ^ 1 << 26)],
        K::Bltz | K::Bgez | K::Bc1 => vec![("branch", word ^ 1 << 16)],
        K::Jal => vec![("skipped call", NOP)],
        K::J => vec![("skipped jump", JR_RA)],
        K::Sll | K::Srl | K::Sra if word != 0 => {
            vec![("immediate", word ^ 1 << 6), ("register", word ^ 1 << 16)]
        }
        K::Addu
        | K::Subu
        | K::And
        | K::Or
        | K::Xor
        | K::Nor
        | K::Slt
        | K::Sltu
        | K::Movz
        | K::Movn
        | K::Max
        | K::Min
        | K::Mult
        | K::Multu
        | K::Mtc1
        | K::Ins
        | K::Ext => {
            vec![register]
        }
        _ => Vec::new(),
    }
}

const NEEDS_INPUTS: &str = "needs other inputs (caught with every context and 64 fuzz variants)";
const NO_EFFECT: &str = "no effect: every register and byte ends the same in every test";

/// Which comparison rule excused what a change did, from the most to the least surprising.
#[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Debug)]
enum Rule {
    /// The original's own value follows never-written stack bytes.
    Undefined,
    ReturnMask,
    ArgumentMask,
    FrameAddress,
    DeadFrame,
    Scratch,
    Path,
    NoEffect,
}

impl Rule {
    fn text(self) -> &'static str {
        match self {
            Rule::Undefined => "rule: the original's value is undefined (never-written stack)",
            Rule::ReturnMask => "rule: return register no caller reads",
            Rule::ArgumentMask => "rule: argument the callee does not read",
            Rule::FrameAddress => "rule: only where an object sits in the function's own frame",
            Rule::DeadFrame => "rule: only the function's own frame after it returned",
            Rule::Scratch => "rule: only caller-saved registers after it returned",
            Rule::Path => "same results by another path",
            Rule::NoEffect => NO_EFFECT,
        }
    }
}

/// `a` and `b` are the unchanged and the changed rewrite on one case; the comparison accepted both.
fn excused_by(subject: &Subject, sp: u32, a: &Outcome, b: &Outcome) -> Rule {
    let tables = subject.prog.tables;
    let mut rule = Rule::NoEffect;
    let mut found = |r: Rule| rule = rule.min(r);
    let returned = [2, 3].map(|r| a.regs.get(r) != b.regs.get(r));
    let returned = [returned[0], returned[1], a.regs.fpr[0] != b.regs.fpr[0]];
    for (i, _) in returned.iter().enumerate().filter(|(_, differs)| **differs) {
        if subject.declared_returns >> i & 1 != 0 {
            found(match subject.return_mask >> i & 1 {
                0 => Rule::ReturnMask,
                _ => Rule::Undefined,
            });
        }
    }
    for (x, y) in a.calls.iter().zip(&b.calls) {
        for i in (0..16).filter(|&i| x.args[i] != y.args[i]) {
            let taken = match tables.import_args(x.target) {
                Some(kinds) => kinds.get(i).is_some_and(|k| *k != ArgKind::Ignore),
                None => tables.argument_mask(x.target) >> i & 1 != 0,
            };
            found(if !taken {
                Rule::ArgumentMask
            } else if in_frame(x.args[i], sp) && in_frame(y.args[i], sp) {
                Rule::FrameAddress
            } else {
                Rule::Undefined
            });
        }
    }
    let page = |o: &Outcome, at: u32| o.pages.iter().find(|p| p.0 == at).map(|p| p.1.clone());
    for (at, pa) in &a.pages {
        let Some(pb) = page(b, *at) else {
            // A page only one side wrote holds what it held before, or the comparison saw it.
            continue;
        };
        for word in (0..PAGE).step_by(4) {
            let (x, y) = (u32_at(&pa[..], word), u32_at(&pb[..], word));
            if x != y {
                found(if in_frame(address(*at as usize * PAGE + word), sp) {
                    Rule::DeadFrame
                } else if in_frame(x, sp) && in_frame(y, sp) {
                    Rule::FrameAddress
                } else {
                    Rule::Undefined
                });
            }
        }
    }
    if a.pages.len() != b.pages.len() {
        found(Rule::DeadFrame);
    }
    if !a.regs.same_values(&b.regs) {
        found(Rule::Scratch);
    }
    if a.hit != b.hit || a.path_hash != b.path_hash {
        found(Rule::Path);
    }
    rule
}

/// Why the comparison missed a change.
fn survivor_cause(
    worker: &mut Worker,
    entry: &Entry,
    mutant: &Subject,
    before: &Tests,
    after: &Tests,
) -> Res<&'static str> {
    let deep = mutant.run_all(worker, 0, 64)?;
    if row(entry, mutant, 0, 64, &deep).status == "FAIL" {
        return Ok(NEEDS_INPUTS);
    }
    let rules = before
        .iter()
        .zip(after)
        .filter_map(|(a, b)| match (&a.2, &b.2) {
            (Tested::Valid { rewrite: x, .. }, Tested::Valid { rewrite: y, .. }) => {
                Some(excused_by(mutant, a.1.regs.get(SP), x, y))
            }
            _ => None,
        });
    Ok(rules.min().unwrap_or(Rule::NoEffect).text())
}

#[derive(Default)]
pub struct Probe {
    pub changes: Vec<Mutation>,
    /// Instructions of the rewrite, and how many of them the tests ran.
    pub total: usize,
    pub executed: usize,
}

/// Up to `count` changes of a passing function; nothing for one that does not pass.
pub fn probe(shared: &Shared, worker: &mut Worker, entry: &Entry, count: usize) -> Res<Probe> {
    let subject = Subject::new(shared, entry)?;
    let options = &shared.options;
    let before = subject.run_all(worker, options.contexts, options.fuzz)?;
    let sites = executed(&subject.prog.rewrite, &before);
    let baseline = row(entry, &subject, options.contexts, options.fuzz, &before);
    if !baseline.status.starts_with("PASS") {
        return Ok(Probe::default());
    }
    let mut choices: Vec<(usize, &'static str, u32)> = sites
        .iter()
        .flat_map(|&i| {
            let word = u32_at(&subject.linked.image, i * 4);
            changes(word).into_iter().map(move |(k, w)| (i, k, w))
        })
        .collect();
    let mut rng = Rng(entry.addr as u64 + 1);
    let mut out = Vec::new();
    while out.len() < count && !choices.is_empty() {
        let (i, kind, mutated) = choices.swap_remove(rng.below(choices.len()));
        let word = u32_at(&subject.linked.image, i * 4);
        let mutant = subject.with_word(i * 4, mutated);
        let after = mutant.run_all(worker, options.contexts, options.fuzz)?;
        let verdict = row(entry, &mutant, options.contexts, options.fuzz, &after);
        let caught = verdict.status == "FAIL";
        let cause = if caught {
            None
        } else {
            Some(survivor_cause(worker, entry, &mutant, &before, &after)?)
        };
        let pc = rewrite::BASE + i as u32 * 4;
        out.push(Mutation {
            addr: format!("0x{:08x}", entry.addr),
            source: entry.source.display().to_string(),
            status: baseline.status.clone(),
            pc: format!("0x{pc:08x}"),
            word: format!("0x{word:08x}"),
            mutated: format!("0x{mutated:08x}"),
            kind,
            instruction: format!("{:?}", decode(word, pc).k).to_lowercase(),
            caught,
            clauses: verdict.failed_clauses,
            cause,
        });
    }
    Ok(Probe {
        changes: out,
        total: subject.prog.rewrite.len,
        executed: sites.len(),
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn only_instructions_that_ran_are_changed() {
        // beqz a0, 4f; nop; sw a1, 4(a0); lw v0, 0(a0); 4: jr ra; nop
        let code = [0x1080_0003, 0, 0xAC85_0004, 0x8C82_0000, 0x03E0_0008, 0];
        let unit = Unit {
            side: None,
            base: 0,
            len: 6,
            ops: code.iter().map(|&w| decode(w, 0)).collect(),
            labels: vec![true, false, true, false, true, false],
        };
        let taken = [true, false, false, false, true, false];
        assert_eq!(executed_blocks(&unit, &taken), [0, 1, 4, 5]);
        let not_taken = [true, false, true, false, true, false];
        assert_eq!(executed_blocks(&unit, &not_taken), [0, 1, 2, 3, 4, 5]);
        assert_eq!(changes(code[0]), [("branch", 0x1480_0003)]);
        assert_eq!(
            changes(code[2]),
            [("skipped store", 0), ("immediate", 0xAC85_0000)]
        );
        assert!(changes(0).is_empty());
    }
}
