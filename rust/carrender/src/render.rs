use crate::{
    camera::ResolvedCamera,
    math::{Bounds, Vec2, Vec3},
    scene::{AlphaMode, Material, Scene, TextureRef, WheelClass, Wrap},
    Background, Picture, Problem, RenderOptions,
};

const MAX_SIDE: u32 = 4096;
const MAX_INTERNAL_PIXELS: usize = 33_554_432;
const SUN: Vec3 = Vec3::new(-0.42, 0.82, 0.38);

#[derive(Clone, Copy, Debug, Default)]
struct Pixel {
    r: f32,
    g: f32,
    b: f32,
    a: f32,
}

impl Pixel {
    fn rgb(colour: Vec3, alpha: f32) -> Self { Self { r: colour.x * alpha, g: colour.y * alpha, b: colour.z * alpha, a: alpha } }
    fn over(self, destination: Self) -> Self {
        let remaining = 1.0 - self.a;
        Self { r: self.r + destination.r * remaining, g: self.g + destination.g * remaining, b: self.b + destination.b * remaining, a: self.a + destination.a * remaining }
    }
    fn multiply(self, factor: f32) -> Self { Self { r: self.r * factor, g: self.g * factor, b: self.b * factor, a: self.a * factor } }
}

#[derive(Clone, Copy)]
struct ClipVertex {
    position: Vec3,
    normal: Vec3,
    tangent: Vec3,
    tangent_w: f32,
    uv0: Vec2,
    uv1: Vec2,
}

impl ClipVertex {
    fn interpolate(self, rhs: Self, t: f32) -> Self {
        Self {
            position: self.position.lerp(rhs.position, t), normal: self.normal.lerp(rhs.normal, t),
            tangent: self.tangent.lerp(rhs.tangent, t), tangent_w: self.tangent_w + (rhs.tangent_w - self.tangent_w) * t,
            uv0: Vec2::new(self.uv0.x + (rhs.uv0.x - self.uv0.x) * t, self.uv0.y + (rhs.uv0.y - self.uv0.y) * t),
            uv1: Vec2::new(self.uv1.x + (rhs.uv1.x - self.uv1.x) * t, self.uv1.y + (rhs.uv1.y - self.uv1.y) * t),
        }
    }
}

#[derive(Clone, Copy)]
struct ScreenVertex {
    x: f32,
    y: f32,
    inverse_z: f32,
    normal: Vec3,
    tangent: Vec3,
    tangent_w: f32,
    uv0: Vec2,
    uv1: Vec2,
}

#[derive(Clone, Copy)]
struct ScreenTriangle {
    vertices: [ScreenVertex; 3],
    material: usize,
    depth: f32,
}

struct Band {
    y0: u32,
    pixels: Vec<Pixel>,
}

pub(crate) fn render_scene(scene: &Scene, options: &RenderOptions) -> Result<Picture, Problem> {
    let grid = validate(options, scene)?;
    let shadow_bounds = selected_bounds(scene, options.part.as_deref())?;
    let camera = ResolvedCamera::resolve(options.camera, scene.bounds, &scene.wheels, options.width, options.height)?;
    let width = options.width * grid;
    let height = options.height * grid;
    let (opaque, transparent) = project(scene, camera, options, width, height);
    let workers = if options.threads == 0 {
        std::thread::available_parallelism().map(usize::from).unwrap_or(1).min(4)
    } else { options.threads.min(4).max(1) };

    let bands = if workers == 1 {
        vec![render_band(scene, camera, shadow_bounds, &opaque, &transparent, options, 0, height, width, height)]
    } else {
        let opaque = opaque.as_slice();
        let transparent = transparent.as_slice();
        std::thread::scope(|scope| -> Result<Vec<Band>, Problem> {
            let mut handles = Vec::with_capacity(workers);
            for worker in 0..workers {
                let y0 = height * worker as u32 / workers as u32;
                let y1 = height * (worker + 1) as u32 / workers as u32;
                handles.push(scope.spawn(move || render_band(scene, camera, shadow_bounds, opaque, transparent, options, y0, y1, width, height)));
            }
            let mut bands = Vec::with_capacity(workers);
            for handle in handles {
                bands.push(handle.join().map_err(|_| Problem::new("E_RENDER_THREAD", "A rendering worker stopped unexpectedly."))?);
            }
            Ok(bands)
        })?
    };
    let mut picture = resolve_picture(bands, options.width, options.height, grid, options.samples);
    if options.wheel_markers { draw_wheel_markers(&mut picture, camera, scene); }
    Ok(picture)
}

