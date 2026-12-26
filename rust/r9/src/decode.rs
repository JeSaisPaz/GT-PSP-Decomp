//! Allegrex instruction words predecoded for the interpreter.

/// Destination of writes to `$zero`: a slot of the register array nothing reads.
pub const TRASH: u8 = 32;

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
#[repr(u8)]
pub enum K {
    // a = destination, b/c = sources (rs, rt), imm = immediate or shift amount
    Nop,
    Addi,
    Addiu,
    Slti,
    Sltiu,
    Andi,
    Ori,
    Xori,
    Lui,
    Add,
    Addu,
    Sub,
    Subu,
    And,
    Or,
    Xor,
    Nor,
    Slt,
    Sltu,
    Max,
    Min,
    Movz,
    Movn,
    Sll,
    Srl,
    Sra,
    Rotr,
    Sllv,
    Srlv,
    Srav,
    Rotrv,
    Clz,
    Clo,
    Ext, // c = position, imm = mask
    Ins, // c = position, imm = source mask
    Seb,
    Seh,
    Bitrev,
    Wsbh,
    Wsbw,
    Mfhi,
    Mflo,
    Mthi,
    Mtlo,
    Mult,
    Multu,
    Div,
    Divu,
    Madd,
    Maddu,
    Msub,
    Msubu,
    // memory: a = destination, b = base, c = stored/merged register, imm = offset
    Lw,
    Lwl,
    Lwr,
    Lh,
    Lhu,
    Lb,
    Lbu,
    Sw,
    Sc,
    Swl,
    Swr,
    Sh,
    Sb,
    Lwc1,
    Swc1,
    // FPU: a = fd, b = fs, c = ft
    Mfc1,
    Mtc1,
    Cfc1,
    Ctc1,
    AddS,
    SubS,
    MulS,
    DivS,
    SqrtS,
    AbsS,
    MovS,
    NegS,
    ToWord, // c = rounding mode
    CvtSW,
    CmpS, // imm = condition
    // VFPU
    Vfpu, // imm = word
    Mfv,
    Mfvc,
    Mtv,
    Mtvc,
    LvS, // a = register index
    SvS,
    LvQ, // a = vector field
    SvQ,
    LvL,
    LvR,
    SvL,
    SvR,
    // stops: imm = word
    Break,
    Unsupported,
    // control transfers: imm = target; c bit 0 = likely, bit 1 = link
    Beq,
    Bne,
    Blez,
    Bgtz,
    Bltz,
    Bgez,
    Bc1, // a = wanted condition
    Bv,  // a = wanted condition, b = condition bit
    J,
    Jal,
    Jr,   // b = source
    Jalr, // a = link, b = source
    /// Control transfer whose delay slot holds another one.
    BadSlot,
    /// Import stub: imm = index into the import table.
    Import,
}

pub const LIKELY: u8 = 1;
pub const LINK: u8 = 2;

impl K {
    pub fn is_control(self) -> bool {
        self as u8 >= K::Beq as u8
    }
    /// Loads of whole values: (bytes, as floats). Four words for a quad.
    pub fn loads(self) -> Option<(u32, bool)> {
        match self {
            K::Lw => Some((4, false)),
            K::Lh | K::Lhu => Some((2, false)),
            K::Lb | K::Lbu => Some((1, false)),
            K::Lwc1 | K::LvS => Some((4, true)),
            K::LvQ => Some((16, true)),
            _ => None,
        }
    }
    pub fn is_branch(self) -> bool {
        (K::Beq as u8..=K::Bv as u8).contains(&(self as u8))
    }
}

#[derive(Clone, Copy, Debug)]
#[repr(C)]
pub struct Op {
    pub k: K,
    pub a: u8,
    pub b: u8,
    pub c: u8,
    pub imm: u32,
}

pub const NOP: Op = Op {
    k: K::Nop,
    a: TRASH,
    b: 0,
    c: 0,
    imm: 0,
};

