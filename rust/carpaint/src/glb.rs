use std::borrow::Cow;
use std::collections::{BTreeMap, HashSet};

use serde_json::{json, Map, Value};

use crate::decal::{self, Decal, Triangle};
use crate::math::{Mat4, V2, V3};
use crate::{Problem, at, xatlas};

const MAX_GLB_BYTES: usize = 256 * 1024 * 1024;
const MAX_JSON_BYTES: usize = 64 * 1024 * 1024;
const MAX_ACCESSOR_COUNT: usize = 20_000_000;

pub(crate) type GResult<T> = Result<T, Problem>;

/// The texture that is the primer of a material.
pub(crate) fn primer_of(json: &Value, material: usize) -> Option<u64> {
    let texture = json["materials"][material]["extras"]["primer"].as_u64()?;
    let image = json["textures"][texture as usize]["source"].as_u64()?;
    (json["images"][image as usize]["name"] == crate::primer::NAME).then_some(texture)
}

fn error(code: &str, message: impl Into<String>) -> Problem {
    Problem::new(code, message)
}

#[derive(Debug)]
pub(crate) struct Model<'a> {
    pub json: Value,
    pub bin: Cow<'a, [u8]>,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub(crate) enum Kind {
    Scalar,
    Vec2,
    Vec3,
    Vec4,
    Mat2,
    Mat3,
    Mat4,
}

impl Kind {
    fn components(self) -> usize {
        match self {
            Self::Scalar => 1,
            Self::Vec2 => 2,
            Self::Vec3 => 3,
            Self::Vec4 | Self::Mat2 => 4,
            Self::Mat3 => 9,
            Self::Mat4 => 16,
        }
    }

    fn name(self) -> &'static str {
        match self {
            Self::Scalar => "SCALAR",
            Self::Vec2 => "VEC2",
            Self::Vec3 => "VEC3",
            Self::Vec4 => "VEC4",
            Self::Mat2 => "MAT2",
            Self::Mat3 => "MAT3",
            Self::Mat4 => "MAT4",
        }
    }
}

#[derive(Debug, Clone)]
pub(crate) struct AccessorInfo {
    pub count: usize,
    pub component_type: u32,
    pub component_size: usize,
    pub kind: Kind,
    pub element_size: usize,
    pub stride: usize,
    pub start: usize,
    pub normalized: bool,
}

#[derive(Debug, Clone)]
pub(crate) struct PrimitiveRef {
    pub mesh: usize,
    pub primitive: usize,
    pub material: Option<usize>,
    pub part: String,
    pub transform: Mat4,
}

#[derive(Debug)]
pub(crate) struct Geometry {
    pub positions: Vec<V3>,
    pub normals: Option<Vec<V3>>,
    pub indices: Vec<u32>,
    pub uvs: Vec<V2>,
}

#[derive(Debug, Clone, serde::Serialize, serde::Deserialize)]
#[serde(deny_unknown_fields)]
pub struct UnwrapResult {
    pub model: Vec<u8>,
    pub uv_set: usize,
    pub parts: usize,
    pub ignored_triangles: usize,
}

impl<'a> Model<'a> {
    pub(crate) fn parse(bytes: &'a [u8]) -> GResult<Self> {
        if bytes.len() < 20 || bytes.len() > MAX_GLB_BYTES {
            return Err(error("E_GLB", "The model is too short or larger than 256 MiB."));
        }
        if &bytes[0..4] != b"glTF" || u32::from_le_bytes(bytes[4..8].try_into().unwrap()) != 2 {
            return Err(error("E_GLB", "The model is not a GLB 2.0 file."));
        }
        let declared = u32::from_le_bytes(bytes[8..12].try_into().unwrap()) as usize;
        if declared != bytes.len() {
            return Err(error("E_GLB", "The GLB length does not match its header."));
        }
        let mut offset = 12;
        let mut json_bytes = None;
        let mut bin = None;
        while offset < bytes.len() {
            if offset + 8 > bytes.len() {
                return Err(error("E_GLB", "The GLB has an incomplete chunk header."));
            }
            let length = u32::from_le_bytes(bytes[offset..offset + 4].try_into().unwrap()) as usize;
            let kind = &bytes[offset + 4..offset + 8];
            offset += 8;
            if length > bytes.len() - offset {
                return Err(error("E_GLB", "A GLB chunk points outside the file."));
            }
            let data = &bytes[offset..offset + length];
            match kind {
                b"JSON" if json_bytes.is_none() && bin.is_none() => {
                    if length > MAX_JSON_BYTES {
                        return Err(error("E_GLB", "The GLB JSON chunk is larger than 64 MiB."));
                    }
                    json_bytes = Some(data);
                }
                b"BIN\0" if json_bytes.is_some() && bin.is_none() => bin = Some(data),
                _ => return Err(error("E_GLB", "The GLB has an unexpected or repeated chunk.")),
            }
            offset += length;
        }
        let json_bytes = json_bytes.ok_or_else(|| error("E_GLB", "The GLB has no JSON chunk."))?;
        let bin = bin.ok_or_else(|| error("E_GLB", "The GLB has no binary chunk."))?;
        let json: Value = serde_json::from_slice(json_bytes).map_err(|_| error("E_GLB", "The GLB JSON is damaged."))?;
        if !json.is_object() {
            return Err(error("E_GLB", "The GLB JSON root is not an object."));
        }
        let buffers = json.get("buffers").and_then(Value::as_array).ok_or_else(|| error("E_GLB", "The GLB has no buffer list."))?;
        if buffers.len() != 1 || buffers[0].get("uri").is_some() {
            return Err(error("E_GLB_BUFFER", "Paint needs one binary buffer inside the GLB; external buffers are not supported."));
        }
        Ok(Self { json, bin: Cow::Borrowed(bin) })
    }

    fn array(&self, name: &str) -> GResult<&Vec<Value>> {
        self.json.get(name).and_then(Value::as_array).ok_or_else(|| at("E_GLB", format!("The GLB has no valid {name} list."), name))
    }