fn validate(options: &RenderOptions, scene: &Scene) -> Result<u32, Problem> {
    if options.width == 0 || options.height == 0 || options.width > MAX_SIDE || options.height > MAX_SIDE {
        return Err(Problem::new("E_PICTURE_SIZE", "The picture sides must be between 1 and 4096 pixels."));
    }
    if !(4..=16).contains(&options.samples) { return Err(Problem::new("E_SAMPLES", "Choose from 4 to 16 samples for each pixel.")); }
    if options.part.as_ref().is_some_and(|part| part.is_empty()) { return Err(Problem::new("E_PART", "The part name cannot be empty.")); }
    if let Background::Colour(colour) = options.background {
        if colour.iter().any(|v| !v.is_finite() || !(0.0..=1.0).contains(v)) { return Err(Problem::new("E_BACKGROUND", "Background colours must be finite values from 0 to 1.")); }
    }
    if options.wheel_markers && scene.wheels.len() != 4 { return Err(Problem::new("E_WHEELS", "Could not find all four wheel pivots in the model.")); }
    let grid = (options.samples as f32).sqrt().ceil() as u32;
    let internal = (options.width as usize).checked_mul(options.height as usize).and_then(|n| n.checked_mul((grid * grid) as usize));
    if internal.is_none_or(|pixels| pixels > MAX_INTERNAL_PIXELS) { return Err(Problem::new("E_PICTURE_SIZE", "The picture and sample count need too much memory.")); }
    Ok(grid)
}

fn part_selected(path: &str, part: &str) -> bool {
    path.split('/').any(|segment| segment == part)
}

fn selected_bounds(scene: &Scene, part: Option<&str>) -> Result<Bounds, Problem> {
    let Some(part) = part else { return Ok(scene.bounds) };
    let mut bounds = Bounds::empty();
    for primitive in scene.primitives.iter().filter(|primitive| part_selected(&primitive.path, part)) {
        bounds.include_bounds(primitive.bounds);
    }
    if bounds.is_empty() { return Err(Problem::new("E_PART", "No node in the model has that part name.")); }
    Ok(bounds)
}

fn project(scene: &Scene, camera: ResolvedCamera, options: &RenderOptions, width: u32, height: u32) -> (Vec<ScreenTriangle>, Vec<ScreenTriangle>) {
    let mut opaque = Vec::new();
    let mut transparent = Vec::new();
    for primitive in &scene.primitives {
        if options.part.as_ref().is_some_and(|part| !part_selected(&primitive.path, part)) { continue; }
        let material = &scene.materials[primitive.material];
        let is_transparent = material.alpha_mode == AlphaMode::Blend || material.transmission > 0.0;
        for indices in primitive.indices.chunks_exact(3) {
            let a = primitive.vertices[indices[0] as usize];
            let b = primitive.vertices[indices[1] as usize];
            let c = primitive.vertices[indices[2] as usize];
            if !material.double_sided {
                let geometric = (b.position - a.position).cross(c.position - a.position);
                if geometric.dot(camera.eye - a.position) <= 0.0 { continue; }
            }
            let input = [clip(a, camera), clip(b, camera), clip(c, camera)];
            let (clipped, count) = clip_near(input, camera.near);
            if count < 3 { continue; }
            let mut projected = [project_vertex(clipped[0], camera, width, height); 4];
            for (index, vertex) in clipped[1..count].iter().enumerate() {
                projected[index + 1] = project_vertex(*vertex, camera, width, height);
            }
            for index in 1..count - 1 {
                let triangle = ScreenTriangle {
                    vertices: [projected[0], projected[index], projected[index + 1]], material: primitive.material,
                    depth: (clipped[0].position.z + clipped[index].position.z + clipped[index + 1].position.z) / 3.0,
                };
                if triangle.vertices.iter().any(|vertex| !vertex.x.is_finite() || !vertex.y.is_finite() || !vertex.inverse_z.is_finite()) { continue; }
                if is_transparent { transparent.push(triangle); } else { opaque.push(triangle); }
            }
        }
    }
    transparent.sort_by(|a, b| b.depth.total_cmp(&a.depth));
    (opaque, transparent)
}

