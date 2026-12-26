//! ADCH012 container decoder (from note 16 / `tools/adhoc/lib/adc.mjs` facts).

use std::rc::Rc;

use crate::error::{VmError, VmResult};
use crate::opcodes::Opcode;

/// Decoder safety limits for untrusted ADCH012 input.
pub const MAX_FRAME_DEPTH: usize = 64;
pub const MAX_STACK_SIZE: u32 = 65_536;
pub const MAX_LOCAL_COUNT: u32 = 65_536;
pub const MAX_STATIC_COUNT: u32 = 65_536;
pub const MAX_PARAMS: usize = 1024;
pub const MAX_CAPTURED: usize = 1024;

/// Decoded operands for one instruction, matching the byte encoding in note 16.
#[derive(Debug, Clone, PartialEq)]
pub enum Operands {
    None,
    U32(u32),
    U64(u64),
    Byte(u8),
    Symbol(String),
    SymList(Vec<String>),
    NameBases { name: String, bases: Vec<String> },
    Named(String),
    Import { mods: Vec<String>, name: String, extra: String },
    SymsIdx { syms: Vec<String>, idx: u32 },
    Pair(u32, u32),
    ListAssign { count: u32, rest: u8 },
    Child,
}

impl Operands {
    pub fn as_u32(&self) -> Option<u32> {
        match self {
            Operands::U32(v) => Some(*v),
            _ => None,
        }
    }
    pub fn as_u64(&self) -> Option<u64> {
        match self {
            Operands::U64(v) => Some(*v),
            _ => None,
        }
    }
    pub fn as_sym(&self) -> Option<&str> {
        match self {
            Operands::Symbol(s) => Some(s),
            _ => None,
        }
    }
    pub fn as_syms(&self) -> Option<&[String]> {
        match self {
            Operands::SymList(v) => Some(v),
            _ => None,
        }
    }
}

#[derive(Debug, Clone, PartialEq)]
pub struct ParamDef {
    pub name: String,
    pub index: u32,
}

#[derive(Debug, Clone, PartialEq)]
pub struct Instruction {
    pub line: u32,
    pub op: Opcode,
    pub operands: Operands,
    pub child: Option<Rc<FrameDef>>,
}

impl Instruction {
    pub fn new(op: Opcode, operands: Operands) -> Self {
        let line = 0;
        Instruction { line, op, operands, child: None }
    }

    pub fn with_line(mut self, line: u32) -> Self {
        self.line = line;
        self
    }

    pub fn with_child(mut self, child: FrameDef) -> Self {
        self.child = Some(Rc::new(child));
        self
    }
}

#[derive(Debug, Clone, PartialEq)]
pub struct FrameDef {
    pub has_debug: bool,
    pub version: u8,
    pub source: Option<String>,
    pub has_rest: bool,
    pub params: Vec<ParamDef>,
    pub captured: Vec<ParamDef>,
    pub unknown: u32,
    pub stack_size: u32,
    pub local_count: u32,
    pub static_count: u32,
    pub instructions: Vec<Instruction>,
}

impl FrameDef {
    pub fn new(stack_size: u32, local_count: u32, static_count: u32, instructions: Vec<Instruction>) -> Self {
        FrameDef {
            has_debug: true,
            version: 12,
            source: None,
            has_rest: false,
            params: Vec::new(),
            captured: Vec::new(),
            unknown: 0,
            stack_size,
            local_count,
            static_count,
            instructions,
        }
    }

    /// Number of frames in this tree (including self).
    pub fn frame_count(&self) -> usize {
        1 + self
            .instructions
            .iter()
            .filter_map(|i| i.child.as_ref())
            .map(|c| c.frame_count())
            .sum::<usize>()
    }

    pub fn instruction_count(&self) -> usize {
        self.instructions.len()
            + self
                .instructions
                .iter()
                .filter_map(|i| i.child.as_ref())
                .map(|c| c.instruction_count())
                .sum::<usize>()
    }
}

