//! VM values and scalar conversions / operators (note 16, note 25, rewrite/adhoc handlers).

use crate::error::{VmError, VmResult};

pub type ObjId = usize;
pub type NativeId = u32;

#[derive(Debug, Clone, PartialEq)]
pub enum Value {
    /// Empty holder (null object pointer in the game).
    Nil,
    /// `void` value carrying source/line metadata (VOID_CONST).
    Void { source: String, line: u32 },
    Bool(bool),
    Int(i32),
    UInt(u32),
    Long(i64),
    ULong(u64),
    Float(f32),
    Double(f64),
    String(String),
    Symbol(String),
    Object(ObjId),
    /// A raised VM error value carried on a catch stack (open question, note 55 G1 progress).
    Exception(String),
}

impl Value {
    pub fn int(v: i32) -> Value {
        Value::Int(v)
    }

    pub fn to_bool(&self) -> bool {
        match self {
            Value::Nil => false,
            Value::Void { .. } => false,
            Value::Bool(b) => *b,
            Value::Int(v) => *v != 0,
            Value::UInt(v) => *v != 0,
            Value::Long(v) => *v != 0,
            Value::ULong(v) => *v != 0,
            Value::Float(v) => *v != 0.0,
            Value::Double(v) => *v != 0.0,
            Value::String(s) => !s.is_empty(),
            Value::Symbol(_) => true,
            Value::Object(_) => true,
            Value::Exception(_) => true,
        }
    }

    pub fn is_nil(&self) -> bool {
        matches!(self, Value::Nil)
    }

    pub fn as_int(&self) -> i32 {
        match self {
            Value::Nil | Value::Void { .. } | Value::Exception(_) => 0,
            Value::Bool(b) => *b as i32,
            Value::Int(v) => *v,
            Value::UInt(v) => *v as i32,
            Value::Long(v) => *v as i32,
            Value::ULong(v) => *v as i32,
            Value::Float(v) => *v as i32,
            Value::Double(v) => *v as i32,
            Value::String(s) | Value::Symbol(s) => parse_int(s),
            Value::Object(_) => 0,
        }
    }

    pub fn to_uint(&self) -> u32 {
        self.as_int() as u32
    }

    pub fn as_long(&self) -> i64 {
        match self {
            Value::Nil | Value::Void { .. } | Value::Exception(_) => 0,
            Value::Bool(b) => *b as i64,
            Value::Int(v) => *v as i64,
            Value::UInt(v) => *v as i64,
            Value::Long(v) => *v,
            Value::ULong(v) => *v as i64,
            Value::Float(v) => *v as i64,
            Value::Double(v) => *v as i64,
            Value::String(s) | Value::Symbol(s) => parse_int(s) as i64,
            Value::Object(_) => 0,
        }
    }

    pub fn as_ulong(&self) -> u64 {
        self.as_long() as u64
    }

    pub fn as_float(&self) -> f32 {
        match self {
            Value::Nil | Value::Void { .. } | Value::Exception(_) => 0.0,
            Value::Bool(b) => *b as u8 as f32,
            Value::Int(v) => *v as f32,
            Value::UInt(v) => *v as f32,
            Value::Long(v) => *v as f32,
            Value::ULong(v) => *v as f32,
            Value::Float(v) => *v,
            Value::Double(v) => *v as f32,
            Value::String(s) | Value::Symbol(s) => s.trim().parse::<f32>().unwrap_or(0.0),
            Value::Object(_) => 0.0,
        }
    }

    pub fn as_double(&self) -> f64 {
        match self {
            Value::Nil | Value::Void { .. } | Value::Exception(_) => 0.0,
            Value::Bool(b) => *b as u8 as f64,
            Value::Int(v) => *v as f64,
            Value::UInt(v) => *v as f64,
            Value::Long(v) => *v as f64,
            Value::ULong(v) => *v as f64,
            Value::Float(v) => *v as f64,
            Value::Double(v) => *v,
            Value::String(s) | Value::Symbol(s) => s.trim().parse::<f64>().unwrap_or(0.0),
            Value::Object(_) => 0.0,
        }
    }

