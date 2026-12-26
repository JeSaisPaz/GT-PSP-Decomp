//! Object store: arrays, maps, scopes/classes, instances, functions, methods, natives and weak handles.
//! The game's HObject/HArray/HMapArray/HModule/HClass/HFunction/HMethod/HValue model reduced to safe
//! handles; identity is the handle id and objects alias on assignment.

use std::collections::{HashMap, HashSet};
use std::rc::Rc;

use crate::error::{VmError, VmResult};
use crate::frame::Code;
use crate::value::{NativeId, ObjId, Value};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum ScopeKind {
    Root,
    Module,
    Class,
}

#[derive(Debug, Clone)]
pub struct ScopeObj {
    pub kind: ScopeKind,
    pub name: String,
    pub members: Vec<(String, Value)>,
    pub parent: Option<ObjId>,
    pub bases: Vec<ObjId>,
    /// Attribute names declared in a class body (compiler `ATTRIBUTE_DEFINE`),
    /// in declaration order. Instance construction copies only these defaults;
    /// statics and methods stay on the class scope.
    pub attributes: Vec<String>,
    /// True for class scopes created by `CLASS_DEFINE` (compiler bytecode). False
    /// for host/test-created scopes, which retain the legacy field-copy fallback.
    pub track_attributes: bool,
}

#[derive(Debug, Clone)]
pub struct InstanceObj {
    pub class: Option<ObjId>,
    pub class_name: Option<String>,
    pub fields: Vec<(String, Value)>,
}

#[derive(Debug, Clone)]
pub struct FunctionObj {
    pub code: Rc<Code>,
    pub name: Option<String>,
    pub is_method: bool,
}

#[derive(Debug, Clone)]
pub struct WeakHandle {
    pub target: ObjId,
}

#[derive(Debug, Clone)]
pub enum Object {
    Array(Vec<Value>),
    Iterator { items: Vec<Value>, next: usize, current: Option<Value> },
    Map(Vec<(Value, Value)>),
    Scope(ScopeObj),
    Instance(InstanceObj),
    Function(FunctionObj),
    BoundMethod { receiver: Value, function: ObjId },
    BoundNative { receiver: Value, id: NativeId, name: String },
    Builtin { name: String, receiver: Option<Box<Value>> },
    Native { id: NativeId, name: String },
    ElementPair { target: Value, key: Value },
    Weak(WeakHandle),
}

pub const DEFAULT_MAX_OBJECTS: usize = 1_000_000;
pub const DEFAULT_MAX_BYTES: usize = 16 * 1024 * 1024;
const OBJECT_OVERHEAD_BYTES: usize = 64;

#[derive(Debug, Clone)]
pub struct ObjectSlot {
    pub object: Option<Object>,
    pub strong: u32,
    pub weak: u32,
    pub alive: bool,
    pub bytes: usize,
}

#[derive(Debug, Clone)]
pub struct ObjectStore {
    slots: Vec<ObjectSlot>,
    scope_index: HashMap<String, Vec<ObjId>>,
    max_objects: usize,
    max_bytes: usize,
    bytes_used: usize,
    native_cache: HashMap<(NativeId, String), ObjId>,
}

impl Default for ObjectStore {
    fn default() -> Self {
        ObjectStore::new()
    }
}

impl ObjectStore {
    pub fn new() -> Self {
        ObjectStore {
            slots: Vec::new(),
            scope_index: HashMap::new(),
            max_objects: DEFAULT_MAX_OBJECTS,
            max_bytes: DEFAULT_MAX_BYTES,
            bytes_used: 0,
            native_cache: HashMap::new(),
        }
    }

    pub fn set_quotas(&mut self, max_objects: usize, max_bytes: usize) {
        self.max_objects = max_objects;
        self.max_bytes = max_bytes;
    }

    pub fn max_objects(&self) -> usize {
        self.max_objects
    }

    pub fn max_bytes(&self) -> usize {
        self.max_bytes
    }

    pub fn bytes_used(&self) -> usize {
        self.bytes_used
    }

    pub fn len(&self) -> usize {
        self.slots.len()
    }

    pub fn is_empty(&self) -> bool {
        self.slots.is_empty()
    }