#[derive(Debug, Clone, PartialEq)]
pub struct Module {
    pub version: u32,
    pub version_text: String,
    pub symbols: Vec<String>,
    pub root: Rc<FrameDef>,
    pub byte_length: usize,
    pub spans: usize,
    pub gaps: usize,
    pub overlaps: usize,
}

impl Module {
    pub fn new(root: FrameDef) -> Self {
        let root = Rc::new(root);
        let byte_length = 0;
        Module {
            version: 12,
            version_text: "012".to_string(),
            symbols: Vec::new(),
            root,
            byte_length,
            spans: 0,
            gaps: 0,
            overlaps: 0,
        }
    }

    pub fn frame_count(&self) -> usize {
        self.root.frame_count()
    }

    pub fn instruction_count(&self) -> usize {
        self.root.instruction_count()
    }
}

struct Reader<'a> {
    data: &'a [u8],
    pos: usize,
    version: u32,
    symbols: Vec<String>,
    spans: usize,
}

impl<'a> Reader<'a> {
    fn err(&self, code: impl Into<String>, msg: impl Into<String>) -> VmError {
        VmError::decode(code, self.pos, msg)
    }

    fn take(&mut self, n: usize) -> VmResult<&'a [u8]> {
        let end = self.pos.checked_add(n).ok_or_else(|| self.err("SHORT_READ", "length overflow"))?;
        if end > self.data.len() {
            return Err(self.err("SHORT_READ", format!("need {} bytes at {}", n, self.pos)));
        }
        let out = &self.data[self.pos..end];
        self.pos = end;
        self.spans += 1;
        Ok(out)
    }

    fn u8(&mut self) -> VmResult<u8> {
        Ok(self.take(1)?[0])
    }

    fn u16(&mut self) -> VmResult<u16> {
        let b = self.take(2)?;
        Ok(u16::from_le_bytes([b[0], b[1]]))
    }

    fn u32(&mut self) -> VmResult<u32> {
        let b = self.take(4)?;
        Ok(u32::from_le_bytes([b[0], b[1], b[2], b[3]]))
    }

    fn u64(&mut self) -> VmResult<u64> {
        let b = self.take(8)?;
        let mut arr = [0u8; 8];
        arr.copy_from_slice(b);
        Ok(u64::from_le_bytes(arr))
    }

    fn raw(&mut self, n: usize) -> VmResult<Vec<u8>> {
        Ok(self.take(n)?.to_vec())
    }

    fn varint(&mut self) -> VmResult<u32> {
        let start = self.pos;
        let mut v = self.u8()? as u64;
        let mut mask: u64 = 0x80;
        let mut extra = 0;
        while v & mask != 0 {
            if extra > 4 {
                return Err(VmError::decode("BAD_VARINT", start, "varint too long"));
            }
            let next = self.u8()? as u64;
            v = ((v - mask) << 8) | next;
            mask <<= 7;
            extra += 1;
            if v > 0xffff_ffff {
                return Err(VmError::decode("BAD_VARINT", start, "varint overflow"));
            }
        }
        Ok(v as u32)
    }

    fn decode_text(bytes: &[u8], version: u32) -> String {
        if version >= 9 {
            match std::str::from_utf8(bytes) {
                Ok(s) => s.to_string(),
                Err(_) => bytes.iter().map(|&b| b as char).collect(),
            }
        } else {
            bytes.iter().map(|&b| b as char).collect()
        }
    }

    fn symbol(&mut self) -> VmResult<String> {
        if self.version >= 9 {
            let idx = self.varint()? as usize;
            if idx >= self.symbols.len() {
                return Err(self.err("BAD_SYMBOL", format!("symbol index {} out of range", idx)));
            }
            Ok(self.symbols[idx].clone())
        } else {
            let len = self.u16()? as usize;
            let bytes = self.raw(len)?;
            Ok(Self::decode_text(&bytes, 8))
        }
    }

    fn symlist(&mut self) -> VmResult<Vec<String>> {
        let n = self.u32()? as usize;
        let mut out = Vec::new();
        // Guard against absurd counts on malformed input before allocating.
        if n > self.data.len() {
            return Err(self.err("BAD_COUNT", format!("symbol list count {} too large", n)));
        }
        out.reserve(n.min(1024));
        for _ in 0..n {
            out.push(self.symbol()?);
        }
        Ok(out)
    }
}

