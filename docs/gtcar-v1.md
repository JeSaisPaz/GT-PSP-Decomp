# `gt.car.v1`: the file of a mod's car

`cars/<id>.gtcar`, made by GT Beyond Studio (`rust/gtcar`), read by the game (`runtime/mod/gtcar.cpp`). Both refuse the same files. A paint design is a file of its own, `cars/<id>.<colour number>.gtpaint`, format `gt.carpaint.v1`.

Beside `cars/<id>.gtcar` a mod can have `cars/<id>.race.gtcar`, the car as races draw it: simpler wheels, the roof closed. Its paint designs are `cars/<id>.race.<colour number>.gtpaint`. The game's own cars have two such models as well. Without it races draw the first one.

GT Beyond 0.5.0 and older refuse three things of this format: paint that is cut out, materials lit as the game lights its own cars, and a paint design with one picture for several materials. A mod with such a file needs `api = "^1.6"` in `mod.toml`, so that those say why they cannot use it; `gtmod build`, `gtmod check` and the Workshop ask for that (`gtcar::is_newer`).

All numbers are little-endian; `f32` is IEEE 754. Everything reserved is 0. There is exactly one way to write a car: sections follow each other in the order below, and records use the vertices, indices, meshes and blocks in order, without gaps or sharing. A reader refuses anything else, so nothing in a file can point at something twice or outside.

## Space

Metres, +Y up, +Z forward, right-handed, so **+X is the car's left**. The origin lies on the ground in the middle between the four wheels. Triangles are counter-clockwise seen from outside. Vertices are relative to the pivot of their part: a vertex in the car is `pivot + turned(position)`.

## Header, 32 bytes

