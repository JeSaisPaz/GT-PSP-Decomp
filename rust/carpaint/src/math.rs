pub type V2 = [f32; 2];
pub type V3 = [f32; 3];

pub fn add(a: V3, b: V3) -> V3 {
    [a[0] + b[0], a[1] + b[1], a[2] + b[2]]
}

pub fn sub(a: V3, b: V3) -> V3 {
    [a[0] - b[0], a[1] - b[1], a[2] - b[2]]
}

pub fn scale(a: V3, s: f32) -> V3 {
    [a[0] * s, a[1] * s, a[2] * s]
}

pub fn dot(a: V3, b: V3) -> f32 {
    a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
}

pub fn cross(a: V3, b: V3) -> V3 {
    [
        a[1] * b[2] - a[2] * b[1],
        a[2] * b[0] - a[0] * b[2],
        a[0] * b[1] - a[1] * b[0],
    ]
}

pub fn length(a: V3) -> f32 {
    dot(a, a).sqrt()
}

pub fn normalize(a: V3) -> Option<V3> {
    let len = length(a);
    (len > 1e-12 && len.is_finite()).then(|| scale(a, 1.0 / len))
}

#[derive(Clone, Copy, Debug)]
pub struct Mat4 {
    /// Column-major, as in glTF.
    pub m: [[f32; 4]; 4],
}

impl Mat4 {
    pub const IDENTITY: Self = Self {
        m: [
            [1., 0., 0., 0.],
            [0., 1., 0., 0.],
            [0., 0., 1., 0.],
            [0., 0., 0., 1.],
        ],
    };

    pub fn multiply(a: Self, b: Self) -> Self {
        let mut out = [[0.; 4]; 4];
        for col in 0..4 {
            for row in 0..4 {
                out[col][row] = (0..4).map(|k| a.m[k][row] * b.m[col][k]).sum();
            }
        }
        Self { m: out }
    }

    pub fn point(self, p: V3) -> V3 {
        let w = self.m[0][3] * p[0] + self.m[1][3] * p[1] + self.m[2][3] * p[2] + self.m[3][3];
        let q = [
            self.m[0][0] * p[0] + self.m[1][0] * p[1] + self.m[2][0] * p[2] + self.m[3][0],
            self.m[0][1] * p[0] + self.m[1][1] * p[1] + self.m[2][1] * p[2] + self.m[3][1],
            self.m[0][2] * p[0] + self.m[1][2] * p[1] + self.m[2][2] * p[2] + self.m[3][2],
        ];
        if w.abs() > 1e-12 && (w - 1.0).abs() > 1e-12 {
            scale(q, 1.0 / w)
        } else {
            q
        }
    }

    pub fn vector(self, p: V3) -> V3 {
        [
            self.m[0][0] * p[0] + self.m[1][0] * p[1] + self.m[2][0] * p[2],
            self.m[0][1] * p[0] + self.m[1][1] * p[1] + self.m[2][1] * p[2],
            self.m[0][2] * p[0] + self.m[1][2] * p[1] + self.m[2][2] * p[2],
        ]
    }

    pub fn normal(self, n: V3) -> V3 {
        let a = [self.m[0][0], self.m[0][1], self.m[0][2]];
        let b = [self.m[1][0], self.m[1][1], self.m[1][2]];
        let c = [self.m[2][0], self.m[2][1], self.m[2][2]];
        let det = dot(a, cross(b, c));
        if det.abs() < 1e-12 {
            return normalize(self.vector(n)).unwrap_or([0., 0., 1.]);
        }
        let rows = [scale(cross(b, c), 1.0 / det), scale(cross(c, a), 1.0 / det), scale(cross(a, b), 1.0 / det)];
        normalize([dot(rows[0], n), dot(rows[1], n), dot(rows[2], n)]).unwrap_or([0., 0., 1.])
    }

    pub fn from_node(node: &serde_json::Value) -> Self {
        if let Some(values) = node.get("matrix").and_then(|v| v.as_array()) {
            if values.len() == 16 {
                let mut m = [[0.; 4]; 4];
                for col in 0..4 {
                    for row in 0..4 {
                        m[col][row] = values[col * 4 + row].as_f64().unwrap_or(0.) as f32;
                    }
                }
                return Self { m };
            }
        }
        let t = node.get("translation").and_then(|v| v.as_array()).map_or([0.; 3], |v| {
            [v.first().and_then(|x| x.as_f64()).unwrap_or(0.) as f32, v.get(1).and_then(|x| x.as_f64()).unwrap_or(0.) as f32, v.get(2).and_then(|x| x.as_f64()).unwrap_or(0.) as f32]
        });
        let s = node.get("scale").and_then(|v| v.as_array()).map_or([1.; 3], |v| {
            [v.first().and_then(|x| x.as_f64()).unwrap_or(1.) as f32, v.get(1).and_then(|x| x.as_f64()).unwrap_or(1.) as f32, v.get(2).and_then(|x| x.as_f64()).unwrap_or(1.) as f32]
        });
        let q = node.get("rotation").and_then(|v| v.as_array()).map_or([0., 0., 0., 1.], |v| {
            [v.first().and_then(|x| x.as_f64()).unwrap_or(0.) as f32, v.get(1).and_then(|x| x.as_f64()).unwrap_or(0.) as f32, v.get(2).and_then(|x| x.as_f64()).unwrap_or(0.) as f32, v.get(3).and_then(|x| x.as_f64()).unwrap_or(1.) as f32]
        });
        let q = {
            let len = (q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]).sqrt();
            if len > 1e-12 { [q[0] / len, q[1] / len, q[2] / len, q[3] / len] } else { [0., 0., 0., 1.] }
        };
        let [x, y, z, w] = q;
        let rotation = [
            [1. - 2. * (y * y + z * z), 2. * (x * y + z * w), 2. * (x * z - y * w), 0.],
            [2. * (x * y - z * w), 1. - 2. * (x * x + z * z), 2. * (y * z + x * w), 0.],
            [2. * (x * z + y * w), 2. * (y * z - x * w), 1. - 2. * (x * x + y * y), 0.],
            [0., 0., 0., 1.],
        ];
        let mut out = Self { m: rotation };
        for col in 0..3 {
            for row in 0..3 {
                out.m[col][row] *= s[col];
            }
        }
        out.m[3] = [t[0], t[1], t[2], 1.];
        out
    }
}