fn clip(vertex: crate::scene::Vertex, camera: ResolvedCamera) -> ClipVertex {
    ClipVertex { position: camera.camera_point(vertex.position), normal: vertex.normal, tangent: vertex.tangent, tangent_w: vertex.tangent_w, uv0: vertex.uv0, uv1: vertex.uv1 }
}

fn clip_near(input: [ClipVertex; 3], near: f32) -> ([ClipVertex; 4], usize) {
    let mut output = [input[0]; 4];
    let mut count = 0;
    for index in 0..3 {
        let current = input[index];
        let next = input[(index + 1) % 3];
        let current_inside = current.position.z >= near;
        let next_inside = next.position.z >= near;
        if current_inside { output[count] = current; count += 1; }
        if current_inside != next_inside {
            let t = (near - current.position.z) / (next.position.z - current.position.z);
            output[count] = current.interpolate(next, t);
            count += 1;
        }
    }
    (output, count)
}

fn project_vertex(vertex: ClipVertex, camera: ResolvedCamera, width: u32, height: u32) -> ScreenVertex {
    let inverse_z = 1.0 / vertex.position.z;
    let nx = vertex.position.x * inverse_z / (camera.tan_fov * camera.aspect);
    let ny = vertex.position.y * inverse_z / camera.tan_fov;
    ScreenVertex {
        x: (nx * 0.5 + 0.5) * width as f32, y: (0.5 - ny * 0.5) * height as f32, inverse_z,
        normal: vertex.normal * inverse_z, tangent: vertex.tangent * inverse_z, tangent_w: vertex.tangent_w * inverse_z,
        uv0: Vec2::new(vertex.uv0.x * inverse_z, vertex.uv0.y * inverse_z),
        uv1: Vec2::new(vertex.uv1.x * inverse_z, vertex.uv1.y * inverse_z),
    }
}

#[allow(clippy::too_many_arguments)]
fn render_band(
    scene: &Scene, camera: ResolvedCamera, shadow_bounds: Bounds, opaque: &[ScreenTriangle], transparent: &[ScreenTriangle],
    options: &RenderOptions, y0: u32, y1: u32, width: u32, height: u32,
) -> Band {
    let band_height = y1 - y0;
    let length = width as usize * band_height as usize;
    let mut pixels = vec![Pixel::default(); length];
    let mut depth = vec![f32::INFINITY; length];
    for y in y0..y1 {
        for x in 0..width {
            pixels[(y - y0) as usize * width as usize + x as usize] = background(shadow_bounds, camera, options.background, x, y, width, height);
        }
    }
    for triangle in opaque { raster_triangle(scene, camera, *triangle, options, &mut pixels, &mut depth, y0, y1, width, height, false); }
    for triangle in transparent { raster_triangle(scene, camera, *triangle, options, &mut pixels, &mut depth, y0, y1, width, height, true); }
    Band { y0, pixels }
}

