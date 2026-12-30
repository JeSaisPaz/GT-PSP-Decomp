use std::io::Cursor;

use gltf::mesh::Mode;
use serde_json::Value;

use crate::{math::{Bounds, Mat4, Vec2, Vec3}, Problem};

pub(crate) const MAX_GLB_BYTES: usize = 256 * 1024 * 1024;
const MAX_JSON_BYTES: usize = 16 * 1024 * 1024;
const MAX_VERTICES: usize = 1_000_000;
const MAX_TRIANGLES: usize = 1_000_000;
const MAX_ACCESSOR_VALUES: usize = 8_000_000;
const MAX_IMAGE_SIDE: u32 = 4096;
const MAX_IMAGE_BYTES: u64 = 64 * 1024 * 1024;
const MAX_TOTAL_IMAGE_BYTES: u64 = 256 * 1024 * 1024;

#[derive(Clone, Copy, Debug, Default)]
pub(crate) struct Vertex {
    pub position: Vec3,
    pub normal: Vec3,
    pub tangent: Vec3,
    pub tangent_w: f32,
    pub uv0: Vec2,
    pub uv1: Vec2,
}

pub(crate) struct Primitive {
    pub vertices: Vec<Vertex>,
    pub indices: Vec<u32>,
    pub material: usize,
    pub path: String,
    pub bounds: Bounds,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub(crate) enum AlphaMode { Opaque, Mask, Blend }

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub(crate) enum Wrap { Repeat, Clamp, Mirror }

#[derive(Clone, Copy, Debug)]
pub(crate) struct TextureRef {
    pub image: usize,
    pub tex_coord: u32,
    pub offset: Vec2,
    pub scale: Vec2,
    pub rotation: f32,
    pub wrap_s: Wrap,
    pub wrap_t: Wrap,
}

pub(crate) struct Material {
    pub base_colour: [f32; 4],
    pub base_texture: Option<TextureRef>,
    pub metallic: f32,
    pub roughness: f32,
    pub metallic_roughness_texture: Option<TextureRef>,
    pub normal_texture: Option<TextureRef>,
    pub normal_scale: f32,
    pub occlusion_texture: Option<TextureRef>,
    pub occlusion_strength: f32,
    pub emissive_factor: [f32; 3],
    pub emissive_texture: Option<TextureRef>,
    pub alpha_mode: AlphaMode,
    pub alpha_cutoff: f32,
    pub double_sided: bool,
    pub transmission: f32,
    pub unlit: bool,
}

impl Default for Material {
    fn default() -> Self {
        Self {
            base_colour: [1.0; 4], base_texture: None,
            metallic: 1.0, roughness: 1.0, metallic_roughness_texture: None,
            normal_texture: None, normal_scale: 1.0, occlusion_texture: None, occlusion_strength: 1.0,
            emissive_factor: [0.0; 3], emissive_texture: None, alpha_mode: AlphaMode::Opaque,
            alpha_cutoff: 0.5, double_sided: false, transmission: 0.0, unlit: false,
        }
    }
}

pub(crate) struct Texture {
    pub width: u32,
    pub height: u32,
    pub rgba: Vec<u8>,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub(crate) enum WheelClass { FrontLeft, FrontRight, RearLeft, RearRight }

#[derive(Clone, Debug)]
pub(crate) struct WheelMarker {
    pub centre: Vec3,
    pub radius: f32,
    pub class: WheelClass,
}

pub(crate) struct Scene {
    pub primitives: Vec<Primitive>,
    pub materials: Vec<Material>,
    pub textures: Vec<Texture>,
    pub bounds: Bounds,
    pub wheels: Vec<WheelMarker>,
}

struct WheelCandidate {
    class: WheelClass,
    path: String,
    centre: Vec3,
    name_length: usize,
}

pub(crate) fn load(bytes: &[u8]) -> Result<Scene, Problem> {
    if bytes.len() > MAX_GLB_BYTES { return Err(Problem::new("E_GLB_TOO_LARGE", "The GLB is larger than the 256 MiB limit.")); }
    let (json, binary) = parse_and_check(bytes)?;
    let gltf = gltf::Gltf::from_slice(bytes).map_err(|error| Problem::new("E_GLB", format!("The GLB is not valid: {error}.")))?;
    let buffer = gltf.blob.as_deref().unwrap_or(binary);
    let textures_json = array(&json, "textures", 1024)?;
    let samplers_json = array(&json, "samplers", 1024)?;
    let images_json = array(&json, "images", 256)?;
    let mut textures = Vec::with_capacity(images_json.len());
    let mut total_image_bytes = 0u64;
    for image in images_json {
        if image.get("uri").is_some() { return Err(external_resource()); }
        let view_index = usize_value(image, "bufferView")?;
        let view = json["bufferViews"].get(view_index).ok_or_else(|| Problem::new("E_GLB", "An image points outside the buffer views."))?;
        let offset = usize_value(view, "byteOffset").unwrap_or(0);
        let length = usize_value(view, "byteLength")?;
        let source = binary.get(offset..offset.checked_add(length).ok_or_else(|| Problem::new("E_GLB", "An image offset is too large."))?).ok_or_else(|| Problem::new("E_GLB", "An image points outside the binary chunk."))?;
        let texture = decode_image(source, &mut total_image_bytes)?;
        textures.push(texture);
    }

    let mut materials = Vec::with_capacity(array(&json, "materials", 1024)?.len() + 1);
    for value in array(&json, "materials", 1024)? {
        materials.push(parse_material(value, textures_json, samplers_json)?);
    }
    let default_material = materials.len();
    materials.push(Material::default());

    let mut scene = Scene { primitives: Vec::new(), materials, textures, bounds: Bounds::empty(), wheels: Vec::new() };
    let mut candidates = Vec::new();
    let mut visited = vec![false; array(&json, "nodes", 4096)?.len()];
    let mut vertex_count = 0usize;
    let mut triangle_count = 0usize;
    let document_scene = gltf.default_scene().or_else(|| gltf.scenes().next()).ok_or_else(|| Problem::new("E_EMPTY_MODEL", "The GLB has no scene to draw."))?;
    for node in document_scene.nodes() {
        visit_node(&node, Mat4::identity(), "", 0, &mut visited, buffer, default_material, &mut scene, &mut candidates, &mut vertex_count, &mut triangle_count)?;
    }
    if scene.primitives.is_empty() || scene.bounds.is_empty() { return Err(Problem::new("E_EMPTY_MODEL", "The model has no triangles to draw.")); }
    scene.wheels = wheel_markers(&candidates, &scene);
    Ok(scene)
}

#[allow(clippy::too_many_arguments)]
fn visit_node(
    node: &gltf::Node<'_>, parent: Mat4, parent_path: &str, depth: usize, visited: &mut [bool], buffer: &[u8], default_material: usize,
    scene: &mut Scene, candidates: &mut Vec<WheelCandidate>, vertex_count: &mut usize, triangle_count: &mut usize,
) -> Result<(), Problem> {
    if depth >= 256 || visited[node.index()] {
        return Err(Problem::new("E_GLB", "The node graph is cyclic, repeated, or deeper than 256 nodes."));
    }
    visited[node.index()] = true;
    let world = parent.multiply(Mat4(node.transform().matrix()));
    let name = node.name().map(str::to_owned).unwrap_or_else(|| format!("node_{}", node.index()));
    let path = if parent_path.is_empty() { name.clone() } else { format!("{parent_path}/{name}") };
    if let Some(class) = wheel_class(&name) {
        candidates.push(WheelCandidate { class, path: path.clone(), centre: world.translation(), name_length: name.chars().filter(|c| c.is_ascii_alphanumeric()).count() });
    }
    if let Some(mesh) = node.mesh() {
        for primitive in mesh.primitives() {
            if !matches!(primitive.mode(), Mode::Triangles | Mode::TriangleStrip | Mode::TriangleFan) { continue; }
            let loaded = load_primitive(&primitive, world, buffer, default_material, path.clone(), vertex_count, triangle_count)?;
            scene.bounds.include_bounds(loaded.bounds);
            scene.primitives.push(loaded);
        }
    }
    for child in node.children() {
        visit_node(&child, world, &path, depth + 1, visited, buffer, default_material, scene, candidates, vertex_count, triangle_count)?;
    }
    Ok(())
}

fn load_primitive(
    primitive: &gltf::Primitive<'_>, world: Mat4, buffer: &[u8], default_material: usize, path: String,
    vertex_count: &mut usize, triangle_count: &mut usize,
) -> Result<Primitive, Problem> {
    let reader = primitive.reader(|_| Some(buffer));
    let positions: Vec<[f32; 3]> = reader.read_positions().ok_or_else(|| Problem::new("E_GLB", "A triangle primitive has no positions."))?.take(MAX_VERTICES + 1).collect();
    if positions.is_empty() || positions.len() > MAX_VERTICES || *vertex_count + positions.len() > MAX_VERTICES {
        return Err(Problem::new("E_MODEL_TOO_LARGE", "The model has more than one million vertices."));
    }
    if positions.iter().flatten().any(|v| !v.is_finite()) { return Err(Problem::new("E_GLB", "A vertex position is not finite.")); }
    let normals: Option<Vec<[f32; 3]>> = reader.read_normals().map(|values| values.take(MAX_VERTICES + 1).collect());
    let tangents: Option<Vec<[f32; 4]>> = reader.read_tangents().map(|values| values.take(MAX_VERTICES + 1).collect());
    let uv0: Option<Vec<[f32; 2]>> = reader.read_tex_coords(0).map(|values| values.into_f32().take(MAX_VERTICES + 1).collect());
    let uv1: Option<Vec<[f32; 2]>> = reader.read_tex_coords(1).map(|values| values.into_f32().take(MAX_VERTICES + 1).collect());
    if normals.as_ref().is_some_and(|v| v.len() != positions.len()) || tangents.as_ref().is_some_and(|v| v.len() != positions.len()) {
        return Err(Problem::new("E_GLB", "A vertex attribute has a different count from the positions."));
    }
    for values in [&uv0, &uv1] {
        if values.as_ref().is_some_and(|v| v.len() != positions.len()) { return Err(Problem::new("E_GLB", "A texture coordinate attribute has a different count from the positions.")); }
    }

    let mut vertices = Vec::with_capacity(positions.len());
    let mut bounds = Bounds::empty();
    for (index, position) in positions.iter().enumerate() {
        let position = world.point(Vec3::from(*position));
        let normal = normals.as_ref().map(|v| world.normal(Vec3::from(v[index])).normalize()).unwrap_or(Vec3::ZERO);
        let tangent = tangents.as_ref().map(|v| world.vector(Vec3::from([v[index][0], v[index][1], v[index][2]])).normalize()).unwrap_or(Vec3::ZERO);
        let vertex = Vertex {
            position, normal, tangent,
            tangent_w: tangents.as_ref().map(|v| if v[index][3] < 0.0 { -1.0 } else { 1.0 }).unwrap_or(1.0),
            uv0: uv0.as_ref().map(|v| Vec2::new(v[index][0], v[index][1])).unwrap_or_default(),
            uv1: uv1.as_ref().map(|v| Vec2::new(v[index][0], v[index][1])).unwrap_or_else(|| uv0.as_ref().map(|v| Vec2::new(v[index][0], v[index][1])).unwrap_or_default()),
        };
        if !position.is_finite() { return Err(Problem::new("E_GLB", "A node transform produced a position that is not finite.")); }
        bounds.include(position);
        vertices.push(vertex);
    }

    let index_values: Vec<u32> = match reader.read_indices() {
        Some(values) => values.into_u32().take(MAX_TRIANGLES * 3 + 3).collect(),
        None => (0..positions.len() as u32).take(MAX_TRIANGLES * 3 + 3).collect(),
    };
    let mut indices = Vec::with_capacity(index_values.len());
    match primitive.mode() {
        Mode::Triangles => {
            if index_values.len() % 3 != 0 { return Err(Problem::new("E_GLB", "A triangle primitive has an incomplete triangle.")); }
            indices.extend_from_slice(&index_values);
        }
        Mode::TriangleStrip => {
            for i in 0..index_values.len().saturating_sub(2) {
                if i % 2 == 0 { indices.extend_from_slice(&[index_values[i], index_values[i + 1], index_values[i + 2]]); }
                else { indices.extend_from_slice(&[index_values[i + 1], index_values[i], index_values[i + 2]]); }
            }
        }
        Mode::TriangleFan => {
            for i in 1..index_values.len().saturating_sub(1) { indices.extend_from_slice(&[index_values[0], index_values[i], index_values[i + 1]]); }
        }
        _ => unreachable!(),
    }
    if indices.len() / 3 > MAX_TRIANGLES || *triangle_count + indices.len() / 3 > MAX_TRIANGLES {
        return Err(Problem::new("E_MODEL_TOO_LARGE", "The model has more than one million triangles."));
    }
    if indices.iter().any(|index| *index as usize >= vertices.len()) { return Err(Problem::new("E_GLB", "A triangle points outside its vertices.")); }
    *vertex_count += vertices.len();
    *triangle_count += indices.len() / 3;

    if normals.is_none() { compute_normals(&mut vertices, &indices); }
    if tangents.is_none() { compute_tangents(&mut vertices, &indices); }
    Ok(Primitive { vertices, indices, material: primitive.material().index().unwrap_or(default_material), path, bounds })
}

fn compute_normals(vertices: &mut [Vertex], indices: &[u32]) {
    for triangle in indices.chunks_exact(3) {
        let [a, b, c] = [triangle[0] as usize, triangle[1] as usize, triangle[2] as usize];
        let normal = (vertices[b].position - vertices[a].position).cross(vertices[c].position - vertices[a].position);
        vertices[a].normal += normal; vertices[b].normal += normal; vertices[c].normal += normal;
    }
    for vertex in vertices { vertex.normal = vertex.normal.normalize(); }
}

fn compute_tangents(vertices: &mut [Vertex], indices: &[u32]) {
    for triangle in indices.chunks_exact(3) {
        let [a, b, c] = [triangle[0] as usize, triangle[1] as usize, triangle[2] as usize];
        let edge1 = vertices[b].position - vertices[a].position;
        let edge2 = vertices[c].position - vertices[a].position;
        let du1 = vertices[b].uv0 - vertices[a].uv0;
        let du2 = vertices[c].uv0 - vertices[a].uv0;
        let determinant = du1.x * du2.y - du2.x * du1.y;
        if determinant.abs() < 1e-12 { continue; }
        let tangent = (edge1 * du2.y - edge2 * du1.y) / determinant;
        vertices[a].tangent += tangent; vertices[b].tangent += tangent; vertices[c].tangent += tangent;
    }
    for vertex in vertices {
        let normal = vertex.normal;
        let tangent = vertex.tangent - normal * normal.dot(vertex.tangent);
        vertex.tangent = if tangent.length_squared() > 1e-20 { tangent.normalize() } else { normal.cross(Vec3::Y).normalize() };
        if vertex.tangent.length_squared() < 0.5 { vertex.tangent = normal.cross(Vec3::X).normalize(); }
    }
}

impl std::ops::Sub for Vec2 {
    type Output = Self;
    fn sub(self, rhs: Self) -> Self { Self::new(self.x - rhs.x, self.y - rhs.y) }
}

fn parse_material(value: &Value, textures: &[Value], samplers: &[Value]) -> Result<Material, Problem> {
    let pbr = &value["pbrMetallicRoughness"];
    let mut material = Material {
        base_colour: factor4(&pbr["baseColorFactor"], [1.0; 4])?,
        base_texture: texture_ref(&pbr["baseColorTexture"], textures, samplers)?,
        metallic: factor1(&pbr["metallicFactor"], 1.0)?,
        roughness: factor1(&pbr["roughnessFactor"], 1.0)?,
        metallic_roughness_texture: texture_ref(&pbr["metallicRoughnessTexture"], textures, samplers)?,
        normal_texture: texture_ref(&value["normalTexture"], textures, samplers)?,
        normal_scale: factor1(&value["normalTexture"]["scale"], 1.0)?,
        occlusion_texture: texture_ref(&value["occlusionTexture"], textures, samplers)?,
        occlusion_strength: factor1(&value["occlusionTexture"]["strength"], 1.0)?,
        emissive_factor: factor3(&value["emissiveFactor"], [0.0; 3])?,
        emissive_texture: texture_ref(&value["emissiveTexture"], textures, samplers)?,
        alpha_cutoff: factor1(&value["alphaCutoff"], 0.5)?,
        double_sided: value["doubleSided"].as_bool().unwrap_or(false),
        transmission: factor1(&value["extensions"]["KHR_materials_transmission"]["transmissionFactor"], 0.0)?,
        unlit: value["extensions"]["KHR_materials_unlit"].is_object(),
        ..Material::default()
    };
    material.alpha_mode = match value["alphaMode"].as_str().unwrap_or("OPAQUE") {
        "OPAQUE" => AlphaMode::Opaque, "MASK" => AlphaMode::Mask, "BLEND" => AlphaMode::Blend,
        _ => return Err(Problem::new("E_GLB", "A material has an unknown alpha mode.")),
    };
    if material.base_colour.iter().any(|v| !v.is_finite() || *v < 0.0)
        || !material.metallic.is_finite() || !material.roughness.is_finite()
        || !material.normal_scale.is_finite() || !material.occlusion_strength.is_finite()
        || !material.transmission.is_finite() {
        return Err(Problem::new("E_GLB", "A material factor is not finite."));
    }
    material.metallic = material.metallic.clamp(0.0, 1.0);
    material.roughness = material.roughness.clamp(0.04, 1.0);
    material.transmission = material.transmission.clamp(0.0, 1.0);
    Ok(material)
}

fn texture_ref(value: &Value, textures: &[Value], samplers: &[Value]) -> Result<Option<TextureRef>, Problem> {
    if value.is_null() { return Ok(None); }
    let texture_index = usize_value(value, "index")?;
    let texture = textures.get(texture_index).ok_or_else(|| Problem::new("E_GLB", "A material points outside the textures."))?;
    let image = usize_value(texture, "source")?;
    let transform = &value["extensions"]["KHR_texture_transform"];
    let tex_coord = if transform["texCoord"].is_u64() { usize_value(transform, "texCoord")? as u32 } else { usize_value(value, "texCoord").unwrap_or(0) as u32 };
    if tex_coord > 1 { return Err(Problem::new("E_UNSUPPORTED", "Only the first two texture coordinate sets can be rendered.")); }
    let (wrap_s, wrap_t) = if let Some(sampler) = usize_value(texture, "sampler").ok().and_then(|index| samplers.get(index)) {
        (wrap(sampler["wrapS"].as_u64().unwrap_or(10497))?, wrap(sampler["wrapT"].as_u64().unwrap_or(10497))?)
    } else { (Wrap::Repeat, Wrap::Repeat) };
    Ok(Some(TextureRef {
        image, tex_coord,
        offset: vec2(&transform["offset"], [0.0, 0.0])?,
        scale: vec2(&transform["scale"], [1.0, 1.0])?,
        rotation: factor1(&transform["rotation"], 0.0)?,
        wrap_s, wrap_t,
    }))
}

fn wrap(value: u64) -> Result<Wrap, Problem> {
    match value { 10497 => Ok(Wrap::Repeat), 33071 => Ok(Wrap::Clamp), 33648 => Ok(Wrap::Mirror), _ => Err(Problem::new("E_GLB", "A texture has an unknown wrapping mode.")) }
}

fn decode_image(bytes: &[u8], total: &mut u64) -> Result<Texture, Problem> {
    let limits = || {
        let mut limits = image::Limits::default();
        limits.max_image_width = Some(MAX_IMAGE_SIDE);
        limits.max_image_height = Some(MAX_IMAGE_SIDE);
        limits.max_alloc = Some(MAX_IMAGE_BYTES);
        limits
    };
    let make_reader = || image::ImageReader::new(Cursor::new(bytes)).with_guessed_format();
    let mut reader = make_reader().map_err(|error| Problem::new("E_TEXTURE", format!("Could not identify a texture: {error}.")))?;
    reader.limits(limits());
    let (width, height) = reader.into_dimensions().map_err(|error| Problem::new("E_TEXTURE", format!("Could not read a texture's size: {error}.")))?;
    let pixels = (width as u64).checked_mul(height as u64).and_then(|pixels| pixels.checked_mul(4)).ok_or_else(|| Problem::new("E_TEXTURE", "A texture is too large."))?;
    if width == 0 || height == 0 || width > MAX_IMAGE_SIDE || height > MAX_IMAGE_SIDE || pixels > MAX_IMAGE_BYTES {
        return Err(Problem::new("E_TEXTURE_TOO_LARGE", "A texture exceeds the 4096×4096 or 64 MiB limit."));
    }
    *total = total.saturating_add(pixels);
    if *total > MAX_TOTAL_IMAGE_BYTES { return Err(Problem::new("E_TEXTURE_TOO_LARGE", "The textures together exceed the 256 MiB limit.")); }
    let mut reader = make_reader().map_err(|error| Problem::new("E_TEXTURE", format!("Could not identify a texture: {error}.")))?;
    reader.limits(limits());
    let decoded = reader.decode().map_err(|error| Problem::new("E_TEXTURE", format!("Could not decode a texture: {error}.")))?.to_rgba8();
    Ok(Texture { width, height, rgba: decoded.into_raw() })
}

fn parse_and_check(bytes: &[u8]) -> Result<(Value, &[u8]), Problem> {
    if bytes.len() < 20 || &bytes[0..4] != b"glTF" { return Err(Problem::new("E_GLB", "The file does not start with the GLB signature.")); }
    if u32::from_le_bytes(bytes[4..8].try_into().unwrap()) != 2 { return Err(Problem::new("E_GLB", "Only GLB version 2 is supported.")); }
    let declared = u32::from_le_bytes(bytes[8..12].try_into().unwrap()) as usize;
    if declared != bytes.len() { return Err(Problem::new("E_GLB", "The GLB length does not match its header.")); }
    let mut offset = 12usize;
    let mut json = None;
    let mut binary = None;
    while offset < bytes.len() {
        if bytes.len() - offset < 8 { return Err(Problem::new("E_GLB", "The GLB has an incomplete chunk header.")); }
        let length = u32::from_le_bytes(bytes[offset..offset + 4].try_into().unwrap()) as usize;
        let kind = u32::from_le_bytes(bytes[offset + 4..offset + 8].try_into().unwrap());
        offset += 8;
        let end = offset.checked_add(length).filter(|end| *end <= bytes.len()).ok_or_else(|| Problem::new("E_GLB", "A GLB chunk points outside the file."))?;
        match kind {
            0x4e4f534a if json.is_none() && binary.is_none() => {
                if length > MAX_JSON_BYTES { return Err(Problem::new("E_GLB_TOO_LARGE", "The GLB JSON is larger than 16 MiB.")); }
                json = Some(serde_json::from_slice(&bytes[offset..end]).map_err(|error| Problem::new("E_GLB", format!("The GLB JSON is not valid: {error}.")))?);
            }
            0x004e4942 if json.is_some() && binary.is_none() => binary = Some(&bytes[offset..end]),
            _ => {}
        }
        offset = end;
    }
    let json = json.ok_or_else(|| Problem::new("E_GLB", "The GLB has no JSON chunk."))?;
    let binary = binary.unwrap_or(&[]);
    check_json(&json, binary)?;
    Ok((json, binary))
}

fn check_json(json: &Value, binary: &[u8]) -> Result<(), Problem> {
    let buffers = array(json, "buffers", 8)?;
    if buffers.len() != 1 || buffers[0].get("uri").is_some() { return Err(external_resource()); }
    let buffer_length = usize_value(&buffers[0], "byteLength")?;
    if buffer_length > binary.len() { return Err(Problem::new("E_GLB", "The buffer is longer than the binary chunk.")); }
    let views = array(json, "bufferViews", 131_072)?;
    for view in views {
        if usize_value(view, "buffer")? != 0 { return Err(external_resource()); }
        let offset = usize_value(view, "byteOffset").unwrap_or(0);
        let length = usize_value(view, "byteLength")?;
        if offset.checked_add(length).is_none_or(|end| end > buffer_length) { return Err(Problem::new("E_GLB", "A buffer view points outside the buffer.")); }
    }
    let accessors = array(json, "accessors", 131_072)?;
    let mut total_values = 0usize;
    for accessor in accessors {
        if accessor.get("sparse").is_some() { return Err(Problem::new("E_UNSUPPORTED", "Sparse accessors are not supported.")); }
        let count = usize_value(accessor, "count")?;
        total_values = total_values.saturating_add(count);
        if total_values > MAX_ACCESSOR_VALUES { return Err(Problem::new("E_MODEL_TOO_LARGE", "The GLB has too many accessor values.")); }
        let view_index = usize_value(accessor, "bufferView")?;
        let view = views.get(view_index).ok_or_else(|| Problem::new("E_GLB", "An accessor points outside the buffer views."))?;
        let component = usize_value(accessor, "componentType")?;
        let component_bytes = match component { 5120 | 5121 => 1, 5122 | 5123 => 2, 5125 | 5126 => 4, _ => return Err(Problem::new("E_GLB", "An accessor has an unknown component type.")) };
        let components = match accessor["type"].as_str() { Some("SCALAR") => 1, Some("VEC2") => 2, Some("VEC3") => 3, Some("VEC4") => 4, Some("MAT2") => 4, Some("MAT3") => 9, Some("MAT4") => 16, _ => return Err(Problem::new("E_GLB", "An accessor has an unknown type.")) };
        if components > 4 && component_bytes < 4 { return Err(Problem::new("E_UNSUPPORTED", "Packed matrix accessors are not supported.")); }
        let element = component_bytes * components;
        let stride = usize_value(view, "byteStride").unwrap_or(element);
        if stride < element { return Err(Problem::new("E_GLB", "An accessor's byte stride is too small.")); }
        let needed = if count == 0 { 0 } else { stride.checked_mul(count - 1).and_then(|n| n.checked_add(element)).ok_or_else(|| Problem::new("E_GLB", "An accessor is too large."))? };
        let start = usize_value(accessor, "byteOffset").unwrap_or(0).checked_add(needed).ok_or_else(|| Problem::new("E_GLB", "An accessor offset is too large."))?;
        if start > usize_value(view, "byteLength")? { return Err(Problem::new("E_GLB", "An accessor points outside its buffer view.")); }
    }
    array(json, "nodes", 4096)?;
    array(json, "meshes", 4096)?;
    array(json, "materials", 1024)?;
    array(json, "textures", 1024)?;
    array(json, "samplers", 1024)?;
    let images = array(json, "images", 256)?;
    for image in images {
        if image.get("uri").is_some() { return Err(external_resource()); }
        let view = usize_value(image, "bufferView")?;
        if view >= views.len() { return Err(Problem::new("E_GLB", "An image points outside the buffer views.")); }
        if usize_value(&views[view], "byteLength")? > MAX_IMAGE_BYTES as usize { return Err(Problem::new("E_TEXTURE_TOO_LARGE", "An encoded texture is larger than 64 MiB.")); }
        if !matches!(image["mimeType"].as_str(), Some("image/png" | "image/jpeg")) { return Err(Problem::new("E_UNSUPPORTED", "Only PNG and JPEG textures are supported.")); }
    }
    let mut triangles = 0usize;
    for mesh in array(json, "meshes", 4096)? {
        let primitives = mesh["primitives"].as_array().ok_or_else(|| Problem::new("E_GLB", "A mesh has no primitive list."))?;
        if primitives.len() > 8192 { return Err(Problem::new("E_MODEL_TOO_LARGE", "A mesh has too many primitives.")); }
        for primitive in primitives {
            let mode = primitive["mode"].as_u64().unwrap_or(4);
            if !matches!(mode, 4 | 5 | 6) { continue; }
            let accessor_index = if let Some(index) = primitive["indices"].as_u64() { index as usize } else { primitive["attributes"]["POSITION"].as_u64().ok_or_else(|| Problem::new("E_GLB", "A primitive has no positions."))? as usize };
            let accessor = accessors.get(accessor_index).ok_or_else(|| Problem::new("E_GLB", "A primitive points outside the accessors."))?;
            let count = usize_value(accessor, "count")?;
            triangles = triangles.saturating_add(if mode == 4 { count / 3 } else { count.saturating_sub(2) });
            if triangles > MAX_TRIANGLES { return Err(Problem::new("E_MODEL_TOO_LARGE", "The model has more than one million triangles.")); }
        }
    }
    Ok(())
}

fn array<'a>(json: &'a Value, key: &str, maximum: usize) -> Result<&'a [Value], Problem> {
    match json.get(key) {
        None => Ok(&[]),
        Some(Value::Array(values)) if values.len() <= maximum => Ok(values),
        Some(Value::Array(_)) => Err(Problem::new("E_MODEL_TOO_LARGE", format!("The GLB has too many {key}."))),
        _ => Err(Problem::new("E_GLB", format!("The GLB field {key} is not a list."))),
    }
}

