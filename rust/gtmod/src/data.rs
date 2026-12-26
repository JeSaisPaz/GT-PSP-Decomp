//! Build-time `gtts:data` sandbox: compile a mod's data entry in gtts-vm with
//! only the five gtts:data natives registered and collect record patches.

use std::collections::BTreeMap;

use gtts_vm::{
    Host, NativeId, Object, ScopeKind, Value, Vm, VmError, VmResult,
};

use crate::json::{
    Diagnostic, E_DATA_ENTRY_ERROR, E_DATA_ENTRY_RESULT, E_DATA_ENTRY_VM, E_SANDBOX_IMPORT,
    PatchGroup, PatchOp,
};
use crate::paths::module_imports;

const MODULE_ID: &str = "gtts:data";
const FN_SPECDB_UPSERT: NativeId = 1;
const FN_SPECDB_DELETE: NativeId = 2;
const FN_XML_UPSERT: NativeId = 3;
const FN_XML_DELETE: NativeId = 4;
const FN_TEXT_SET: NativeId = 5;

struct FlatPatch {
    format: &'static str,
    table: String,
    op: PatchOp,
}

pub struct DataHost {
    patches: Vec<FlatPatch>,
}

struct FieldsError {
    code: &'static str,
    message: String,
}

impl FieldsError {
    fn new(code: &'static str, message: impl Into<String>) -> Self {
        FieldsError { code, message: message.into() }
    }
}

impl DataHost {
    fn new() -> Self {
        DataHost { patches: Vec::new() }
    }

    fn finish(self) -> Vec<PatchGroup> {
        let mut groups: Vec<PatchGroup> = Vec::new();
        for flat in self.patches {
            if let Some(group) = groups
                .iter_mut()
                .find(|g| g.format == flat.format && g.table == flat.table)
            {
                group.ops.push(flat.op);
            } else {
                groups.push(PatchGroup {
                    format: flat.format.to_string(),
                    table: flat.table,
                    ops: vec![flat.op],
                });
            }
        }
        groups
    }

    fn push(&mut self, format: &'static str, table: String, op: PatchOp) {
        self.patches.push(FlatPatch { format, table, op });
    }
}

fn valid_table(value: &str) -> bool {
    !value.is_empty()
        && value.len() <= 32
        && value
            .bytes()
            .all(|c| c.is_ascii_alphanumeric() || c == b'_')
}

fn valid_chars(value: &str, max_len: usize, extra: &[u8]) -> bool {
    !value.is_empty()
        && value.len() <= max_len
        && value.bytes().all(|c| c.is_ascii_alphanumeric() || extra.contains(&c))
}

fn valid_row(value: &str) -> bool {
    valid_chars(value, 64, b"_.:-")
}

fn valid_key(value: &str) -> bool {
    valid_chars(value, 64, b"_.-")
}

fn valid_field_name(name: &str) -> bool {
    if name.is_empty() || name.len() > 64 {
        return false;
    }
    for (i, b) in name.bytes().enumerate() {
        let ok = if i == 0 {
            b.is_ascii_alphabetic() || b == b'_'
        } else {
            b.is_ascii_alphanumeric() || b == b'_'
        };
        if !ok {
            return false;
        }
    }
    true
}

fn string_arg(value: &Value) -> Option<String> {
    match value {
        Value::String(s) | Value::Symbol(s) => Some(s.clone()),
        _ => None,
    }
}