    fn value_payload_bytes(value: &Value) -> usize {
        match value {
            Value::String(s) | Value::Symbol(s) | Value::Exception(s) => s.len(),
            Value::Void { source, .. } => source.len(),
            _ => 0,
        }
    }

    fn object_size(object: &Object) -> usize {
        let base = OBJECT_OVERHEAD_BYTES;
        let values = |items: &[Value]| {
            items.len() * std::mem::size_of::<Value>()
                + items.iter().map(Self::value_payload_bytes).sum::<usize>()
        };
        match object {
            Object::Array(items) => base + values(items),
            Object::Iterator { items, .. } => base + values(items),
            Object::Map(entries) => {
                base + entries.len() * std::mem::size_of::<(Value, Value)>()
                    + entries
                        .iter()
                        .map(|(k, v)| Self::value_payload_bytes(k) + Self::value_payload_bytes(v))
                        .sum::<usize>()
            }
            Object::Scope(scope) => {
                base + scope.name.len()
                    + scope.members.iter().map(|(n, v)| n.len() + std::mem::size_of::<Value>() + Self::value_payload_bytes(v)).sum::<usize>()
                    + scope.bases.len() * std::mem::size_of::<ObjId>()
                    + scope.attributes.len() * std::mem::size_of::<String>()
                    + scope.attributes.iter().map(|n| n.len()).sum::<usize>()
            }
            Object::Instance(inst) => {
                base + inst.class_name.as_ref().map_or(0, |s| s.len())
                    + inst.fields.iter().map(|(n, v)| n.len() + std::mem::size_of::<Value>() + Self::value_payload_bytes(v)).sum::<usize>()
            }
            Object::Function(func) => base + func.name.as_ref().map_or(0, |s| s.len()),
            Object::BoundMethod { .. } => base + std::mem::size_of::<Value>(),
            Object::BoundNative { name, .. } => base + name.len() + std::mem::size_of::<Value>(),
            Object::Builtin { name, .. } => base + name.len() + std::mem::size_of::<Value>(),
            Object::Native { name, .. } => base + name.len(),
            Object::ElementPair { .. } => base + 2 * std::mem::size_of::<Value>(),
            Object::Weak(_) => base,
        }
    }

    fn alloc(&mut self, object: Object) -> VmResult<ObjId> {
        if self.slots.len() >= self.max_objects {
            return Err(VmError::runtime(
                "OUT_OF_MEMORY",
                format!("object quota exceeded ({} objects)", self.max_objects),
            ));
        }
        let bytes = Self::object_size(&object);
        if self.bytes_used.saturating_add(bytes) > self.max_bytes {
            return Err(VmError::runtime(
                "OUT_OF_MEMORY",
                format!("object byte quota exceeded ({} bytes)", self.max_bytes),
            ));
        }
        let id = self.slots.len();
        self.slots.push(ObjectSlot { object: Some(object), strong: 1, weak: 0, alive: true, bytes });
        self.bytes_used = self.bytes_used.saturating_add(bytes);
        Ok(id)
    }

    pub(crate) fn alloc_initial(&mut self, object: Object) -> ObjId {
        let bytes = Self::object_size(&object);
        let id = self.slots.len();
        self.slots.push(ObjectSlot { object: Some(object), strong: 1, weak: 0, alive: true, bytes });
        self.bytes_used = self.bytes_used.saturating_add(bytes);
        id
    }

    fn charge_object_growth(&mut self, id: ObjId, additional: usize) -> VmResult<()> {
        self.adjust_object_bytes(id, additional as isize)
    }

    fn adjust_object_bytes(&mut self, id: ObjId, delta: isize) -> VmResult<()> {
        if delta > 0 && self.bytes_used.saturating_add(delta as usize) > self.max_bytes {
            return Err(VmError::runtime(
                "OUT_OF_MEMORY",
                format!("object byte quota exceeded ({} bytes)", self.max_bytes),
            ));
        }
        if let Some(slot) = self.slots.get_mut(id) {
            if delta >= 0 {
                slot.bytes = slot.bytes.saturating_add(delta as usize);
                self.bytes_used = self.bytes_used.saturating_add(delta as usize);
            } else {
                let decrease = (-delta) as usize;
                let applied = decrease.min(slot.bytes);
                slot.bytes -= applied;
                self.bytes_used = self.bytes_used.saturating_sub(applied);
            }
        }
        Ok(())
    }

