//! Deterministic gtts-vm cost model and per-frame budget estimation (G5).
//!
//! The model is calibrated from `gt_adhoc_bench`/`gtts_vm_bench` measurements
//! (`tools/gtts/bench/calibrate.mjs`) and maps deterministic VM counters
//! (instructions, steps, native calls, allocations) to estimated script CPU
//! microseconds per frame. Native body time is reported separately and is NOT
//! included in the script estimate; the per-native-call coefficient covers only
//! the VM-side call overhead.

use std::collections::BTreeMap;
use std::fs;
use std::path::Path;

pub const COST_MODEL_SCHEMA: &str = "gtts.cost_model.v1";

#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct CostCounts {
    pub instructions: u64,
    pub steps: u64,
    pub native_calls: u64,
    pub allocations: u64,
    pub calls: u64,
    pub binary_ops: u64,
    pub attr_ops: u64,
    pub string_bytes: u64,
}

impl CostCounts {
    pub fn new(instructions: u64, steps: u64, native_calls: u64, allocations: u64) -> Self {
        CostCounts {
            instructions,
            steps,
            native_calls,
            allocations,
            ..Default::default()
        }
    }

    pub fn with_diagnostics(
        mut self,
        calls: u64,
        binary_ops: u64,
        attr_ops: u64,
        string_bytes: u64,
    ) -> Self {
        self.calls = calls;
        self.binary_ops = binary_ops;
        self.attr_ops = attr_ops;
        self.string_bytes = string_bytes;
        self
    }
}

#[derive(Clone, Debug, PartialEq)]
pub struct CostModel {
    pub schema: String,
    pub model_version: String,
    pub reference_host: String,
    pub generated_by: String,
    pub native_body_included: bool,
    pub per_instruction_us: f64,
    pub per_step_us: f64,
    pub per_native_call_us: f64,
    pub per_allocation_us: f64,
    pub per_call_us: f64,
    pub per_binary_op_us: f64,
    pub per_attr_op_us: f64,
    pub per_string_byte_us: f64,
    pub per_frame_base_us: f64,
}

#[derive(Clone, Debug, PartialEq)]
pub struct CostEstimate {
    /// Estimated VM script CPU time in microseconds (native body excluded).
    pub script_us: f64,
    /// Always 0: native body time is not included in the script estimate.
    pub native_body_us: f64,
    /// Equals `script_us` (kept explicit for reports).
    pub total_us: f64,
    pub instructions_us: f64,
    pub steps_us: f64,
    pub native_calls_us: f64,
    pub allocations_us: f64,
    pub calls_us: f64,
    pub binary_ops_us: f64,
    pub attr_ops_us: f64,
    pub string_bytes_us: f64,
    pub base_us: f64,
    pub budget_us: Option<f64>,
    pub over_budget: Option<bool>,
    pub within_budget: Option<bool>,
    pub native_body_included: bool,
    pub note: &'static str,
}

pub const ESTIMATE_NOTE: &str = "estimated VM script CPU time; native body time excluded";

impl CostModel {
    pub fn from_json(text: &str) -> Result<CostModel, String> {
        let map = parse_flat_json_object(text)?;
        let schema = map_string(&map, "schema")?;
        if schema != COST_MODEL_SCHEMA {
            return Err(format!("unsupported cost model schema {:?}", schema));
        }
        let model_version = map_string(&map, "model_version")?;
        let reference_host = map_string(&map, "reference_host")?;
        let generated_by = map_opt_string(&map, "generated_by").unwrap_or_default();
        let native_body_included = map_opt_bool(&map, "native_body_included").unwrap_or(false);
        if native_body_included {
            return Err("cost model must not include native body time".to_string());
        }
        let per_instruction_us = map_nonneg_f64(&map, "per_instruction_us")?;
        let per_step_us = map_nonneg_f64(&map, "per_step_us")?;
        let per_native_call_us = map_nonneg_f64(&map, "per_native_call_us")?;
        let per_allocation_us = map_nonneg_f64(&map, "per_allocation_us")?;
        let per_call_us = map_opt_nonneg_f64(&map, "per_call_us")?;
        let per_binary_op_us = map_opt_nonneg_f64(&map, "per_binary_op_us")?;
        let per_attr_op_us = map_opt_nonneg_f64(&map, "per_attr_op_us")?;
        let per_string_byte_us = map_opt_nonneg_f64(&map, "per_string_byte_us")?;
        let per_frame_base_us = map_nonneg_f64(&map, "per_frame_base_us")?;
        Ok(CostModel {
            schema,
            model_version,
            reference_host,
            generated_by,
            native_body_included,
            per_instruction_us,
            per_step_us,
            per_native_call_us,
            per_allocation_us,
            per_call_us,
            per_binary_op_us,
            per_attr_op_us,
            per_string_byte_us,
            per_frame_base_us,
        })
    }

