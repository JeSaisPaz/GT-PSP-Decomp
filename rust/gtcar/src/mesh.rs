//! Normals and tangents for models that come without.
use std::borrow::Cow;
use std::collections::HashMap;
use std::hash::Hash;

use bevy_mikktspace::{Geometry, Ops, TangentSpace, generate_tangents};

use crate::{MAX_REACH, Mesh, Vertex};

/// Faces that meet at a smaller angle than this look like one round surface: cos 45 degrees, a little more.
const SMOOTH: f64 = 0.7;

type V3 = [f64; 3];

fn wide(v: [f32; 3]) -> V3 {
    v.map(f64::from)
}
fn sub(a: V3, b: V3) -> V3 {
    std::array::from_fn(|i| a[i] - b[i])
}
fn add(a: &mut V3, b: V3) {
    (0..3).for_each(|i| a[i] += b[i]);
}
fn scale(a: V3, by: f64) -> V3 {
    a.map(|x| x * by)
}
fn dot(a: V3, b: V3) -> f64 {
    a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
}
fn cross(a: V3, b: V3) -> V3 {
    [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
}
fn unit(a: V3) -> Option<V3> {
    let length = dot(a, a).sqrt();
    (length > 1e-30 && length.is_finite()).then(|| scale(a, 1.0 / length))
}

/// The mesh with a normal and a tangent at every vertex. Every index must be one of a vertex, their number one of
/// triangles.
pub(crate) fn completed(mesh: &Mesh) -> Cow<'_, Mesh> {
    let normals = mesh.vertices.iter().any(|v| v.normal == [0.0; 3]);
    if !normals && mesh.vertices.iter().all(|v| v.tangent[3] != 0.0) {
        return Cow::Borrowed(mesh);
    }
    let mesh = if normals { Cow::Owned(with_normals(mesh)) } else { Cow::Borrowed(mesh) };
    Cow::Owned(with_tangents(&mesh))
}

/// The mesh with `vertex(corner)` at each corner of its triangles. Corners that had one vertex and have one key share
/// a vertex again.
fn rebuilt<K: Hash + Eq>(mesh: &Mesh, key: impl Fn(usize) -> K, vertex: impl Fn(usize) -> Vertex) -> Mesh {
    let mut made = HashMap::new();
    let mut vertices = Vec::with_capacity(mesh.vertices.len());
    let indices = (0..mesh.indices.len())
        .map(|corner| {
            *made.entry((mesh.indices[corner], key(corner))).or_insert_with(|| {
                vertices.push(vertex(corner));
                vertices.len() as u32 - 1
            })
        })
        .collect();
    Mesh { material: mesh.material, vertices, indices }
}