    fn value_bytes_delta(old: Option<&Value>, new: &Value) -> isize {
        Self::value_payload_bytes(new) as isize
            - old.map(Self::value_payload_bytes).unwrap_or(0) as isize
    }

    pub fn get(&self, id: ObjId) -> VmResult<&Object> {
        self.slots
            .get(id)
            .filter(|s| s.alive)
            .and_then(|s| s.object.as_ref())
            .ok_or_else(|| VmError::runtime("BAD_OBJECT", format!("object {} is not alive", id)))
    }

    pub fn get_mut(&mut self, id: ObjId) -> VmResult<&mut Object> {
        self.slots
            .get_mut(id)
            .filter(|s| s.alive)
            .and_then(|s| s.object.as_mut())
            .ok_or_else(|| VmError::runtime("BAD_OBJECT", format!("object {} is not alive", id)))
    }

    pub fn kind_name(&self, id: ObjId) -> &'static str {
        match self.get(id) {
            Ok(Object::Array(_)) => "array",
            Ok(Object::Iterator { .. }) => "iterator",
            Ok(Object::Map(_)) => "map",
            Ok(Object::Scope(s)) => match s.kind {
                ScopeKind::Root => "root",
                ScopeKind::Module => "module",
                ScopeKind::Class => "class",
            },
            Ok(Object::Instance(_)) => "object",
            Ok(Object::Function(_)) => "closure",
            Ok(Object::BoundMethod { .. }) => "method",
            Ok(Object::BoundNative { .. }) => "native",
            Ok(Object::Builtin { .. }) => "native",
            Ok(Object::Native { .. }) => "native",
            Ok(Object::ElementPair { .. }) => "pair",
            Ok(Object::Weak(_)) => "weak",
            Err(_) => "dead",
        }
    }

    // --- reference counting / weak lifetimes (explicit; tested in tests/objects.rs) ---

    pub fn retain(&mut self, id: ObjId) {
        if let Some(slot) = self.slots.get_mut(id) {
            if slot.alive {
                slot.strong = slot.strong.saturating_add(1);
            }
        }
    }

    /// Release one strong reference. When the count reaches zero the object is disposed and weak
    /// handles no longer upgrade; true is returned when disposal happened.
    pub fn release(&mut self, id: ObjId) -> bool {
        if let Some(slot) = self.slots.get_mut(id) {
            if slot.alive {
                if slot.strong > 0 {
                    slot.strong -= 1;
                }
                if slot.strong == 0 {
                    slot.alive = false;
                    slot.object = None;
                    let bytes = slot.bytes;
                    slot.bytes = 0;
                    self.bytes_used = self.bytes_used.saturating_sub(bytes);
                    return true;
                }
            }
        }
        false
    }

    pub fn strong_count(&self, id: ObjId) -> u32 {
        self.slots.get(id).map(|s| s.strong).unwrap_or(0)
    }

    pub fn weak_count(&self, id: ObjId) -> u32 {
        self.slots.get(id).map(|s| s.weak).unwrap_or(0)
    }

    pub fn make_weak(&mut self, target: ObjId) -> VmResult<ObjId> {
        if let Some(slot) = self.slots.get_mut(target) {
            slot.weak = slot.weak.saturating_add(1);
        }
        self.alloc(Object::Weak(WeakHandle { target }))
    }

    pub fn weak_target(&self, weak_id: ObjId) -> Option<ObjId> {
        match self.get(weak_id) {
            Ok(Object::Weak(handle)) => Some(handle.target),
            _ => None,
        }
    }

    pub fn weak_upgrade(&self, weak_id: ObjId) -> Option<ObjId> {
        let target = self.weak_target(weak_id)?;
        let slot = self.slots.get(target)?;
        if slot.alive && slot.strong > 0 {
            Some(target)
        } else {
            None
        }
    }

    // --- constructors ---

    pub fn new_array(&mut self, items: Vec<Value>) -> VmResult<ObjId> {
        self.alloc(Object::Array(items))
    }

    pub fn new_iterator(&mut self, items: Vec<Value>) -> VmResult<ObjId> {
        self.alloc(Object::Iterator { items, next: 0, current: None })
    }

    pub fn new_map(&mut self) -> VmResult<ObjId> {
        self.alloc(Object::Map(Vec::new()))
    }

    pub fn new_scope(&mut self, kind: ScopeKind, name: impl Into<String>, parent: Option<ObjId>) -> VmResult<ObjId> {
        let name = name.into();
        let id = self.alloc(Object::Scope(ScopeObj {
            kind,
            name: name.clone(),
            members: Vec::new(),
            parent,
            bases: Vec::new(),
            attributes: Vec::new(),
            track_attributes: false,
        }))?;
        self.scope_index.entry(name).or_default().push(id);
        Ok(id)
    }

    /// Find a live scope by name in allocation order (used for module lookup
    /// without scanning every object in the store).
    pub fn find_scope_by_name(&self, name: &str) -> Option<ObjId> {
        let ids = self.scope_index.get(name)?;
        for id in ids {
            if let Some(slot) = self.slots.get(*id) {
                if slot.alive {
                    if let Some(Object::Scope(s)) = &slot.object {
                        if s.name == name {
                            return Some(*id);
                        }
                    }
                }
            }
        }
        None
    }

    pub fn new_instance(&mut self, class: Option<ObjId>, class_name: Option<String>, fields: Vec<(String, Value)>) -> VmResult<ObjId> {
        self.alloc(Object::Instance(InstanceObj { class, class_name, fields }))
    }

    pub fn new_function(&mut self, code: Rc<Code>, name: Option<String>, is_method: bool) -> VmResult<ObjId> {
        self.alloc(Object::Function(FunctionObj { code, name, is_method }))
    }

    pub fn new_bound_method(&mut self, receiver: Value, function: ObjId) -> VmResult<ObjId> {
        self.alloc(Object::BoundMethod { receiver, function })
    }

    pub fn new_bound_native(&mut self, receiver: Value, id: NativeId, name: impl Into<String>) -> VmResult<ObjId> {
        self.alloc(Object::BoundNative { receiver, id, name: name.into() })
    }

    pub fn new_builtin(&mut self, name: impl Into<String>, receiver: Option<Value>) -> VmResult<ObjId> {
        self.alloc(Object::Builtin { name: name.into(), receiver: receiver.map(Box::new) })
    }

    pub fn new_native(&mut self, id: NativeId, name: impl Into<String>) -> VmResult<ObjId> {
        self.alloc(Object::Native { id, name: name.into() })
    }

    /// Resolve a native object for a resolved native id+name, reusing the same
    /// VM object across repeated evaluations so hot native-call loops do not
    /// allocate a wrapper object per instruction.
    pub fn native_object(&mut self, id: NativeId, name: &str) -> VmResult<ObjId> {
        let key = (id, name.to_string());
        if let Some(existing) = self.native_cache.get(&key).copied() {
            if self.slots.get(existing).map(|s| s.alive).unwrap_or(false) {
                return Ok(existing);
            }
        }
        let obj = self.new_native(id, name)?;
        self.native_cache.insert(key, obj);
        Ok(obj)
    }

    pub fn new_element_pair(&mut self, target: Value, key: Value) -> VmResult<ObjId> {
        self.alloc(Object::ElementPair { target, key })
    }

    // --- arrays and maps ---

    pub fn array_len(&self, id: ObjId) -> VmResult<usize> {
        match self.get(id)? {
            Object::Array(items) => Ok(items.len()),
            _ => Err(VmError::runtime("TYPE_ERROR", "value is not an array")),
        }
    }

    pub fn array_get(&self, id: ObjId, index: usize) -> VmResult<Value> {
        match self.get(id)? {
            Object::Array(items) => Ok(items.get(index).cloned().unwrap_or(Value::Nil)),
            _ => Err(VmError::runtime("TYPE_ERROR", "value is not an array")),
        }
    }

    pub const MAX_ARRAY_LEN: usize = 1_048_576;

    pub fn array_set(&mut self, id: ObjId, index: usize, value: Value) -> VmResult<()> {
        if index >= Self::MAX_ARRAY_LEN {
            return Err(VmError::runtime(
                "BAD_INDEX",
                format!("array index {} exceeds limit {}", index, Self::MAX_ARRAY_LEN),
            ));
        }
        let (old_len, old_value_weight) = match self.get(id)? {
            Object::Array(items) => (
                items.len(),
                if index < items.len() { Self::value_payload_bytes(&items[index]) } else { 0 },
            ),
            _ => return Err(VmError::runtime("TYPE_ERROR", "value is not an array")),
        };
        let new_weight = Self::value_payload_bytes(&value);
        let delta = if index >= old_len {
            let new_len = index + 1;
            let additional = new_len - old_len;
            additional.saturating_mul(std::mem::size_of::<Value>()) as isize + new_weight as isize
        } else {
            new_weight as isize - old_value_weight as isize
        };
        self.adjust_object_bytes(id, delta)?;
        if index >= old_len {
            let additional = (index + 1) - old_len;
            let reserved = match self.get_mut(id)? {
                Object::Array(items) => items.try_reserve(additional).is_ok(),
                _ => false,
            };
            if !reserved {
                self.adjust_object_bytes(id, -delta)?;
                return Err(VmError::runtime(
                    "OUT_OF_MEMORY",
                    format!("cannot grow array to {}", index + 1),
                ));
            }
        }
        match self.get_mut(id)? {
            Object::Array(items) => {
                if index >= items.len() {
                    let new_len = index + 1;
                    items.resize(new_len, Value::Nil);
                }
                items[index] = value;
                Ok(())
            }
            _ => Err(VmError::runtime("TYPE_ERROR", "value is not an array")),
        }
    }

    pub fn array_push(&mut self, id: ObjId, value: Value) -> VmResult<()> {
        match self.get_mut(id)? {
            Object::Array(_) => {}
            _ => return Err(VmError::runtime("TYPE_ERROR", "value is not an array")),
        }
        self.charge_object_growth(
            id,
            std::mem::size_of::<Value>() + Self::value_payload_bytes(&value),
        )?;
        match self.get_mut(id)? {
            Object::Array(items) => {
                items.push(value);
                Ok(())
            }
            _ => Err(VmError::runtime("TYPE_ERROR", "value is not an array")),
        }
    }

    pub fn map_len(&self, id: ObjId) -> VmResult<usize> {
        match self.get(id)? {
            Object::Map(entries) => Ok(entries.len()),
            _ => Err(VmError::runtime("TYPE_ERROR", "value is not a map")),
        }
    }

    pub fn map_get(&self, id: ObjId, key: &Value) -> VmResult<Option<Value>> {
        match self.get(id)? {
            Object::Map(entries) => Ok(entries
                .iter()
                .find(|(k, _)| map_key_equal(k, key))
                .map(|(_, v)| v.clone())),
            _ => Err(VmError::runtime("TYPE_ERROR", "value is not a map")),
        }
    }

    pub fn map_insert(&mut self, id: ObjId, key: Value, value: Value) -> VmResult<()> {
        let existing_old = match self.get(id)? {
            Object::Map(entries) => entries
                .iter()
                .find(|(k, _)| map_key_equal(k, &key))
                .map(|(_, v)| v.clone()),
            _ => return Err(VmError::runtime("TYPE_ERROR", "value is not a map")),
        };
        let delta = match existing_old {
            Some(old_value) => Self::value_bytes_delta(Some(&old_value), &value),
            None => (std::mem::size_of::<(Value, Value)>()
                + Self::value_payload_bytes(&key)
                + Self::value_payload_bytes(&value)) as isize,
        };
        self.adjust_object_bytes(id, delta)?;
        match self.get_mut(id)? {
            Object::Map(entries) => {
                if let Some(entry) = entries.iter_mut().find(|(k, _)| map_key_equal(k, &key)) {
                    entry.1 = value;
                } else {
                    entries.push((key, value));
                }
                Ok(())
            }
            _ => Err(VmError::runtime("TYPE_ERROR", "value is not a map")),
        }
    }

    // --- element access (ELEMENT_EVAL / ELEMENT_PUSH) ---

    pub fn element_get(&self, target: &Value, key: &Value) -> VmResult<Value> {
        match target {
            Value::Object(id) => match self.get(*id)? {
                Object::Array(items) => {
                    if key.is_nil() {
                        return Err(VmError::assert_fault("HObject"));
                    }
                    let idx = key.as_int();
                    if idx < 0 {
                        Ok(Value::Nil)
                    } else {
                        Ok(items.get(idx as usize).cloned().unwrap_or(Value::Nil))
                    }
                }
                Object::Map(entries) => Ok(entries
                    .iter()
                    .find(|(k, _)| map_key_equal(k, key))
                    .map(|(_, v)| v.clone())
                    .unwrap_or(Value::Nil)),
                Object::Scope(s) => {
                    let name = key.scalar_text();
                    Ok(s.members
                        .iter()
                        .find(|(k, _)| k == &name)
                        .map(|(_, v)| v.clone())
                        .unwrap_or(Value::Nil))
                }
                Object::Instance(inst) => {
                    let name = key.scalar_text();
                    Ok(inst
                        .fields
                        .iter()
                        .find(|(k, _)| k == &name)
                        .map(|(_, v)| v.clone())
                        .unwrap_or(Value::Nil))
                }
                // Every non-container holder shares the base HValue element_get:
                // it initializes `out` empty (nil) and ignores the index/key.
                Object::Native { .. } | Object::Builtin { .. } | Object::Function(_)
                | Object::BoundMethod { .. } | Object::BoundNative { .. } | Object::Iterator { .. }
                | Object::Weak(_) => Ok(Value::Nil),
                _ => Ok(Value::Nil),
            },
            Value::String(s) => {
                let idx = key.as_int();
                if idx < 0 {
                    Ok(Value::Nil)
                } else {
                    Ok(s.chars()
                        .nth(idx as usize)
                        .map(|c| Value::String(c.to_string()))
                        .unwrap_or(Value::Nil))
                }
            }
            Value::Nil => Err(VmError::assert_fault("HObject")),
            // HInt/HFloat/HBool/HDouble/... inherit the base HValue element_get
            // (0x272b88): it writes an empty holder and returns nil.
            _ => Ok(Value::Nil),
        }
    }

    pub fn element_set(&mut self, target: &Value, key: &Value, value: Value) -> VmResult<()> {
        match target {
            Value::Object(id) => match self.get(*id)? {
                Object::Array(_) => {
                    let idx = key.as_int();
                    if idx < 0 {
                        return Err(VmError::runtime("BAD_INDEX", "negative array index"));
                    }
                    self.array_set(*id, idx as usize, value)
                }
                Object::Map(_) => self.map_insert(*id, key.clone(), value),
                Object::Instance(_) | Object::Scope(_) => {
                    // String keys on objects/modules behave as fields (HMapArray compatibility).
                    let name = key.scalar_text();
                    self.set_attr(*id, &name, value)
                }
                _ => Err(VmError::runtime("TYPE_ERROR", "element assignment on non-array/map object")),
            },
            Value::Nil => Err(VmError::assert_fault("HObject")),
            _ => Err(VmError::runtime("TYPE_ERROR", "element assignment on scalar")),
        }
    }

    // --- scopes, attributes and members ---

    pub fn scope_member(&self, scope: ObjId, name: &str) -> Option<Value> {
        match self.get(scope).ok()? {
            Object::Scope(s) => s
                .members
                .iter()
                .find(|(k, _)| k == name)
                .map(|(_, v)| v.clone()),
            _ => None,
        }
    }

    pub fn scope_member_mut(&mut self, scope: ObjId, name: &str) -> Option<&mut Value> {
        match self.get_mut(scope).ok()? {
            Object::Scope(s) => s.members.iter_mut().find(|(k, _)| k == name).map(|(_, v)| v),
            _ => None,
        }
    }

    pub fn define_scope_member(&mut self, scope: ObjId, name: &str, value: Value) -> VmResult<()> {
        let (is_new, old_value) = match self.get(scope)? {
            Object::Scope(s) => match s.members.iter().find(|(k, _)| k == name) {
                Some((_, v)) => (false, Some(v.clone())),
                None => (true, None),
            },
            Object::Instance(inst) => match inst.fields.iter().find(|(k, _)| k == name) {
                Some((_, v)) => (false, Some(v.clone())),
                None => (true, None),
            },
            _ => (false, None),
        };
        let delta = if is_new {
            (name.len() + std::mem::size_of::<Value>() + Self::value_payload_bytes(&value)) as isize
        } else {
            Self::value_bytes_delta(old_value.as_ref(), &value)
        };
        self.adjust_object_bytes(scope, delta)?;
        match self.get_mut(scope)? {
            Object::Scope(s) => {
                if let Some(slot) = s.members.iter_mut().find(|(k, _)| k == name) {
                    slot.1 = value;
                } else {
                    s.members.push((name.to_string(), value));
                }
                Ok(())
            }
            Object::Instance(inst) => {
                if let Some(slot) = inst.fields.iter_mut().find(|(k, _)| k == name) {
                    slot.1 = value;
                } else {
                    inst.fields.push((name.to_string(), value));
                }
                Ok(())
            }
            _ => Err(VmError::runtime("TYPE_ERROR", "attribute define on non-scope object")),
        }
    }

    /// Define a class attribute declaration default: stores the member value and,
    /// on a compiler-tracked class scope, records the attribute name so instance
    /// construction copies it without copying statics.
    pub fn define_attribute(&mut self, scope: ObjId, name: &str, value: Value) -> VmResult<()> {
        let track = match self.get(scope)? {
            Object::Scope(s) if s.kind == ScopeKind::Class && s.track_attributes => true,
            _ => false,
        };
        self.define_scope_member(scope, name, value)?;
        if track {
            let already = match self.get(scope)? {
                Object::Scope(s) => s.attributes.iter().any(|n| n == name),
                _ => true,
            };
            if !already {
                let delta = (name.len() + std::mem::size_of::<String>()) as isize;
                self.adjust_object_bytes(scope, delta)?;
                if let Object::Scope(s) = self.get_mut(scope)? {
                    s.attributes.push(name.to_string());
                }
            }
        }
        Ok(())
    }

    pub fn remove_scope_member(&mut self, scope: ObjId, name: &str) -> VmResult<()> {
        match self.get_mut(scope)? {
            Object::Scope(s) => {
                s.members.retain(|(k, _)| k != name);
                Ok(())
            }
            Object::Instance(inst) => {
                inst.fields.retain(|(k, _)| k != name);
                Ok(())
            }
            _ => Err(VmError::runtime("TYPE_ERROR", "attribute undef on non-scope object")),
        }
    }

    /// Look up a name in a scope, its bases and parent chain (used by variable chains).
    pub fn lookup_scope_chain(&self, scope: ObjId, name: &str) -> Option<(ObjId, Value)> {
        let mut current = Some(scope);
        let mut guard = 0usize;
        while let Some(id) = current {
            guard += 1;
            if guard > 10_000 {
                break;
            }
            match self.get(id).ok()? {
                Object::Scope(s) => {
                    if let Some((_, v)) = s.members.iter().find(|(k, _)| k == name) {
                        return Some((id, v.clone()));
                    }
                    for base in &s.bases {
                        if let Some(found) = self.find_in_scope_tree(*base, name) {
                            return Some(found);
                        }
                    }
                    current = s.parent;
                }
                Object::Instance(inst) => {
                    if let Some((_, v)) = inst.fields.iter().find(|(k, _)| k == name) {
                        return Some((id, v.clone()));
                    }
                    if let Some(class) = inst.class {
                        return self.find_in_scope_tree(class, name);
                    }
                    current = None;
                }
                _ => current = None,
            }
        }
        None
    }

    fn find_in_scope_tree(&self, scope: ObjId, name: &str) -> Option<(ObjId, Value)> {
        match self.get(scope).ok()? {
            Object::Scope(s) => {
                if let Some((_, v)) = s.members.iter().find(|(k, _)| k == name) {
                    return Some((scope, v.clone()));
                }
                for base in &s.bases {
                    if let Some(found) = self.find_in_scope_tree(*base, name) {
                        return Some(found);
                    }
                }
                None
            }
            _ => None,
        }
    }

    /// Read an attribute/field/member on an object (before method binding / builtins).
    pub fn raw_attr(&self, id: ObjId, name: &str) -> VmResult<Option<Value>> {
        match self.get(id)? {
            Object::Scope(s) => {
                if let Some((_, v)) = s.members.iter().find(|(k, _)| k == name) {
                    return Ok(Some(v.clone()));
                }
                for base in &s.bases {
                    if let Some((_, v)) = self.find_in_scope_tree(*base, name) {
                        return Ok(Some(v));
                    }
                }
                Ok(None)
            }
            Object::Instance(inst) => {
                if let Some((_, v)) = inst.fields.iter().find(|(k, _)| k == name) {
                    return Ok(Some(v.clone()));
                }
                if let Some(class) = inst.class {
                    if let Some((_, v)) = self.find_in_scope_tree(class, name) {
                        return Ok(Some(v));
                    }
                }
                Ok(None)
            }
            other => {
                let _ = other;
                Ok(None)
            }
        }
    }

    pub fn set_attr(&mut self, id: ObjId, name: &str, value: Value) -> VmResult<()> {
        match self.get(id)? {
            Object::Scope(_) | Object::Instance(_) => self.define_scope_member(id, name, value),
            _ => Err(VmError::runtime("TYPE_ERROR", "attribute assignment on non-object")),
        }
    }

    pub fn display_value(&self, value: &Value) -> String {
        let mut visited = HashSet::new();
        self.display_value_inner(value, &mut visited, 0)
    }

    fn display_value_inner(&self, value: &Value, visited: &mut HashSet<ObjId>, depth: usize) -> String {
        const MAX_FORMAT_DEPTH: usize = 64;
        if depth > MAX_FORMAT_DEPTH {
            return "[depth]".to_string();
        }
        match value {
            Value::Object(id) => {
                if !visited.insert(*id) {
                    return "[cycle]".to_string();
                }
                let rendered = match self.get(*id) {
                    Ok(Object::Array(items)) => {
                        let parts: Vec<String> = items
                            .iter()
                            .map(|v| self.display_value_inner(v, visited, depth + 1))
                            .collect();
                        format!("[{}]", parts.join(","))
                    }
                    Ok(Object::Iterator { current, .. }) => current
                        .as_ref()
                        .map(|v| self.display_value_inner(v, visited, depth + 1))
                        .unwrap_or_default(),
                    Ok(Object::Map(entries)) => {
                        let parts: Vec<String> = entries
                            .iter()
                            .map(|(k, v)| {
                                format!(
                                    "{}:{}",
                                    self.display_value_inner(k, visited, depth + 1),
                                    self.display_value_inner(v, visited, depth + 1)
                                )
                            })
                            .collect();
                        format!("{{{}}}", parts.join(","))
                    }
                    Ok(Object::Scope(s)) => format!("scope:{}", s.name),
                    Ok(Object::Instance(inst)) => {
                        format!("object:{}", inst.class_name.clone().unwrap_or_default())
                    }
                    Ok(Object::Function(_)) => "function".to_string(),
                    Ok(Object::BoundMethod { .. }) => "method".to_string(),
                    Ok(Object::BoundNative { name, .. }) => format!("native:{}", name),
                    Ok(Object::Builtin { name, .. }) => format!("builtin:{}", name),
                    Ok(Object::Native { name, .. }) => format!("native:{}", name),
                    Ok(Object::ElementPair { .. }) => "pair".to_string(),
                    Ok(Object::Weak(_)) => "weak".to_string(),
                    Err(_) => "dead".to_string(),
                };
                visited.remove(id);
                rendered
            }
            other => other.scalar_text(),
        }
    }
}

fn map_key_equal(a: &Value, b: &Value) -> bool {
    match (a, b) {
        (Value::String(x), Value::String(y)) => x == y,
        (Value::Symbol(x), Value::Symbol(y)) => x == y,
        (Value::String(x), Value::Symbol(y)) | (Value::Symbol(x), Value::String(y)) => x == y,
        (Value::Int(x), Value::Int(y)) => x == y,
        (Value::UInt(x), Value::UInt(y)) => x == y,
        (Value::Long(x), Value::Long(y)) => x == y,
        (Value::ULong(x), Value::ULong(y)) => x == y,
        (Value::Float(x), Value::Float(y)) => x == y,
        (Value::Double(x), Value::Double(y)) => x == y,
        (Value::Bool(x), Value::Bool(y)) => x == y,
        (Value::Object(x), Value::Object(y)) => x == y,
        (Value::Nil, Value::Nil) => true,
        _ => {
            let numeric = |v: &Value| {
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
            };
            numeric(a) && numeric(b) && a.as_double() == b.as_double()
        }
    }
}
