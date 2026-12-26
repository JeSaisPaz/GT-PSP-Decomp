//! Typed VM errors. Every malformed input and every VM error is reported here; nothing panics.

use std::fmt;

/// Stable error code + source position metadata.
#[derive(Debug, Clone, PartialEq, Eq)]
pub enum VmError {
    Decode(DecodeError),
    Runtime(RuntimeError),
    Native(NativeError),
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct DecodeError {
    pub code: String,
    pub offset: usize,
    pub message: String,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct RuntimeError {
    pub code: String,
    pub message: String,
    pub pc: Option<usize>,
    pub line: Option<u32>,
    pub frame: Option<String>,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct NativeError {
    pub native_id: u32,
    pub name: String,
    pub message: String,
}

impl VmError {
    pub fn decode(code: impl Into<String>, offset: usize, message: impl Into<String>) -> Self {
        VmError::Decode(DecodeError { code: code.into(), offset, message: message.into() })
    }

    pub fn runtime(code: impl Into<String>, message: impl Into<String>) -> Self {
        VmError::Runtime(RuntimeError {
            code: code.into(),
            message: message.into(),
            pc: None,
            line: None,
            frame: None,
        })
    }

    pub fn native(native_id: u32, name: impl Into<String>, message: impl Into<String>) -> Self {
        VmError::Native(NativeError {
            native_id,
            name: name.into(),
            message: message.into(),
        })
    }

    /// EBOOT release-build assert fault: the assert stub `0x257b7c` is a no-op
    /// in the shipped release, then the handler dereferences the null object.
    /// `symbol` is the EBOOT assert string (`HObject`, `HValue`, `HInst`).
    pub fn assert_fault(symbol: &str) -> Self {
        VmError::runtime("EBOOT_ASSERT", symbol)
    }

    pub fn with_position(mut self, pc: usize, line: u32, frame: Option<String>) -> Self {
        if let VmError::Runtime(err) = &mut self {
            err.pc = Some(pc);
            err.line = Some(line);
            err.frame = frame;
        }
        self
    }

    pub fn code(&self) -> &str {
        match self {
            VmError::Decode(e) => &e.code,
            VmError::Runtime(e) => &e.code,
            VmError::Native(_) => "NATIVE_ERROR",
        }
    }

    pub fn message(&self) -> String {
        match self {
            VmError::Decode(e) => e.message.clone(),
            VmError::Runtime(e) => e.message.clone(),
            VmError::Native(e) => e.message.clone(),
        }
    }
}

impl fmt::Display for VmError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            VmError::Decode(e) => write!(f, "decode error {} at byte {}: {}", e.code, e.offset, e.message),
            VmError::Runtime(e) => {
                write!(f, "runtime error {}", e.code)?;
                if let Some(pc) = e.pc {
                    write!(f, " at pc {} line {}", pc, e.line.unwrap_or(0))?;
                }
                if let Some(frame) = &e.frame {
                    write!(f, " in {}", frame)?;
                }
                write!(f, ": {}", e.message)
            }
            VmError::Native(e) => write!(f, "native {} ({}) error: {}", e.native_id, e.name, e.message),
        }
    }
}

impl std::error::Error for VmError {}

pub type VmResult<T> = Result<T, VmError>;
