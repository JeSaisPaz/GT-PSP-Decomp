//! Basic-block entries of a stretch of code, by the recompiler's rules (function seeds, then a
//! CFG walk from each). Coverage and the step budget count entries of these blocks.
use crate::decode::{K, LINK, Op};
use std::collections::BTreeSet;

struct Code<'a> {
    ops: &'a [Op],
    base: u32,
}

impl Code<'_> {
    fn has(&self, pc: u32) -> bool {
        pc & 3 == 0 && pc.wrapping_sub(self.base) >> 2 < self.ops.len() as u32
    }
    fn at(&self, pc: u32) -> Op {
        self.ops[(pc.wrapping_sub(self.base) >> 2) as usize]
    }
    fn pcs(&self) -> impl Iterator<Item = u32> + use<> {
        (self.base..self.base + self.ops.len() as u32 * 4).step_by(4)
    }
}

/// `entry` and `extra_seeds` are addresses; the result has one flag per instruction.
pub fn block_labels(ops: &[Op], base: u32, entry: u32, extra_seeds: &[u32]) -> Vec<bool> {
    let code = Code { ops, base };
    let mut seeds = BTreeSet::new();
    let mut seed = |pc: u32| {
        if code.has(pc) {
            seeds.insert(pc);
        }
    };
    seed(entry);
    code.pcs()
        .map(|pc| code.at(pc))
        .filter(|o| o.k == K::Jal)
        .for_each(|o| seed(o.imm));
    materialized_pointers(&code, &mut seed);
    computed_jump_targets(&code, &mut seed);
    extra_seeds.iter().for_each(|&pc| seed(pc));

    let mut covered = vec![false; ops.len()];
    let mut labels = vec![false; ops.len()];
    let slot = |pc: u32| (pc.wrapping_sub(base) >> 2) as usize;
    for &s in &seeds {
        walk(&code, s, &seeds, |pc, is_entry| {
            covered[slot(pc)] = true;
            labels[slot(pc)] |= is_entry;
        });
    }
    for i in 0..ops.len() {
        labels[i] |= covered[i] && (i == 0 || !covered[i - 1]);
        labels[i] &= covered[i];
    }
    labels
}

fn walk(code: &Code, entry: u32, seeds: &BTreeSet<u32>, mut visit: impl FnMut(u32, bool)) {
    let mut pending = vec![entry];
    let mut queued = BTreeSet::from([entry]);
    let mut seen = BTreeSet::new();
    let mut next = 0;
    while let Some(&start) = pending.get(next) {
        next += 1;
        let mut queue = |pc: u32| {
            if code.has(pc) && queued.insert(pc) {
                pending.push(pc);
            }
        };
        if seen.contains(&start) {
            visit(start, true);
            continue;
        }
        let mut pc = start;
        while code.has(pc) {
            if pc != start && (seen.contains(&pc) || seeds.contains(&pc) && pc != entry) {
                break;
            }
            if !seen.insert(pc) {
                break;
            }
            visit(pc, pc == start);
            let op = code.at(pc);
            match op.k {
                k if k.is_branch() => {
                    queue(op.imm);
                    queue(pc + 8);
                    break;
                }
                K::J => {
                    if op.imm == entry || !seeds.contains(&op.imm) {
                        queue(op.imm);
                    }
                    break;
                }
                K::Jal | K::Jalr => {
                    queue(pc + 8);
                    break;
                }
                K::Jr | K::BadSlot => break,
                _ => pc += 4,
            }
        }
    }
}

type Constants = [Option<u32>; 33];
const NO_CONSTANTS: Constants = {
    let mut c = [None; 33];
    c[0] = Some(0);
    c
};

/// Tracks register constants over one instruction; every constant built counts as a possible
/// code pointer.
fn propagate(op: Op, pc: u32, c: &mut Constants, seed: &mut impl FnMut(u32)) {
    let (b, t) = (c[op.b as usize & 31], c[op.c as usize & 31]);
    let value = match op.k {
        K::Lui => Some(op.imm),
        K::Addiu => b.map(|b| b.wrapping_add(op.imm)),
        K::Andi => b.map(|b| b & op.imm),
        K::Ori => b.map(|b| b | op.imm),
        K::Xori => b.map(|b| b ^ op.imm),
        K::Addu => b.zip(t).map(|(b, t)| b.wrapping_add(t)),
        K::Subu => b.zip(t).map(|(b, t)| b.wrapping_sub(t)),
        K::And => b.zip(t).map(|(b, t)| b & t),
        K::Or => b.zip(t).map(|(b, t)| b | t),
        K::Xor => b.zip(t).map(|(b, t)| b ^ t),
        K::Nor => b.zip(t).map(|(b, t)| !(b | t)),
        K::Sll => t.map(|t| t << op.imm),
        K::Srl => t.map(|t| t >> op.imm),
        K::Sra => t.map(|t| (t as i32 >> op.imm) as u32),
        K::Ext => b.map(|b| b >> op.c & op.imm),
        K::Ins => b
            .zip(c[op.a as usize])
            .map(|(b, d)| d & !(op.imm << op.c) | (b & op.imm) << op.c),
        K::Slti | K::Sltiu | K::Slt | K::Sltu | K::Mfhi | K::Mflo => None,
        K::Lw | K::Lwl | K::Lwr | K::Lh | K::Lhu | K::Lb | K::Lbu | K::Lwc1 => None,
        K::Mfc1 | K::Cfc1 | K::Mfv | K::Mfvc => None,
        K::Jal => {
            c[31] = Some(pc + 8);
            return;
        }
        K::Jalr => {
            c[op.a as usize] = Some(pc + 8);
            return;
        }
        k if k.is_branch() && op.c & LINK != 0 => {
            c[31] = Some(pc + 8);
            return;
        }
        K::Unsupported | K::Break => {
            *c = NO_CONSTANTS;
            return;
        }
        _ => return,
    };
    if op.a == 0 || op.a >= 32 {
        return;
    }
    c[op.a as usize] = value;
    if let (Some(v), true) = (value, op.a != 31) {
        seed(v);
    }
}

