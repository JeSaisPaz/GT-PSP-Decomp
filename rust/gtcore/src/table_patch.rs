//! Table patch files (`patches/**/*.json`, `build/patches/patches.json`) as far as they can be
//! judged without the game's tables: the rules of `runtime/mod/tables`, which refuses to start the
//! game over a patch that breaks one. The values themselves are not kept.

use std::fmt;
use std::marker::PhantomData;

use serde::Deserialize;
use serde::de::value::MapAccessDeserializer;
use serde::de::{Deserializer, IgnoredAny, MapAccess, SeqAccess, Visitor};

/// The most rows one mod may change. The game's largest table has fewer, and each row costs the
/// start of the game a pass over its table.
pub const MAX_ROWS: usize = 10_000;
/// Every group, row and value list in a file opens a bracket, so this bounds what reading it costs.
const MAX_BRACKETS: usize = 5 * MAX_ROWS;

/// A JSON value reduced to what decides whether a patch is well formed.
#[derive(Debug, Clone, PartialEq, Eq)]
enum Shape {
    Text(String),
    Whole(u64),
    /// Any other number, true or false.
    Scalar,
    /// `values`: it has some, each named and none a list or an object.
    Object { values: bool },
    Other,
}

impl<'de> Deserialize<'de> for Shape {
    fn deserialize<D: Deserializer<'de>>(deserializer: D) -> Result<Self, D::Error> {
        struct Reader;
        impl<'de> Visitor<'de> for Reader {
            type Value = Shape;
            fn expecting(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
                f.write_str("a JSON value")
            }
            fn visit_str<E>(self, text: &str) -> Result<Shape, E> {
                Ok(Shape::Text(text.to_string()))
            }
            fn visit_u64<E>(self, number: u64) -> Result<Shape, E> {
                Ok(Shape::Whole(number))
            }
            fn visit_i64<E>(self, _: i64) -> Result<Shape, E> {
                Ok(Shape::Scalar)
            }
            fn visit_f64<E>(self, _: f64) -> Result<Shape, E> {
                Ok(Shape::Scalar)
            }
            fn visit_bool<E>(self, _: bool) -> Result<Shape, E> {
                Ok(Shape::Scalar)
            }
            fn visit_unit<E>(self) -> Result<Shape, E> {
                Ok(Shape::Other)
            }
            fn visit_seq<A: SeqAccess<'de>>(self, mut seq: A) -> Result<Shape, A::Error> {
                while seq.next_element::<IgnoredAny>()?.is_some() {}
                Ok(Shape::Other)
            }
            fn visit_map<A: MapAccess<'de>>(self, mut map: A) -> Result<Shape, A::Error> {
                let (mut any, mut good) = (false, true);
                while let Some((name, value)) = map.next_entry::<String, Shape>()? {
                    any = true;
                    good &= (1..=64).contains(&name.len()) && !matches!(value, Shape::Object { .. } | Shape::Other);
                }
                Ok(Shape::Object { values: any && good })
            }
        }
        deserializer.deserialize_any(Reader)
    }
}

/// A `T` written as a JSON object. Serde would take a list of its fields too; the game does not.
#[derive(Debug)]
struct Object<T>(T);

impl<'de, T: Deserialize<'de>> Deserialize<'de> for Object<T> {
    fn deserialize<D: Deserializer<'de>>(deserializer: D) -> Result<Self, D::Error> {
        struct Reader<T>(PhantomData<T>);
        impl<'de, T: Deserialize<'de>> Visitor<'de> for Reader<T> {
            type Value = Object<T>;
            fn expecting(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
                f.write_str("an object")
            }
            fn visit_map<A: MapAccess<'de>>(self, map: A) -> Result<Object<T>, A::Error> {
                T::deserialize(MapAccessDeserializer::new(map)).map(Object)
            }
        }
        deserializer.deserialize_map(Reader(PhantomData))
    }
}

#[derive(Deserialize)]
struct RawGroup {
    format: Option<String>,
    r#mod: Option<String>,
    table: Option<String>,
    patches: Option<Vec<Object<RawGroup>>>,
    ops: Option<Vec<Object<Op>>>,
}

/// One change of a row. Which of the last three belongs to it depends on the format.
#[derive(Debug, Deserialize)]
pub struct Op {
    op: Option<Shape>,
    row: Option<Shape>,
    key: Option<Shape>,
    fields: Option<Shape>,
    value: Option<Shape>,
    element: Option<Shape>,
}

impl Op {
    /// The row it changes, written the same way for every format.
    pub fn record(&self) -> Option<String> {
        match self.row.as_ref().or(self.key.as_ref())? {
            Shape::Text(name) => Some(name.clone()),
            Shape::Whole(number) => Some(number.to_string()),
            _ => None,
        }
    }