pub fn decode(word: u32, pc: u32) -> Op {
    let rs = (word >> 21 & 31) as u8;
    let rt = (word >> 16 & 31) as u8;
    let rd = (word >> 11 & 31) as u8;
    let sa = (word >> 6 & 31) as u8;
    let simm = word as u16 as i16 as i32 as u32;
    let uimm = word & 0xFFFF;
    let dst = |r: u8| if r == 0 { TRASH } else { r };
    let op = |k, a, b, c, imm| Op { k, a, b, c, imm };
    let unsupported = op(K::Unsupported, 0, 0, 0, word);
    let branch = |k, a, b, c| {
        op(
            k,
            a,
            b,
            c,
            pc.wrapping_add(4).wrapping_add(simm.wrapping_mul(4)),
        )
    };
    let alu = |k| op(k, dst(rd), rs, rt, 0);
    let shift = |k| op(k, dst(rd), 0, rt, sa as u32);
    let alu_imm = |k, imm| op(k, dst(rt), rs, 0, imm);
    let load = |k| op(k, dst(rt), rs, rt, simm);
    let store = |k| op(k, dst(rt), rs, rt, simm);
    // lv.s/sv.s put register bits 5-6 in the low offset bits; quads use one of them.
    let voff = (word & 0xFFFC) as u16 as i16 as i32 as u32;
    let vscalar = scalar_index((word >> 16 & 31) | (word & 3) << 5);
    let vquad = (rt as u32 | (word & 1) << 5) as u8;

    match word >> 26 {
        0x00 => match word & 0x3F {
            0x00 if word == 0 => NOP,
            0x00 => shift(K::Sll),
            0x02 => shift(if rs == 1 { K::Rotr } else { K::Srl }),
            0x03 => shift(K::Sra),
            0x04 => alu(K::Sllv),
            0x06 => alu(if sa == 1 { K::Rotrv } else { K::Srlv }),
            0x07 => alu(K::Srav),
            0x08 => op(K::Jr, 0, rs, 0, 0),
            0x09 => op(K::Jalr, if rd == 0 { 31 } else { rd }, rs, 0, 0),
            0x0A => alu(K::Movz),
            0x0B => alu(K::Movn),
            0x0D => op(K::Break, 0, 0, 0, word),
            0x0F => NOP, // sync
            0x10 => alu(K::Mfhi),
            0x11 => alu(K::Mthi),
            0x12 => alu(K::Mflo),
            0x13 => alu(K::Mtlo),
            0x16 => alu(K::Clz),
            0x17 => alu(K::Clo),
            0x18 => alu(K::Mult),
            0x19 => alu(K::Multu),
            0x1A => alu(K::Div),
            0x1B => alu(K::Divu),
            0x1C => alu(K::Madd),
            0x1D => alu(K::Maddu),
            0x20 => alu(K::Add),
            0x21 => alu(K::Addu),
            0x22 => alu(K::Sub),
            0x23 => alu(K::Subu),
            0x24 => alu(K::And),
            0x25 => alu(K::Or),
            0x26 => alu(K::Xor),
            0x27 => alu(K::Nor),
            0x2A => alu(K::Slt),
            0x2B => alu(K::Sltu),
            0x2C => alu(K::Max),
            0x2D => alu(K::Min),
            0x2E => alu(K::Msub),
            0x2F => alu(K::Msubu),
            _ => unsupported,
        },
        0x01 => match rt {
            0x00 => branch(K::Bltz, rs, 0, 0),
            0x01 => branch(K::Bgez, rs, 0, 0),
            0x02 => branch(K::Bltz, rs, 0, LIKELY),
            0x03 => branch(K::Bgez, rs, 0, LIKELY),
            0x10 => branch(K::Bltz, rs, 0, LINK),
            0x11 => branch(K::Bgez, rs, 0, LINK),
            0x12 => branch(K::Bltz, rs, 0, LINK | LIKELY),
            0x13 => branch(K::Bgez, rs, 0, LINK | LIKELY),
            _ => unsupported,
        },
        0x02 | 0x03 => op(
            if word >> 26 == 2 { K::J } else { K::Jal },
            0,
            0,
            0,
            pc.wrapping_add(4) & 0xF000_0000 | (word & 0x03FF_FFFF) << 2,
        ),
        0x04 => branch(K::Beq, rs, rt, 0),
        0x05 => branch(K::Bne, rs, rt, 0),
        0x06 => branch(K::Blez, rs, 0, 0),
        0x07 => branch(K::Bgtz, rs, 0, 0),
        0x14 => branch(K::Beq, rs, rt, LIKELY),
        0x15 => branch(K::Bne, rs, rt, LIKELY),
        0x16 => branch(K::Blez, rs, 0, LIKELY),
        0x17 => branch(K::Bgtz, rs, 0, LIKELY),
        0x08 => alu_imm(K::Addi, simm),
        0x09 => alu_imm(K::Addiu, simm),
        0x0A => alu_imm(K::Slti, simm),
        0x0B => alu_imm(K::Sltiu, simm),
        0x0C => alu_imm(K::Andi, uimm),
        0x0D => alu_imm(K::Ori, uimm),
        0x0E => alu_imm(K::Xori, uimm),
        0x0F => alu_imm(K::Lui, uimm << 16),
        0x11 => match rs {
            0x00 => op(K::Mfc1, dst(rt), rd, 0, 0),
            0x02 if rd == 31 => op(K::Cfc1, dst(rt), 0, 0, 0),
            0x04 => op(K::Mtc1, rd, rt, 0, 0),
            0x06 if rd == 31 => op(K::Ctc1, 0, rt, 0, 0),
            0x08 => branch(K::Bc1, rt & 1, 0, if rt & 2 != 0 { LIKELY } else { 0 }),
            0x10 => {
                let fpu = |k| op(k, sa, rd, rt, 0);
                match word & 0x3F {
                    0x00 => fpu(K::AddS),
                    0x01 => fpu(K::SubS),
                    0x02 => fpu(K::MulS),
                    0x03 => fpu(K::DivS),
                    0x04 => fpu(K::SqrtS),
                    0x05 => fpu(K::AbsS),
                    0x06 => fpu(K::MovS),
                    0x07 => fpu(K::NegS),
                    f @ 0x0C..=0x0F => op(K::ToWord, sa, rd, (f - 0x0C) as u8, 0),
                    0x24 => op(K::ToWord, sa, rd, 4, 0),
                    f @ 0x30..=0x3F => op(K::CmpS, 0, rd, rt, f & 7),
                    _ => unsupported,
                }
            }
            0x14 if word & 0x3F == 0x20 => op(K::CvtSW, sa, rd, 0, 0),
            _ => unsupported,
        },
        0x12 => {
            let index = (word & 0x7F) as u8;
            match rs {
                0x03 if word & 0x80 != 0 => {
                    if index < 16 {
                        op(K::Mfvc, dst(rt), index, 0, 0)
                    } else {
                        NOP
                    }
                }
                0x03 => op(K::Mfv, dst(rt), scalar_index(index as u32), 0, 0),
                0x07 if word & 0x80 != 0 => op(K::Mtvc, index, rt, 0, 0),
                0x07 => op(K::Mtv, scalar_index(index as u32), rt, 0, 0),
                0x08 => branch(K::Bv, rt & 1, rt >> 2, if rt & 2 != 0 { LIKELY } else { 0 }),
                _ => unsupported,
            }
        }
        0x18 | 0x19 | 0x1B | 0x34 | 0x37 | 0x3C | 0x3F => op(K::Vfpu, 0, 0, 0, word),
        0x1F => match word & 0x3F {
            0x00 => op(K::Ext, dst(rt), rs, sa, mask(rd as u32 + 1)),
            0x04 => op(
                K::Ins,
                dst(rt),
                rs,
                sa,
                mask((rd as u32 + 1).saturating_sub(sa as u32)),
            ),
            0x18 | 0x20 => match sa {
                0x02 => alu(K::Wsbh),
                0x03 => alu(K::Wsbw),
                0x10 => alu(K::Seb),
                0x14 => alu(K::Bitrev),
                0x18 => alu(K::Seh),
                _ => unsupported,
            },
            _ => unsupported,
        },
        0x20 => load(K::Lb),
        0x21 => load(K::Lh),
        0x22 => load(K::Lwl),
        0x23 | 0x30 => load(K::Lw), // ll
        0x24 => load(K::Lbu),
        0x25 => load(K::Lhu),
        0x26 => load(K::Lwr),
        0x28 => store(K::Sb),
        0x29 => store(K::Sh),
        0x2A => store(K::Swl),
        0x2B => store(K::Sw),
        0x2E => store(K::Swr),
        0x2F => NOP, // cache
        0x31 => op(K::Lwc1, rt, rs, 0, simm),
        0x38 => store(K::Sc),
        0x39 => op(K::Swc1, 0, rs, rt, simm),
        0x32 => op(K::LvS, vscalar, rs, 0, voff),
        0x3A => op(K::SvS, vscalar, rs, 0, voff),
        0x36 => op(K::LvQ, vquad, rs, 0, voff),
        0x3E => op(K::SvQ, vquad, rs, 0, voff),
        0x35 => op(
            if word & 2 != 0 { K::LvR } else { K::LvL },
            vquad,
            rs,
            0,
            voff,
        ),
        0x3D => op(
            if word & 2 != 0 { K::SvR } else { K::SvL },
            vquad,
            rs,
            0,
            voff,
        ),
        _ => unsupported,
    }
}

fn mask(bits: u32) -> u32 {
    if bits >= 32 {
        u32::MAX
    } else {
        (1 << bits) - 1
    }
}

/// Register-file slot of a VFPU scalar operand.
fn scalar_index(field: u32) -> u8 {
    (4 * (field & 31) + (field >> 5 & 3)) as u8
}

/// Decodes consecutive words at `base`, marking transfers whose delay slot is a transfer.
pub fn decode_all(words: impl Iterator<Item = u32>, base: u32) -> Vec<Op> {
    let mut ops: Vec<Op> = words
        .zip((base..).step_by(4))
        .map(|(w, pc)| decode(w, pc))
        .collect();
    for i in 1..ops.len() {
        if ops[i].k.is_control() && ops[i - 1].k.is_control() {
            ops[i - 1].k = K::BadSlot;
        }
    }
    ops
}
