//! Build-time `gtts:data` sandbox: compile a mod's data entry in gtts-vm with
//! only the gtts:data natives registered and collect record patches.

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
const FN_ADD_CAR: NativeId = 6;
const FN_ADD_MAKER: NativeId = 7;
const FN_ADD_DEALER: NativeId = 8;
const FN_SET_MODEL: NativeId = 9;

/// The save keeps a car's colours as 32 bytes (runtime/mod/tables/content.hpp).
const CAR_COLOURS: usize = 32;

/// The countries of the program's list (runtime/mod/tables/content.cpp).
const COUNTRIES: [&str; 12] = ["JP", "US", "GB", "DE", "FR", "IT", "AU", "KR", "BE", "NL", "SE", "ES"];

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

/// A car a new one is like: one of the game's, or `<mod id>:<car id>`.
fn valid_like(value: &str) -> bool {
    match gtcore::mod_cars::of_mod(value) {
        Some((of, car)) => gtcore::manifest::is_valid_mod_id(of) && valid_id(car, 32),
        None => valid_key(value),
    }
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

/// An id of a new car or brand: what the game's tables and picture names can hold.
fn valid_id(value: &str, most: usize) -> bool {
    !value.is_empty() && value.len() <= most && value.bytes().all(|c| c.is_ascii_lowercase() || c.is_ascii_digit() || c == b'_')
}

/// The engine sound of a car as JSON: maps, lists, texts and numbers.
fn engine_to_json(vm: &Vm, value: &Value, depth: usize) -> Result<serde_json::Value, String> {
    let Value::Object(id) = value else { return data_value_to_json(value) };
    if depth == 0 {
        return Err("it is nested too deep".to_string());
    }
    match vm.store.get(*id) {
        Ok(Object::Array(list)) => list.iter().map(|v| engine_to_json(vm, v, depth - 1)).collect(),
        Ok(Object::Map(entries)) => entries
            .iter()
            .filter(|(_, v)| !matches!(v, Value::Nil))
            .map(|(k, v)| {
                // A gear is a number where the author wrote one.
                let name = string_arg(k).or_else(|| data_value_to_json(k).ok().map(|k| k.to_string()));
                Ok((name.ok_or("a name is no text")?, engine_to_json(vm, v, depth - 1)?))
            })
            .collect(),
        Ok(Object::Instance(one)) => one
            .fields
            .iter()
            .filter(|(_, v)| !matches!(v, Value::Nil))
            .map(|(k, v)| Ok((k.clone(), engine_to_json(vm, v, depth - 1)?)))
            .collect(),
        _ => Err("it holds something that is no text, number, list or object".to_string()),
    }
}

fn png_file(value: &Value) -> Option<String> {
    string_arg(value).filter(|t| t.ends_with(".png") && !t.starts_with('/') && !t.contains("..") && !t.contains('\\'))
}

/// addCar's `colours` as the flat fields colourName0, colourRgb0, colourPicture0 and so on.
fn colour_fields(vm: &Vm, value: &Value, out: &mut BTreeMap<String, serde_json::Value>) -> Result<(), FieldsError> {
    let bad = |message: String| FieldsError::new("invalid_fields", message);
    let list = match value {
        Value::Object(id) => match vm.store.get(*id) {
            Ok(Object::Array(list)) if (1..=CAR_COLOURS).contains(&list.len()) => list,
            _ => return Err(bad(format!("colours must be a list of 1 to {CAR_COLOURS} colours"))),
        },
        _ => return Err(bad(format!("colours must be a list of 1 to {CAR_COLOURS} colours"))),
    };
    for (i, colour) in list.iter().enumerate() {
        let fields = read_fields_of(colour, vm).ok_or_else(|| bad(format!("colours[{i}] must be an object")))?;
        let (mut name, mut rgb) = (false, false);
        for (key, value) in fields {
            let (field, text) = match key.as_str() {
                _ if matches!(value, Value::Nil) => continue,
                "name" => match string_arg(&value) {
                    Some(t) if !t.is_empty() && t.len() <= 64 && !t.contains('\0') => {
                        name = true;
                        ("colourName", t)
                    }
                    _ => return Err(bad(format!("colours[{i}].name: a text of 1 to 64 bytes"))),
                },
                "colour" => match string_arg(&value) {
                    Some(t) if t.len() == 7 && t.starts_with('#') && t[1..].bytes().all(|b| b.is_ascii_hexdigit()) => {
                        rgb = true;
                        ("colourRgb", t)
                    }
                    _ => return Err(bad(format!("colours[{i}].colour must be #rrggbb"))),
                },
                "picture" => match png_file(&value) {
                    Some(t) => ("colourPicture", t),
                    None => return Err(bad(format!("colours[{i}].picture must be a .png file of the mod"))),
                },
                _ => return Err(bad(format!("colours[{i}]: unknown field {key}"))),
            };
            out.insert(format!("{field}{i}"), text.into());
        }
        if !name || !rgb {
            return Err(bad(format!("colours[{i}] needs a name and a colour")));
        }
    }
    Ok(())
}

/// gtts:data addCar(carId, like, change), setCarModel(carId, change), addMaker(makerId, maker), addToDealer(makerId,
/// change) as the row of a gt.content.v1 patch: its table, its id and flat fields ("tables" become "TABLE.field", a list of cars one text).
fn content_patch(
    vm: &Vm,
    id: NativeId,
    args: &[Value],
) -> Result<(&'static str, String, BTreeMap<String, serde_json::Value>), FieldsError> {
    let bad = |message: &str| Err(FieldsError::new("invalid_fields", message));
    let (table, id_length, count) = match id {
        FN_ADD_CAR => ("car", 32, 3),
        FN_SET_MODEL => ("model", 32, 2),
        FN_ADD_MAKER => ("maker", 24, 2),
        _ => ("dealer", 24, 2),
    };
    if args.len() != count {
        return bad("wrong number of arguments");
    }
    let row = match string_arg(&args[0]) {
        Some(r) if valid_id(&r, id_length) || (id == FN_ADD_DEALER && valid_chars(&r, 24, b"_")) => r,
        _ => return Err(FieldsError::new("invalid_row", format!("an id is 1 to {id_length} of a-z, 0-9 and _"))),
    };
    let Some(change) = read_fields_of(&args[count - 1], vm) else {
        return bad("the last argument must be an object");
    };
    let mut out = BTreeMap::new();
    if id == FN_ADD_CAR {
        match string_arg(&args[1]) {
            Some(like) if valid_like(&like) => out.insert("like".to_string(), serde_json::Value::String(like)),
            _ => return bad("like must be the id of a car of the game, or <mod id>:<car id> for one of another mod"),
        };
    }
    for (name, value) in change {
        let value = match (table, name.as_str(), &value) {
            (_, _, Value::Nil) => continue,
            ("car", "name", v) | ("maker", "name", v) => match string_arg(v) {
                Some(t) if !t.is_empty() && t.len() <= if table == "car" { 64 } else { 40 } && !t.contains('\0') => t.into(),
                _ => return bad("name: a text of 1 to 64 bytes for a car, 40 for a brand"),
            },
            ("car", "makerId", v) => match string_arg(v) {
                Some(t) if valid_chars(&t, 24, b"_") => t.into(),
                _ => return bad("makerId must be a brand id"),
            },
            ("car", "price", v) | ("car", "year", v) | ("dealer", "everyDays", v) => {
                let (low, high) = match name.as_str() {
                    "price" => (0, 100_000_000),
                    "year" => (1880, 2100),
                    _ => (1, 350),
                };
                match data_value_to_json(v).ok().and_then(|v| v.as_i64()) {
                    Some(n) if (low..=high).contains(&n) => n.into(),
                    _ => return bad(&format!("{name} must be a whole number from {low} to {high}")),
                }
            }
            // One text: the patch's values are flat.
            ("car" | "model", "engine", v) => {
                let engine = engine_to_json(vm, v, 6).map_err(|why| FieldsError::new("invalid_fields", format!("engine: {why}")))?;
                if let Err(why) = gtcore::engine::check(&engine) {
                    return bad(&format!("engine: {why}"));
                }
                engine.to_string().into()
            }
            ("car" | "model", "model", v) => match string_arg(v) {
                Some(t) if t.starts_with("cars/") && t.ends_with(".gtcar") && valid_chars(&t, 128, b"_-./") && !t.contains("..") => t.into(),
                _ => return bad("model must be a .gtcar file in the folder cars of the mod"),
            },
            ("car", "tables", v) => {
                let Some(tables) = read_fields_of(v, vm) else {
                    return bad("tables must be an object of tables, each an object of fields");
                };
                for (table_name, fields) in tables {
                    if !valid_table(&table_name) {
                        return bad(&format!("tables: invalid table name {table_name}"));
                    }
                    for (field, value) in parse_fields(vm, &fields)? {
                        out.insert(format!("{table_name}.{field}"), value);
                    }
                }
                continue;
            }
            ("car", "colours", v) => {
                colour_fields(vm, v, &mut out)?;
                continue;
            }
            ("maker", "country", v) => match string_arg(v) {
                Some(t) if COUNTRIES.contains(&t.as_str()) => t.into(),
                _ => return bad(&format!("country must be one of {}", COUNTRIES.join(", "))),
            },
            ("maker", "logo", v) => match png_file(v) {
                Some(t) => t.into(),
                None => return bad("logo must be a .png file of the mod"),
            },
            ("dealer", "cars", Value::Object(list)) => match vm.store.get(*list) {
                Ok(Object::Array(cars)) => {
                    let mut ids = Vec::new();
                    for car in cars {
                        match string_arg(car) {
                            Some(c) if valid_key(&c) => ids.push(c),
                            _ => return bad("cars must be a list of car ids"),
                        }
                    }
                    if ids.is_empty() {
                        return bad("cars must not be empty");
                    }
                    ids.join(",").into()
                }
                _ => return bad("cars must be a list of car ids"),
            },
            _ => return bad(&format!("unknown field {name}")),
        };
        out.insert(name, value);
    }
    let needed: &[&str] = match table {
        "car" => &["name"],
        "maker" => &["name", "country", "logo"],
        _ => &[],
    };
    if let Some(missing) = needed.iter().find(|n| !out.contains_key(**n)) {
        return bad(&format!("{missing} is missing"));
    }
    if table == "model" && out.is_empty() {
        return bad("nothing is changed: give engine or model");
    }
    // A dealer entry of the brand's own cars names no field.
    if out.is_empty() {
        out.insert("everyDays".to_string(), 2.into());
    }
    Ok((table, row, out))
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
            "addCar" => Some(FN_ADD_CAR),
            "setCarModel" => Some(FN_SET_MODEL),
            "addMaker" => Some(FN_ADD_MAKER),
            "addToDealer" => Some(FN_ADD_DEALER),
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
            FN_ADD_CAR | FN_SET_MODEL | FN_ADD_MAKER | FN_ADD_DEALER => Ok(match content_patch(vm, id, args) {
                Ok((table, row, fields)) => {
                    let op = PatchOp { op: "upsert".to_string(), row: Some(row), key: None, fields: Some(fields), element: None, value: None };
                    self.push("gt.content.v1", table.to_string(), op);
                    result_ok(vm)
                }
                Err(e) => result_err(vm, e.code, e.message),
            }),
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

/// What is wrong with the recordings the engines in `patches` name.
pub fn check_engines(mod_root: &std::path::Path, file: &str, patches: &[PatchGroup]) -> Vec<Diagnostic> {
    let ops = patches.iter().filter(|g| g.format == "gt.content.v1").flat_map(|g| &g.ops);
    ops.filter_map(|op| {
        let engine = serde_json::from_str(op.fields.as_ref()?.get("engine")?.as_str()?).ok()?;
        let recordings = gtcore::engine::check(&engine).ok()?;
        let why = gtcore::engine::check_files(&recordings, |path| std::fs::read(mod_root.join(path)).ok()).err()?;
        let car = op.row.as_deref().unwrap_or_default();
        Some(Diagnostic::simple(crate::json::E_SOUND, format!("the engine of {car}: {why}")).with_file(file, None, None))
    })
    .collect()
}

fn vm_fault(file: &str, part: &str, e: &VmError) -> Diagnostic {
    let line = if let VmError::Runtime(r) = e { r.line } else { None };
    Diagnostic::simple(E_DATA_ENTRY_VM, format!("{part}: {}: {}", e.code(), e.message())).with_file(file, line, None)
}

/// Execute a compiled data-entry module (exported `main`) in the sandbox.
/// Rejects imports of any module other than `gtts:data`.
pub fn run_data_entry(file: &str, bytes: &[u8]) -> Result<Vec<PatchGroup>, Vec<Diagnostic>> {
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
        .map_err(|e| vec![vm_fault(file, "init", &e)])?;
    let value = vm
        .call_function_sync(&mut host, module_id, "main", None, &[])
        .map_err(|e| match e {
            VmError::Runtime(ref r) if r.code == "NO_FUNCTION" => {
                vec![Diagnostic::simple(E_DATA_ENTRY_RESULT, "data entry must export function main()")]
            }
            other => vec![vm_fault(file, "main", &other)],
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