    /// Scalar text conversion (objects are formatted by the store).
    pub fn scalar_text(&self) -> String {
        match self {
            Value::Nil => "nil".to_string(),
            Value::Void { .. } => String::new(),
            Value::Bool(b) => if *b { "true".to_string() } else { "false".to_string() },
            Value::Int(v) => v.to_string(),
            Value::UInt(v) => v.to_string(),
            Value::Long(v) => v.to_string(),
            Value::ULong(v) => v.to_string(),
            Value::Float(v) => format_float(*v as f64),
            Value::Double(v) => format_float(*v),
            Value::String(s) => s.clone(),
            Value::Symbol(s) => s.clone(),
            Value::Object(id) => format!("object#{}", id),
            Value::Exception(msg) => msg.clone(),
        }
    }

    pub fn type_name(&self) -> &'static str {
        match self {
            Value::Nil => "nil",
            Value::Void { .. } => "void",
            Value::Bool(_) => "bool",
            Value::Int(_) => "int",
            Value::UInt(_) => "uint",
            Value::Long(_) => "long",
            Value::ULong(_) => "ulong",
            Value::Float(_) => "float",
            Value::Double(_) => "double",
            Value::String(_) => "string",
            Value::Symbol(_) => "symbol",
            Value::Object(_) => "object",
            Value::Exception(_) => "exception",
        }
    }
}

fn format_float(v: f64) -> String {
    if v.is_nan() {
        "NaN".to_string()
    } else if v == f64::INFINITY {
        "Infinity".to_string()
    } else if v == f64::NEG_INFINITY {
        "-Infinity".to_string()
    } else {
        let s = v.to_string();
        s
    }
}

fn parse_int(s: &str) -> i32 {
    let t = s.trim();
    if let Some(hex) = t.strip_prefix("0x").or_else(|| t.strip_prefix("0X")) {
        i64::from_str_radix(hex, 16).unwrap_or(0) as i32
    } else {
        t.parse::<i64>().unwrap_or(0) as i32
    }
}

/// Numeric kind promotion for binary operators: Double > Float > ULong > Long > UInt > Int.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum NumKind {
    Int,
    UInt,
    Long,
    ULong,
    Float,
    Double,
}

fn is_numeric(v: &Value) -> bool {
    matches!(
        v,
        Value::Bool(_)
            | Value::Int(_)
            | Value::UInt(_)
            | Value::Long(_)
            | Value::ULong(_)
            | Value::Float(_)
            | Value::Double(_)
    )
}

fn num_kind(v: &Value) -> Option<NumKind> {
    match v {
        Value::Bool(_) | Value::Int(_) => Some(NumKind::Int),
        Value::UInt(_) => Some(NumKind::UInt),
        Value::Long(_) => Some(NumKind::Long),
        Value::ULong(_) => Some(NumKind::ULong),
        Value::Float(_) => Some(NumKind::Float),
        Value::Double(_) => Some(NumKind::Double),
        _ => None,
    }
}

fn promote(a: &Value, b: &Value) -> Option<NumKind> {
    let ka = num_kind(a)?;
    let kb = num_kind(b)?;
    let rank = |k: NumKind| match k {
        NumKind::Int => 0,
        NumKind::UInt => 1,
        NumKind::Long => 2,
        NumKind::ULong => 3,
        NumKind::Float => 4,
        NumKind::Double => 5,
    };
    Some(if rank(ka) >= rank(kb) { ka } else { kb })
}

fn stringish(v: &Value) -> Option<&str> {
    match v {
        Value::String(s) | Value::Symbol(s) => Some(s),
        _ => None,
    }
}

/// Binary operator evaluation (`__add__`, `__eq__`, ...). Objects only support identity equality.
pub fn binary_operator(op: &str, lhs: &Value, rhs: &Value) -> VmResult<Value> {
    match op {
        "__eq__" => return Ok(Value::Bool(values_equal(lhs, rhs))),
        "__ne__" => return Ok(Value::Bool(!values_equal(lhs, rhs))),
        "__add__" => {
            if let (Some(a), Some(b)) = (stringish(lhs), stringish(rhs)) {
                return Ok(Value::String(format!("{}{}", a, b)));
            }
            if matches!(lhs, Value::String(_)) || matches!(rhs, Value::String(_)) {
                return Ok(Value::String(format!("{}{}", lhs.scalar_text(), rhs.scalar_text())));
            }
        }
        "__lt__" | "__le__" | "__gt__" | "__ge__" => {
            if let (Some(a), Some(b)) = (stringish(lhs), stringish(rhs)) {
                let cmp = a.cmp(b);
                let r = match op {
                    "__lt__" => cmp.is_lt(),
                    "__le__" => cmp.is_le(),
                    "__gt__" => cmp.is_gt(),
                    _ => cmp.is_ge(),
                };
                return Ok(Value::Bool(r));
            }
        }
        _ => {}
    }

    if let (Some(a), Some(b)) = (stringish(lhs), stringish(rhs)) {
        if op == "__mul__" {
            // gt_operator_eval returns 0 for an unsupported operator; the handler
            // pushes the empty holder (nil) and execution continues.
            return Ok(Value::Nil);
        }
        let _ = (a, b);
    }

    if is_numeric(lhs) && is_numeric(rhs) {
        let kind = promote(lhs, rhs).unwrap_or(NumKind::Int);
        return numeric_binary(op, kind, lhs, rhs);
    }
    if matches!(lhs, Value::Object(_)) || matches!(rhs, Value::Object(_)) {
        return Ok(Value::Nil);
    }
    if matches!(lhs, Value::Nil) || matches!(rhs, Value::Nil) {
        return Ok(Value::Nil);
    }
    Ok(Value::Nil)
}

