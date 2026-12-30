//! `third_party/xatlas` lays surfaces out flat beside each other. The same surfaces are laid out alike on every system.

use std::ffi::c_void;
use std::ptr::null;

pub struct Shape<'a> {
    /// Three numbers for each vertex.
    pub positions: &'a [f32],
    /// As many, or none.
    pub normals: &'a [f32],
    pub indices: &'a [u32],
}

#[derive(Clone, Copy)]
#[repr(C)]
pub struct Vertex {
    /// Below 0 when it has no place.
    pub atlas_index: i32,
    pub chart_index: i32,
    /// In pixels.
    pub uv: [f32; 2],
    /// The vertex it was made from.
    pub xref: u32,
}

pub struct Placed {
    pub vertices: Vec<Vertex>,
    pub indices: Vec<u32>,
}

unsafe extern "C" {
    fn carpaint_atlas_new() -> *mut c_void;
    fn carpaint_atlas_free(atlas: *mut c_void);
    fn carpaint_atlas_add(atlas: *mut c_void, positions: *const f32, normals: *const f32, vertices: u32, indices: *const u32, count: u32) -> bool;
    fn carpaint_atlas_lay_out(atlas: *mut c_void, width: *mut u32, height: *mut u32) -> u32;
    fn carpaint_atlas_mesh(atlas: *const c_void, mesh: u32, vertices: *mut *const Vertex, vertex_count: *mut u32, indices: *mut *const u32, index_count: *mut u32) -> u32;
}

struct Atlas(*mut c_void);

impl Drop for Atlas {
    fn drop(&mut self) {
        // SAFETY: it was made by `carpaint_atlas_new` and is freed once.
        unsafe { carpaint_atlas_free(self.0) }
    }
}

/// Each shape on one picture together, and that picture's width and height. An error names the shape that is refused, if it is one.
pub fn lay_out(shapes: &[Shape]) -> Result<(Vec<Placed>, [u32; 2]), Option<usize>> {
    // SAFETY: no conditions.
    let atlas = Atlas(unsafe { carpaint_atlas_new() });
    for (n, shape) in shapes.iter().enumerate() {
        let vertices = shape.positions.len() / 3;
        let normals = if shape.normals.is_empty() { null() } else { shape.normals.as_ptr() };
        if !shape.normals.is_empty() && shape.normals.len() != shape.positions.len() {
            return Err(Some(n));
        }
        let (Ok(count), Ok(vertices)) = (u32::try_from(shape.indices.len()), u32::try_from(vertices)) else { return Err(Some(n)) };
        // SAFETY: the slices hold as many numbers as is said, and the library copies them; it checks the indices itself.
        if !unsafe { carpaint_atlas_add(atlas.0, shape.positions.as_ptr(), normals, vertices, shape.indices.as_ptr(), count) } {
            return Err(Some(n));
        }
    }
    let mut side = [0; 2];
    let [width, height] = &mut side;
    // SAFETY: both numbers are written before it answers.
    if unsafe { carpaint_atlas_lay_out(atlas.0, width, height) } != 1 {
        return Err(None);
    }
    let mut placed = Vec::with_capacity(shapes.len());
    for n in 0..shapes.len() {
        let (mut vertices, mut indices, mut counts) = (null(), null(), [0u32; 2]);
        let [vertex_count, index_count] = &mut counts;
        // SAFETY: the places are written when there is such a mesh.
        let meshes = unsafe { carpaint_atlas_mesh(atlas.0, n as u32, &mut vertices, vertex_count, &mut indices, index_count) };
        if meshes as usize != shapes.len() {
            return Err(None);
        }
        // SAFETY: `count` of them are at `from`, which is null only when there are none.
        unsafe fn copied<T: Copy>(from: *const T, count: u32) -> Vec<T> {
            if from.is_null() { Vec::new() } else { unsafe { std::slice::from_raw_parts(from, count as usize) }.to_vec() }
        }
        // SAFETY: the library's lists live as long as the atlas and are copied here.
        placed.push(unsafe { Placed { vertices: copied(vertices, counts[0]), indices: copied(indices, counts[1]) } });
    }
    Ok((placed, side))
}

#[unsafe(no_mangle)]
extern "C" fn carpaint_acosf(x: f32) -> f32 {
    libm::acosf(x)
}
#[unsafe(no_mangle)]
extern "C" fn carpaint_sinf(x: f32) -> f32 {
    libm::sinf(x)
}
#[unsafe(no_mangle)]
extern "C" fn carpaint_cosf(x: f32) -> f32 {
    libm::cosf(x)
}
#[unsafe(no_mangle)]
extern "C" fn carpaint_atan2f(y: f32, x: f32) -> f32 {
    libm::atan2f(y, x)
}