/// Faces that share a place and meet at a small angle share a normal, larger faces counting more; at a sharp edge
/// the vertices are doubled.
fn with_normals(mesh: &Mesh) -> Mesh {
    struct Side {
        first: V3,
        sum: V3,
        next: Option<usize>,
    }
    let mut places = HashMap::new();
    let place: Vec<usize> = mesh
        .vertices
        .iter()
        .map(|v| {
            let next = places.len();
            *places.entry(v.position.map(|x| (x + 0.0).to_bits())).or_insert(next) // -0 is 0
        })
        .collect();
    // The normals at each place, a linked list. They are far apart from each other, so there are never many: a place
    // where a million faces meet costs no more than others.
    let mut heads: Vec<Option<usize>> = vec![None; places.len()];
    let mut sides: Vec<Side> = Vec::new();
    let mut side_of = |place: usize, face: Option<V3>| {
        let mut at = heads[place];
        let direction = face.and_then(unit);
        while let Some(n) = at {
            // A triangle without an area takes any normal of the place.
            if direction.is_none_or(|d| dot(sides[n].first, d) >= SMOOTH) {
                add(&mut sides[n].sum, face.unwrap_or_default());
                return n;
            }
            at = sides[n].next;
        }
        let first = direction.unwrap_or([0.0, 1.0, 0.0]);
        sides.push(Side { first, sum: if direction.is_some() { face.unwrap() } else { first }, next: heads[place] });
        heads[place] = Some(sides.len() - 1);
        sides.len() - 1
    };
    let face = |t: &[u32]| {
        let [a, b, c] = [0, 1, 2].map(|i| wide(mesh.vertices[t[i] as usize].position));
        let normal = cross(sub(b, a), sub(c, a));
        unit(normal).map(|_| normal)
    };
    let mut side_at = vec![0; mesh.indices.len()];
    for flat in [false, true] {
        for (n, t) in mesh.indices.chunks_exact(3).enumerate() {
            let face = face(t);
            if face.is_none() == flat {
                (0..3).for_each(|i| side_at[3 * n + i] = side_of(place[t[i] as usize], face));
            }
        }
    }
    rebuilt(mesh, |corner| side_at[corner], |corner| {
        let side = &sides[side_at[corner]];
        let normal = unit(side.sum).unwrap_or(side.first).map(|x| x as f32);
        Vertex { normal, tangent: [0.0; 4], ..mesh.vertices[mesh.indices[corner] as usize] }
    })
}

/// The same numbers on every system: the library of the system has its own arc cosine.
struct Maths;

impl Ops for Maths {
    fn sqrt(x: f32) -> f32 {
        x.sqrt()
    }
    fn acos(x: f32) -> f32 {
        libm::acos(f64::from(x)) as f32
    }
}

/// MikkTSpace, as glTF asks: a vertex is doubled where its picture is mirrored.
fn with_tangents(mesh: &Mesh) -> Mesh {
    struct Corners<'a> {
        mesh: &'a Mesh,
        /// The first corner of each triangle that has an area.
        faces: Vec<usize>,
        tangents: Vec<Option<[f32; 4]>>,
    }
    impl Corners<'_> {
        fn vertex(&self, face: usize, corner: usize) -> &Vertex {
            &self.mesh.vertices[self.mesh.indices[self.faces[face] + corner] as usize]
        }
    }
    impl Geometry<Maths> for Corners<'_> {
        fn num_faces(&self) -> usize {
            self.faces.len()
        }
        fn num_vertices_of_face(&self, _: usize) -> usize {
            3
        }
        fn position(&self, face: usize, corner: usize) -> [f32; 3] {
            self.vertex(face, corner).position
        }
        fn normal(&self, face: usize, corner: usize) -> [f32; 3] {
            self.vertex(face, corner).normal
        }
        /// MikkTSpace has v growing upwards, glTF downwards.
        fn tex_coord(&self, face: usize, corner: usize) -> [f32; 2] {
            let [u, v] = self.vertex(face, corner).uv;
            [u, 1.0 - v]
        }
        fn set_tangent(&mut self, space: Option<TangentSpace>, face: usize, corner: usize) {
            let at = self.faces[face] + corner;
            self.tangents[at] = space
                .map(|s| s.tangent_encoded())
                .filter(|t| (0.99..=1.01).contains(&(t[0] * t[0] + t[1] * t[1] + t[2] * t[2])));
        }
    }
    if !suits_mikktspace(mesh) {
        let mut mesh = mesh.clone();
        make_tangents(&mut mesh);
        return mesh;
    }
    let place = |corner: usize| mesh.vertices[mesh.indices[corner] as usize].position;
    let mut corners = Corners {
        mesh,
        faces: (0..mesh.indices.len())
            .step_by(3)
            .filter(|&f| place(f) != place(f + 1) && place(f + 1) != place(f + 2) && place(f + 2) != place(f))
            .collect(),
        tangents: vec![None; mesh.indices.len()],
    };
    generate_tangents(&mut corners).expect("it knows no error");
    let tangents = corners.tangents;
    // What has no area or no place in the picture takes a tangent its vertex has elsewhere, or any.
    let mut others = vec![None; mesh.vertices.len()];
    for (&index, tangent) in mesh.indices.iter().zip(&tangents) {
        others[index as usize] = others[index as usize].or(*tangent);
    }
    let tangent = |corner: usize| {
        let index = mesh.indices[corner] as usize;
        tangents[corner].or(others[index]).unwrap_or_else(|| {
            let [x, y, z] = across(wide(mesh.vertices[index].normal)).map(|x| x as f32);
            [x, y, z, 1.0]
        })
    };
    rebuilt(mesh, |corner| tangent(corner).map(f32::to_bits), |corner| {
        Vertex { tangent: tangent(corner), ..mesh.vertices[mesh.indices[corner] as usize] }
    })
}

