use serde::{Deserialize, Serialize};

use crate::{math::{Bounds, Vec3}, scene::WheelMarker, Problem};

/// A camera not tied to the car. Distances are metres and `fov_y` is in degrees.
#[derive(Clone, Copy, Debug, Serialize, Deserialize, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct FreeCamera {
    pub eye: [f32; 3],
    pub target: [f32; 3],
    pub up: [f32; 3],
    pub fov_y: f32,
    pub near: f32,
}

/// Named views fit the car's bounds. `Free` keeps the supplied camera unchanged.
#[derive(Clone, Copy, Debug, Default, Serialize, Deserialize, PartialEq)]
#[serde(rename_all = "snake_case")]
pub enum Camera {
    Front,
    Rear,
    Left,
    Right,
    Top,
    #[default]
    ThreeQuarterFront,
    ThreeQuarterRear,
    Wheel,
    Interior,
    /// As the game's pictures in lists of cars.
    List,
    Free(FreeCamera),
}

impl Camera {
    pub const NAMES: [&'static str; 10] = ["front", "rear", "left", "right", "top", "three_quarter_front", "three_quarter_rear", "wheel", "interior", "list"];
}

#[derive(Clone, Copy, Debug)]
pub(crate) struct ResolvedCamera {
    pub eye: Vec3,
    pub forward: Vec3,
    pub right: Vec3,
    pub up: Vec3,
    pub tan_fov: f32,
    pub aspect: f32,
    pub near: f32,
}

impl ResolvedCamera {
    pub fn resolve(camera: Camera, bounds: Bounds, wheels: &[WheelMarker], width: u32, height: u32) -> Result<Self, Problem> {
        let aspect = width as f32 / height as f32;
        if let Camera::Free(free) = camera {
            if !free.eye.iter().chain(free.target.iter()).chain(free.up.iter()).all(|v| v.is_finite())
                || !free.fov_y.is_finite() || !(10.0..=160.0).contains(&free.fov_y)
                || !free.near.is_finite() || free.near <= 0.0 {
                return Err(Problem::new("E_CAMERA", "The free camera needs finite positions, a field of view from 10 to 160 degrees, and a positive near distance."));
            }
            let eye = Vec3::from(free.eye);
            let forward = (Vec3::from(free.target) - eye).normalize();
            let right = forward.cross(Vec3::from(free.up)).normalize();
            if forward.length_squared() < 0.5 || right.length_squared() < 0.5 {
                return Err(Problem::new("E_CAMERA", "The camera's eye, target and up direction must be different."));
            }
            return Ok(Self { eye, forward, right, up: right.cross(forward).normalize(), tan_fov: libm::tanf(free.fov_y.to_radians() * 0.5), aspect, near: free.near });
        }
        if bounds.is_empty() || bounds.radius() <= 0.0 {
            return Err(Problem::new("E_EMPTY_MODEL", "The model has no triangles to draw."));
        }
        let fov: f32 = match camera { Camera::Interior => 75.0, _ => 40.0 };
        let tan_fov = libm::tanf(fov.to_radians() * 0.5);
        let centre = bounds.center();
        let radius = bounds.radius();
        let (target, direction, up, fit_radius) = match camera {
            Camera::Front => (centre, Vec3::new(0.0, 0.22, 1.0), Vec3::Y, radius),
            Camera::Rear => (centre, Vec3::new(0.0, 0.22, -1.0), Vec3::Y, radius),
            Camera::Left => (centre, Vec3::new(1.0, 0.18, 0.0), Vec3::Y, radius),
            Camera::Right => (centre, Vec3::new(-1.0, 0.18, 0.0), Vec3::Y, radius),
            Camera::Top => (centre, Vec3::new(0.0, 1.0, 0.0001), Vec3::new(0.0, 0.0, -1.0), radius),
            Camera::ThreeQuarterFront => (centre, Vec3::new(1.15, 0.48, 1.65), Vec3::Y, radius),
            Camera::ThreeQuarterRear => (centre, Vec3::new(-1.15, 0.48, -1.65), Vec3::Y, radius),
            Camera::Wheel => {
                let wheel = wheels.first().ok_or_else(|| Problem::new("E_WHEELS", "No wheel pivots were found in the model."))?;
                (wheel.centre, Vec3::new(1.0, 0.35, 1.0), Vec3::Y, wheel.radius.max(0.05))
            }
            Camera::Interior => {
                let size = bounds.size();
                let eye = centre + Vec3::new(size.x * 0.18, -size.y * 0.05, size.z * 0.05);
                let target = eye + Vec3::new(0.0, -0.08, 1.0);
                return Self::resolve(Camera::Free(FreeCamera { eye: eye.to_array(), target: target.to_array(), up: Vec3::Y.to_array(), fov_y: fov, near: 0.015 }), bounds, wheels, width, height);
            }
            Camera::List => return Self::resolve(list_camera(bounds, width, height), bounds, wheels, width, height),
            Camera::Free(_) => unreachable!(),
        };
        let direction = direction.normalize();
        let margin = if matches!(camera, Camera::Wheel) { 1.25 } else { 1.12 };
        let distance = fit_distance(fit_radius, tan_fov, aspect, margin);
        let eye = target + direction * distance;
        let forward = (target - eye).normalize();
        let right = forward.cross(up).normalize();
        Ok(Self { eye, forward, right, up: right.cross(forward).normalize(), tan_fov, aspect, near: (radius * 0.001).max(0.005) })
    }