    pub(crate) fn accessor(&self, index: usize) -> GResult<AccessorInfo> {
        let accessor = self.array("accessors")?.get(index).ok_or_else(|| at("E_GLB_ACCESSOR", "An accessor index is outside the list.", format!("accessors.{index}")))?;
        if accessor.get("sparse").is_some() {
            return Err(at("E_GLB_ACCESSOR", "Sparse accessors cannot be used for painting.", format!("accessors.{index}")));
        }
        let count = accessor.get("count").and_then(Value::as_u64).unwrap_or(0) as usize;
        if count == 0 || count > MAX_ACCESSOR_COUNT {
            return Err(at("E_GLB_ACCESSOR", "An accessor has an invalid vertex count.", format!("accessors.{index}")));
        }
        let component_type = accessor.get("componentType").and_then(Value::as_u64).unwrap_or(0) as u32;
        let component_size = match component_type {
            5120 | 5121 => 1,
            5122 | 5123 => 2,
            5125 | 5126 => 4,
            _ => return Err(at("E_GLB_ACCESSOR", "An accessor has an unknown component type.", format!("accessors.{index}"))),
        };
        let kind = match accessor.get("type").and_then(Value::as_str) {
            Some("SCALAR") => Kind::Scalar,
            Some("VEC2") => Kind::Vec2,
            Some("VEC3") => Kind::Vec3,
            Some("VEC4") => Kind::Vec4,
            Some("MAT2") => Kind::Mat2,
            Some("MAT3") => Kind::Mat3,
            Some("MAT4") => Kind::Mat4,
            _ => return Err(at("E_GLB_ACCESSOR", "An accessor has an unknown value type.", format!("accessors.{index}"))),
        };
        let packed = kind.components() * component_size;
        let element_size = match kind {
            Kind::Mat2 if component_size == 1 => 8,
            Kind::Mat3 if component_size == 1 => 12,
            Kind::Mat3 if component_size == 2 => 12,
            _ => packed,
        };
        let view_index = accessor.get("bufferView").and_then(Value::as_u64).ok_or_else(|| at("E_GLB_ACCESSOR", "An accessor has no buffer view.", format!("accessors.{index}")))? as usize;
        let view = self.array("bufferViews")?.get(view_index).ok_or_else(|| at("E_GLB_ACCESSOR", "A buffer view index is outside the list.", format!("bufferViews.{view_index}")))?;
        if view.get("buffer").and_then(Value::as_u64) != Some(0) {
            return Err(at("E_GLB_ACCESSOR", "An accessor uses an external buffer.", format!("bufferViews.{view_index}")));
        }
        let view_start = view.get("byteOffset").and_then(Value::as_u64).unwrap_or(0) as usize;
        let view_length = view.get("byteLength").and_then(Value::as_u64).unwrap_or(0) as usize;
        let relative = accessor.get("byteOffset").and_then(Value::as_u64).unwrap_or(0) as usize;
        let stride = view.get("byteStride").and_then(Value::as_u64).map_or(element_size, |v| v as usize);
        if stride < element_size || relative > view_length || view_start > self.bin.len() || view_length > self.bin.len() - view_start {
            return Err(at("E_GLB_ACCESSOR", "An accessor points outside its buffer view.", format!("accessors.{index}")));
        }
        let needed = (count - 1).checked_mul(stride).and_then(|v| v.checked_add(element_size)).ok_or_else(|| at("E_GLB_ACCESSOR", "An accessor is too large.", format!("accessors.{index}")))?;
        if relative > view_length || needed > view_length - relative {
            return Err(at("E_GLB_ACCESSOR", "An accessor does not fit in its buffer view.", format!("accessors.{index}")));
        }
        let start = view_start.checked_add(relative).ok_or_else(|| at("E_GLB_ACCESSOR", "An accessor offset is too large.", format!("accessors.{index}")))?;
        Ok(AccessorInfo {
            count,
            component_type,
            component_size,
            kind,
            element_size,
            stride,
            start,
            normalized: accessor.get("normalized").and_then(Value::as_bool).unwrap_or(false),
        })
    }

    pub(crate) fn element(&self, info: &AccessorInfo, index: usize) -> GResult<&[u8]> {
        if index >= info.count {
            return Err(error("E_GLB_ACCESSOR", "A vertex index is outside its accessor."));
        }
        let start = info.start + index * info.stride;
        self.bin.get(start..start + info.element_size).ok_or_else(|| error("E_GLB_ACCESSOR", "An accessor element is outside the binary buffer."))
    }

    fn component(bytes: &[u8], info: &AccessorInfo, component: usize) -> GResult<f32> {
        let at = component * info.component_size;
        let raw = bytes.get(at..at + info.component_size).ok_or_else(|| error("E_GLB_ACCESSOR", "An accessor component is incomplete."))?;
        let value = match info.component_type {
            5120 => raw[0] as i8 as f32,
            5121 => raw[0] as f32,
            5122 => i16::from_le_bytes(raw.try_into().unwrap()) as f32,
            5123 => u16::from_le_bytes(raw.try_into().unwrap()) as f32,
            5125 => u32::from_le_bytes(raw.try_into().unwrap()) as f32,
            5126 => f32::from_le_bytes(raw.try_into().unwrap()),
            _ => return Err(error("E_GLB_ACCESSOR", "Unknown accessor component type.")),
        };
        Ok(if info.normalized {
            match info.component_type {
                5120 => (value / 127.0).max(-1.0),
                5121 => value / 255.0,
                5122 => (value / 32767.0).max(-1.0),
                5123 => value / 65535.0,
                _ => value,
            }
        } else {
            value
        })
    }

    fn vector<const N: usize>(&self, accessor: usize, expected: Kind) -> GResult<Vec<[f32; N]>> {
        let info = self.accessor(accessor)?;
        if info.kind != expected {
            return Err(at("E_GLB_ACCESSOR", format!("Expected {} data in accessor {accessor}.", expected.name()), format!("accessors.{accessor}")));
        }
        let mut out = Vec::with_capacity(info.count);
        for index in 0..info.count {
            let bytes = self.element(&info, index)?;
            let mut value = [0.; N];
            for (component, slot) in value.iter_mut().enumerate() {
                *slot = Self::component(bytes, &info, component)?;
            }
            if value.iter().any(|v| !v.is_finite()) {
                return Err(at("E_GLB_ACCESSOR", "An accessor contains a non-finite number.", format!("accessors.{accessor}")));
            }
            out.push(value);
        }
        Ok(out)
    }

    fn attribute(primitive: &Value, semantic: &str) -> Option<usize> {
        primitive.get("attributes")?.get(semantic)?.as_u64().map(|v| v as usize)
    }