fn values_equal(lhs: &Value, rhs: &Value) -> bool {
    match (lhs, rhs) {
        (Value::Int(a), Value::Int(b)) => a == b,
        (Value::UInt(a), Value::UInt(b)) => a == b,
        (Value::Long(a), Value::Long(b)) => a == b,
        (Value::ULong(a), Value::ULong(b)) => a == b,
        (Value::Float(a), Value::Float(b)) => a == b,
        (Value::Double(a), Value::Double(b)) => a == b,
        (Value::Bool(a), Value::Bool(b)) => a == b,
        (Value::String(a), Value::String(b)) => a == b,
        (Value::Symbol(a), Value::Symbol(b)) => a == b,
        (Value::String(a), Value::Symbol(b)) | (Value::Symbol(a), Value::String(b)) => a == b,
        (Value::Object(a), Value::Object(b)) => a == b,
        (Value::Nil, Value::Nil) => true,
        (Value::Void { .. }, Value::Void { .. }) => true,
        (Value::Exception(a), Value::Exception(b)) => a == b,
        _ => {
            if is_numeric(lhs) && is_numeric(rhs) {
                lhs.as_double() == rhs.as_double()
            } else {
                false
            }
        }
    }
}

fn numeric_binary(op: &str, kind: NumKind, lhs: &Value, rhs: &Value) -> VmResult<Value> {
    if kind == NumKind::Double || kind == NumKind::Float {
        let a = lhs.as_double();
        let b = rhs.as_double();
        let result = match op {
            "__add__" => a + b,
            "__sub__" => a - b,
            "__mul__" => a * b,
            "__div__" => a / b,
            "__mod__" => a % b,
            "__pow__" => a.powf(b),
            "__lt__" => return Ok(Value::Bool(a < b)),
            "__le__" => return Ok(Value::Bool(a <= b)),
            "__gt__" => return Ok(Value::Bool(a > b)),
            "__ge__" => return Ok(Value::Bool(a >= b)),
            "__eq__" => return Ok(Value::Bool(a == b)),
            "__ne__" => return Ok(Value::Bool(a != b)),
            _ => return Ok(Value::Nil),
        };
        return Ok(if kind == NumKind::Float { Value::Float(result as f32) } else { Value::Double(result) });
    }

    let signed = matches!(kind, NumKind::Int | NumKind::Long);
    if signed {
        let a = lhs.as_long();
        let b = rhs.as_long();
        let wrap = |v: i64| -> Value {
            if kind == NumKind::Int { Value::Int(v as i32) } else { Value::Long(v) }
        };
        match op {
            "__add__" => return Ok(wrap(a.wrapping_add(b))),
            "__sub__" => return Ok(wrap(a.wrapping_sub(b))),
            "__mul__" => return Ok(wrap(a.wrapping_mul(b))),
            "__div__" => {
                if b == 0 {
                    return Err(VmError::runtime("DIV_ZERO", "division by zero"));
                }
                return Ok(wrap(a.wrapping_div(b)));
            }
            "__mod__" => {
                if b == 0 {
                    return Err(VmError::runtime("DIV_ZERO", "modulo by zero"));
                }
                return Ok(wrap(a.wrapping_rem(b)));
            }
            "__and__" => return Ok(wrap(a & b)),
            "__or__" => return Ok(wrap(a | b)),
            "__xor__" => return Ok(wrap(a ^ b)),
            "__lshift__" => return Ok(wrap(a.wrapping_shl(b as u32))),
            "__rshift__" => return Ok(wrap(a.wrapping_shr(b as u32))),
            "__lt__" => return Ok(Value::Bool(a < b)),
            "__le__" => return Ok(Value::Bool(a <= b)),
            "__gt__" => return Ok(Value::Bool(a > b)),
            "__ge__" => return Ok(Value::Bool(a >= b)),
            _ => {}
        }
    } else {
        let a = lhs.as_ulong();
        let b = rhs.as_ulong();
        let wrap = |v: u64| -> Value {
            if kind == NumKind::UInt { Value::UInt(v as u32) } else { Value::ULong(v) }
        };
        match op {
            "__add__" => return Ok(wrap(a.wrapping_add(b))),
            "__sub__" => return Ok(wrap(a.wrapping_sub(b))),
            "__mul__" => return Ok(wrap(a.wrapping_mul(b))),
            "__div__" => {
                if b == 0 {
                    return Err(VmError::runtime("DIV_ZERO", "division by zero"));
                }
                return Ok(wrap(a / b));
            }
            "__mod__" => {
                if b == 0 {
                    return Err(VmError::runtime("DIV_ZERO", "modulo by zero"));
                }
                return Ok(wrap(a % b));
            }
            "__and__" => return Ok(wrap(a & b)),
            "__or__" => return Ok(wrap(a | b)),
            "__xor__" => return Ok(wrap(a ^ b)),
            "__lshift__" => return Ok(wrap(a.wrapping_shl(b as u32))),
            "__rshift__" => return Ok(wrap(a.wrapping_shr(b as u32))),
            "__lt__" => return Ok(Value::Bool(a < b)),
            "__le__" => return Ok(Value::Bool(a <= b)),
            "__gt__" => return Ok(Value::Bool(a > b)),
            "__ge__" => return Ok(Value::Bool(a >= b)),
            _ => {}
        }
    }
    Ok(Value::Nil)
}