    pub fn from_file(path: &Path) -> Result<CostModel, String> {
        let text = fs::read_to_string(path)
            .map_err(|e| format!("cannot read cost model {}: {}", path.display(), e))?;
        CostModel::from_json(&text)
    }

    pub fn to_json(&self) -> String {
        format!(
            "{{\n  \"schema\": \"{}\",\n  \"model_version\": \"{}\",\n  \"reference_host\": \"{}\",\n  \"generated_by\": \"{}\",\n  \"native_body_included\": false,\n  \"per_instruction_us\": {},\n  \"per_step_us\": {},\n  \"per_native_call_us\": {},\n  \"per_allocation_us\": {},\n  \"per_call_us\": {},\n  \"per_binary_op_us\": {},\n  \"per_attr_op_us\": {},\n  \"per_string_byte_us\": {},\n  \"per_frame_base_us\": {}\n}}\n",
            escape_json(&self.schema),
            escape_json(&self.model_version),
            escape_json(&self.reference_host),
            escape_json(&self.generated_by),
            fmt_num(self.per_instruction_us),
            fmt_num(self.per_step_us),
            fmt_num(self.per_native_call_us),
            fmt_num(self.per_allocation_us),
            fmt_num(self.per_call_us),
            fmt_num(self.per_binary_op_us),
            fmt_num(self.per_attr_op_us),
            fmt_num(self.per_string_byte_us),
            fmt_num(self.per_frame_base_us),
        )
    }

    pub fn estimate(&self, counts: &CostCounts) -> CostEstimate {
        self.estimate_with_budget(counts, None)
    }

    /// Estimate the aggregate per-frame cost of several handlers/modules and
    /// compare the total against an aggregate budget when supplied.
    pub fn estimate_total_with_budget<'a, I>(
        &self,
        counts_iter: I,
        budget_us: Option<f64>,
    ) -> CostEstimate
    where
        I: IntoIterator<Item = &'a CostCounts>,
    {
        let mut total = CostCounts::default();
        for c in counts_iter {
            total.instructions = total.instructions.saturating_add(c.instructions);
            total.steps = total.steps.saturating_add(c.steps);
            total.native_calls = total.native_calls.saturating_add(c.native_calls);
            total.allocations = total.allocations.saturating_add(c.allocations);
            total.calls = total.calls.saturating_add(c.calls);
            total.binary_ops = total.binary_ops.saturating_add(c.binary_ops);
            total.attr_ops = total.attr_ops.saturating_add(c.attr_ops);
            total.string_bytes = total.string_bytes.saturating_add(c.string_bytes);
        }
        self.estimate_with_budget(&total, budget_us)
    }

    pub fn estimate_with_budget(&self, counts: &CostCounts, budget_us: Option<f64>) -> CostEstimate {
        let instructions_us = counts.instructions as f64 * self.per_instruction_us;
        let steps_us = counts.steps as f64 * self.per_step_us;
        let native_calls_us = counts.native_calls as f64 * self.per_native_call_us;
        let allocations_us = counts.allocations as f64 * self.per_allocation_us;
        let calls_us = counts.calls as f64 * self.per_call_us;
        let binary_ops_us = counts.binary_ops as f64 * self.per_binary_op_us;
        let attr_ops_us = counts.attr_ops as f64 * self.per_attr_op_us;
        let string_bytes_us = counts.string_bytes as f64 * self.per_string_byte_us;
        let base_us = self.per_frame_base_us;
        let script_us = instructions_us
            + steps_us
            + native_calls_us
            + allocations_us
            + calls_us
            + binary_ops_us
            + attr_ops_us
            + string_bytes_us
            + base_us;
        let script_us = if script_us.is_finite() && script_us >= 0.0 { script_us } else { 0.0 };
        let (over_budget, within_budget) = match budget_us {
            Some(b) => (Some(script_us > b), Some(script_us <= b)),
            None => (None, None),
        };
        CostEstimate {
            script_us,
            native_body_us: 0.0,
            total_us: script_us,
            instructions_us,
            steps_us,
            native_calls_us,
            allocations_us,
            calls_us,
            binary_ops_us,
            attr_ops_us,
            string_bytes_us,
            base_us,
            budget_us,
            over_budget,
            within_budget,
            native_body_included: false,
            note: ESTIMATE_NOTE,
        }
    }
}

