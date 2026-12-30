use std::fs::{self, OpenOptions};
use std::io::{Read, Write};
use std::path::Path;

use toml_edit::{Array, ArrayOfTables, Document, DocumentMut, InlineTable, Item, Table, Value};

use gtcore::livery::check_layer;

use crate::{at, line_column, ColourPaint, LayerKind, PaintDesign, PaintFile, Problem, MAX_COLOURS, MAX_LAYERS};

const MAX_FILE_BYTES: u64 = 4 * 1024 * 1024;

pub fn parse(text: &str) -> Result<PaintFile, Vec<Problem>> {
    if text.len() > MAX_FILE_BYTES as usize {
        return Err(vec![Problem::new("E_PAINT_IO", "The paint file is larger than 4 MiB.")]);
    }
    let document = text.parse::<Document<String>>().map_err(|error| {
        let mut problem = Problem::new("E_PAINT_TOML", error.message());
        if let Some(span) = error.span() {
            let (line, column) = line_column(text, span.start);
            problem.line = Some(line);
            problem.column = Some(column);
        }
        vec![problem]
    })?;
    let mut file: PaintFile = toml_edit::de::from_document(document).map_err(|error| {
        let message = error.message();
        let plain = if message.starts_with("unknown field") {
            "There is an unknown field here; remove it or check its spelling.".to_string()
        } else if message.starts_with("missing field") {
            format!("A required field is missing: {message}")
        } else if message.starts_with("invalid type") {
            "This value has the wrong type; check the paint file example.".to_string()
        } else {
            message.to_string()
        };
        let mut problem = Problem::new("E_PAINT_SCHEMA", plain);
        if let Some(span) = error.span() {
            let (line, column) = line_column(text, span.start);
            problem.line = Some(line);
            problem.column = Some(column);
        }
        vec![problem]
    })?;
    file.source = Some(text.to_string());
    let errors = check(&file);
    if errors.is_empty() {
        Ok(file)
    } else {
        Err(errors.into_iter().map(|mut problem| {
            locate(text, &mut problem);
            problem
        }).collect())
    }
}

pub fn check(file: &PaintFile) -> Vec<Problem> {
    let mut errors = Vec::new();
    if file.format != 1 {
        errors.push(at("E_PAINT_FORMAT", "The paint file format must be 1.", "format"));
    }
    if file.colours.is_empty() || file.colours.len() > MAX_COLOURS {
        errors.push(at("E_PAINT_COLOURS", "Add between 1 and 32 colours.", "colours"));
    }
    for (index, colour) in file.colours.iter().enumerate() {
        let base = format!("colours.{index}");
        if colour.name.trim().is_empty() {
            errors.push(at("E_PAINT_NAME", "Give this colour a name.", format!("{base}.name")));
        }
        match &colour.paint {
            ColourPaint::Solid(solid) => {
                check_colour(&solid.colour, &format!("{base}.colour"), &mut errors);
                check_amount(solid.metallic, &format!("{base}.metallic"), "metallic", &mut errors);
                check_amount(solid.pearl, &format!("{base}.pearl"), "pearl", &mut errors);
            }
            ColourPaint::Design(design) => {
                check_amount(design.metallic, &format!("{base}.metallic"), "metallic", &mut errors);
                check_amount(design.pearl, &format!("{base}.pearl"), "pearl", &mut errors);
                check_design_at(design, &format!("{base}.layers"), &mut errors);
            }
        }
    }
    errors
}

pub fn check_design(design: &PaintDesign) -> Vec<Problem> {
    let mut errors = Vec::new();
    check_amount(design.metallic, "metallic", "metallic", &mut errors);
    check_amount(design.pearl, "pearl", "pearl", &mut errors);
    check_design_at(design, "layers", &mut errors);
    errors
}

fn check_design_at(design: &PaintDesign, prefix: &str, errors: &mut Vec<Problem>) {
    if design.layers.is_empty() || design.layers.len() > MAX_LAYERS + 1 {
        errors.push(at("E_PAINT_LAYERS", "Start with a base colour, and add at most 64 layers.", prefix));
    }
    for (index, layer) in design.layers.iter().enumerate() {
        let key = format!("{prefix}.{index}");
        if index == 0 && layer.kind != LayerKind::Base || index > 0 && layer.kind == LayerKind::Base {
            errors.push(at("E_PAINT_BASE", "The first layer must be the only base colour layer.", &key));
        }
        errors.extend(check_layer(layer, &key).into_iter().map(|flaw| at(flaw.code, flaw.message, flaw.key)));
    }
}

fn check_colour(colour: &str, key: &str, errors: &mut Vec<Problem>) {
    if gtcore::livery::colour(colour).is_none() {
        errors.push(at("E_PAINT_COLOUR", "Use a colour like #ff0000 or #ff000080.", key));
    }
}

fn check_amount(value: f64, key: &str, name: &str, errors: &mut Vec<Problem>) {
    if !value.is_finite() || !(0.0..=1.0).contains(&value) {
        errors.push(at("E_PAINT_AMOUNT", format!("The {name} amount must be between 0 and 1."), key));
    }
}