fn usize_value(value: &Value, key: &str) -> Result<usize, Problem> {
    value.get(key).and_then(Value::as_u64).and_then(|v| usize::try_from(v).ok()).ok_or_else(|| Problem::new("E_GLB", format!("The GLB field {key} is missing or too large.")))
}

fn factor1(value: &Value, default: f32) -> Result<f32, Problem> {
    if value.is_null() { return Ok(default); }
    value.as_f64().map(|v| v as f32).ok_or_else(|| Problem::new("E_GLB", "A material factor is not a number."))
}
fn factor3(value: &Value, default: [f32; 3]) -> Result<[f32; 3], Problem> {
    if value.is_null() { return Ok(default); }
    let array = value.as_array().filter(|v| v.len() == 3).ok_or_else(|| Problem::new("E_GLB", "A colour factor does not have three components."))?;
    Ok([factor1(&array[0], 0.0)?, factor1(&array[1], 0.0)?, factor1(&array[2], 0.0)?])
}
fn factor4(value: &Value, default: [f32; 4]) -> Result<[f32; 4], Problem> {
    if value.is_null() { return Ok(default); }
    let array = value.as_array().filter(|v| v.len() == 4).ok_or_else(|| Problem::new("E_GLB", "A colour factor does not have four components."))?;
    Ok([factor1(&array[0], 0.0)?, factor1(&array[1], 0.0)?, factor1(&array[2], 0.0)?, factor1(&array[3], 0.0)?])
}
fn vec2(value: &Value, default: [f32; 2]) -> Result<Vec2, Problem> {
    if value.is_null() { return Ok(Vec2::new(default[0], default[1])); }
    let array = value.as_array().filter(|v| v.len() == 2).ok_or_else(|| Problem::new("E_GLB", "A texture transform does not have two components."))?;
    let result = Vec2::new(factor1(&array[0], 0.0)?, factor1(&array[1], 0.0)?);
    if !result.x.is_finite() || !result.y.is_finite() { return Err(Problem::new("E_GLB", "A texture transform is not finite.")); }
    Ok(result)
}