    fn indices(&self, primitive: &Value, vertex_count: usize) -> GResult<Vec<u32>> {
        let Some(index) = primitive.get("indices").and_then(Value::as_u64).map(|v| v as usize) else {
            return Ok((0..vertex_count as u32).collect());
        };
        let info = self.accessor(index)?;
        if info.kind != Kind::Scalar || !matches!(info.component_type, 5121 | 5123 | 5125) {
            return Err(at("E_GLB_ACCESSOR", "Triangle indices must be unsigned integers.", format!("accessors.{index}")));
        }
        if info.count % 3 != 0 {
            return Err(at("E_GLB_ACCESSOR", "The triangle index count is not divisible by three.", format!("accessors.{index}")));
        }
        let mut out = Vec::with_capacity(info.count);
        for i in 0..info.count {
            let bytes = self.element(&info, i)?;
            let value = match info.component_type {
                5121 => bytes[0] as u32,
                5123 => u16::from_le_bytes(bytes.try_into().unwrap()) as u32,
                5125 => u32::from_le_bytes(bytes.try_into().unwrap()),
                _ => unreachable!(),
            };
            if value as usize >= vertex_count {
                return Err(at("E_GLB_ACCESSOR", "A triangle points to a missing vertex.", format!("accessors.{index}")));
            }
            out.push(value);
        }
        Ok(out)
    }

    pub(crate) fn primitive(&self, reference: &PrimitiveRef) -> GResult<&Value> {
        self.array("meshes")?
            .get(reference.mesh)
            .and_then(|mesh| mesh.get("primitives"))
            .and_then(Value::as_array)
            .and_then(|primitives| primitives.get(reference.primitive))
            .ok_or_else(|| at("E_GLB", "A paint primitive is missing.", format!("meshes.{}.primitives.{}", reference.mesh, reference.primitive)))
    }

    pub(crate) fn geometry(&self, reference: &PrimitiveRef, uv_set: Option<usize>) -> GResult<Geometry> {
        let primitive = self.primitive(reference)?;
        if primitive.get("mode").and_then(Value::as_u64).unwrap_or(4) != 4 {
            return Err(at("E_GLB_TRIANGLES", "Paint parts must contain triangles.", format!("meshes.{}.primitives.{}", reference.mesh, reference.primitive)));
        }
        if primitive.get("extensions").and_then(|v| v.get("KHR_draco_mesh_compression")).is_some() {
            return Err(at("E_GLB_COMPRESSED", "Compressed paint meshes must be decoded before painting.", format!("meshes.{}.primitives.{}", reference.mesh, reference.primitive)));
        }
        let position = Self::attribute(primitive, "POSITION").ok_or_else(|| at("E_GLB_POSITION", "A paint part has no positions.", format!("meshes.{}.primitives.{}", reference.mesh, reference.primitive)))?;
        let local = self.vector::<3>(position, Kind::Vec3)?;
        let indices = self.indices(primitive, local.len())?;
        let positions: Vec<V3> = local.iter().map(|p| reference.transform.point(*p)).collect();
        let normals = Self::attribute(primitive, "NORMAL").map(|accessor| {
            self.vector::<3>(accessor, Kind::Vec3).map(|values| values.iter().map(|n| reference.transform.normal(*n)).collect::<Vec<_>>())
        }).transpose()?;
        if normals.as_ref().is_some_and(|values| values.len() != positions.len()) {
            return Err(error("E_GLB_ACCESSOR", "A paint part has different position and normal counts."));
        }
        let uvs = match uv_set {
            Some(set) => {
                let accessor = Self::attribute(primitive, &format!("TEXCOORD_{set}")).ok_or_else(|| at("E_PAINT_UV", format!("A paint part has no TEXCOORD_{set}."), format!("meshes.{}.primitives.{}", reference.mesh, reference.primitive)))?;
                let values = self.vector::<2>(accessor, Kind::Vec2)?;
                if values.len() != positions.len() {
                    return Err(error("E_GLB_ACCESSOR", "A paint part has different position and UV counts."));
                }
                values
            }
            None => Vec::new(),
        };
        Ok(Geometry { positions, normals, indices, uvs })
    }

    pub(crate) fn paint_primitives(&self) -> GResult<Vec<PrimitiveRef>> {
        let out = self.primitives(&|material| self.paint_material(material))?;
        if out.is_empty() {
            return Err(error("E_PAINT_PARTS", "The model has no parts with a paint material."));
        }
        Ok(out)
    }

    /// What the game lays over the paint: what is solid, such as the field of a number, under what is see-through.
    pub(crate) fn decals(&self) -> GResult<Vec<Decal>> {
        let mark = |material: Option<usize>| material.and_then(|n| self.json["materials"][n]["extras"][decal::KEY].as_str());
        let mut out = Vec::new();
        for reference in self.primitives(&|material| Ok(mark(material).is_some()))? {
            let Some((mut picture, cut, over)) = self.own_picture(&reference)? else { continue };
            if !over {
                picture.pixels_mut().for_each(|dot| dot[3] = if cut && dot[3] < 128 { 0 } else { 255 });
            }
            let shape = self.geometry(&reference, Some(0))?;
            let corners = shape.indices.chunks_exact(3).map(|ids| [ids[0] as usize, ids[1] as usize, ids[2] as usize]);
            let triangles = corners.filter_map(|ids| Some((Triangle::new(ids.map(|i| shape.positions[i]))?, ids.map(|i| shape.uvs[i])))).collect();
            out.push((over, Decal { triangles, picture, stays: mark(reference.material) == Some(decal::STAYS) }));
        }
        out.sort_by_key(|(over, _)| *over);
        Ok(out.into_iter().map(|(_, decal)| decal).collect())
    }

    fn primitives(&self, wanted: &dyn Fn(Option<usize>) -> GResult<bool>) -> GResult<Vec<PrimitiveRef>> {
        let nodes = self.array("nodes")?;
        if nodes.len() > 100_000 {
            return Err(error("E_GLB", "The model has too many nodes."));
        }
        let scenes = self.json.get("scenes").and_then(Value::as_array);
        let roots: Vec<usize> = if let Some(scenes) = scenes.filter(|scenes| !scenes.is_empty()) {
            let scene_index = self.json.get("scene").and_then(Value::as_u64).unwrap_or(0) as usize;
            let scene = scenes.get(scene_index).ok_or_else(|| error("E_GLB", "The default scene is missing."))?;
            scene.get("nodes").and_then(Value::as_array).map_or_else(Vec::new, |roots| roots.iter().map(|v| v.as_u64().unwrap_or(usize::MAX as u64) as usize).collect())
        } else {
            (0..nodes.len()).collect()
        };
        let mut out = Vec::new();
        let mut visiting = vec![false; nodes.len()];
        let mut visits = 0;
        for root in roots {
            self.visit_node(root, Mat4::IDENTITY, wanted, &mut visiting, &mut visits, &mut out)?;
        }
        Ok(out)
    }

