use crate::glb::Model;
use crate::math::{cross, dot, normalize, scale, sub};
use crate::{Pick, Problem, Ray};

pub fn pick(glb: &[u8], ray: Ray) -> Result<Option<Pick>, Vec<Problem>> {
    pick_model(glb, ray).map_err(|problem| vec![problem])
}

fn pick_model(glb: &[u8], ray: Ray) -> Result<Option<Pick>, Problem> {
    if ray.origin.iter().chain(ray.direction.iter()).any(|v| !v.is_finite()) {
        return Err(Problem::new("E_PAINT_RAY", "The mouse ray must contain finite numbers."));
    }
    let direction = normalize(ray.direction).ok_or_else(|| Problem::new("E_PAINT_RAY", "The mouse ray must have a non-zero direction."))?;
    let model = Model::parse(glb)?;
    let paint = model.paint_primitives()?;
    let mut nearest: Option<(f32, Pick)> = None;
    for reference in paint {
        let geometry = model.geometry(&reference, None)?;
        for triangle in geometry.indices.chunks_exact(3) {
            let [ia, ib, ic] = [triangle[0] as usize, triangle[1] as usize, triangle[2] as usize];
            let a = geometry.positions[ia];
            let b = geometry.positions[ib];
            let c = geometry.positions[ic];
            let ab = sub(b, a);
            let ac = sub(c, a);
            let p = cross(direction, ac);
            let determinant = dot(ab, p);
            if determinant <= 1e-10 {
                continue;
            }
            let inverse = 1.0 / determinant;
            let from_a = sub(ray.origin, a);
            let u = dot(from_a, p) * inverse;
            if !(0.0..=1.0).contains(&u) {
                continue;
            }
            let q = cross(from_a, ab);
            let v = dot(direction, q) * inverse;
            if v < 0.0 || u + v > 1.0 {
                continue;
            }
            let distance = dot(ac, q) * inverse;
            if distance <= 1e-7 || nearest.as_ref().is_some_and(|(best, _)| distance >= *best) {
                continue;
            }
            let w = 1.0 - u - v;
            let point = [
                ray.origin[0] + direction[0] * distance,
                ray.origin[1] + direction[1] * distance,
                ray.origin[2] + direction[2] * distance,
            ];
            let face_normal = normalize(cross(ab, ac)).unwrap_or([0., 0., 1.]);
            let normal = geometry.normals.as_ref().map_or(face_normal, |normals| {
                normalize([
                    normals[ia][0] * w + normals[ib][0] * u + normals[ic][0] * v,
                    normals[ia][1] * w + normals[ib][1] * u + normals[ic][1] * v,
                    normals[ia][2] * w + normals[ib][2] * u + normals[ic][2] * v,
                ]).unwrap_or(face_normal)
            });
            let normal = if dot(normal, direction) > 0.0 { scale(normal, -1.0) } else { normal };
            nearest = Some((distance, Pick { point, normal, part: reference.part.clone() }));
        }
    }
    Ok(nearest.map(|(_, pick)| pick))
}