#[allow(clippy::too_many_arguments)]
fn raster_triangle(
    scene: &Scene, camera: ResolvedCamera, triangle: ScreenTriangle, options: &RenderOptions,
    pixels: &mut [Pixel], depth: &mut [f32], y0: u32, y1: u32, width: u32, height: u32, transparent: bool,
) {
    if options.wireframe {
        for edge in 0..3 { draw_wire_edge(scene, triangle, edge, transparent, pixels, depth, y0, y1, width, height); }
        return;
    }
    let [a, b, c] = triangle.vertices;
    let area = edge(a, b, c.x, c.y);
    if area.abs() < 1e-8 { return; }
    let min_x = a.x.min(b.x).min(c.x).floor().max(0.0) as u32;
    let max_x = a.x.max(b.x).max(c.x).ceil().min(width as f32).max(0.0) as u32;
    let min_y = a.y.min(b.y).min(c.y).floor().max(y0 as f32) as u32;
    let max_y = a.y.max(b.y).max(c.y).ceil().min(y1 as f32).max(y0 as f32) as u32;
    let material = &scene.materials[triangle.material];
    for y in min_y..max_y {
        for x in min_x..max_x {
            let px = x as f32 + 0.5;
            let py = y as f32 + 0.5;
            let w0 = edge(b, c, px, py);
            let w1 = edge(c, a, px, py);
            let w2 = edge(a, b, px, py);
            if if area > 0.0 { w0 < 0.0 || w1 < 0.0 || w2 < 0.0 } else { w0 > 0.0 || w1 > 0.0 || w2 > 0.0 } { continue; }
            let inverse_z = (w0 * a.inverse_z + w1 * b.inverse_z + w2 * c.inverse_z) / area;
            if inverse_z <= 0.0 { continue; }
            let z = 1.0 / inverse_z;
            let at = (y - y0) as usize * width as usize + x as usize;
            if z >= depth[at] { continue; }
            let w0 = w0 / area * z;
            let w1 = w1 / area * z;
            let w2 = w2 / area * z;
            let normal = (a.normal * w0 + b.normal * w1 + c.normal * w2).normalize();
            let tangent = (a.tangent * w0 + b.tangent * w1 + c.tangent * w2).normalize();
            let tangent_w = a.tangent_w * w0 + b.tangent_w * w1 + c.tangent_w * w2;
            let uv0 = Vec2::new(a.uv0.x * w0 + b.uv0.x * w1 + c.uv0.x * w2, a.uv0.y * w0 + b.uv0.y * w1 + c.uv0.y * w2);
            let uv1 = Vec2::new(a.uv1.x * w0 + b.uv1.x * w1 + c.uv1.x * w2, a.uv1.y * w0 + b.uv1.y * w1 + c.uv1.y * w2);
            let world = camera.world_at(px, py, z, width, height);
            let shaded = shade(scene, material, normal, tangent, tangent_w, uv0, uv1, world, camera);
            let alpha = if transparent { shaded.alpha } else if material.alpha_mode == AlphaMode::Mask && shaded.alpha < material.alpha_cutoff { continue } else { 1.0 };
            let source = Pixel::rgb(shaded.colour, alpha);
            if transparent { pixels[at] = source.over(pixels[at]); } else { pixels[at] = source; depth[at] = z; }
        }
    }
}

fn edge(a: ScreenVertex, b: ScreenVertex, x: f32, y: f32) -> f32 { (x - a.x) * (b.y - a.y) - (y - a.y) * (b.x - a.x) }

#[allow(clippy::too_many_arguments)]
fn draw_wire_edge(
    scene: &Scene, triangle: ScreenTriangle, edge_index: usize, transparent: bool,
    pixels: &mut [Pixel], depth: &mut [f32], y0: u32, y1: u32, width: u32, height: u32,
) {
    let a = triangle.vertices[edge_index];
    let b = triangle.vertices[(edge_index + 1) % 3];
    if (a.x < 0.0 && b.x < 0.0) || (a.x >= width as f32 && b.x >= width as f32) || (a.y < y0 as f32 && b.y < y0 as f32) || (a.y >= y1 as f32 && b.y >= y1 as f32) { return; }
    let steps = (b.x - a.x).abs().max((b.y - a.y).abs()).ceil().min((width + height) as f32 * 2.0).max(1.0) as usize;
    let material = &scene.materials[triangle.material];
    let colour = Vec3::new(material.base_colour[0], material.base_colour[1], material.base_colour[2]);
    let alpha = if transparent { material.base_colour[3].min(0.5) } else { 1.0 };
    for step in 0..=steps {
        let t = step as f32 / steps as f32;
        let x = (a.x + (b.x - a.x) * t).round();
        let y = (a.y + (b.y - a.y) * t).round();
        if x < 0.0 || y < y0 as f32 || x >= width as f32 || y >= y1 as f32 { continue; }
        let inverse_z = a.inverse_z + (b.inverse_z - a.inverse_z) * t;
        if inverse_z <= 0.0 { continue; }
        let z = 1.0 / inverse_z;
        let at = (y as u32 - y0) as usize * width as usize + x as u32 as usize;
        if z >= depth[at] { continue; }
        let source = Pixel::rgb(colour, alpha);
        if transparent { pixels[at] = source.over(pixels[at]); } else { pixels[at] = source; depth[at] = z; }
    }
}

struct Shaded { colour: Vec3, alpha: f32 }