    fn visit_node(
        &self,
        index: usize,
        parent: Mat4,
        wanted: &dyn Fn(Option<usize>) -> GResult<bool>,
        visiting: &mut [bool],
        visits: &mut usize,
        out: &mut Vec<PrimitiveRef>,
    ) -> GResult<()> {
        *visits += 1;
        if *visits > 200_000 {
            return Err(error("E_GLB", "The model scene graph is too large."));
        }
        let nodes = self.array("nodes")?;
        let node = nodes.get(index).ok_or_else(|| at("E_GLB", "A scene points to a missing node.", format!("nodes.{index}")))?;
        if visiting[index] {
            return Err(at("E_GLB", "The model scene graph contains a cycle.", format!("nodes.{index}")));
        }
        validate_transform(node, index)?;
        visiting[index] = true;
        let transform = Mat4::multiply(parent, Mat4::from_node(node));
        if let Some(mesh_index) = node.get("mesh").and_then(Value::as_u64).map(|v| v as usize) {
            let mesh = self.array("meshes")?.get(mesh_index).ok_or_else(|| at("E_GLB", "A node points to a missing mesh.", format!("nodes.{index}.mesh")))?;
            let primitives = mesh.get("primitives").and_then(Value::as_array).ok_or_else(|| at("E_GLB", "A mesh has no primitives.", format!("meshes.{mesh_index}")))?;
            for (primitive_index, primitive) in primitives.iter().enumerate() {
                let material = primitive.get("material").and_then(Value::as_u64).map(|v| v as usize);
                if !wanted(material)? {
                    continue;
                }
                let part = node.get("name").or_else(|| mesh.get("name")).and_then(Value::as_str).unwrap_or("paint part").to_string();
                out.push(PrimitiveRef { mesh: mesh_index, primitive: primitive_index, material, part, transform });
            }
        }
        if let Some(children) = node.get("children").and_then(Value::as_array) {
            if children.len() > 100_000 {
                return Err(at("E_GLB", "A node has too many children.", format!("nodes.{index}.children")));
            }
            for child in children {
                let child = child.as_u64().unwrap_or(usize::MAX as u64) as usize;
                self.visit_node(child, transform, wanted, visiting, visits, out)?;
            }
        }
        visiting[index] = false;
        Ok(())
    }

    fn paint_material(&self, material: Option<usize>) -> GResult<bool> {
        let Some(index) = material else { return Ok(false) };
        let material = self.array("materials")?.get(index).ok_or_else(|| at("E_GLB", "A primitive points to a missing material.", format!("materials.{index}")))?;
        if material.get("name").and_then(Value::as_str).is_some_and(|name| name.to_lowercase().contains("paint")) {
            return Ok(true);
        }
        let extras = material.get("extras");
        Ok(extras.and_then(|v| v.get("kind")).and_then(Value::as_str) == Some("paint")
            || extras.and_then(|v| v.get("studio")).and_then(|v| v.get("kind")).and_then(Value::as_str) == Some("paint"))
    }

    pub(crate) fn uv_sets(&self, paint: &[PrimitiveRef]) -> GResult<Vec<usize>> {
        let mut sets = HashSet::new();
        for reference in paint {
            let primitive = self.primitive(reference)?;
            if let Some(attributes) = primitive.get("attributes").and_then(Value::as_object) {
                for key in attributes.keys() {
                    if let Some(suffix) = key.strip_prefix("TEXCOORD_") {
                        if let Ok(set) = suffix.parse::<usize>() {
                            sets.insert(set);
                        }
                    }
                }
            }
        }
        let mut sets: Vec<_> = sets.into_iter().collect();
        sets.sort_unstable();
        Ok(sets)
    }

    /// What stays of a paint material under any colour, and how much of the colour it takes: `primer.rs`.
    pub(crate) fn primer(&self, reference: &PrimitiveRef) -> GResult<Option<image::RgbaImage>> {
        reference.material.and_then(|index| primer_of(&self.json, index)).map(|texture| self.picture(texture)).transpose()
    }

    /// The picture of a paint material, whether its alpha is holes, and whether the picture lies over the paint by it.
    pub(crate) fn own_picture(&self, reference: &PrimitiveRef) -> GResult<Option<(image::RgbaImage, bool, bool)>> {
        let Some(material) = reference.material.and_then(|index| self.json["materials"].get(index)) else { return Ok(None) };
        let texture = &material["pbrMetallicRoughness"]["baseColorTexture"];
        if texture["texCoord"].as_u64().unwrap_or(0) != 0 {
            return Ok(None);
        }
        let Some(texture) = texture["index"].as_u64() else { return Ok(None) };
        Ok(Some((self.picture(texture)?, material["alphaMode"] == "MASK", material["alphaMode"] == "BLEND")))
    }

    /// Whether the picture of a paint material covers the paint as in the game, in light and not in the numbers of the picture.
    pub(crate) fn mixes_light(&self, reference: &PrimitiveRef) -> bool {
        reference.material.is_some_and(|index| self.json["materials"][index]["extras"]["light"] == true)
    }

    fn picture(&self, texture: u64) -> GResult<image::RgbaImage> {
        let wrong = || at("E_GLB", "A picture of the paint cannot be read.", format!("textures.{texture}"));
        let source = self.json["textures"][texture as usize]["source"].as_u64().ok_or_else(wrong)?;
        let view = self.json["images"][source as usize]["bufferView"].as_u64().ok_or_else(wrong)?;
        let view = &self.json["bufferViews"][view as usize];
        let start = view["byteOffset"].as_u64().unwrap_or(0) as usize;
        let length = view["byteLength"].as_u64().ok_or_else(wrong)? as usize;
        let bytes = start.checked_add(length).and_then(|end| self.bin.get(start..end)).ok_or_else(wrong)?;
        let mut reader = image::ImageReader::new(std::io::Cursor::new(bytes)).with_guessed_format().map_err(|_| wrong())?;
        let mut limits = image::Limits::default();
        (limits.max_image_width, limits.max_image_height) = (Some(4096), Some(4096));
        reader.limits(limits);
        Ok(reader.decode().map_err(|_| wrong())?.to_rgba8())
    }

    pub(crate) fn bake_uv_sets(&self, paint: &[PrimitiveRef]) -> GResult<Vec<usize>> {
        let all = self.uv_sets(paint)?;
        let mut ordered = Vec::new();
        for reference in paint {
            let Some(index) = reference.material else { continue };
            let material = self.array("materials")?.get(index).ok_or_else(|| at("E_GLB", "A paint material is missing.", format!("materials.{index}")))?;
            let texture = material.get("pbrMetallicRoughness").and_then(|pbr| pbr.get("baseColorTexture"));
            if let Some(texture) = texture {
                let set = texture.get("texCoord").and_then(Value::as_u64).unwrap_or(0) as usize;
                if all.contains(&set) && !ordered.contains(&set) {
                    ordered.push(set);
                }
            }
        }
        for set in all {
            if !ordered.contains(&set) {
                ordered.push(set);
            }
        }
        Ok(ordered)
    }