| At | Type | |
|---|---|---|
| 0 | 8 bytes | `gtcar\0\0\0`, or `gtpaint\0` for a paint design |
| 8 | u32 | version, 1 |
| 12 | u32 | CRC-32 (zlib's) of the file from byte 16 to its end |
| 16 | u64 | size of the file, at most 64 MiB |
| 24 | u32 | number of sections: 9, or 3 for a paint design |
| 28 | u32 | 0 |

Then the table, 24 bytes for each section:

| At | Type | |
|---|---|---|
| 0 | 4 bytes | name |
| 4 | u32 | number of records |
| 8 | u64 | offset from the start of the file, a multiple of 16 |
| 16 | u64 | size in bytes: records times their size |

A section starts at the next multiple of 16 after the one before; the bytes between are 0. The last one ends the file.

## Sections of a car, in this order

| Name | Record | Bytes | Records |
|---|---|---|---|
| `PART` | part | 68 | 5 to 256 |
| `MESH` | mesh | 20 | 5 to 4096 |
| `MATL` | material | 56 | 1 to 256 |
| `PICT` | picture | 24 | 0 to 256 |
| `COLR` | colour | 100 | 1 to 32 |
| `EYE ` | the driver's eye | 24 | 0 or 1 |
| `VERT` | vertex | 48 | to 1,000,000 |
| `INDX` | u32 | 4 | to 6,000,000 |
| `BLCK` | block of 4x4 pixels | 16 | |

`VERT`, `INDX` and the blocks of a picture go to the GPU as they are.

### Part

| At | Type | |
|---|---|---|
| 0 | u32 | kind: 0 body, 1 wheel front left, 2 front right, 3 rear left, 4 rear right, 5 glass, 6 head light, 7 tail light, 8 brake light, 9 reverse light, 10 indicator, 11 number plate, 12 interior, 13 steering wheel, 14 needle for speed, 15 needle for engine speed |
| 4 | u32 | number of levels of detail, 1 to 4, the finest first; 1 for kinds 12 to 15 |
| 8 | u32 | first mesh: the sum of all meshes before |
| 12 | 4 x u32 | meshes of each level, at least 1; 0 for a level that is not there |
| 28 | 3 x f32 | pivot |
| 40 | 3 x f32 | axis, a unit vector |
| 52 | 2 x f32 | angles in radians |
| 60 | 2 x f32 | values, the first smaller than the second |

At least one body, exactly one of each wheel, at most one of each of 13, 14, 15. Axis, angles and values belong to kinds 13 to 15 and are 0 for all others. The part turns by an angle that goes straight from `angles[0]` at `values[0]` to `angles[1]` at `values[1]` and stays at these ends outside: the needles by km/h and turns per minute, the steering wheel by -1 (front wheels fully to the right) to 1 (fully to the left).

Kinds 12 to 15 are the interior. A car without them shows the interior of the car it is based on.

### Mesh

| At | Type | |
|---|---|---|
| 0 | u32 | material |
| 4 | u32 | first vertex: the sum of all vertices before |
| 8 | u32 | vertices, at least 1 |
| 12 | u32 | first index: the sum of all indices before |
| 16 | u32 | indices, a multiple of 3, at least 3 |

Indices count from the mesh's first vertex.

### Material

| At | Type | |
|---|---|---|
| 0 | u32 | kind: 0 paint, 1 metal, 2 chrome, 3 glass, 4 rubber, 5 plastic, 6 light |
| 4 | u32 | 1 shown from both sides, 2 cut out (not drawn where the colour picture's alpha is under 0.5; not for glass), 4 lit as the game lights its own cars |
| 8 | 4 x f32 | colour and alpha, linear, 0 to 1 |
| 24 | 3 x f32 | glow: light it gives off when on, linear, 0 to 100 |
| 36 | f32 | roughness, 0 to 1 |
| 40 | f32 | metal, 0 to 1 |
| 44 | u32 | colour picture (format 0), or `0xffffffff` for none |
| 48 | u32 | normal picture (format 1), or none: x and y of the normal as 0 to 1 for -1 to 1, along the tangent and the bitangent |
| 52 | u32 | surface picture (format 1), or none: roughness, metal |

Glow shines all the time, but on parts of kind 6 to 10 only while that light is on: 6 and 7 at night, 7 with at most a third of its glow and of white; 8 while braking, and 7 instead in a car without any 8 that glows; 9 in reverse gear; 10 never.

Pictures multiply the numbers. Paint takes the chosen colour instead of its own; its colour picture lies over that by its alpha, and a paint design takes that picture's place. The alpha of paint that is cut out is its holes; the picture then covers all that is left.

With 4, for copies of the game's cars, the colours are used as they are stored, times the lamps, twice, as the PSP does. Some numbers then mean something else: the colour is the answer to direct light and does not dim light from everywhere; glow is light of its own (1 and more: only there while the part's lamp is on), the highlight, and the answer to light from everywhere; roughness is 1 / the exponent of the highlight; metal is how much of the surroundings is added.

### Picture

| At | Type | |
|---|---|---|
| 0 | u32 | format: 0 is BC7 sRGB with alpha, 1 is BC5 with two plain numbers |
| 4 | u32 | width, 1 to 4096 |
| 8 | u32 | height, 1 to 4096 |
| 12 | u32 | sizes: all down to 1x1, `1 + floor(log2(max(width, height)))` |
| 16 | u32 | first block: the sum of all blocks before |
| 20 | u32 | blocks of all sizes together |

Each size is `max(1, side >> n)` and has `ceil(width / 4) * ceil(height / 4)` blocks, row by row.

### Colour

| At | Type | |
|---|---|---|
| 0 | 64 bytes | name in UTF-8, 1 to 63 bytes without control characters, then zeros |
| 64 | 3 x f32 | paint, linear, 0 to 1 |
| 76 | f32 | metallic, 0 to 1 |
| 80 | 3 x f32 | pearl: the colour where the paint is seen from the side |
| 92 | f32 | how much of the pearl, 0 to 1 |
| 96 | u32 | 1 when a paint design belongs to it: the file with this colour's number, counted from 0 |

### The driver's eye

| At | Type | |
|---|---|---|
| 0 | 3 x f32 | position in the car |
| 12 | 3 x f32 | direction, a unit vector whose y is between -0.99 and 0.99; (0, 0, 1) is straight ahead |

The view from the driver's seat starts here when the car has an interior (kinds 12 to 15). Without either it stays that of the car this one is based on.

### Vertex

| At | Type | |
|---|---|---|
| 0 | 3 x f32 | position |
| 12 | 3 x f32 | normal, a unit vector |
| 24 | 4 x f32 | tangent along u, a unit vector; w is 1 or -1; the bitangent `cross(normal, tangent) * w` points up in the picture, against v, as in glTF |
| 40 | 2 x f32 | u, v; (0, 0) is the picture's upper left corner |

All numbers are finite. No position, pivot or eye is more than 50 m from its origin along an axis, no u or v more than 10,000 from 0, no angle more than 100 from 0, no value more than 100,000. Unit vectors are between 0.99 and 1.01 long.

## Sections of a paint design, in this order

| Name | Record | Bytes | Records |
|---|---|---|---|
| `DSGN` | u32: the material in the car, of kind paint | 4 | 1 to 256, rising |
| `PICT` | picture, all of format 0 | 24 | as many, or 1 for all of them |
| `BLCK` | block | 16 | |

Picture n takes the place of the colour picture of material n of `DSGN`. A number that is no paint material of the car does nothing.

## Limits

Named constants in `rust/gtcar/src/lib.rs` and `runtime/mod/gtcar.hpp`. The ones above are generous first values; they will be set after measuring.
