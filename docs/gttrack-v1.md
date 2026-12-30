# `gt.track.v1`: the file of a mod's race track

`tracks/<id>.gttrack` in a mod's folder, written by `rust/gttrack` (GT Beyond Studio and our converters use it) and read by the launcher (`gttrack::Reader`) and the game (`runtime/mod/gttrack.cpp`). Both readers refuse the same files. It holds the road the game drives on and the scenery our renderer draws; no byte of a disc.

All numbers are little-endian; `f32` is IEEE 754. Everything reserved is 0. There is exactly one way to write a track: sections follow each other in the order below, and records use the points, meshes, vertices, indices, blocks and pixels in order, without gaps or sharing. A reader refuses anything else.

## Space

Metres, +Y up, right-handed; a driver heading +Z has +X on his left. Triangles are counter-clockwise seen from outside (the road: from above), and one-sided: a model's triangle is drawn from that side only, unless its material is two-sided.

A **metre of the course** (`at`, a camera's `from` and `to`) is counted along the course from the start line. It lies between the first and the last place of `CRSS`: on a circuit between 0 and `length`; from A to B before the start line it is negative and behind the finish (`length`) it goes on over the run-off.

## Header, 56 bytes

| At | Type | |
|---|---|---|
| 0 | 8 bytes | `gttrack\0` |
| 8 | u32 | version, 1 |
| 12 | u32 | number of sections, 27 |
| 16 | u64 | size of the file, at most 2 GiB |
| 24 | u32 | 1 when converted from a disc image on the player's PC (such a file is never packed or uploaded), else 0 |
| 28 | 7 x u32 | 0 |

Then the table, 56 bytes for each section:

| At | Type | |
|---|---|---|
| 0 | 4 bytes | name |
| 4 | u32 | number of records |
| 8 | u64 | offset from the start of the file, a multiple of 16 |
| 16 | u64 | size in bytes: records times their size |
| 24 | 32 bytes | SHA-256 of the section |

A section starts at the next multiple of 16 after the one before (the first after the table); the bytes between are 0. The last one ends the file.

**The key of a track** is the SHA-256 of its table (27 x 56 bytes). **The key of its road**, to which lap times belong, is the SHA-256 of name (4 bytes) and hash (32 bytes) of `PNTS`, `TRIS`, `WALL`, `WPTS`, `STRT`, `PITL`, one after the other: pictures, names or lamps may change and the times stay.

A reader reads the sections up to `SHOW` whole when it opens the file. The last five are large and read in pieces of at most 4 MiB; a file is good only when they have been read and checked too.

## Sections, in this order

| # | Name | Record | Bytes | Records |
|---|---|---|---|---|
| 0 | `FACT` | facts | 12 | 1 |
| 1 | `NAME` | a name in one language | 72 | 1 to 144 |
| 2 | `PNTS` | point of the road | 12 | 3 to 65,535 |
| 3 | `TRIS` | triangle of the road | 16 | 1 to 65,535 |
| 4 | `WALL` | wall | 8 | 1 to 4096 |
| 5 | `WPTS` | point of a wall | 12 | 2 to 65,535 |
| 6 | `STRT` | start | 148 | 1 |
| 7 | `PITL` | point of the pit lane | 12 | 0 or 2 to 4096 |
| 8 | `COUR` | course | 8 | 1 |
| 9 | `CRSS` | the road cut across | 40 | 3 to 65,535 |
| 10 | `LINE` | racing line | 8 | 1 or 2 |
| 11 | `FIXD` | point the author fixed | 8 | to 2048 a line |
| 12 | `SOLV` | point of a solved line | 24 | 2 to 65,535 a line |
| 13 | `CAMR` | camera | 40 | 0 to 512 |
| 14 | `MODL` | model | 60 | 0 to 16,384 |
| 15 | `MESH` | mesh | 12 | 0 to 65,536 |
| 16 | `PLCD` | a model placed | 64 | 0 to 65,536 |
| 17 | `PICT` | material picture | 12 | 0 to 1024 |
| 18 | `MATL` | material | 52 | 0 to 1024 |
| 19 | `LAMP` | lamp | 52 | 0 to 512 |
| 20 | `TIME` | time of day | 20 | 1 to 8 |
| 21 | `SHOW` | map or menu picture | 8 | 1 to 5 |
| 22 | `FLAT` | pixel of those | 4 | |
| 23 | `VERT` | vertex | 36 | to 15,000,000 |
| 24 | `INDX` | u32 | 4 | to 15,000,000 |
| 25 | `BLCK` | block of 4x4 pixels | 16 | |
| 26 | `SKYB` | pixel of a sky | 4 | |

`VERT`, `INDX`, the blocks and the skies' pixels go to the graphics card as they are.

### Facts

| At | Type | |
|---|---|---|
| 0 | 4 bytes | country: two capital letters (ISO 3166) and two zeros, or four zeros |
| 4 | u32 | what the whole course is, by the game's number: 0 tarmac, 2 dirt, 3 snow |
| 8 | u32 | 1 when the track is driven backwards too |

### Name

| At | Type | |
|---|---|---|
| 0 | u32 | whose: 0 the track, 1 + n the time of day n |
| 4 | 4 bytes | language: two small letters and two zeros |
| 8 | 64 bytes | name in UTF-8, 1 to 63 bytes without control characters, then zeros |

The records rise by (whose, language), and the track and every time of day have an `en`.

### Road, walls

A point is 3 x f32. A triangle is 3 x u32 points and a u32 surface, by the game's number: 0 tarmac, 1 kerb, 2 grass, 3 gravel, 5 dirt (snow is dirt on a snow course). A wall is u32 closed (1: the last point leads to the first) and u32 points, at least 2, closed 3; its points are the next ones of `WPTS`, in the order the wall is walked.

### Start

| At | Type | |
|---|---|---|
| 0 | 2 x point | the start line: its left and right end across road and pit lane, seen driving |
| 24 | u32 | 1 for a track from A to B |
| 28 | 2 x point | then the finish line; else zeros |
| 52 | 4 x (point, direction) | the places of the grid |

The two ends of a line differ. A direction is a unit vector (length 0.99 to 1.01). The pit lane is `PITL`, in the order of driving.

### Course and the road cut across

`COUR` is u32 open (1 from A to B, as in `STRT`) and f32 length, 500 to 30,000 m: the whole way of a circuit, from A to B the metre of the finish. A record of `CRSS` is f32 metre, then three points: the road's left edge, middle and right edge there. The metres rise. A circuit's first is 0 and its last under `length`; from A to B the first is 0 or less and the last `length` or more.

### Racing line

`LINE`: u32 fixed points, u32 solved points; the lines' points follow each other in `FIXD` and `SOLV`. The first line is forward; a second, for driving backwards (its metres those of the backwards course), only when facts say backwards.

| `FIXD` at | Type | |
|---|---|---|
| 0 | f32 | metre |
| 4 | f32 | across the road, 0 the left edge to 1 the right |

| `SOLV` at | Type | |
|---|---|---|
| 0 | f32 | metre |
| 4 | point | place |
| 16 | f32 | radius of the bend, positive to the left, `+inf` on a straight |
| 20 | f32 | speed in m/s, 0 to 200 |

The metres of a line's fixed points rise, and so do those of its solved points.

### Camera

| At | Type | |
|---|---|---|
| 0 | point | where it stands |
| 12 | u32 | 0 it looks at the target, 1 it follows the car along the track |
| 16 | point | target, zeros when it follows the car |
| 28 | f32 | field of view: degrees across the picture from left to right, 1 to 150 |
| 32 | 2 x f32 | the stretch of road it films, from and to; on a circuit from > to goes over the start line, from A to B from < to |

### Model, mesh

| Model at | Type | |
|---|---|---|
| 0 | u32 | versions, 1 to 4, the finest first |
| 4 | 4 x u32 | meshes of each version, at least 1; 0 for one that is not there |
| 20 | 4 x f32 | each version is drawn up to this distance, rising, above 0, at most 1e9 (for ever); 0 for one not there |
| 36 | 2 x 3 x f32 | the box of all its vertices: least and most of x, y, z (a zero is +0) |

**The distance** of a placed model is in metres from the camera to the middle of its box where it stands, divided by the matrix's scale (the cube root of the determinant).

A mesh is u32 material, u32 vertices (at least 1), u32 indices (a multiple of 3, at least 3). The models' meshes follow each other in `MESH`, their vertices in `VERT`, their indices in `INDX`; indices count from the mesh's first vertex.

### Vertex

| At | Type | |
|---|---|---|
| 0 | 3 x f32 | position in the model |
| 12 | 4 x i16 | normal times 32767, the fourth 0; its squared length within 2 % of 32767² |
| 20 | 4 x i8 | tangent along u times 127, squared length within 4 % of 127²; the fourth 127 or -127: `cross(normal, tangent) * w` points up in the picture |
| 24 | 2 x f32 | u, v; (0, 0) is the picture's upper left corner; at most 10,000 from 0 |
| 32 | 4 x u8 | colour, multiplies the material's; alpha is not used |

### A model placed

u32 model, then a 3 x 4 matrix in rows (12 x f32; a point p of the model lies at `rows * (p, 1)`; the last number of a row at most 50,000 from 0, the others at most 1000; the determinant of the 3 x 3 part, computed in f64, above 1e-9, so that nothing is mirrored or flat: a mirrored thing has its triangles turned instead), then 3 x f32 tint that multiplies the colour, 0 to 4.

### Material picture

u32 format (0 BC7 sRGB with alpha, 1 BC5 with two plain numbers), u32 width, u32 height, 1 to 4096. Its blocks are the next ones of `BLCK`: all sizes down to 1x1, the largest first, each `max(1, side >> n)` with `ceil(w / 4) * ceil(h / 4)` blocks, row by row.

### Material

| At | Type | |
|---|---|---|
| 0 | 3 x f32 | tint, linear, 0 to 4 |
| 12 | f32 | roughness, 0 to 2, multiplies the surface picture's |
| 16 | f32 | metal, 0 to 1 |
| 20 | f32 | bump: depth of the normal picture's relief, 0 to 4 |
| 24 | f32 | glow: light it gives off while the lamps are on, 0 to 100 |
| 28 | f32 | specular: mirrored straight on, 0 to 1 |
| 32 | u32 | 1 cut out (nothing where the colour's alpha is low), 2 two-sided, 4 leaf (light shines through), 8 glows with its colour picture and only while the lamps are on |
| 36 | u32 | colour picture (format 0), or `0xffffffff` |
| 40 | u32 | normal picture (format 1), or none: x and y of the normal, 0..1 for -1..1, +y up in the picture |
| 44 | u32 | surface picture (format 1), or none: roughness; how much light from everywhere reaches the place |
| 48 | u32 | glow picture (format 0), or none: what glows (without one all of it), when 8 is not set |

### Lamp

| At | Type | |
|---|---|---|
| 0 | point | |
| 12 | 3 x f32 | direction, a unit vector |
| 24 | 3 x f32 | colour, linear, 0 to 1 |
| 36 | f32 | strength, above 0 to 1e6: a surface facing it at d metres gets `strength / (d² + 1)` |
| 40 | 2 x f32 | cosines of the inner and outer half angle of the cone, -1 ≤ outer < inner ≤ 1 |
| 48 | f32 | reach in metres, above 0 to 500 |

No more than 8 lamps reach any point of `PNTS`: a lamp reaches p when `|p - at| ≤ reach` and `(p - at) · direction ≥ outer * |p - at|`, computed in f64.

### Time of day

| At | Type | |
|---|---|---|
| 0 | u32 | width of the sky |
| 4 | u32 | height, 1 to 2048; the width is twice this |
| 8 | f32 | turn of the sky around +Y (+Z towards +X) in radians, 0 to under 2π |
| 12 | f32 | exposure, above 0 to 1000: all light of this time, sky and lamps, is multiplied by it before it is shown |
| 16 | u32 | 1 when the lamps are on |

Its sky's pixels are the next width x height of `SKYB`, row by row from the top: latitude and longitude, linear light as `VK_FORMAT_E5B9G9R9_UFLOAT_PACK32` (9 bits for each of red, green, blue and a shared exponent). One size only: the renderer makes the smaller ones. The direction (x, y, z) is at u = atan2(x, z) / 2π + 0.5, v = acos(y) / π before the turn.

This format and not BC6H: the card reads and filters it as it is, any program writes it in a few lines without loss that matters, and a sky of 4096x2048 is 32 MiB in the file (43 with its smaller sizes on the card, one sky at a time).

### Map and menu pictures

u32 width, u32 height, 1 to 1024. RGBA8 sRGB, the next pixels of `FLAT`, row by row from the top. The first is the map; up to 4 follow: the track's photo, then its logo.

## Limits

Named constants in `rust/gttrack/src/limits.rs` and `runtime/mod/gttrack.hpp`, the same.

| | Allowed | The Studio advises |
|---|---|---|
| Track file | 2 GiB | 600 MiB |
| A mod with tracks, all files | 5 GiB | |
| Pictures on the graphics card (`BLCK` and the largest sky with its smaller sizes) | 1.5 GiB | 600 MiB |
| Triangles: stored in the file / in one picture | 5,000,000 / 1,500,000 | 2,000,000 / 700,000 |
| Road | 65,535 triangles and points | |
| Lamps: in the track / reaching one place | 512 / 8 | 120 / 4 |
| Length | 500 m to 30 km | |

The triangles of one picture depend on the camera: the Studio counts them, no file is refused for them. No point of the road, walls, lines, cameras or lamps, no placed model and no vertex lies more than 50,000 m from its origin along an axis.