fn value_type_name(value: &Value) -> &'static str {
    match value {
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

fn data_value_to_json(value: &Value) -> Result<serde_json::Value, String> {
    match value {
        Value::String(s) | Value::Symbol(s) => Ok(serde_json::Value::String(s.clone())),
        Value::Int(v) => Ok(serde_json::json!(i64::from(*v))),
        Value::UInt(v) => Ok(serde_json::json!(i64::from(*v))),
        Value::Long(v) => Ok(serde_json::json!(v)),
        Value::ULong(v) => i64::try_from(*v)
            .map(|n| serde_json::json!(n))
            .map_err(|_| "integer value out of range".to_string()),
        Value::Float(v) => {
            if !v.is_finite() {
                return Err("non-finite float value".to_string());
            }
            Ok(serde_json::json!(f64::from(*v)))
        }
        Value::Double(v) => {
            if !v.is_finite() {
                return Err("non-finite double value".to_string());
            }
            Ok(serde_json::json!(v))
        }
        Value::Bool(v) => Ok(serde_json::Value::Bool(*v)),
        other => Err(format!("unsupported field value type {}", value_type_name(other))),
    }
}

fn parse_fields(vm: &Vm, value: &Value) -> Result<BTreeMap<String, serde_json::Value>, FieldsError> {
    let id = match value {
        Value::Object(id) => *id,
        other => {
            return Err(FieldsError::new(
                "invalid_fields",
                format!("fields must be an object, got {}", value_type_name(other)),
            ))
        }
    };
    let entries: Vec<(Value, Value)> = match vm.store.get(id) {
        Ok(Object::Map(entries)) => entries.clone(),
        Ok(Object::Instance(inst)) => inst
            .fields
            .iter()
            .map(|(k, v)| (Value::String(k.clone()), v.clone()))
            .collect(),
        _ => return Err(FieldsError::new("invalid_fields", "fields must be an object")),
    };
    if entries.is_empty() {
        return Err(FieldsError::new("empty_fields", "fields must not be empty"));
    }
    let mut out = BTreeMap::new();
    for (k, v) in entries {
        let name = string_arg(&k)
            .ok_or_else(|| FieldsError::new("invalid_fields", "field name must be a string"))?;
        if !valid_field_name(&name) {
            return Err(FieldsError::new("invalid_fields", format!("invalid field name: {name}")));
        }
        let json = data_value_to_json(&v)
            .map_err(|e| FieldsError::new("invalid_fields", format!("field '{name}': {e}")))?;
        out.insert(name, json);
    }
    Ok(out)
}

fn read_fields_of(value: &Value, vm: &Vm) -> Option<Vec<(String, Value)>> {
    match value {
        Value::Object(id) => match vm.store.get(*id) {
            Ok(Object::Map(entries)) => Some(
                entries
                    .iter()
                    .filter_map(|(k, v)| string_arg(k).map(|name| (name, v.clone())))
                    .collect(),
            ),
            Ok(Object::Instance(inst)) => Some(inst.fields.clone()),
            _ => None,
        },
        _ => None,
    }
}

fn make_result_object(vm: &mut Vm, ok: bool, code: &str, message: &str) -> Value {
    // Public result envelope: a field map read through ATTRIBUTE_EVAL.
    let id = vm.store.new_map().unwrap_or(0);
    let _ = vm.store.map_insert(id, Value::String("ok".to_string()), Value::Bool(ok));
    let _ = vm.store.map_insert(id, Value::String("value".to_string()), Value::Nil);
    if !ok {
        let _ = vm.store.map_insert(id, Value::String("code".to_string()), Value::String(code.to_string()));
        let _ = vm.store.map_insert(id, Value::String("message".to_string()), Value::String(message.to_string()));
    }
    Value::Object(id)
}

fn result_ok(vm: &mut Vm) -> Value {
    make_result_object(vm, true, "", "")
}

fn result_err(vm: &mut Vm, code: &str, message: impl Into<String>) -> Value {
    make_result_object(vm, false, code, &message.into())
}

impl Host for DataHost {
    fn resolve_native(&mut self, name: &str) -> Option<NativeId> {
        match name {
            "specdbUpsert" => Some(FN_SPECDB_UPSERT),
            "specdbDelete" => Some(FN_SPECDB_DELETE),
            "xmlListUpsert" => Some(FN_XML_UPSERT),
            "xmlListDelete" => Some(FN_XML_DELETE),
            "textKeySet" => Some(FN_TEXT_SET),
            _ => None,
        }
    }

    fn invoke_native(
        &mut self,
        id: NativeId,
        name: &str,
        args: &mut [Value],
        vm: &mut Vm,
    ) -> VmResult<Value> {
        match id {
            FN_SPECDB_UPSERT => {
                if args.len() != 3 {
                    return Ok(result_err(vm, "invalid_fields", "specdbUpsert expects 3 arguments"));
                }
                let table = match string_arg(&args[0]) {
                    Some(t) if valid_table(&t) => t,
                    Some(t) => return Ok(result_err(vm, "invalid_table", format!("invalid table: {t}"))),
                    None => return Ok(result_err(vm, "invalid_table", "table must be a string")),
                };
                let row = match string_arg(&args[1]) {
                    Some(r) if valid_row(&r) => r,
                    Some(r) => return Ok(result_err(vm, "invalid_row", format!("invalid rowId: {r}"))),
                    None => return Ok(result_err(vm, "invalid_row", "rowId must be a string")),
                };
                let fields = match parse_fields(vm, &args[2]) {
                    Ok(f) => f,
                    Err(e) => return Ok(result_err(vm, e.code, e.message)),
                };
                self.push(
                    "gt.specdb.row.v1",
                    table,
                    PatchOp {
                        op: "upsert".to_string(),
                        row: Some(row),
                        key: None,
                        fields: Some(fields),
                        element: None,
                        value: None,
                    },
                );
                Ok(result_ok(vm))
            }
            FN_SPECDB_DELETE => {
                if args.len() != 2 {
                    return Ok(result_err(vm, "invalid_fields", "specdbDelete expects 2 arguments"));
                }
                let table = match string_arg(&args[0]) {
                    Some(t) if valid_table(&t) => t,
                    Some(t) => return Ok(result_err(vm, "invalid_table", format!("invalid table: {t}"))),
                    None => return Ok(result_err(vm, "invalid_table", "table must be a string")),
                };
                let row = match string_arg(&args[1]) {
                    Some(r) if valid_row(&r) => r,
                    Some(r) => return Ok(result_err(vm, "invalid_row", format!("invalid rowId: {r}"))),
                    None => return Ok(result_err(vm, "invalid_row", "rowId must be a string")),
                };
                self.push(
                    "gt.specdb.row.v1",
                    table,
                    PatchOp {
                        op: "delete".to_string(),
                        row: Some(row),
                        key: None,
                        fields: None,
                        element: None,
                        value: None,
                    },
                );
                Ok(result_ok(vm))
            }
            FN_XML_UPSERT => {
                if args.len() != 3 {
                    return Ok(result_err(vm, "invalid_fields", "xmlListUpsert expects 3 arguments"));
                }
                let table = match string_arg(&args[0]) {
                    Some(t) if valid_table(&t) => t,
                    Some(t) => return Ok(result_err(vm, "invalid_table", format!("invalid table: {t}"))),
                    None => return Ok(result_err(vm, "invalid_table", "table must be a string")),
                };
                let key = match string_arg(&args[1]) {
                    Some(k) if valid_key(&k) => k,
                    Some(k) => return Ok(result_err(vm, "invalid_key", format!("invalid key: {k}"))),
                    None => return Ok(result_err(vm, "invalid_key", "key must be a string")),
                };
                let fields = match parse_fields(vm, &args[2]) {
                    Ok(f) => f,
                    Err(e) => return Ok(result_err(vm, e.code, e.message)),
                };
                self.push(
                    "gt.xmllist.v1",
                    table,
                    PatchOp {
                        op: "upsert".to_string(),
                        row: None,
                        key: Some(key),
                        fields: None,
                        element: Some(fields),
                        value: None,
                    },
                );
                Ok(result_ok(vm))
            }
            FN_XML_DELETE => {
                if args.len() != 2 {
                    return Ok(result_err(vm, "invalid_fields", "xmlListDelete expects 2 arguments"));
                }
                let table = match string_arg(&args[0]) {
                    Some(t) if valid_table(&t) => t,
                    Some(t) => return Ok(result_err(vm, "invalid_table", format!("invalid table: {t}"))),
                    None => return Ok(result_err(vm, "invalid_table", "table must be a string")),
                };
                let key = match string_arg(&args[1]) {
                    Some(k) if valid_key(&k) => k,
                    Some(k) => return Ok(result_err(vm, "invalid_key", format!("invalid key: {k}"))),
                    None => return Ok(result_err(vm, "invalid_key", "key must be a string")),
                };
                self.push(
                    "gt.xmllist.v1",
                    table,
                    PatchOp {
                        op: "delete".to_string(),
                        row: None,
                        key: Some(key),
                        fields: None,
                        element: None,
                        value: None,
                    },
                );
                Ok(result_ok(vm))
            }
            FN_TEXT_SET => {
                if args.len() != 3 {
                    return Ok(result_err(vm, "invalid_text", "textKeySet expects 3 arguments"));
                }
                let table = match string_arg(&args[0]) {
                    Some(t) if valid_table(&t) => t,
                    Some(t) => return Ok(result_err(vm, "invalid_table", format!("invalid table: {t}"))),
                    None => return Ok(result_err(vm, "invalid_table", "table must be a string")),
                };
                let key = match string_arg(&args[1]) {
                    Some(k) if valid_key(&k) => k,
                    Some(k) => return Ok(result_err(vm, "invalid_key", format!("invalid key: {k}"))),
                    None => return Ok(result_err(vm, "invalid_key", "key must be a string")),
                };
                let value = match string_arg(&args[2]) {
                    Some(v) if v.len() <= 2048 => v,
                    Some(_) => return Ok(result_err(vm, "invalid_text", "text exceeds 2048 characters")),
                    None => return Ok(result_err(vm, "invalid_text", "text value must be a string")),
                };
                self.push(
                    "gt.strdb.v1",
                    table,
                    PatchOp {
                        op: "upsert".to_string(),
                        row: None,
                        key: Some(key),
                        fields: None,
                        element: None,
                        value: Some(value),
                    },
                );
                Ok(result_ok(vm))
            }
            _ => {
                let _ = name;
                Err(VmError::native(id, name, "native is not available in the gtts:data sandbox"))
            }
        }
    }
}

/// Execute a compiled data-entry module (exported `main`) in the sandbox.
/// Rejects imports of any module other than `gtts:data`.
pub fn run_data_entry(bytes: &[u8]) -> Result<Vec<PatchGroup>, Vec<Diagnostic>> {
    let imports = module_imports(bytes).map_err(|e| {
        vec![Diagnostic::simple(E_COMPILE_IMPORT, format!("cannot decode data entry: {e}"))]
    })?;
    let mut sandbox_diags = Vec::new();
    for (module, name) in &imports {
        if module != MODULE_ID {
            sandbox_diags.push(Diagnostic::simple(
                E_SANDBOX_IMPORT,
                format!("data entry may only use gtts:data; imported {module}/{name}"),
            ));
        }
    }
    if !sandbox_diags.is_empty() {
        return Err(sandbox_diags);
    }

    let mut vm = Vm::new();
    // The IMPORT opcode resolves `gtts:data` to a scope with that name; its
    // members resolve through the sandbox host's resolve_native.
    let _ = vm.store.new_scope(ScopeKind::Module, MODULE_ID, None);
    let module_id = vm
        .decode_and_load(bytes)
        .map_err(|e| vec![Diagnostic::simple(E_DATA_ENTRY_VM, format!("load: {}: {}", e.code(), e.message()))])?;
    let mut host = DataHost::new();
    let root_tid = vm
        .create_root_thread(module_id)
        .map_err(|e| vec![Diagnostic::simple(E_DATA_ENTRY_VM, format!("thread: {}: {}", e.code(), e.message()))])?;
    vm.run_thread(root_tid, &mut host)
        .map_err(|e| vec![Diagnostic::simple(E_DATA_ENTRY_VM, format!("init: {}: {}", e.code(), e.message()))])?;
    let value = vm
        .call_function_sync(&mut host, module_id, "main", None, &[])
        .map_err(|e| match e {
            VmError::Runtime(ref r) if r.code == "NO_FUNCTION" => {
                vec![Diagnostic::simple(E_DATA_ENTRY_RESULT, "data entry must export function main()")]
            }
            other => vec![Diagnostic::simple(E_DATA_ENTRY_VM, format!("main: {}: {}", other.code(), other.message()))],
        })?;

    let fields = read_fields_of(&value, &vm).ok_or_else(|| {
        vec![Diagnostic::simple(E_DATA_ENTRY_RESULT, "main() must return a typed result object")]
    })?;
    let ok = fields.iter().find(|(k, _)| k == "ok").map(|(_, v)| v.to_bool());
    match ok {
        Some(true) => Ok(host.finish()),
        Some(false) => {
            let code = fields
                .iter()
                .find(|(k, _)| k == "code")
                .and_then(|(_, v)| string_arg(v))
                .unwrap_or_else(|| "unknown".to_string());
            let message = fields
                .iter()
                .find(|(k, _)| k == "message")
                .and_then(|(_, v)| string_arg(v))
                .unwrap_or_else(|| "data entry returned an error result".to_string());
            Err(vec![Diagnostic::simple(
                E_DATA_ENTRY_ERROR,
                format!("data entry returned {code}: {message}"),
            )])
        }
        None => Err(vec![Diagnostic::simple(
            E_DATA_ENTRY_RESULT,
            "main() result object is missing boolean field 'ok'",
        )]),
    }
}

const E_COMPILE_IMPORT: &str = crate::json::E_COMPILE;