    fn uv_geometry(&self, reference: &PrimitiveRef, set: usize) -> GResult<(Vec<u32>, Vec<V2>)> {
        let primitive = self.primitive(reference)?;
        if primitive.get("mode").and_then(Value::as_u64).unwrap_or(4) != 4 {
            return Err(at("E_GLB_TRIANGLES", "Paint parts must contain triangles.", format!("meshes.{}.primitives.{}", reference.mesh, reference.primitive)));
        }
        let position = Self::attribute(primitive, "POSITION").ok_or_else(|| at("E_GLB_POSITION", "A paint part has no positions.", format!("meshes.{}.primitives.{}", reference.mesh, reference.primitive)))?;
        let vertex_count = self.accessor(position)?.count;
        let indices = self.indices(primitive, vertex_count)?;
        let uv_accessor = Self::attribute(primitive, &format!("TEXCOORD_{set}")).ok_or_else(|| at("E_PAINT_UV", format!("A paint part has no TEXCOORD_{set}."), format!("meshes.{}.primitives.{}", reference.mesh, reference.primitive)))?;
        let uvs = self.vector::<2>(uv_accessor, Kind::Vec2)?;
        if uvs.len() != vertex_count {
            return Err(error("E_GLB_ACCESSOR", "A paint part has different position and UV counts."));
        }
        Ok((indices, uvs))
    }

    pub(crate) fn clean_uv_set(&self, paint: &[PrimitiveRef], set: usize) -> GResult<bool> {
        let mut triangles = Vec::new();
        for reference in paint {
            let primitive = self.primitive(reference)?;
            if Self::attribute(primitive, &format!("TEXCOORD_{set}")).is_none() {
                return Ok(false);
            }
            let (indices, uvs) = self.uv_geometry(reference, set)?;
            for indices in indices.chunks_exact(3) {
                let uv = [uvs[indices[0] as usize], uvs[indices[1] as usize], uvs[indices[2] as usize]];
                if uv.iter().flatten().any(|v| !v.is_finite() || !(0.0..=1.0).contains(v)) {
                    return Ok(false);
                }
                let area = (uv[1][0] - uv[0][0]) * (uv[2][1] - uv[0][1]) - (uv[1][1] - uv[0][1]) * (uv[2][0] - uv[0][0]);
                if area <= 1e-14 {
                    return Ok(false);
                }
                triangles.push(uv);
            }
        }
        if triangles.len() > 5_000_000 {
            return Ok(false);
        }
        let mut exact = HashSet::new();
        for uv in &triangles {
            let mut points = uv.map(|p| [(p[0] * 1_000_000.0) as i64, (p[1] * 1_000_000.0) as i64]);
            points.sort();
            if !exact.insert(points.concat()) {
                return Ok(false);
            }
        }
        // A strict-interior occupancy grid catches partial overlaps without pairing every triangle.
        const GRID: usize = 128;
        let mut owner = vec![u32::MAX; GRID * GRID];
        let mut work = 0usize;
        for (index, uv) in triangles.iter().enumerate() {
            let min_x = uv.iter().map(|p| p[0]).fold(1.0f32, f32::min);
            let max_x = uv.iter().map(|p| p[0]).fold(0.0f32, f32::max);
            let min_y = uv.iter().map(|p| p[1]).fold(1.0f32, f32::min);
            let max_y = uv.iter().map(|p| p[1]).fold(0.0f32, f32::max);
            let x0 = (min_x * GRID as f32).floor().max(0.0) as usize;
            let x1 = (max_x * GRID as f32).ceil().min(GRID as f32) as usize;
            let y0 = (min_y * GRID as f32).floor().max(0.0) as usize;
            let y1 = (max_y * GRID as f32).ceil().min(GRID as f32) as usize;
            work = work.saturating_add((x1 - x0) * (y1 - y0));
            if work > 12_000_000 {
                return Ok(false);
            }
            for y in y0..y1 {
                for x in x0..x1 {
                    let p = [(x as f32 + 0.5) / GRID as f32, (y as f32 + 0.5) / GRID as f32];
                    let a = edge(uv[0], uv[1], p);
                    let b = edge(uv[1], uv[2], p);
                    let c = edge(uv[2], uv[0], p);
                    if a > 1e-7 && b > 1e-7 && c > 1e-7 {
                        let cell = &mut owner[y * GRID + x];
                        if *cell != u32::MAX && *cell as usize != index {
                            return Ok(false);
                        }
                        *cell = index as u32;
                    }
                }
            }
        }
        Ok(true)
    }
}

fn edge(a: V2, b: V2, p: V2) -> f32 {
    (b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0])
}

fn validate_transform(node: &Value, index: usize) -> GResult<()> {
    for (key, length) in [("matrix", 16), ("translation", 3), ("rotation", 4), ("scale", 3)] {
        if let Some(value) = node.get(key) {
            let valid = value.as_array().is_some_and(|values| values.len() == length && values.iter().all(|v| v.as_f64().is_some_and(|v| v.is_finite() && v.abs() <= f32::MAX as f64)));
            if !valid {
                return Err(at("E_GLB_TRANSFORM", format!("The node {key} must contain {length} finite numbers."), format!("nodes.{index}.{key}")));
            }
        }
    }
    Ok(())
}

struct FlatMesh {
    positions: Vec<f32>,
    source_positions: Vec<V3>,
    normals: Vec<f32>,
    indices: Vec<u32>,
    reference: PrimitiveRef,
}

struct OutputMesh {
    vertices: Vec<(V2, u32)>,
    indices: Vec<u32>,
}

struct PendingMesh {
    vertices: Vec<(V2, u32, i32)>,
    indices: Vec<u32>,
    ignored_triangles: usize,
}

struct ChartRect {
    mesh: usize,
    chart: i32,
    min: V2,
    max: V2,
    origin: V2,
    width: u32,
    height: u32,
    x: u32,
    y: u32,
    negative: bool,
}

fn shelf_pack(charts: &mut [ChartRect], side: u32) -> bool {
    let (mut x, mut y, mut shelf) = (0u32, 0u32, 0u32);
    for chart in charts.iter_mut() {
        if chart.width > side || chart.height > side {
            return false;
        }
        if x.saturating_add(chart.width) > side {
            x = 0;
            y = y.saturating_add(shelf);
            shelf = 0;
        }
        chart.x = x;
        chart.y = y;
        x += chart.width;
        shelf = shelf.max(chart.height);
    }
    y.saturating_add(shelf) <= side
}