pub fn estimate_frame_us(model: &CostModel, counts: &CostCounts) -> CostEstimate {
    model.estimate(counts)
}

pub fn estimate_frame_with_budget(
    model: &CostModel,
    counts: &CostCounts,
    budget_us: Option<f64>,
) -> CostEstimate {
    model.estimate_with_budget(counts, budget_us)
}

pub fn load_cost_model(path: &Path) -> Result<CostModel, String> {
    CostModel::from_file(path)
}

impl CostEstimate {
    pub fn over_budget_amount(&self) -> f64 {
        match self.budget_us {
            Some(b) => (self.script_us - b).max(0.0),
            None => 0.0,
        }
    }
}

fn escape_json(text: &str) -> String {
    let mut out = String::with_capacity(text.len());
    for c in text.chars() {
        match c {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            c if (c as u32) < 0x20 => out.push_str(&format!("\\u{:04x}", c as u32)),
            c => out.push(c),
        }
    }
    out
}

fn fmt_num(value: f64) -> String {
    if value.is_finite() {
        format!("{:.12}", value)
    } else {
        "0".to_string()
    }
}

#[derive(Clone, Debug, PartialEq)]
enum Scalar {
    Str(String),
    Num(f64),
    Bool(bool),
    Null,
}

fn skip_ws(bytes: &[u8], pos: &mut usize) {
    while *pos < bytes.len() && matches!(bytes[*pos], b' ' | b'\n' | b'\r' | b'\t') {
        *pos += 1;
    }
}

fn parse_flat_json_object(text: &str) -> Result<BTreeMap<String, Scalar>, String> {
    let bytes = text.as_bytes();
    let mut pos = 0usize;
    let mut map = BTreeMap::new();
    skip_ws(bytes, &mut pos);
    expect_byte(bytes, &mut pos, b'{')?;
    skip_ws(bytes, &mut pos);
    if pos < bytes.len() && bytes[pos] == b'}' {
        pos += 1;
    } else {
        loop {
            skip_ws(bytes, &mut pos);
            let key = parse_string(bytes, &mut pos)?;
            skip_ws(bytes, &mut pos);
            expect_byte(bytes, &mut pos, b':')?;
            skip_ws(bytes, &mut pos);
            let value = parse_scalar(bytes, &mut pos)?;
            map.insert(key, value);
            skip_ws(bytes, &mut pos);
            if pos >= bytes.len() {
                return Err("unterminated JSON object".to_string());
            }
            match bytes[pos] {
                b',' => {
                    pos += 1;
                    continue;
                }
                b'}' => {
                    pos += 1;
                    break;
                }
                other => return Err(format!("unexpected byte {:?} in JSON object", other as char)),
            }
        }
    }
    skip_ws(bytes, &mut pos);
    if pos != bytes.len() {
        return Err(format!("trailing JSON data at byte {}", pos));
    }
    Ok(map)
}

fn expect_byte(bytes: &[u8], pos: &mut usize, expected: u8) -> Result<(), String> {
    if *pos >= bytes.len() || bytes[*pos] != expected {
        return Err(format!("expected '{}' at byte {}", expected as char, *pos));
    }
    *pos += 1;
    Ok(())
}

