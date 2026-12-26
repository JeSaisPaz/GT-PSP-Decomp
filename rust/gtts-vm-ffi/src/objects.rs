//! Object token helpers for the C ABI bridge (one stable token per VM object).

use gtts_vm::{canonical_graph, Object, ObjectStore, Value, Vm, VmError, VmResult};

use crate::abi::{object_kind_code, token_object, value_token, GttsObjectId};

pub fn require_object(token: GttsObjectId) -> VmResult<usize> {
    token_object(token).ok_or_else(|| VmError::runtime("BAD_OBJECT", "null object token"))
}

pub fn object_kind(store: &ObjectStore, token: GttsObjectId) -> VmResult<u32> {
    let id = require_object(token)?;
    let object = store.get(id)?;
    Ok(object_kind_code(object))
}

pub fn object_native_id(store: &ObjectStore, token: GttsObjectId) -> VmResult<(u32, bool)> {
    let id = require_object(token)?;
    match store.get(id)? {
        Object::Native { id, .. } => Ok((*id, false)),
        Object::BoundNative { id, .. } => Ok((*id, true)),
        _ => Err(VmError::runtime("NOT_NATIVE", "object is not a native value")),
    }
}

pub fn object_value(token: GttsObjectId) -> VmResult<Value> {
    let id = require_object(token)?;
    Ok(Value::Object(id))
}

pub fn token_for_object(id: usize) -> GttsObjectId {
    value_token(id)
}

pub fn graph_json(vm: &Vm, roots: &[Value]) -> String {
    canonical_graph(&vm.store, roots)
}

pub fn object_is_array(object: &Object) -> bool {
    matches!(object, Object::Array(_))
}
