use std::ops::{Add, AddAssign, Div, Mul, Neg, Sub, SubAssign};

#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub(crate) struct Vec2 {
    pub x: f32,
    pub y: f32,
}

impl Vec2 {
    pub fn new(x: f32, y: f32) -> Self { Self { x, y } }
}

#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub(crate) struct Vec3 {
    pub x: f32,
    pub y: f32,
    pub z: f32,
}

impl Vec3 {
    pub const ZERO: Self = Self::new(0.0, 0.0, 0.0);
    pub const X: Self = Self::new(1.0, 0.0, 0.0);
    pub const Y: Self = Self::new(0.0, 1.0, 0.0);

    pub const fn new(x: f32, y: f32, z: f32) -> Self { Self { x, y, z } }
    pub fn from_array(v: [f32; 3]) -> Self { Self::new(v[0], v[1], v[2]) }
    pub fn to_array(self) -> [f32; 3] { [self.x, self.y, self.z] }
    pub fn dot(self, rhs: Self) -> f32 { self.x * rhs.x + self.y * rhs.y + self.z * rhs.z }
    pub fn cross(self, rhs: Self) -> Self {
        Self::new(self.y * rhs.z - self.z * rhs.y, self.z * rhs.x - self.x * rhs.z, self.x * rhs.y - self.y * rhs.x)
    }
    pub fn length_squared(self) -> f32 { self.dot(self) }
    pub fn length(self) -> f32 { self.length_squared().sqrt() }
    pub fn normalize(self) -> Self {
        let length = self.length();
        if length > 1e-20 { self / length } else { Self::ZERO }
    }
    pub fn mul(self, rhs: Self) -> Self { Self::new(self.x * rhs.x, self.y * rhs.y, self.z * rhs.z) }
    pub fn lerp(self, rhs: Self, t: f32) -> Self { self + (rhs - self) * t }
    pub fn is_finite(self) -> bool { self.x.is_finite() && self.y.is_finite() && self.z.is_finite() }
}

impl From<[f32; 3]> for Vec3 { fn from(v: [f32; 3]) -> Self { Self::from_array(v) } }
impl Add for Vec3 { type Output = Self; fn add(self, r: Self) -> Self { Self::new(self.x + r.x, self.y + r.y, self.z + r.z) } }
impl Sub for Vec3 { type Output = Self; fn sub(self, r: Self) -> Self { Self::new(self.x - r.x, self.y - r.y, self.z - r.z) } }
impl Mul<f32> for Vec3 { type Output = Self; fn mul(self, r: f32) -> Self { Self::new(self.x * r, self.y * r, self.z * r) } }
impl Mul<Vec3> for f32 { type Output = Vec3; fn mul(self, r: Vec3) -> Vec3 { r * self } }
impl Div<f32> for Vec3 { type Output = Self; fn div(self, r: f32) -> Self { self * (1.0 / r) } }
impl Neg for Vec3 { type Output = Self; fn neg(self) -> Self { Self::new(-self.x, -self.y, -self.z) } }
impl AddAssign for Vec3 { fn add_assign(&mut self, r: Self) { *self = *self + r; } }
impl SubAssign for Vec3 { fn sub_assign(&mut self, r: Self) { *self = *self - r; } }

#[derive(Clone, Copy, Debug)]
pub(crate) struct Mat4(pub [[f32; 4]; 4]);

impl Mat4 {
    pub fn identity() -> Self {
        Self([[1.0, 0.0, 0.0, 0.0], [0.0, 1.0, 0.0, 0.0], [0.0, 0.0, 1.0, 0.0], [0.0, 0.0, 0.0, 1.0]])
    }

    pub fn multiply(self, rhs: Self) -> Self {
        let mut out = [[0.0; 4]; 4];
        for column in 0..4 {
            for row in 0..4 {
                out[column][row] = (0..4).map(|k| self.0[k][row] * rhs.0[column][k]).sum();
            }
        }
        Self(out)
    }

    pub fn point(self, p: Vec3) -> Vec3 {
        let m = &self.0;
        Vec3::new(
            m[0][0] * p.x + m[1][0] * p.y + m[2][0] * p.z + m[3][0],
            m[0][1] * p.x + m[1][1] * p.y + m[2][1] * p.z + m[3][1],
            m[0][2] * p.x + m[1][2] * p.y + m[2][2] * p.z + m[3][2],
        )
    }

    pub fn vector(self, p: Vec3) -> Vec3 {
        let m = &self.0;
        Vec3::new(
            m[0][0] * p.x + m[1][0] * p.y + m[2][0] * p.z,
            m[0][1] * p.x + m[1][1] * p.y + m[2][1] * p.z,
            m[0][2] * p.x + m[1][2] * p.y + m[2][2] * p.z,
        )
    }

    pub fn normal(self, n: Vec3) -> Vec3 {
        let a = Vec3::new(self.0[0][0], self.0[0][1], self.0[0][2]);
        let b = Vec3::new(self.0[1][0], self.0[1][1], self.0[1][2]);
        let c = Vec3::new(self.0[2][0], self.0[2][1], self.0[2][2]);
        let determinant = a.dot(b.cross(c));
        if determinant.abs() < 1e-20 { return n; }
        (b.cross(c) * n.x + c.cross(a) * n.y + a.cross(b) * n.z) / determinant
    }

    pub fn translation(self) -> Vec3 { Vec3::new(self.0[3][0], self.0[3][1], self.0[3][2]) }
}

#[derive(Clone, Copy, Debug)]
pub(crate) struct Bounds {
    pub min: Vec3,
    pub max: Vec3,
}

impl Bounds {
    pub fn empty() -> Self { Self { min: Vec3::new(f32::INFINITY, f32::INFINITY, f32::INFINITY), max: Vec3::new(f32::NEG_INFINITY, f32::NEG_INFINITY, f32::NEG_INFINITY) } }
    pub fn include(&mut self, p: Vec3) {
        self.min.x = self.min.x.min(p.x); self.min.y = self.min.y.min(p.y); self.min.z = self.min.z.min(p.z);
        self.max.x = self.max.x.max(p.x); self.max.y = self.max.y.max(p.y); self.max.z = self.max.z.max(p.z);
    }
    pub fn include_bounds(&mut self, other: Self) { self.include(other.min); self.include(other.max); }
    pub fn center(self) -> Vec3 { (self.min + self.max) * 0.5 }
    pub fn size(self) -> Vec3 { self.max - self.min }
    pub fn radius(self) -> f32 { self.size().length() * 0.5 }
    pub fn is_empty(self) -> bool { !self.min.is_finite() || !self.max.is_finite() }
}