fn parse_scalar(bytes: &[u8], pos: &mut usize) -> Result<Scalar, String> {
    if *pos >= bytes.len() {
        return Err("unexpected end of JSON value".to_string());
    }
    match bytes[*pos] {
        b'"' => Ok(Scalar::Str(parse_string(bytes, pos)?)),
        b't' => {
            if bytes[*pos..].starts_with(b"true") {
                *pos += 4;
                Ok(Scalar::Bool(true))
            } else {
                Err("bad JSON literal".to_string())
            }
        }
        b'f' => {
            if bytes[*pos..].starts_with(b"false") {
                *pos += 5;
                Ok(Scalar::Bool(false))
            } else {
                Err("bad JSON literal".to_string())
            }
        }
        b'n' => {
            if bytes[*pos..].starts_with(b"null") {
                *pos += 4;
                Ok(Scalar::Null)
            } else {
                Err("bad JSON literal".to_string())
            }
        }
        b'-' | b'0'..=b'9' => {
            let start = *pos;
            if bytes[*pos] == b'-' {
                *pos += 1;
            }
            while *pos < bytes.len()
                && matches!(bytes[*pos], b'0'..=b'9' | b'.' | b'e' | b'E' | b'+' | b'-')
            {
                *pos += 1;
            }
            let s = std::str::from_utf8(&bytes[start..*pos]).map_err(|e| e.to_string())?;
            let value: f64 = s.parse().map_err(|_| format!("bad JSON number {:?}", s))?;
            if !value.is_finite() {
                return Err(format!("non-finite JSON number {:?}", s));
            }
            Ok(Scalar::Num(value))
        }
        other => Err(format!("unexpected byte {:?} in JSON value", other as char)),
    }
}

fn parse_string(bytes: &[u8], pos: &mut usize) -> Result<String, String> {
    expect_byte(bytes, pos, b'"')?;
    let mut out = String::new();
    while *pos < bytes.len() {
        let b = bytes[*pos];
        *pos += 1;
        match b {
            b'"' => return Ok(out),
            b'\\' => {
                if *pos >= bytes.len() {
                    return Err("unterminated JSON escape".to_string());
                }
                let esc = bytes[*pos];
                *pos += 1;
                match esc {
                    b'"' => out.push('"'),
                    b'\\' => out.push('\\'),
                    b'/' => out.push('/'),
                    b'b' => out.push('\u{0008}'),
                    b'f' => out.push('\u{000c}'),
                    b'n' => out.push('\n'),
                    b'r' => out.push('\r'),
                    b't' => out.push('\t'),
                    b'u' => {
                        if *pos + 4 > bytes.len() {
                            return Err("short JSON unicode escape".to_string());
                        }
                        let hex = std::str::from_utf8(&bytes[*pos..*pos + 4]).map_err(|e| e.to_string())?;
                        *pos += 4;
                        let code = u32::from_str_radix(hex, 16).map_err(|_| "bad JSON unicode escape".to_string())?;
                        let ch = char::from_u32(code).ok_or_else(|| "bad JSON unicode code point".to_string())?;
                        out.push(ch);
                    }
                    other => return Err(format!("bad JSON escape \\{}", other as char)),
                }
            }
            b if b < 0x80 => out.push(b as char),
            _ => {
                // Re-decode a UTF-8 sequence starting at this byte.
                let start = *pos - 1;
                let tail = std::str::from_utf8(&bytes[start..]).map_err(|e| format!("bad JSON utf-8: {}", e))?;
                let ch = tail.chars().next().ok_or_else(|| "bad JSON utf-8".to_string())?;
                out.push(ch);
                *pos = start + ch.len_utf8();
            }
        }
    }
    Err("unterminated JSON string".to_string())
}

fn map_string(map: &BTreeMap<String, Scalar>, key: &str) -> Result<String, String> {
    match map.get(key) {
        Some(Scalar::Str(s)) => Ok(s.clone()),
        Some(_) => Err(format!("cost model field {} must be a string", key)),
        None => Err(format!("cost model missing field {}", key)),
    }
}

fn map_opt_string(map: &BTreeMap<String, Scalar>, key: &str) -> Option<String> {
    match map.get(key) {
        Some(Scalar::Str(s)) => Some(s.clone()),
        _ => None,
    }
}

fn map_opt_bool(map: &BTreeMap<String, Scalar>, key: &str) -> Option<bool> {
    match map.get(key) {
        Some(Scalar::Bool(b)) => Some(*b),
        _ => None,
    }
}

fn map_opt_nonneg_f64(map: &BTreeMap<String, Scalar>, key: &str) -> Result<f64, String> {
    if !map.contains_key(key) {
        return Ok(0.0);
    }
    map_nonneg_f64(map, key)
}

fn map_nonneg_f64(map: &BTreeMap<String, Scalar>, key: &str) -> Result<f64, String> {
    match map.get(key) {
        Some(Scalar::Num(v)) if v.is_finite() && *v >= 0.0 => Ok(*v),
        Some(Scalar::Num(v)) => Err(format!("cost model field {} must be finite and >= 0 (got {})", key, v)),
        Some(_) => Err(format!("cost model field {} must be a number", key)),
        None => Err(format!("cost model missing field {}", key)),
    }
}