/// Unary operator evaluation (`__not__`, `__uminus__`, `__invert__`).
pub fn unary_operator(op: &str, value: &Value) -> VmResult<Value> {
    match op {
        "__not__" => {
            if value.is_nil() {
                Ok(Value::Nil)
            } else {
                Ok(Value::Bool(!value.to_bool()))
            }
        }
        "__uminus__" => match value {
            Value::Int(v) => Ok(Value::Int(v.wrapping_neg())),
            Value::UInt(v) => Ok(Value::UInt((*v as i32).wrapping_neg() as u32)),
            Value::Long(v) => Ok(Value::Long(v.wrapping_neg())),
            Value::ULong(v) => Ok(Value::ULong((*v as i64).wrapping_neg() as u64)),
            Value::Float(v) => Ok(Value::Float(-*v)),
            Value::Double(v) => Ok(Value::Double(-*v)),
            Value::Bool(b) => Ok(Value::Int(-(*b as i32))),
            Value::String(_) | Value::Symbol(_) => Ok(Value::Int(-value.as_int())),
            _ => Ok(Value::Nil),
        },
        "__invert__" => match value {
            Value::Int(v) => Ok(Value::Int(!*v)),
            Value::UInt(v) => Ok(Value::UInt(!*v)),
            Value::Long(v) => Ok(Value::Long(!*v)),
            Value::ULong(v) => Ok(Value::ULong(!*v)),
            Value::Nil | Value::Void { .. } | Value::Exception(_) | Value::Object(_) => Ok(Value::Nil),
            _ => Ok(Value::Int(!value.as_int())),
        },
        _ => Ok(Value::Nil),
    }
}

/// Increment/decrement in the operand's numeric kind; returns the new value.
pub fn step_value(value: &Value, delta: i64) -> Value {
    match value {
        Value::UInt(v) => Value::UInt((*v as i64 + delta) as u32),
        Value::Long(v) => Value::Long(v.wrapping_add(delta)),
        Value::ULong(v) => Value::ULong((*v as i64 + delta) as u64),
        Value::Float(v) => Value::Float(*v + delta as f32),
        Value::Double(v) => Value::Double(*v + delta as f64),
        Value::Bool(_) | Value::Int(_) => Value::Int(value.as_int().wrapping_add(delta as i32)),
        _ => Value::Int(value.as_int().wrapping_add(delta as i32)),
    }
}