/// MikkTSpace compares all faces around a vertex with each other and goes from one to the next by recursion, so there
/// may not be too many; and it takes numbers only (others are refused when the car is written).
fn suits_mikktspace(mesh: &Mesh) -> bool {
    const MOST_FACES: u32 = 256;
    let mut faces: HashMap<[u32; 8], u32> = HashMap::new();
    mesh.vertices.iter().all(|v| {
        v.position.iter().all(|x| x.abs() <= MAX_REACH)
            && v.normal.iter().all(|x| x.abs() <= 2.0)
            && v.uv.iter().all(|x| x.abs() <= 10_000.0)
    }) && mesh.indices.iter().all(|&i| {
        let Vertex { position: [x, y, z], normal: [a, b, c], uv: [u, v], .. } = mesh.vertices[i as usize];
        let count = faces.entry([x, y, z, a, b, c, u, v].map(|n| (n + 0.0).to_bits())).or_default();
        *count += 1;
        *count <= MOST_FACES
    })
}

/// Some unit vector at a right angle to `n`.
fn across(n: V3) -> V3 {
    let steep = if n[0].abs() < 0.8 { [1.0, 0.0, 0.0] } else { [0.0, 1.0, 0.0] };
    unit(sub(steep, scale(n, dot(n, steep)))).unwrap_or(steep)
}

/// For what MikkTSpace cannot take: one tangent for each vertex, along its faces' pictures, larger faces counting more.
fn make_tangents(mesh: &mut Mesh) {
    let mut along = vec![([0.0; 3], [0.0; 3]); mesh.vertices.len()];
    for t in mesh.indices.chunks_exact(3) {
        let [a, b, c] = [0, 1, 2].map(|i| &mesh.vertices[t[i] as usize]);
        let (e1, e2) = (sub(wide(b.position), wide(a.position)), sub(wide(c.position), wide(a.position)));
        let uv = |v: &Vertex, i: usize| f64::from(v.uv[i]) - f64::from(a.uv[i]);
        let (u1, v1, u2, v2) = (uv(b, 0), uv(b, 1), uv(c, 0), uv(c, 1));
        // Larger faces count more, however their picture is stretched.
        let area = dot(cross(e1, e2), cross(e1, e2)).sqrt() * (u1 * v2 - u2 * v1).signum();
        let (Some(u), Some(v)) =
            (unit(sub(scale(e1, v2), scale(e2, v1))), unit(sub(scale(e2, u1), scale(e1, u2))))
        else {
            continue;
        };
        for &i in t {
            add(&mut along[i as usize].0, scale(u, area));
            add(&mut along[i as usize].1, scale(v, area));
        }
    }
    for (vertex, (u, v)) in mesh.vertices.iter_mut().zip(along) {
        let n = wide(vertex.normal);
        let t = unit(sub(u, scale(n, dot(n, u)))).unwrap_or_else(|| across(n));
        let side = if dot(cross(n, t), v) > 0.0 { -1.0 } else { 1.0 }; // v grows downwards in the picture
        vertex.tangent = [t[0] as f32, t[1] as f32, t[2] as f32, side];
    }
}