pub fn decode_module(bytes: &[u8]) -> VmResult<Module> {
    let mut r = Reader { data: bytes, pos: 0, version: 12, symbols: Vec::new(), spans: 0 };
    let magic = r.raw(4)?;
    if magic != b"ADCH" {
        return Err(VmError::decode("BAD_MAGIC", 0, "expected ADCH magic"));
    }
    let vbytes = r.raw(3)?;
    let version_text = String::from_utf8_lossy(&vbytes).to_string();
    let version: u32 = version_text
        .parse()
        .map_err(|_| VmError::decode("BAD_VERSION", 4, format!("bad version {:?}", version_text)))?;
    r.u8()?;
    r.version = version;

    if version > 8 {
        let count = r.varint()? as usize;
        if count > bytes.len() {
            return Err(r.err("BAD_COUNT", format!("symbol count {} too large", count)));
        }
        let mut symbols = Vec::with_capacity(count.min(4096));
        for _ in 0..count {
            let len = r.varint()? as usize;
            let raw = r.raw(len)?;
            symbols.push(Reader::decode_text(&raw, 9));
        }
        r.symbols = symbols;
    }
    let root = parse_frame(&mut r, version, 0)?;
    if r.pos != bytes.len() {
        return Err(VmError::decode(
            "TRAILING_BYTES",
            r.pos,
            format!("trailing bytes: {} of {} consumed", r.pos, bytes.len()),
        ));
    }
    Ok(Module {
        version,
        version_text,
        symbols: r.symbols,
        root: Rc::new(root),
        byte_length: bytes.len(),
        spans: r.spans,
        gaps: 0,
        overlaps: 0,
    })
}

fn parse_frame(r: &mut Reader<'_>, parent_version: u32, depth: usize) -> VmResult<FrameDef> {
    if depth > MAX_FRAME_DEPTH {
        return Err(r.err("BAD_FRAME", format!("frame nesting exceeds limit {}", MAX_FRAME_DEPTH)));
    }
    let has_debug = r.u8()? != 0;
    let fver = r.u8()?;
    let saved_version = r.version;
    let saved = if saved_version == 0 { parent_version } else { saved_version };
    r.version = fver as u32;

    let source = if fver >= 9 && has_debug { Some(r.symbol()?) } else { None };
    let has_rest = if fver > 11 { r.u8()? != 0 } else { false };

    let pc = r.u32()? as usize;
    if pc > MAX_PARAMS || pc > r.data.len() {
        return Err(r.err("BAD_COUNT", format!("param count {} too large", pc)));
    }
    let mut params = Vec::with_capacity(pc.min(256));
    for _ in 0..pc {
        let name = r.symbol()?;
        let index = r.u32()?;
        params.push(ParamDef { name, index });
    }
    let cc = r.u32()? as usize;
    if cc > MAX_CAPTURED || cc > r.data.len() {
        return Err(r.err("BAD_COUNT", format!("captured count {} too large", cc)));
    }
    let mut captured = Vec::with_capacity(cc.min(256));
    for _ in 0..cc {
        let name = r.symbol()?;
        let index = r.u32()?;
        captured.push(ParamDef { name, index });
    }
    let unknown = r.u32()?;
    let (stack_size, local_count, static_count) = if fver < 11 {
        let var_storage = r.u32()?;
        let stack = r.u32()?;
        (stack, var_storage, var_storage)
    } else {
        let stack = r.u32()?;
        let local = r.u32()?;
        let static_count = r.u32()?;
        (stack, local, static_count)
    };
    if stack_size > MAX_STACK_SIZE || local_count > MAX_LOCAL_COUNT || static_count > MAX_STATIC_COUNT {
        return Err(r.err(
            "BAD_FRAME",
            format!(
                "frame storage exceeds limits (stack={}, local={}, static={})",
                stack_size, local_count, static_count
            ),
        ));
    }
    let nins = r.u32()? as usize;
    if nins > r.data.len() {
        return Err(r.err("BAD_COUNT", format!("instruction count {} too large", nins)));
    }
    let mut instructions = Vec::with_capacity(nins.min(4096));
    for _ in 0..nins {
        let line = if has_debug { r.u32()? } else { 0 };
        let op_byte = r.u8()?;
        let op = Opcode::from_u8(op_byte)
            .ok_or_else(|| VmError::decode("UNKNOWN_OPCODE", r.pos - 1, format!("unknown opcode 0x{:02x}", op_byte)))?;
        let operands = read_operands(r, op)?;
        let child = if matches!(
            op,
            Opcode::FunctionDefine | Opcode::MethodDefine | Opcode::FunctionConst | Opcode::MethodConst
        ) {
            Some(Rc::new(parse_frame(r, fver as u32, depth + 1)?))
        } else {
            None
        };
        instructions.push(Instruction { line, op, operands, child });
    }
    r.version = saved;
    Ok(FrameDef {
        has_debug,
        version: fver,
        source,
        has_rest,
        params,
        captured,
        unknown,
        stack_size,
        local_count,
        static_count,
        instructions,
    })
}

