//! The light on the game's cars (`.envptr`), a file that names its own numbers.

use crate::bytes::Bytes;

/// A time of day as the game's own cars are lit. Colours are what the game multiplies with, 0 to 1 and above.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Light {
    /// Towards the sun, a unit vector.
    pub sun: [f32; 3],
    pub sunlight: [f32; 3],
    pub ambient: [f32; 3],
    pub fog: [f32; 3],
    /// Metres where the fog begins and where it is thick, and how fast it gets there.
    pub fog_near: f32,
    pub fog_far: f32,
    pub fog_bias: f32,
    /// How far one sees at all.
    pub far: f32,
    /// How much cars mirror.
    pub mirror: f32,
    pub shadow: [f32; 3],
}

impl Light {
    /// A clear day in the afternoon.
    pub const DAY: Self = Self {
        sun: [0.45, 0.75, 0.48],
        sunlight: [0.94, 0.92, 0.86],
        ambient: [0.42, 0.43, 0.46],
        fog: [0.75, 0.84, 0.92],
        fog_near: 60.0,
        fog_far: 3000.0,
        fog_bias: 0.6,
        far: 3000.0,
        mirror: 0.9,
        shadow: [0.0, 0.0, 0.0],
    };
}

#[derive(Clone, Copy)]
enum Kind {
    Float,
    Flag,
    Byte,
    Four,
    /// One of the groups, and a row of them.
    Group(u16),
    Groups(u16, u32),
}

use Kind::{Byte, Flag, Float, Four, Group, Groups};

/// The names the game looks its numbers up by.
const GROUPS: &[(&str, &[(&str, Kind)])] = &[
    ("Flag", &[("flag", Flag)]),
    ("Header", &[("flags_", Group(0))]),
    (
        "Etc",
        &[
            ("baseNear", Float),
            ("nearAdjCurve", Float),
            ("far", Float),
            ("envmapRate", Float),
            ("brakeGlowRate", Float),
            ("carLODBase", Float),
            ("lightEmissionRate", Float),
        ],
    ),
    (
        "Fog",
        &[
            ("RGBA", Four),
            ("near", Float),
            ("far", Float),
            ("bias", Float),
        ],
    ),
    (
        "Light",
        &[
            ("position", Four),
            ("ambient", Four),
            ("diffuse", Four),
            ("specular", Four),
            ("shadow", Four),
            ("spot", Four),
            ("spot_exponent", Float),
            ("spot_cutoff", Float),
            ("constant_attenuation", Float),
            ("linear_attenuation", Float),
            ("quadratic_attenuation", Float),
        ],
    ),
    ("WorldLight", &[("AmbientRGBA", Four)]),
    ("CourseMisc", &[("afterFireColor", Four)]),
    (
        "RoadIntensity",
        &[
            ("shadowScale", Float),
            ("shadowIntensityScale", Float),
            ("intensityOffset", Float),
            ("shadowIntensityOffset", Float),
            ("specularIntensityOffset", Float),
            ("shadowSpecularIntensityOffset", Float),
            ("ambientIntensityOffset", Float),
            ("shadowAmbientIntensityOffset", Float),
            ("envIntensityOffset", Float),
            ("shadowEnvIntensityOffset", Float),
        ],
    ),
    ("Shadow", &[("RGBA", Four), ("flatShadowAlphaScale", Float)]),
    ("SmokeSetting", &[("RGBA", Four)]),
    ("SmokeLightSetting", &[("ambient", Float)]),
    (
        "FarFog",
        &[
            ("near", Float),
            ("far", Float),
            ("bias", Float),
            ("constant", Byte),
        ],
    ),
    (
        "Environment",
        &[
            ("header", Group(1)),
            ("etc", Group(2)),
            ("fog", Group(3)),
            ("lights", Groups(4, 8)),
            ("worldcarlight", Group(5)),
            ("courseMisc", Group(6)),
            ("roadintensity", Group(7)),
            ("shadow", Group(8)),
            ("smoke_tarmac", Group(9)),
            ("smoke_green", Group(9)),
            ("smoke_sand", Group(9)),
            ("smoke_gravel", Group(9)),
            ("smoke_dirt", Group(9)),
            ("smoke_water", Group(9)),
            ("smoke_light", Group(10)),
            ("farFog", Group(11)),
        ],
    ),
];

pub fn make(light: &Light) -> Vec<u8> {
    let mut b = Bytes::default();
    b.0.extend(b"SDEF");
    b.u32(0).u32(1).0.push(0);
    b.u32(GROUPS.len() as u32);
    let name = |b: &mut Bytes, n: &str| {
        b.u32(n.len() as u32 + 1).0.extend(n.as_bytes());
        b.0.push(0);
    };
    for (group, fields) in GROUPS {
        name(&mut b, group);
        b.u32(fields.len() as u32);
        for (field, kind) in *fields {
            name(&mut b, field);
            match *kind {
                Float => b.u16(12).u16(0),
                Flag => b.u16(11).u16(0),
                Byte => b.u16(7).u16(0),
                Four => b.u16(2).u16(0).u16(12).u16(0).u32(4),
                Group(i) => b.u16(i).u16(1),
                Groups(i, n) => b.u16(2).u16(0).u16(i).u16(1).u32(n),
            };
        }
    }
    b.u16(GROUPS.len() as u16 - 1).u16(1);
    // The numbers themselves, in the order of the names.
    let with = |c: [f32; 3], a: f32| [c[0], c[1], c[2], a];
    b.u32(0);
    b.floats(&[1.2, 0.95, light.far, light.mirror, 0.25, 210.0, 0.0]);
    b.floats(&with(light.fog, 1.0))
        .floats(&[light.fog_near, light.fog_far, light.fog_bias]);
    b.floats(&with(light.sun, 0.0))
        .floats(&with(light.ambient, 1.0));
    b.floats(&with(light.sunlight, 1.0))
        .floats(&with(light.sunlight, 1.0));
    b.floats(&[
        0.2, 0.2, 0.2, 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0.0, 1.0, 0.0, 0.0,
    ]);
    // Seven more lights, all dark.
    for _ in 0..7 {
        b.floats(
            &[
                [0.0; 4],
                [0.0, 0.0, 0.0, 1.0],
                [0.0, 0.0, 0.0, 1.0],
                [0.0; 4],
                [0.0, 0.0, 0.0, 1.0],
                [0.0, 0.0, 0.0, 1.0],
            ]
            .concat(),
        );
        b.floats(&[0.0; 5]);
    }
    b.floats(&[0.0, 0.0, 0.0, 1.0])
        .floats(&[1.0, 0.9, 0.7, 0.5]);
    b.floats(&[1.35, 0.55, 0.05, 0.05, 0.4, 0.2, 0.85, 0.7, 0.85, 0.6]);
    b.floats(&with(light.shadow, 0.85)).floats(&[1.0]);
    // Smoke and dust: tarmac, grass, sand, gravel, dirt, water.
    for smoke in [
        [0.62, 0.62, 0.64, 0.3],
        [0.55, 0.6, 0.42, 0.3],
        [0.74, 0.68, 0.52, 0.6],
        [0.6, 0.57, 0.5, 0.8],
        [0.5, 0.4, 0.3, 0.8],
        [0.5, 0.5, 0.5, 0.5],
    ] {
        b.floats(&smoke);
    }
    b.floats(&[0.45, 80.0, light.far * 1.2, 0.7]).0.push(0);
    b.0
}