#[allow(clippy::too_many_arguments)]
fn shade(
    scene: &Scene, material: &Material, mut normal: Vec3, tangent: Vec3, tangent_w: f32,
    uv0: Vec2, uv1: Vec2, world: Vec3, camera: ResolvedCamera,
) -> Shaded {
    let base_texture = material.base_texture.map(|reference| sample(scene, reference, uv0, uv1, true)).unwrap_or([1.0; 4]);
    let base = Vec3::new(material.base_colour[0] * base_texture[0], material.base_colour[1] * base_texture[1], material.base_colour[2] * base_texture[2]);
    let mut alpha = material.base_colour[3] * base_texture[3];
    let mut metallic = material.metallic;
    let mut roughness = material.roughness;
    if let Some(reference) = material.metallic_roughness_texture {
        let sampled = sample(scene, reference, uv0, uv1, false);
        metallic = (metallic * sampled[2]).clamp(0.0, 1.0);
        roughness = (roughness * sampled[1]).clamp(0.04, 1.0);
    }
    let mut occlusion = 1.0;
    if let Some(reference) = material.occlusion_texture {
        let sampled = sample(scene, reference, uv0, uv1, false)[0];
        occlusion = 1.0 - material.occlusion_strength * (1.0 - sampled);
    }
    let view = (camera.eye - world).normalize();
    if material.double_sided && normal.dot(view) < 0.0 { normal = -normal; }
    if let Some(reference) = material.normal_texture {
        let sampled = sample(scene, reference, uv0, uv1, false);
        let mapped = Vec3::new((sampled[0] * 2.0 - 1.0) * material.normal_scale, (sampled[1] * 2.0 - 1.0) * material.normal_scale, sampled[2] * 2.0 - 1.0).normalize();
        let tangent = (tangent - normal * normal.dot(tangent)).normalize();
        let bitangent = normal.cross(tangent) * if tangent_w < 0.0 { -1.0 } else { 1.0 };
        normal = (tangent * mapped.x + bitangent * mapped.y + normal * mapped.z).normalize();
    }
    let emissive_texture = material.emissive_texture.map(|reference| sample(scene, reference, uv0, uv1, true)).unwrap_or([1.0; 4]);
    let emissive = Vec3::new(material.emissive_factor[0] * emissive_texture[0], material.emissive_factor[1] * emissive_texture[1], material.emissive_factor[2] * emissive_texture[2]);
    if material.unlit { return Shaded { colour: base + emissive, alpha }; }

    let sun = SUN.normalize();
    let sun_colour = Vec3::new(1.0, 0.94, 0.84);
    let diffuse = normal.dot(sun).max(0.0);
    let half = (sun + view).normalize();
    let specular_angle = normal.dot(half).max(0.0);
    let specular_power = 2.0 / (roughness * roughness * roughness * roughness + 0.03);
    let fresnel_angle = (1.0 - normal.dot(view).max(0.0)).powi(5);
    let f0 = Vec3::new(0.04, 0.04, 0.04).lerp(base, metallic);
    let fresnel = f0 + (Vec3::new(1.0, 1.0, 1.0) - f0) * fresnel_angle;
    let reflection = environment((normal * (2.0 * normal.dot(view)) - view).normalize(), roughness);
    let ambient = environment(normal, 1.0) * (0.42 * occlusion);
    let direct_specular = fresnel * (libm::powf(specular_angle, specular_power) * diffuse * (1.0 - roughness * 0.65));
    let transmission = material.transmission;
    let mut colour = base.mul(ambient + sun_colour * diffuse) * (1.0 - metallic) * (1.0 - transmission * 0.75)
        + reflection.mul(fresnel) * (1.0 - roughness * 0.55) + sun_colour.mul(direct_specular) + emissive;
    if transmission > 0.0 { alpha *= 1.0 - transmission * 0.82; colour = colour * (1.0 - transmission * 0.35); }
    if !colour.is_finite() { colour = base; }
    Shaded { colour, alpha: alpha.clamp(0.0, 1.0) }
}

trait Srgb {
    fn map_srgb(self) -> Self;
}
impl Srgb for Vec3 {
    fn map_srgb(self) -> Self { Vec3::new(srgb_to_linear(self.x), srgb_to_linear(self.y), srgb_to_linear(self.z)) }
}