    fn check(&self, format: &str) -> Result<(), String> {
        let upsert = match &self.op {
            Some(Shape::Text(op)) if op == "upsert" => true,
            Some(Shape::Text(op)) if op == "delete" => false,
            _ => return Err("an op is neither upsert nor delete".to_string()),
        };
        let (key_ok, payload_ok) = match format {
            "gt.specdb.row.v1" => (
                match &self.row {
                    // No row of the game has a longer name.
                    Some(Shape::Text(name)) => (1..=128).contains(&name.len()),
                    Some(Shape::Whole(key)) => u32::try_from(*key).is_ok(),
                    _ => false,
                },
                self.fields == Some(Shape::Object { values: true }),
            ),
            // A new car or brand, or what a dealer sells: its id and what the game reads of it.
            "gt.content.v1" => (
                matches!(&self.row, Some(Shape::Text(id)) if (1..=32).contains(&id.len())),
                self.fields == Some(Shape::Object { values: true }),
            ),
            "gt.strdb.v1" => (
                self.key_is(|b| b.is_ascii_alphanumeric() || matches!(b, b'_' | b'.' | b':' | b'-')),
                matches!(&self.value, Some(Shape::Text(text)) if text.len() <= 65533 && !text.contains('\0')),
            ),
            _ => (
                self.key_is(|b| b >= 0x20 && !matches!(b, b'<' | b'>' | b'"' | b'&')),
                self.element == Some(Shape::Object { values: true }),
            ),
        };
        if !key_ok {
            return Err("a row or key is missing or not allowed".to_string());
        }
        if upsert && !payload_ok {
            return Err("an upsert has no values, or some that are not allowed".to_string());
        }
        Ok(())
    }

    fn key_is(&self, allowed: fn(u8) -> bool) -> bool {
        matches!(&self.key, Some(Shape::Text(key)) if (1..=128).contains(&key.len()) && key.bytes().all(allowed))
    }
}

/// The changes to one table.
#[derive(Debug)]
pub struct Group {
    pub format: String,
    pub table: String,
    pub ops: Option<Vec<Op>>,
}

impl Group {
    pub fn is_known(&self) -> bool {
        matches!(self.format.as_str(), "gt.specdb.row.v1" | "gt.xmllist.v1" | "gt.strdb.v1" | "gt.content.v1")
    }

    /// Why the game would refuse it.
    pub fn check(&self) -> Result<(), String> {
        if !self.is_known() {
            return Err(format!("unknown patch format '{:.100}'", self.format));
        }
        let table = self.table.as_str();
        let named = match self.format.as_str() {
            "gt.xmllist.v1" => (1..=128).contains(&table.len()),
            _ => {
                (1..=64).contains(&table.len())
                    && table.bytes().all(|b| b.is_ascii_alphanumeric() || matches!(b, b'_' | b'-' | b'/'))
            }
        };
        if !named {
            return Err(format!("table name '{table:.100}' is not allowed"));
        }
        self.ops.as_ref().ok_or("no list of ops")?.iter().try_for_each(|op| op.check(&self.format))
    }
}

#[derive(Debug)]
pub struct TablePatch {
    /// The mod the file says it belongs to.
    pub owner: Option<String>,
    pub groups: Vec<Group>,
}

impl TablePatch {
    pub fn parse(text: &str) -> Result<Self, String> {
        // Strings may hold brackets too; no patch comes near the limit because of them.
        if text.bytes().filter(|b| matches!(b, b'{' | b'[')).count() > MAX_BRACKETS {
            return Err("too many rows".to_string());
        }
        let Object(mut root) =
            serde_json::from_str::<Object<RawGroup>>(text).map_err(|e| crate::shortened(e.to_string()))?;
        let owner = root.r#mod.take();
        let mut groups = Vec::new();
        flatten(root, &mut groups);
        Ok(Self { owner, groups })
    }

    pub fn rows(&self) -> usize {
        self.groups.iter().filter_map(|group| group.ops.as_ref()).map(Vec::len).sum()
    }
}

fn flatten(raw: RawGroup, out: &mut Vec<Group>) {
    if raw.format.as_deref() == Some("gt.patches.v1") {
        raw.patches.into_iter().flatten().for_each(|Object(group)| flatten(group, out));
        return;
    }
    let ops = raw.ops.map(|ops| ops.into_iter().map(|Object(op)| op).collect());
    out.push(Group { format: raw.format.unwrap_or_default(), table: raw.table.unwrap_or_default(), ops });
}