fn materialized_pointers(code: &Code, seed: &mut impl FnMut(u32)) {
    let mut starts = BTreeSet::from([code.base]);
    for pc in code.pcs() {
        let op = code.at(pc);
        if op.k.is_branch() || op.k == K::J {
            starts.insert(op.imm);
        }
        if op.k.is_branch() || matches!(op.k, K::Jal | K::Jalr) {
            starts.insert(pc + 8);
        }
    }
    let slot = |pc: u32, c: &mut Constants, seed: &mut dyn FnMut(u32)| {
        if code.has(pc) {
            propagate(code.at(pc), pc, c, &mut |v| seed(v));
        }
    };
    for &start in starts.iter().filter(|&&pc| code.has(pc)) {
        let mut c = NO_CONSTANTS;
        let mut pc = start;
        while code.has(pc) && (pc == start || !starts.contains(&pc)) {
            slot(pc, &mut c, seed);
            if code.at(pc).k.is_control() {
                slot(pc + 4, &mut c, seed);
                break;
            }
            pc += 4;
        }
    }
    // Pointers assembled across a block boundary: a short straight window after every lui.
    for start in code
        .pcs()
        .filter(|&pc| code.at(pc).k == K::Lui && code.at(pc).a < 32)
    {
        let mut c = NO_CONSTANTS;
        let mut pc = start;
        for _ in 0..24 {
            if !code.has(pc) {
                break;
            }
            slot(pc, &mut c, seed);
            let k = code.at(pc).k;
            if !k.is_control() {
                pc += 4;
                continue;
            }
            slot(pc + 4, &mut c, seed);
            if !matches!(k, K::Jal | K::Jalr) {
                break;
            }
            for r in (1..16).chain(24..28).chain([31]) {
                c[r] = None; // caller-saved
            }
            pc += 8;
        }
    }
}

/// `lui at; addiu at; subu at,at,idx; jr at` switch tails jump to base - 4k.
fn computed_jump_targets(code: &Code, seed: &mut impl FnMut(u32)) {
    for pc in code.pcs().skip(2) {
        if !code.has(pc + 4) {
            break;
        }
        let (subu, jr) = (code.at(pc), code.at(pc + 4));
        if subu.k != K::Subu
            || jr.k != K::Jr
            || jr.b != subu.a
            || subu.b == 0
            || subu.c == 0
            || subu.b == subu.c
        {
            continue;
        }
        let (index, base_reg) = (subu.c, subu.b);
        let (hi, lo) = (code.at(pc - 8), code.at(pc - 4));
        if hi.k != K::Lui || hi.a != base_reg || lo.a != base_reg || lo.b != base_reg {
            continue;
        }
        let base = match lo.k {
            K::Addiu => hi.imm.wrapping_add(lo.imm),
            K::Ori => hi.imm.wrapping_add(lo.imm),
            _ => continue,
        };
        if !code.has(base) {
            continue;
        }
        let mut max_offset = None;
        let mut scale = 1u32;
        for back in 1..=24 {
            let at = pc.wrapping_sub(back * 4);
            if !code.has(at) {
                break;
            }
            let op = code.at(at);
            match op.k {
                K::Sll if op.a == index && op.c == index => scale = 1 << op.imm,
                K::Sltiu | K::Slti
                    if max_offset.is_none() && op.b == index && (1..64).contains(&op.imm) =>
                {
                    max_offset = Some((op.imm - 1) * scale)
                }
                K::Andi if max_offset.is_none() && op.a == index && (1..256).contains(&op.imm) => {
                    max_offset = Some(op.imm.wrapping_mul(scale))
                }
                _ => {}
            }
        }
        if let Some(max @ 1..=0x100) = max_offset {
            (0..=max)
                .step_by(4)
                .for_each(|off| seed(base.wrapping_sub(off)));
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::decode::decode_all;

    const BASE: u32 = 0x0891_0000;

    fn labels(words: &[u32], seeds: &[u32]) -> Vec<usize> {
        let ops = decode_all(words.iter().copied(), BASE);
        let labels = block_labels(&ops, BASE, BASE, seeds);
        (0..words.len()).filter(|&i| labels[i]).collect()
    }

    const NOP: u32 = 0;
    const JR_RA: u32 = 0x03E0_0008;

    #[test]
    fn blocks_start_at_targets_and_after_transfers() {
        let beqz_plus_3 = 0x1080_0003;
        let jal_far = 0x0C00_0000;
        assert_eq!(
            labels(&[beqz_plus_3, NOP, jal_far, NOP, JR_RA, NOP], &[]),
            [0, 2, 4]
        );
        // Code nothing reaches has no blocks until something points at it (a switch case).
        let code = [JR_RA, NOP, NOP, JR_RA, NOP];
        assert_eq!(labels(&code, &[]), [0]);
        assert_eq!(labels(&code, &[BASE + 8]), [0, 2]);
    }

    #[test]
    fn computed_switch_tails_reach_every_case() {
        // sltiu v0,a0,3; lui at; addiu at,at,&w9; subu at,at,a0; jr at
        let code = [
            0x2C82_0009,
            0x3C01_0891,
            0x2421_0024,
            0x0024_0823,
            0x0020_0008,
            NOP,
            NOP,
            NOP,
            NOP,
            JR_RA,
            NOP,
        ];
        assert_eq!(labels(&code, &[]), [0, 7, 8, 9]);
    }
}