fn sample(scene: &Scene, reference: TextureRef, uv0: Vec2, uv1: Vec2, srgb: bool) -> [f32; 4] {
    let Some(texture) = scene.textures.get(reference.image) else { return [1.0; 4] };
    let uv = if reference.tex_coord == 0 { uv0 } else { uv1 };
    let scaled = Vec2::new(uv.x * reference.scale.x, uv.y * reference.scale.y);
    let (sin, cos) = libm::sincosf(reference.rotation);
    let u = scaled.x * cos - scaled.y * sin + reference.offset.x;
    let v = scaled.x * sin + scaled.y * cos + reference.offset.y;
    if !u.is_finite() || !v.is_finite() { return [1.0; 4]; }
    let fx = u * texture.width as f32 - 0.5;
    let fy = v * texture.height as f32 - 0.5;
    let x0 = fx.floor() as i64;
    let y0 = fy.floor() as i64;
    let tx = fx - x0 as f32;
    let ty = fy - y0 as f32;
    let mut result = [0.0; 4];
    for (x, y, weight) in [
        (x0, y0, (1.0 - tx) * (1.0 - ty)), (x0 + 1, y0, tx * (1.0 - ty)),
        (x0, y0 + 1, (1.0 - tx) * ty), (x0 + 1, y0 + 1, tx * ty),
    ] {
        let x = wrap_index(x, texture.width, reference.wrap_s);
        let y = wrap_index(y, texture.height, reference.wrap_t);
        let at = (y * texture.width + x) as usize * 4;
        for channel in 0..4 {
            let value = texture.rgba[at + channel] as f32 / 255.0;
            let value = if srgb && channel < 3 { srgb_to_linear(value) } else { value };
            result[channel] += value * weight;
        }
    }
    result
}

fn wrap_index(index: i64, size: u32, mode: Wrap) -> u32 {
    let size = size as i64;
    (match mode {
        Wrap::Repeat => index.rem_euclid(size),
        Wrap::Clamp => index.clamp(0, size - 1),
        Wrap::Mirror => {
            let repeated = index.rem_euclid(size * 2);
            if repeated < size { repeated } else { size * 2 - 1 - repeated }
        }
    }) as u32
}

fn environment(direction: Vec3, roughness: f32) -> Vec3 {
    let direction = direction.normalize();
    let horizon = Vec3::new(0.72, 0.76, 0.80);
    let zenith = Vec3::new(0.24, 0.38, 0.58);
    let ground = Vec3::new(0.075, 0.08, 0.09);
    let mut colour = if direction.y >= 0.0 { horizon.lerp(zenith, direction.y.sqrt()) } else { horizon.lerp(ground, (-direction.y).sqrt()) };
    let softbox = direction.dot(Vec3::new(0.55, 0.45, -0.70).normalize()).max(0.0).powi(18);
    let strip = direction.dot(Vec3::new(-0.75, 0.25, 0.35).normalize()).max(0.0).powi(36);
    colour += Vec3::new(1.0, 0.98, 0.92) * (softbox * 1.4 + strip * 0.8);
    colour.lerp(Vec3::new(0.34, 0.37, 0.40), roughness * 0.72)
}

fn background(bounds: Bounds, camera: ResolvedCamera, background: Background, x: u32, y: u32, width: u32, height: u32) -> Pixel {
    let base = match background {
        Background::Transparent => Pixel::default(),
        Background::Colour(colour) => Pixel::rgb(Vec3::from(colour).map_srgb(), 1.0),
    };
    let nx = (x as f32 + 0.5) / width as f32 * 2.0 - 1.0;
    let ny = 1.0 - (y as f32 + 0.5) / height as f32 * 2.0;
    let direction = camera.forward + camera.right * (nx * camera.tan_fov * camera.aspect) + camera.up * (ny * camera.tan_fov);
    if direction.y >= -1e-6 { return base; }
    let ground_y = bounds.min.y;
    let distance = (ground_y - camera.eye.y) / direction.y;
    if distance <= 0.0 { return base; }
    let point = camera.eye + direction * distance;
    let centre = bounds.center();
    let size = bounds.size();
    let rx = (size.x * 0.50).max(0.001);
    let rz = (size.z * 0.45).max(0.001);
    let dx = (point.x - centre.x) / rx;
    let dz = (point.z - centre.z - size.z * 0.08) / rz;
    let distance = (dx * dx + dz * dz).sqrt();
    let shadow = (1.0 - smoothstep(0.25, 1.0, distance)) * 0.55;
    match background {
        Background::Transparent => Pixel { r: 0.0, g: 0.0, b: 0.0, a: shadow },
        Background::Colour(_) => Pixel { r: base.r * (1.0 - shadow), g: base.g * (1.0 - shadow), b: base.b * (1.0 - shadow), a: base.a },
    }
}