fn locate(text: &str, problem: &mut Problem) {
    let Some(key) = problem.key.clone() else { return };
    let parts: Vec<_> = key.split('.').collect();
    let colour = parts.first().and_then(|_| parts.get(1)).and_then(|v| v.parse::<usize>().ok());
    let layer = parts.get(3).and_then(|v| v.parse::<usize>().ok());
    let field = parts.last().copied().unwrap_or("");
    let mut current_colour = None;
    let mut current_layer = None;
    for (index, line) in text.lines().enumerate() {
        let trimmed = line.trim_start();
        if trimmed.starts_with("[[colours]]") {
            current_colour = Some(current_colour.map_or(0, |v: usize| v + 1));
            current_layer = None;
        } else if trimmed.starts_with("[[colours.layers]]") {
            current_layer = Some(current_layer.map_or(0, |v: usize| v + 1));
        }
        let in_table = colour.is_none() || current_colour == colour && (layer.is_none() || current_layer == layer);
        if !in_table {
            continue;
        }
        let header = layer.is_some() && trimmed.starts_with("[[colours.layers]]") || layer.is_none() && colour.is_some() && trimmed.starts_with("[[colours]]");
        let field_at = line.find(field).filter(|_| line.trim_start().starts_with(field));
        if header && !parts.last().is_some_and(|last| ["name", "colour", "metallic", "pearl", "opacity", "file", "text", "position", "direction", "size", "turn", "mirror", "count"].contains(last)) || field_at.is_some() {
            problem.line = Some(index as u32 + 1);
            problem.column = Some(field_at.unwrap_or(0) as u32 + 1);
            return;
        }
    }
    if problem.line.is_none() {
        problem.line = Some(1);
        problem.column = Some(1);
    }
}

fn read_text(path: &Path) -> Result<String, Problem> {
    let file = path.to_string_lossy().into_owned();
    let io_error = |error: std::io::Error| {
        let mut problem = Problem::new("E_PAINT_IO", format!("Cannot read this file: {error}"));
        problem.file = Some(file.clone());
        problem
    };
    let input = fs::File::open(path).map_err(io_error)?;
    let mut bytes = Vec::new();
    input.take(MAX_FILE_BYTES + 1).read_to_end(&mut bytes).map_err(io_error)?;
    if bytes.len() as u64 > MAX_FILE_BYTES {
        let mut problem = Problem::new("E_PAINT_IO", "The paint file is larger than 4 MiB.");
        problem.file = Some(file);
        return Err(problem);
    }
    String::from_utf8(bytes).map_err(|_| {
        let mut problem = Problem::new("E_PAINT_IO", "The paint file is not UTF-8 text.");
        problem.file = Some(file);
        problem
    })
}

pub fn load(path: impl AsRef<Path>) -> Result<PaintFile, Vec<Problem>> {
    let path = path.as_ref();
    let text = read_text(path).map_err(|error| vec![error])?;
    parse(&text).map_err(|errors| {
        errors.into_iter().map(|mut problem| {
            if problem.file.is_none() {
                problem.file = Some(path.to_string_lossy().into_owned());
            }
            problem
        }).collect()
    })
}

#[derive(Clone, Copy)]
enum Schema {
    Root,
    Colour,
    Colours,
    Layer,
    Layers,
    Values,
}

impl Schema {
    fn fields(self) -> &'static [&'static str] {
        match self {
            Self::Root => &["format", "colours"],
            Self::Colour => &["name", "colour", "metallic", "pearl", "layers"],
            Self::Layer => &["kind", "colour", "file", "text", "position", "direction", "size", "turn", "mirror", "mirrored", "opacity", "count"],
            _ => &[],
        }
    }

    fn child(self, key: &str) -> Self {
        match (self, key) {
            (Self::Root, "colours") => Self::Colours,
            (Self::Colour, "layers") => Self::Layers,
            _ => Self::Values,
        }
    }

    fn element(self) -> Self {
        match self {
            Self::Colours => Self::Colour,
            Self::Layers => Self::Layer,
            _ => Self::Values,
        }
    }
}

fn merge_table(old: &mut Table, new: &Table, schema: Schema) {
    let old_keys: Vec<String> = old.iter().map(|(key, _)| key.to_string()).collect();
    for key in old_keys {
        if schema.fields().contains(&key.as_str()) && new.get(&key).is_none() {
            old.remove(&key);
        }
    }
    for (key, new_item) in new.iter() {
        if let Some(old_item) = old.get_mut(key) {
            merge_item(old_item, new_item, schema.child(key));
        } else {
            old.insert(key, new_item.clone());
        }
    }
}

fn merge_inline(old: &mut InlineTable, new: &InlineTable, schema: Schema) {
    let old_keys: Vec<String> = old.iter().map(|(key, _)| key.to_string()).collect();
    for key in old_keys {
        if schema.fields().contains(&key.as_str()) && new.get(&key).is_none() {
            old.remove(&key);
        }
    }
    for (key, new_value) in new.iter() {
        if let Some(old_value) = old.get_mut(key) {
            merge_value(old_value, new_value, schema.child(key));
        } else {
            old.insert(key, new_value.clone());
        }
    }
}