    pub fn camera_point(self, world: Vec3) -> Vec3 {
        let relative = world - self.eye;
        Vec3::new(relative.dot(self.right), relative.dot(self.up), relative.dot(self.forward))
    }

    pub fn world_at(self, x: f32, y: f32, depth: f32, width: u32, height: u32) -> Vec3 {
        let nx = (x / width as f32 * 2.0 - 1.0) * self.tan_fov * self.aspect;
        let ny = (1.0 - y / height as f32 * 2.0) * self.tan_fov;
        self.eye + self.forward * depth + self.right * (nx * depth) + self.up * (ny * depth)
    }
}

/// Where the game's own list pictures are taken from, found by laying the outlines of seven of its cars over them. A car that
/// is larger than its largest is seen from farther away.
fn list_camera(bounds: Bounds, width: u32, height: u32) -> Camera {
    const FOV_Y: f32 = 15.84;
    let aspect = width as f32 / height as f32;
    let tan_fov = libm::tanf((FOV_Y / 2.0).to_radians());
    let direction = Vec3::new(0.2391, 0.0274, 0.9706).normalize();
    let forward = -direction;
    let right = forward.cross(Vec3::Y).normalize();
    let up = right.cross(forward).normalize();
    let at = |distance: f32| {
        let eye = Vec3::new(0.0, 0.837, 0.0) + direction * distance;
        // The car stands to the right of the middle and above it.
        let target = eye + (forward - right * (0.1406 * tan_fov * aspect) - up * (0.0877 * tan_fov)) * distance;
        (eye, target)
    };
    let all_seen = |distance: f32| {
        let (eye, target) = at(distance);
        let ahead = (target - eye).normalize();
        let side = ahead.cross(Vec3::Y).normalize();
        let above = side.cross(ahead);
        (0..8).all(|corner| {
            let of = |bit: u32, min: f32, max: f32| if corner >> bit & 1 == 0 { min } else { max };
            let point = Vec3::new(of(0, bounds.min.x, bounds.max.x), of(1, bounds.min.y, bounds.max.y), of(2, bounds.min.z, bounds.max.z)) - eye;
            let depth = point.dot(ahead) * tan_fov;
            depth > 0.0 && point.dot(side).abs() < depth * aspect && point.dot(above).abs() < depth
        })
    };
    let mut distance = 9.3;
    while !all_seen(distance) && distance < 1000.0 {
        distance *= 1.05;
    }
    let (eye, target) = at(distance);
    Camera::Free(FreeCamera {
        eye: eye.to_array(), target: target.to_array(), up: Vec3::Y.to_array(), fov_y: FOV_Y,
        near: (bounds.radius() * 0.001).max(0.005),
    })
}

fn fit_distance(radius: f32, tan_fov: f32, aspect: f32, margin: f32) -> f32 {
    radius / (tan_fov * aspect.min(1.0)) * margin
}