fn external_resource() -> Problem { Problem::new("E_EXTERNAL_RESOURCE", "The GLB must contain its buffer and textures; external file links are not allowed.") }

fn wheel_class(name: &str) -> Option<WheelClass> {
    let normalized: String = name.chars().filter(|c| c.is_ascii_alphanumeric()).flat_map(char::to_lowercase).collect();
    if !normalized.contains("wheel") { return None; }
    if normalized.contains("frontl") || normalized.contains("leftfront") || normalized.ends_with("fl") { Some(WheelClass::FrontLeft) }
    else if normalized.contains("frontr") || normalized.contains("rightfront") || normalized.ends_with("fr") { Some(WheelClass::FrontRight) }
    else if normalized.contains("rearleft") || normalized.contains("leftrear") || normalized.ends_with("rl") { Some(WheelClass::RearLeft) }
    else if normalized.contains("rearright") || normalized.contains("rightrear") || normalized.ends_with("rr") { Some(WheelClass::RearRight) }
    else { None }
}

fn wheel_markers(candidates: &[WheelCandidate], scene: &Scene) -> Vec<WheelMarker> {
    let classes = [WheelClass::FrontLeft, WheelClass::FrontRight, WheelClass::RearLeft, WheelClass::RearRight];
    let mut markers = Vec::with_capacity(4);
    for class in classes {
        let Some(candidate) = candidates.iter().filter(|candidate| candidate.class == class).min_by_key(|candidate| candidate.name_length) else { continue };
        let prefix = format!("{}/", candidate.path);
        let mut radius: f32 = 0.0;
        for primitive in scene.primitives.iter().filter(|primitive| primitive.path == candidate.path || primitive.path.starts_with(&prefix)) {
            radius = radius.max((primitive.bounds.center() - candidate.centre).length() + primitive.bounds.radius());
        }
        if radius == 0.0 { radius = (scene.bounds.radius() * 0.08).max(0.02); }
        markers.push(WheelMarker { centre: candidate.centre, radius, class });
    }
    markers
}