fn replace_item(old: &mut Item, new: &Item) {
    let decor = match old {
        Item::Table(table) => Some(table.decor().clone()),
        Item::Value(value) => Some(value.decor().clone()),
        _ => None,
    };
    *old = new.clone();
    match (decor, old) {
        (Some(decor), Item::Table(table)) => *table.decor_mut() = decor,
        (Some(decor), Item::Value(value)) => *value.decor_mut() = decor,
        _ => {}
    }
}

fn array_to_tables(array: &Array) -> ArrayOfTables {
    array.iter().filter_map(|value| Item::Value(value.clone()).into_table().ok()).collect()
}

fn merge_item(old: &mut Item, new: &Item, schema: Schema) {
    if matches!(old, Item::Value(_)) {
        if let Item::Table(table) = new {
            let converted = Item::Value(Value::InlineTable(table.clone().into_inline_table()));
            merge_item(old, &converted, schema);
            return;
        }
    }
    if matches!(old, Item::Table(_)) {
        if let Item::Value(Value::InlineTable(table)) = new {
            let converted = Item::Table(table.clone().into_table());
            merge_item(old, &converted, schema);
            return;
        }
    }
    if let (Item::Value(Value::Array(array)), Item::ArrayOfTables(tables)) = (&mut *old, new) {
        let converted = tables.clone().into_array();
        merge_array(array, &converted, schema);
        return;
    }
    if let (Item::ArrayOfTables(_), Item::Value(Value::Array(array))) = (&mut *old, new) {
        let converted = Item::ArrayOfTables(array_to_tables(array));
        merge_item(old, &converted, schema);
        return;
    }
    match (old, new) {
        (Item::Table(old), Item::Table(new)) => merge_table(old, new, schema),
        (Item::ArrayOfTables(old), Item::ArrayOfTables(new)) => merge_tables(old, new, schema),
        (Item::Value(old), Item::Value(new)) => merge_value(old, new, schema),
        (old, new) => replace_item(old, new),
    }
}

fn merge_tables(old: &mut ArrayOfTables, new: &ArrayOfTables, schema: Schema) {
    while old.len() > new.len() {
        old.remove(old.len() - 1);
    }
    for (index, new_table) in new.iter().enumerate() {
        if let Some(old_table) = old.get_mut(index) {
            merge_table(old_table, new_table, schema.element());
        } else {
            old.push(new_table.clone());
        }
    }
}

fn merge_value(old: &mut Value, new: &Value, schema: Schema) {
    let decor = old.decor().clone();
    match (old, new) {
        (Value::InlineTable(old), Value::InlineTable(new)) => merge_inline(old, new, schema),
        (Value::Array(old), Value::Array(new)) => merge_array(old, new, schema),
        (old, new) => {
            *old = new.clone();
            *old.decor_mut() = decor;
        }
    }
}

fn merge_array(old: &mut Array, new: &Array, schema: Schema) {
    while old.len() > new.len() {
        old.remove(old.len() - 1);
    }
    for (index, new_value) in new.iter().enumerate() {
        if let Some(old_value) = old.get_mut(index) {
            merge_value(old_value, new_value, schema.element());
        } else {
            old.push(new_value.clone());
        }
    }
}

pub fn try_render(old_text: &str, data: &PaintFile) -> Result<String, Vec<Problem>> {
    let new = toml_edit::ser::to_document(data).map_err(|error| vec![Problem::new("E_PAINT_SCHEMA", error.to_string())])?;
    if old_text.trim().is_empty() {
        return Ok(new.to_string());
    }
    let mut old = old_text.parse::<DocumentMut>().map_err(|error| vec![Problem::new("E_PAINT_TOML", error.message())])?;
    merge_table(old.as_table_mut(), new.as_table(), Schema::Root);
    Ok(old.to_string())
}

pub fn render(old_text: &str, data: &PaintFile) -> String {
    try_render(old_text, data).unwrap_or_else(|_| old_text.to_string())
}

pub fn save(data: &PaintFile, path: impl AsRef<Path>) -> Result<(), Problem> {
    let path = path.as_ref();
    let old = if path.exists() { read_text(path)? } else { String::new() };
    let rendered = try_render(&old, data).map_err(|errors| errors.into_iter().next().unwrap_or_else(|| Problem::new("E_PAINT_SCHEMA", "Cannot render this paint file.")))?;
    let file = path.to_string_lossy().into_owned();
    let name = path.file_name().map_or_else(|| "paint.toml".into(), |name| name.to_string_lossy());
    let temporary = path.with_file_name(format!(".{name}.{}.tmp", std::process::id()));
    let result = (|| -> std::io::Result<()> {
        let mut output = OpenOptions::new().write(true).create_new(true).open(&temporary)?;
        output.write_all(rendered.as_bytes())?;
        output.sync_all()?;
        drop(output);
        fs::rename(&temporary, path)
    })();
    if let Err(error) = result {
        let _ = fs::remove_file(&temporary);
        let mut problem = Problem::new("E_PAINT_IO", format!("Cannot save this file: {error}"));
        problem.file = Some(file);
        return Err(problem);
    }
    Ok(())
}