fn smoothstep(min: f32, max: f32, value: f32) -> f32 {
    let t = ((value - min) / (max - min)).clamp(0.0, 1.0);
    t * t * (3.0 - 2.0 * t)
}

fn resolve_picture(bands: Vec<Band>, width: u32, height: u32, grid: u32, samples: u32) -> Picture {
    let internal_width = width * grid;
    let internal_height = height * grid;
    let mut rgba = vec![0u8; width as usize * height as usize * 4];
    for y in 0..height {
        for x in 0..width {
            let mut total = Pixel::default();
            for sample in 0..samples {
                let internal_sample = sample * grid * grid / samples;
                let sx = internal_sample % grid;
                let sy = internal_sample / grid;
                let internal_x = x * grid + sx;
                let internal_y = y * grid + sy;
                debug_assert!(internal_x < internal_width && internal_y < internal_height);
                let band_index = bands.partition_point(|band| band.y0 <= internal_y) - 1;
                let band = &bands[band_index];
                let at = (internal_y - band.y0) as usize * internal_width as usize + internal_x as usize;
                let pixel = band.pixels[at];
                total.r += pixel.r; total.g += pixel.g; total.b += pixel.b; total.a += pixel.a;
            }
            let inverse = 1.0 / samples as f32;
            total = total.multiply(inverse);
            let at = (y * width + x) as usize * 4;
            if total.a > 1e-6 {
                rgba[at] = linear_to_srgb(total.r / total.a);
                rgba[at + 1] = linear_to_srgb(total.g / total.a);
                rgba[at + 2] = linear_to_srgb(total.b / total.a);
            }
            rgba[at + 3] = (total.a.clamp(0.0, 1.0) * 255.0).round() as u8;
        }
    }
    Picture { width, height, rgba }
}

fn draw_wheel_markers(picture: &mut Picture, camera: ResolvedCamera, scene: &Scene) {
    for wheel in &scene.wheels {
        let point = camera.camera_point(wheel.centre);
        if point.z <= camera.near { continue; }
        let nx = point.x / point.z / (camera.tan_fov * camera.aspect);
        let ny = point.y / point.z / camera.tan_fov;
        let centre_x = (nx * 0.5 + 0.5) * picture.width as f32;
        let centre_y = (0.5 - ny * 0.5) * picture.height as f32;
        let colour = match wheel.class {
            WheelClass::FrontLeft => [255, 70, 70, 255], WheelClass::FrontRight => [255, 210, 50, 255],
            WheelClass::RearLeft => [70, 255, 120, 255], WheelClass::RearRight => [70, 160, 255, 255],
        };
        let radius = (picture.width.min(picture.height) / 80).max(4) as i32;
        for offset in -radius..=radius {
            for thickness in -1..=1 {
                blend_pixel(picture, centre_x as i32 + offset, centre_y as i32 + thickness, colour);
                blend_pixel(picture, centre_x as i32 + thickness, centre_y as i32 + offset, colour);
            }
        }
    }
}

fn blend_pixel(picture: &mut Picture, x: i32, y: i32, colour: [u8; 4]) {
    if x < 0 || y < 0 || x >= picture.width as i32 || y >= picture.height as i32 { return; }
    let at = (y as u32 * picture.width + x as u32) as usize * 4;
    let alpha = colour[3] as u16;
    for channel in 0..3 {
        let old = picture.rgba[at + channel] as u16;
        picture.rgba[at + channel] = ((colour[channel] as u16 * alpha + old * (255 - alpha)) / 255) as u8;
    }
    picture.rgba[at + 3] = 255;
}

fn srgb_to_linear(value: f32) -> f32 {
    if value <= 0.04045 { value / 12.92 } else { libm::powf((value + 0.055) / 1.055, 2.4) }
}
fn linear_to_srgb(value: f32) -> u8 {
    let value = value.clamp(0.0, 1.0);
    let srgb = if value <= 0.0031308 { value * 12.92 } else { 1.055 * libm::powf(value, 1.0 / 2.4) - 0.055 };
    (srgb * 255.0).round() as u8
}