fn read_operands(r: &mut Reader<'_>, op: Opcode) -> VmResult<Operands> {
    use Opcode::*;
    let v = r.version;
    let out = match op {
        ArrayConstOld | ArrayConst | MapConstOld | Call | CallOld | Print | StringPush
        | ListAssignOld | Jump | JumpIfTrue | JumpIfFalse | LogicalAndOld | LogicalOrOld | LogicalAnd
        | LogicalOr | TryCatch | IntConst | FloatConst | UintConst => Operands::U32(r.u32()?),
        AttributeDefine | LocalDefine | StaticDefine | StringConst | SourceFile | SymbolConst
        | BinaryAssignOperator | BinaryOperator | UnaryAssignOperator | UnaryOperator => {
            Operands::Symbol(r.symbol()?)
        }
        AttributePush => {
            if v < 6 {
                Operands::SymList(vec![r.symbol()?])
            } else {
                Operands::SymList(r.symlist()?)
            }
        }
        AttributeEval | Undef | ModuleDefine => Operands::SymList(r.symlist()?),
        ClassDefine => {
            let name = r.symbol()?;
            let bases = r.symlist()?;
            Operands::NameBases { name, bases }
        }
        FunctionDefine | MethodDefine => Operands::Named(r.symbol()?),
        Import => {
            let mods = r.symlist()?;
            let name = r.symbol()?;
            let extra = if v > 9 { r.symbol()? } else { String::new() };
            Operands::Import { mods, name, extra }
        }
        LongConst | UlongConst | DoubleConst => Operands::U64(r.u64()?),
        NilConst | Nop | Eval | AssignOld | Assign | PopOld | Pop | VoidConst | AssignPop
        | ObjectSelector | ArrayPush | MapInsert | MapConst | ElementPush | ElementEval
        | ModuleConstructor | Require | Throw => Operands::None,
        SetStateOld | SetState | BoolConst => Operands::Byte(r.u8()?),
        VariablePush | VariableEval => {
            let syms = r.symlist()?;
            let idx = r.u32()?;
            Operands::SymsIdx { syms, idx }
        }
        FunctionConst | MethodConst => Operands::Child,
        ListAssign => {
            let count = r.u32()?;
            let rest = if v > 11 { r.u8()? } else { 0 };
            Operands::ListAssign { count, rest }
        }
        Leave => {
            let a = r.u32()?;
            let b = r.u32()?;
            Operands::Pair(a, b)
        }
    };
    Ok(out)
}