/// The smallest square atlas side in atlas texels that holds every chart rectangle; no power-of-two rounding.
fn pack_chart_rects(charts: &mut [ChartRect], initial_side: u32) -> Option<u32> {
    charts.sort_by(|a, b| b.height.cmp(&a.height).then(b.width.cmp(&a.width)).then(a.mesh.cmp(&b.mesh)).then(a.chart.cmp(&b.chart)));
    let largest = charts.iter().map(|chart| chart.width.max(chart.height)).max().unwrap_or(1).max(1);
    let mut high = initial_side.max(largest).max(1);
    while !shelf_pack(charts, high) {
        high = high.checked_mul(2)?;
        if high > 1 << 20 {
            return None;
        }
    }
    let mut low = largest;
    while low < high {
        let mid = low + (high - low) / 2;
        if shelf_pack(charts, mid) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    shelf_pack(charts, low);
    Some(low)
}

pub fn unwrap(glb: &[u8]) -> Result<UnwrapResult, Vec<Problem>> {
    unwrap_model(glb).map_err(|problem| vec![problem])
}

pub(crate) fn unwrap_model(glb: &[u8]) -> GResult<UnwrapResult> {
    let model = Model::parse(glb)?;
    let paint = model.paint_primitives()?;
    let mut unique = BTreeMap::new();
    for reference in &paint {
        let key = (reference.mesh, reference.primitive);
        if unique.insert(key, reference.clone()).is_some() {
            return Err(at("E_PAINT_INSTANCING", "A paint mesh is used by more than one node; make a separate mesh for each copy.", format!("meshes.{}.primitives.{}", reference.mesh, reference.primitive)));
        }
    }
    let references: Vec<_> = unique.into_values().collect();
    let uv_set = model.uv_sets(&references)?.last().map_or(Ok(0), |set| set.checked_add(1).ok_or_else(|| error("E_PAINT_UV", "The model has too many UV sets.")))?;
    let mut flats = Vec::with_capacity(references.len());
    for reference in references {
        let primitive = model.primitive(&reference)?;
        let position = Model::attribute(primitive, "POSITION").ok_or_else(|| error("E_GLB_POSITION", "A paint part has no positions."))?;
        let positions = model.vector::<3>(position, Kind::Vec3)?;
        let indices = model.indices(primitive, positions.len())?;
        let normals = Model::attribute(primitive, "NORMAL").map(|accessor| model.vector::<3>(accessor, Kind::Vec3)).transpose()?;
        let mut flat_positions = Vec::with_capacity(positions.len() * 3);
        for position in &positions {
            flat_positions.extend_from_slice(position);
        }
        let flat_normals = normals.as_ref().map_or_else(Vec::new, |values| {
            let mut flattened = Vec::with_capacity(values.len() * 3);
            for normal in values {
                flattened.extend_from_slice(normal);
            }
            flattened
        });
        flats.push(FlatMesh { positions: flat_positions, source_positions: positions, normals: flat_normals, indices, reference });
    }
    let shapes: Vec<_> = flats.iter().map(|flat| xatlas::Shape { positions: &flat.positions, normals: &flat.normals, indices: &flat.indices }).collect();
    let (meshes, side) = xatlas::lay_out(&shapes).map_err(|refused| match refused.map(|n| &flats[n].reference) {
        Some(reference) => at("E_PAINT_UNWRAP", "The UV unwrapper rejected a paint mesh.", format!("meshes.{}.primitives.{}", reference.mesh, reference.primitive)),
        None => error("E_PAINT_UNWRAP", "The UV unwrapper could not make one clean texture atlas."),
    })?;
    let mut pending = Vec::with_capacity(flats.len());
    for (mesh, flat) in meshes.iter().zip(&flats) {
        let mut used = vec![false; mesh.vertices.len()];
        let mut kept_indices = Vec::with_capacity(mesh.indices.len());
        let mut ignored_triangles = 0;
        for triangle in mesh.indices.chunks_exact(3) {
            let mut ignored = false;
            for index in triangle {
                let vertex = mesh.vertices.get(*index as usize).ok_or_else(|| error("E_PAINT_UNWRAP", "The UV unwrapper returned an invalid triangle."))?;
                if vertex.atlas_index < 0 || vertex.chart_index < 0 {
                    ignored = true;
                    break;
                }
            }
            if ignored {
                ignored_triangles += 1;
                continue;
            }
            for index in triangle {
                let slot = used.get_mut(*index as usize).ok_or_else(|| error("E_PAINT_UNWRAP", "The UV unwrapper returned an invalid triangle."))?;
                *slot = true;
                kept_indices.push(*index);
            }
        }
        if kept_indices.is_empty() {
            return Err(at("E_PAINT_UNWRAP", "No triangle in this paint part could be placed in the UV atlas.", format!("meshes.{}.primitives.{}", flat.reference.mesh, flat.reference.primitive)));
        }
        let mut remap = vec![u32::MAX; mesh.vertices.len()];
        let mut vertices = Vec::with_capacity(mesh.vertices.len());
        for (output_index, vertex) in mesh.vertices.iter().enumerate() {
            if !used[output_index] {
                continue;
            }
            remap[output_index] = vertices.len() as u32;
            let original = vertex.xref;
            if original as usize >= flat.source_positions.len() {
                return Err(at("E_PAINT_UNWRAP", format!("The UV unwrapper returned vertex {} outside the {} vertices of this paint part.", original, flat.source_positions.len()), format!("meshes.{}.primitives.{}", flat.reference.mesh, flat.reference.primitive)));
            }
            if vertex.atlas_index != 0 {
                return Err(at("E_PAINT_UNWRAP", format!("The UV unwrapper returned atlas {} instead of the only atlas.", vertex.atlas_index), format!("meshes.{}.primitives.{}", flat.reference.mesh, flat.reference.primitive)));
            }
            if vertex.uv.iter().any(|v| !v.is_finite()) {
                return Err(at("E_PAINT_UNWRAP", "The UV unwrapper returned non-finite texture coordinates.", format!("meshes.{}.primitives.{}", flat.reference.mesh, flat.reference.primitive)));
            }
            vertices.push((vertex.uv, original, vertex.chart_index));
        }
        let mut indices = Vec::with_capacity(kept_indices.len());
        for index in &kept_indices {
            let mapped = remap[*index as usize];
            if mapped == u32::MAX {
                return Err(error("E_PAINT_UNWRAP", "A triangle points to an unmapped vertex."));
            }
            indices.push(mapped);
        }
        pending.push(PendingMesh { vertices, indices, ignored_triangles });
    }

    let mut bounds: BTreeMap<(usize, i32), (V2, V2, usize, usize)> = BTreeMap::new();
    for (mesh_index, mesh) in pending.iter().enumerate() {
        for (uv, _, chart) in &mesh.vertices {
            let entry = bounds.entry((mesh_index, *chart)).or_insert(([f32::INFINITY; 2], [f32::NEG_INFINITY; 2], 0, 0));
            for axis in 0..2 {
                entry.0[axis] = entry.0[axis].min(uv[axis]);
                entry.1[axis] = entry.1[axis].max(uv[axis]);
            }
        }
        for triangle in mesh.indices.chunks_exact(3) {
            let first = &mesh.vertices[triangle[0] as usize];
            let second = &mesh.vertices[triangle[1] as usize];
            let third = &mesh.vertices[triangle[2] as usize];
            let uv = [first.0, second.0, third.0];
            let area = (uv[1][0] - uv[0][0]) * (uv[2][1] - uv[0][1]) - (uv[1][1] - uv[0][1]) * (uv[2][0] - uv[0][0]);
            let entry = bounds.get_mut(&(mesh_index, first.2)).ok_or_else(|| error("E_PAINT_UNWRAP", "A triangle has no UV chart."))?;
            if area > 1e-8 {
                entry.2 += 1;
            } else if area < -1e-8 {
                entry.3 += 1;
            } else {
                return Err(error("E_PAINT_UNWRAP", "The UV unwrapper returned a degenerate triangle."));
            }
        }
    }
    let mut charts = Vec::with_capacity(bounds.len());
    for ((mesh, chart), (min, max, positive, negative)) in bounds {
        if positive > 0 && negative > 0 {
            return Err(error("E_PAINT_UNWRAP", "A UV chart has inconsistent winding."));
        }
        // Gutter of four atlas pixels each side: enough for conservative coverage and 4-texel dilation.
        let origin = [(min[0].floor() as i32 - 4).max(0) as f32, (min[1].floor() as i32 - 4).max(0) as f32];
        let far = [(max[0].ceil() as i32 + 4).max(0) as f32, (max[1].ceil() as i32 + 4).max(0) as f32];
        charts.push(ChartRect {
            mesh,
            chart,
            min,
            max,
            origin,
            width: (far[0] - origin[0]).max(1.0) as u32,
            height: (far[1] - origin[1]).max(1.0) as u32,
            x: 0,
            y: 0,
            negative: negative > 0,
        });
    }
    let side = pack_chart_rects(&mut charts, side[0].max(side[1])).ok_or_else(|| error("E_PAINT_UNWRAP", "The clean UV atlas would be too large."))?;
    let locations: BTreeMap<_, _> = charts.iter().enumerate().map(|(index, chart)| ((chart.mesh, chart.chart), index)).collect();
    for (mesh_index, mesh) in pending.iter_mut().enumerate() {
        for (uv, _, chart) in &mut mesh.vertices {
            let rect = locations.get(&(mesh_index, *chart)).and_then(|index| charts.get(*index)).ok_or_else(|| error("E_PAINT_UNWRAP", "A vertex has no packed UV chart."))?;
            let x = if rect.negative { rect.min[0] + rect.max[0] - uv[0] } else { uv[0] };
            *uv = [(rect.x as f32 + x - rect.origin[0]) / side as f32, (rect.y as f32 + uv[1] - rect.origin[1]) / side as f32];
            if uv.iter().any(|v| !v.is_finite() || !(0.0..=1.0).contains(v)) {
                return Err(error("E_PAINT_UNWRAP", "The packed UV atlas returned an invalid texture coordinate."));
            }
        }
    }
    let ignored_triangles = pending.iter().map(|mesh| mesh.ignored_triangles).sum();
    let outputs: Vec<_> = pending.into_iter().map(|mesh| OutputMesh {
        vertices: mesh.vertices.into_iter().map(|(uv, original, _)| (uv, original)).collect(),
        indices: mesh.indices,
    }).collect();

    let mut json = model.json.clone();
    let mut bin = model.bin.to_vec();
    for (flat, output) in flats.iter().zip(&outputs) {
        let original = model.primitive(&flat.reference)?.clone();
        let mut rebuilt = original.clone();
        let mut attributes = Map::new();
        if let Some(old_attributes) = original.get("attributes").and_then(Value::as_object) {
            for (semantic, accessor) in old_attributes {
                let accessor = accessor.as_u64().unwrap_or(usize::MAX as u64) as usize;
                let info = model.accessor(accessor)?;
                let mut bytes = Vec::with_capacity(output.vertices.len() * info.element_size);
                for (_, original_index) in &output.vertices {
                    bytes.extend_from_slice(model.element(&info, *original_index as usize)?);
                }
                let minmax = (semantic == "POSITION").then(|| position_minmax(&output.vertices, flat));
                let new_accessor = add_accessor(&mut json, &mut bin, &bytes, &info, output.vertices.len(), 34962, minmax)?;
                attributes.insert(semantic.clone(), json!(new_accessor));
            }
        }
        let mut uv_bytes = Vec::with_capacity(output.vertices.len() * 8);
        for (uv, _) in &output.vertices {
            uv_bytes.extend_from_slice(&uv[0].to_le_bytes());
            uv_bytes.extend_from_slice(&uv[1].to_le_bytes());
        }
        let uv_info = AccessorInfo { count: output.vertices.len(), component_type: 5126, component_size: 4, kind: Kind::Vec2, element_size: 8, stride: 8, start: 0, normalized: false };
        let uv_accessor = add_accessor(&mut json, &mut bin, &uv_bytes, &uv_info, output.vertices.len(), 34962, None)?;
        attributes.insert(format!("TEXCOORD_{uv_set}"), json!(uv_accessor));
        rebuilt["attributes"] = Value::Object(attributes);

        if let Some(targets) = original.get("targets").and_then(Value::as_array) {
            let mut new_targets = Vec::with_capacity(targets.len());
            for target in targets {
                let mut new_target = Map::new();
                for (semantic, accessor) in target.as_object().into_iter().flatten() {
                    let accessor = accessor.as_u64().unwrap_or(usize::MAX as u64) as usize;
                    let info = model.accessor(accessor)?;
                    let mut bytes = Vec::with_capacity(output.vertices.len() * info.element_size);
                    for (_, original_index) in &output.vertices {
                        bytes.extend_from_slice(model.element(&info, *original_index as usize)?);
                    }
                    let new_accessor = add_accessor(&mut json, &mut bin, &bytes, &info, output.vertices.len(), 34962, None)?;
                    new_target.insert(semantic.clone(), json!(new_accessor));
                }
                new_targets.push(Value::Object(new_target));
            }
            rebuilt["targets"] = Value::Array(new_targets);
        }
        let mut index_bytes = Vec::with_capacity(output.indices.len() * 4);
        for index in &output.indices {
            if *index as usize >= output.vertices.len() {
                return Err(error("E_PAINT_UNWRAP", "The UV unwrapper returned an invalid triangle."));
            }
            index_bytes.extend_from_slice(&index.to_le_bytes());
        }
        let index_info = AccessorInfo { count: output.indices.len(), component_type: 5125, component_size: 4, kind: Kind::Scalar, element_size: 4, stride: 4, start: 0, normalized: false };
        let index_accessor = add_accessor(&mut json, &mut bin, &index_bytes, &index_info, output.indices.len(), 34963, None)?;
        rebuilt["indices"] = json!(index_accessor);
        json["meshes"][flat.reference.mesh]["primitives"][flat.reference.primitive] = rebuilt;
    }
    let bytes = write_glb(&mut json, bin)?;
    Ok(UnwrapResult { model: bytes, uv_set, parts: flats.len(), ignored_triangles })
}

fn position_minmax(vertices: &[(V2, u32)], current: &FlatMesh) -> (Vec<f32>, Vec<f32>) {
    let mut min = [f32::INFINITY; 3];
    let mut max = [f32::NEG_INFINITY; 3];
    for (_, original) in vertices {
        let p = current.source_positions[*original as usize];
        for component in 0..3 {
            min[component] = min[component].min(p[component]);
            max[component] = max[component].max(p[component]);
        }
    }
    (min.to_vec(), max.to_vec())
}

fn add_accessor(
    json: &mut Value,
    bin: &mut Vec<u8>,
    bytes: &[u8],
    info: &AccessorInfo,
    count: usize,
    target: u32,
    minmax: Option<(Vec<f32>, Vec<f32>)>,
) -> GResult<usize> {
    if count > MAX_ACCESSOR_COUNT || bin.len().saturating_add(bytes.len()) > MAX_GLB_BYTES {
        return Err(error("E_GLB", "The unwrapped model would be too large."));
    }
    while bin.len() % 4 != 0 {
        bin.push(0);
    }
    let offset = bin.len();
    bin.extend_from_slice(bytes);
    if json.get("bufferViews").is_none() {
        json["bufferViews"] = json!([]);
    }
    let views = json["bufferViews"].as_array_mut().ok_or_else(|| error("E_GLB", "The buffer view list is invalid."))?;
    let view_index = views.len();
    views.push(json!({"buffer": 0, "byteOffset": offset, "byteLength": bytes.len(), "target": target}));
    if json.get("accessors").is_none() {
        json["accessors"] = json!([]);
    }
    let accessors = json["accessors"].as_array_mut().ok_or_else(|| error("E_GLB", "The accessor list is invalid."))?;
    let accessor_index = accessors.len();
    let mut accessor = json!({
        "bufferView": view_index,
        "componentType": info.component_type,
        "count": count,
        "type": info.kind.name()
    });
    if info.normalized {
        accessor["normalized"] = json!(true);
    }
    if let Some((min, max)) = minmax {
        accessor["min"] = json!(min);
        accessor["max"] = json!(max);
    }
    accessors.push(accessor);
    Ok(accessor_index)
}

fn write_glb(json: &mut Value, mut binary: Vec<u8>) -> GResult<Vec<u8>> {
    while binary.len() % 4 != 0 {
        binary.push(0);
    }
    json["buffers"][0]["byteLength"] = json!(binary.len());
    let mut json_bytes = serde_json::to_vec(json).map_err(|_| error("E_GLB", "The model JSON cannot be written."))?;
    while json_bytes.len() % 4 != 0 {
        json_bytes.push(b' ');
    }
    let length = 12usize.checked_add(8 + json_bytes.len() + 8 + binary.len()).ok_or_else(|| error("E_GLB", "The model is too large."))?;
    if length > MAX_GLB_BYTES {
        return Err(error("E_GLB", "The model is larger than 256 MiB."));
    }
    let mut out = Vec::with_capacity(length);
    out.extend_from_slice(b"glTF");
    out.extend_from_slice(&2u32.to_le_bytes());
    out.extend_from_slice(&(length as u32).to_le_bytes());
    out.extend_from_slice(&(json_bytes.len() as u32).to_le_bytes());
    out.extend_from_slice(b"JSON");
    out.extend_from_slice(&json_bytes);
    out.extend_from_slice(&(binary.len() as u32).to_le_bytes());
    out.extend_from_slice(b"BIN\0");
    out.extend_from_slice(&binary);
    Ok(out)
}

pub(crate) fn with_paint_texture(model: &Model, png: &[u8], uv_set: usize, metallic: f32, pearl: f32) -> GResult<Vec<u8>> {
    let paint = model.paint_primitives()?;
    let mut json = model.json.clone();
    let mut bin = model.bin.to_vec();
    while bin.len() % 4 != 0 {
        bin.push(0);
    }
    let offset = bin.len();
    bin.extend_from_slice(png);
    let views = json.get("bufferViews").and_then(Value::as_array).cloned().unwrap_or_default();
    let mut views = views;
    let view = views.len();
    views.push(json!({"buffer": 0, "byteOffset": offset, "byteLength": png.len()}));
    json["bufferViews"] = Value::Array(views);
    let images = json.get("images").and_then(Value::as_array).cloned().unwrap_or_default();
    let mut images = images;
    let image = images.len();
    images.push(json!({"name": "GT Studio Paint", "bufferView": view, "mimeType": "image/png"}));
    json["images"] = Value::Array(images);
    let textures = json.get("textures").and_then(Value::as_array).cloned().unwrap_or_default();
    let mut textures = textures;
    let texture = textures.len();
    textures.push(json!({"source": image}));
    json["textures"] = Value::Array(textures);
    let mut materials = HashSet::new();
    for reference in paint {
        if let Some(material) = reference.material {
            materials.insert(material);
        }
    }
    for index in materials {
        let material = json["materials"].get_mut(index).ok_or_else(|| error("E_GLB", "A paint material is missing."))?;
        if material.get("pbrMetallicRoughness").is_none() {
            material["pbrMetallicRoughness"] = json!({});
        }
        material["pbrMetallicRoughness"]["baseColorTexture"] = json!({"index": texture, "texCoord": uv_set});
        material["pbrMetallicRoughness"]["baseColorFactor"] = json!([1., 1., 1., 1.]);
        material["pbrMetallicRoughness"]["metallicFactor"] = json!(metallic);
        if pearl > 0.0 {
            if material.get("extras").is_none() {
                material["extras"] = json!({});
            }
            material["extras"]["gtBeyondPearl"] = json!(pearl);
        }
    }
    write_glb(&mut json, bin)
}
