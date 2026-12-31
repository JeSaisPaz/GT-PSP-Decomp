// GT native runtime: GE backend interface (M2 contract).
// MIT licensed; see THIRD_PARTY.md / LICENSE.
//
// GeEngine (runtime/ge) decodes PSP GE display lists, applies all vertex
// processing (matrices, morph/skin, lighting, fog, texcoord generation,
// projection and the PSP viewport transform) and emits ready-to-rasterize
// clip-space vertices to a GeBackend. A backend only rasterizes primitives,
// samples uploaded RGBA8 textures and applies GE raster state.
#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace gt::ge {

// GE primitive selector, low 3 bits of PRIM data (0x04).
enum class Primitive : uint8_t {
    Points = 0,
    Lines = 1,
    LineStrip = 2,
    Triangles = 3,
    TriangleStrip = 4,
    TriangleFan = 5,
    Sprites = 6,
};

// Framebuffer/depth pixel formats (GE framebuffer format, 0..3).
enum class PixelFormat : uint8_t {
    Rgb565 = 0,
    Rgba5551 = 1,
    Rgba4444 = 2,
    Rgba8888 = 3,
};

// RGBA8888 byte order used everywhere in this interface: R in bits 0..7,
// G in bits 8..15, B in bits 16..23, A in bits 24..31 (PSP little-endian
// RGBA byte order).
using TextureHandle = uint32_t;  // 0 = none
inline constexpr TextureHandle kNoTexture = 0;

// A vertex emitted by GeEngine.
//
// Positions have already been transformed to clip space, including the PSP
// viewport transform (x,y,z are NDC * w; NDC is independent of the backend's
// internal resolution). w is the original clip-space w used for
// perspective-correct interpolation. Through-mode vertices use the same
// convention (w = 1).
//
// rgba: vertex colour, R low byte .. A high byte.
// u,v,q: normalized texture coordinates (sample at u/q, v/q); u,v already have
//        the GE texture matrix / texcoord generation / UV scale+offset
//        applied; q is the generated Q (usually 1).
// fog: per-vertex fog factor, 0 = pure fog colour, 1 = original colour.
struct Vertex {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 1.0f;
    uint32_t rgba = 0xFFFFFFFFu;
    float u = 0.0f;
    float v = 0.0f;
    float q = 1.0f;
    float fog = 1.0f;
};

// A vertex with the GE's own screen-space values, for backends that rasterise
// bit-exactly (softraster). Only sent when GeBackend::wants_ge_vertices().
struct GeVertex {
    uint32_t rgba = 0xFFFFFFFFu;  // vertex colour, R low byte .. A high byte
    int32_t x16 = 0;        // drawing-space 12.4: floor(viewport x * 16) - OFFSETX,
    int32_t y16 = 0;        //   through mode (int)(x * 16), no offset
    int32_t z = 0;          // window depth, truncated, unclamped (through: raw z)
    float w = 1.0f;         // clip w (1 in through mode)
    float clip_x = 0.0f, clip_y = 0.0f, clip_z = 0.0f;  // raw clip xyz (GE float24), pre-viewport
    float s_raw = 0.0f;     // texcoords after texgen / UV scale+offset, normalized
    float t_raw = 0.0f;     //   (through: texels / level-0 size)
    uint8_t fog8 = 255;     // per-vertex fog factor * 255, rounded
    bool through = false;
};

// One mip level of an RGBA8888 texture, tightly packed (width*height*4 bytes),
// top row first. Pointers are only valid during upload_texture().
struct TextureLevel {
    const uint8_t* rgba8 = nullptr;
    uint32_t width = 0;
    uint32_t height = 0;
};

// Texture upload description. The engine decodes every PSP texture format
// (565/5551/4444/8888, CLUT4/8/16/32, swizzled, DXT1/3/5, mip levels) into
// RGBA8888 before calling upload_texture(). The returned handle is used in
// GeState::texture; the engine owns the handle cache and calls
// release_texture() before destroying a replaced/evicted texture.
struct TextureUpload {
    const TextureLevel* levels = nullptr;
    uint32_t level_count = 0;
    // Original PSP texture parameters (informational; sampling state is in
    // GeState because filter/wrap are GE registers, not per-texture).
    uint8_t psp_format = 0;
    uint32_t psp_address = 0;
    // The palette the levels were decoded with, as the game loaded it, for palette_key(); null without one.
    const uint8_t* clut = nullptr;
    uint32_t clut_bytes = 0, clut_word = 0;
    // A picture of an HD pack: a full chain of levels, sampled with the backend's own filtering; its memory is
    // given back on release.
    bool hd = false;
    // With hd, a drawing: colour multiplied by alpha, sides of any size, and it covers only this share of the
    // game's texture, from the top left. Levels without pixels follow through upload_rows() before the first draw.
    bool drawing = false;
    float share_u = 1.0f, share_v = 1.0f;
    // Levels hold 16-byte BC7 blocks (straight alpha, VK_FORMAT_BC7_UNORM_BLOCK), top row first; upload_rows() then
    // takes rows in fours (first_row and height are pixel rows, a multiple of 4 unless the level is shorter).
    bool bc7 = false;
};

// Clear request. Clears the current framebuffer/depth target.
struct ClearDesc {
    bool color = false;   // clear framebuffer RGB
    bool alpha = false;   // clear framebuffer alpha
    bool depth = false;   // clear depth buffer
    uint32_t rgba = 0x00000000u;  // R low byte .. A high byte
    float depth_value = 0.0f;     // 0..1 window depth
};

// Copy request (GE block transfer / framebuffer copy). src is a decoded
// texture handle; the rectangle is copied to the framebuffer with the current
// pixel format. Only used if GT's display lists contain block transfers.
struct CopyDesc {
    TextureHandle src = kNoTexture;
    uint32_t src_x = 0, src_y = 0;
    int32_t dst_x = 0, dst_y = 0;
    uint32_t width = 0, height = 0;
    bool flip_y = false;
};

// GE raster state for the next draw. Numeric enums carry the raw PSP GE
// values (the backend maps them directly to its API):
//   blend equation: 0 add, 1 subtract, 2 reverse subtract, 3 min, 4 max, 5 absdiff
//   blend factors (raw GE): 0 dst colour, 1 1-dst colour, 2 src alpha,
//     3 1-src alpha, 4 dst alpha, 5 1-dst alpha, 6 2*src alpha,
//     7 1-2*src alpha, 8 2*dst alpha, 9 1-2*dst alpha, 10 fixed colour.
//     (For the source factor 0/1 are the destination colour; for the
//     destination factor 0/1 are the source colour; 10 uses blend_fix_src /
//     blend_fix_dst. GE has no explicit ONE/ZERO factor.)
//   alpha test / depth func / color test / stencil func: 0 never, 1 always,
//                 2 ==, 3 !=, 4 <, 5 <=, 6 >, 7 >=
//   logic op: 0 clear, 1 and, 2 and reverse, 3 copy, 4 and inverted, 5 noop,
//             6 xor, 7 or, 8 nor, 9 equivalent, 10 inverted, 11 or reverse,
//             12 inverted copy, 13 inverted and, 14 or inverted, 15 nop
//   texture function: 0 modulate, 1 decal, 2 blend, 3 replace, 4 add
//   texture filter: 0 nearest, 1 linear
//   texture wrap: 0 repeat, 1 clamp
//
// Shader-side features (the SDL3 GPU API cannot do these in fixed-function
// pipeline state, so the platform must handle them in shaders or emulate):
//   - texture function modes + texture alpha + double colour + env colour
//   - alpha test (func/ref/mask)
//   - fog (colour/end/slope -> per-vertex fog factor in Vertex.fog)
//   - framebuffer format quantisation (565/5551/4444/8888)
//   - logic op, colour test, stencil ops (if the platform lacks them)
//   - depth clamp (if Vulkan depthClampEnable is unavailable via SDL3)
// shader_features advertises which of these are active for this draw; the
// state fields themselves always carry the authoritative values.
enum ShaderFeature : uint32_t {
    kShaderTextureFunction = 1u << 0,
    kShaderAlphaTest = 1u << 1,
    kShaderFog = 1u << 2,
    kShaderFramebufferQuantize = 1u << 3,
    kShaderLogicOp = 1u << 4,
    kShaderColorTest = 1u << 5,
    kShaderStencilTest = 1u << 6,
    kShaderDepthClamp = 1u << 7,
    kShaderTextureEnabled = 1u << 8,
};

struct GeState {
    // --- Current render target ---
    uint32_t fb_addr = 0;
    uint32_t fb_stride = 0;   // pixels per row
    PixelFormat fb_format = PixelFormat::Rgba8888;
    uint32_t depth_addr = 0;      // ZBUF pointer (independent of fb_addr)
    uint32_t depth_stride = 0;    // pixels per row
    uint8_t depth_format = 16;    // depth bits (PSP depth buffer is 16-bit)

    // --- Scissor/region in logical 480x272 framebuffer pixels (x1/y1
    //     exclusive); the backend scales to its internal resolution ---
    int32_t scissor_x0 = 0;
    int32_t scissor_y0 = 0;
    int32_t scissor_x1 = 480;
    int32_t scissor_y1 = 272;

    // --- Culling ---
    bool cull_enable = false;
    bool cull_front_ccw = false;  // winding that counts as front-facing
    bool cull_front_face = false; // true = cull front faces, false = cull back

    // --- Colour / alpha ---
    uint8_t color_write_mask = 0xFu;  // bit0 R, bit1 G, bit2 B, bit3 A
    // Raw MASKRGB (0xE8) / MASKALPHA (0xE9): a set bit protects that colour
    // bit (R bits 0..7, G 8..15, B 16..23) or alpha/stencil bit. 0 = write
    // all. Exact backends apply them bit by bit; color_write_mask is the
    // coarse per-channel form (a partially masked channel counts writable).
    uint32_t mask_rgb = 0;
    uint32_t mask_alpha = 0;
    bool blend_enable = false;
    uint8_t blend_equation = 0;
    uint8_t blend_src = 0;
    uint8_t blend_dst = 0;
    uint32_t blend_fix_src = 0xFF000000u;  // R low .. A high (fixed blend colour)
    uint32_t blend_fix_dst = 0xFF000000u;
    bool alpha_test_enable = false;
    uint8_t alpha_test_func = 1;
    uint8_t alpha_test_ref = 0;
    uint8_t alpha_test_mask = 0xFF;
    bool color_test_enable = false;
    uint8_t color_test_func = 1;
    uint32_t color_test_ref = 0;   // R low byte .. A high byte
    uint32_t color_test_mask = 0xFFFFFFFFu;
    bool logic_op_enable = false;
    uint8_t logic_op = 5;          // 5 = noop

    // --- Depth / stencil ---
    bool depth_test_enable = false;
    bool depth_write_enable = false;
    uint8_t depth_func = 1;
    bool depth_clamp_enable = false;
    bool stencil_test_enable = false;
    uint8_t stencil_func = 1;
    uint8_t stencil_ref = 0;
    uint8_t stencil_mask = 0xFF;
    uint8_t stencil_write_mask = 0xFF;
    uint8_t stencil_fail_op = 0;
    uint8_t stencil_zfail_op = 0;
    uint8_t stencil_zpass_op = 0;

    // --- Misc raster ---
    bool dither_enable = false;
    bool antialias_enable = false;
    bool patch_cull_enable = false;
    bool clear_mode = false;       // drawing in GE clear mode

    // --- Texture / sampling ---
    bool texture_enable = false;
    TextureHandle texture = kNoTexture;
    uint8_t tex_func = 0;          // 0 modulate .. 4 add
    bool tex_use_alpha = false;
    bool tex_double_color = false;
    uint32_t tex_env_color = 0;    // R low byte .. A high byte
    uint8_t tex_min_filter = 0;    // 0 nearest, 1 linear
    uint8_t tex_mag_filter = 0;
    uint8_t tex_wrap_u = 0;        // 0 repeat, 1 clamp
    uint8_t tex_wrap_v = 0;
    uint8_t tex_max_level = 0;
    float tex_lod_bias = 0.0f;

    // --- Fog (shader mix with Vertex.fog) ---
    bool fog_enable = false;
    uint32_t fog_color = 0xFF000000u;  // R low byte .. A high byte
    float fog_end = 0.0f;
    float fog_slope = 0.0f;

    // Shader-side feature bitmask (see enum ShaderFeature).
    uint32_t shader_features = 0;

    // --- Depth range (GE MINZ/MAXZ 0xD6/0xD7 / 65535): fragments whose window
    //     depth lies outside [min, max] are discarded ---
    float depth_range_min = 0.0f;
    float depth_range_max = 1.0f;

    // --- GE viewport registers 0x42-0x47 and OFFSETX/Y 0x4C/0x4D (raw data):
    //     used to reproduce the hardware viewport transform for clipped vertices.
    float vp_xscale = 0.0f, vp_yscale = 0.0f, vp_zscale = 0.0f;
    float vp_xcenter = 0.0f, vp_ycenter = 0.0f, vp_zcenter = 0.0f;
    int32_t vp_xoffset = 0, vp_yoffset = 0;

    // DITH0-3 (0xE2-0xE5): entry [y*4+x] = nibble x of DITHy sign-extended
    // (-8..7), added to the 8-bit colour before quantisation when dither_enable.
    int8_t dither_matrix[16] = {};

    // SHADEMODE 0x50 bit0 == 0: flat shading, each primitive takes the colour
    // of its last vertex.
    bool flat_shading = false;
    // Raw texture-level registers for exact LOD/filter selection.
    uint32_t tex_filter_word = 0;   // TEXFILTER 0xC6 data
    uint32_t tex_level_word = 0;    // TEXLEVEL 0xC8 data
    float tex_lod_slope = 0.0f;     // TEXLODSLOPE 0xD0 (float24)

    bool operator==(const GeState&) const = default;
};

// The vertices of one draw, not transformed yet: the GE state they are transformed with and the address of
// the vertex data. decode() may run on any thread, but only before the display list that drew it ends (the guest may
// reuse its vertex buffers after that).
struct VertexLayout;
struct TransformState;
struct GeRawVertices {
    const uint8_t* vertices;  // first vertex, `layout->stride` bytes each
    const uint8_t* indices;   // layout->index_size() bytes each; null when the vertices follow each other
    uint32_t count;
    const VertexLayout* layout;
    const uint32_t* cmd;      // the 256 GE registers; same pointer, same registers and matrices
    const TransformState* transform;
};
struct GeVertexSource {
    virtual ~GeVertexSource() = default;
    virtual void decode(GeVertex* out) const = 0;
    virtual GeRawVertices raw() const = 0;
};

// A car in one view, right before the game draws a part of it: the renderer may draw another model in its place.
// Metres; car space is +X left, +Y up, +Z forward, its origin on the ground between the wheels while the car stands.
struct CarMark {
    enum Part : uint8_t {
        kOutside,  // body and wheels
        kInside,   // what the driver sees
        kShadow,   // cast by the sun: `body` flattens the car onto the road
        kUnder,    // the darkness below it, likewise
    } part = kOutside;
    uint32_t car = 0;     // tells the cars of a picture apart; the same one in the next picture
    static constexpr uint32_t kGames = ~0u;
    uint32_t model = 0;   // the renderer's own number for it; 0: it is still being read, and nothing is drawn; kGames: it is
                          // the game's own, marked for the light on it
    uint32_t colour = 0;  // the paint, as the game counts them
    bool modern = false;  // of kGames, and of a model copied from one of the game's cars: it is lit as those of mods are
    bool brake = false, reverse = false;                // lamps
    float night = 0;                                    // 0 .. 1: how far its head and tail lights are on
    float darkness = 1;                                 // of a shadow, 0 .. 1
    float steering = 0, speed = 0, engine_speed = 0;    // -1 right .. 1 left; km/h; turns per minute
    // The picture of the course a car reflects: a mirror ball seen from the camera, DXT1, `reflection_size` pixels a side.
    const uint8_t* reflection = nullptr;
    uint32_t reflection_size = 0;
    std::array<float, 3> reflects{};                    // how much of it
    std::array<float, 16> body{};   // car to camera, 4x4, columns first
    std::array<float, 16> place{};  // car to world, likewise
    // The wheels, front left, front right, rear left, rear right: how each is steered and tilted (3x3, columns first), how
    // far it has rolled around its own axle, how far since the last game frame, and how much higher in the car than
    // while it stands.
    std::array<std::array<float, 9>, 4> turn{};
    std::array<float, 4> roll{}, rolled{}, rise{};
    // Of a car of the game: half the distance between its left and right wheels, and where its front and rear axle are.
    std::array<float, 3> axles{};
};

// Backend contract. The engine calls begin_frame() before the first draw/clear
// to a render target, set_state() before each draw (only when state changed),
// upload_texture() when a decoded texture is created or changes, draw() for
// each primitive, clear() for clear-mode draws, copy() for block transfers,
// and end_frame() when the render pass ends. present() is called by the
// runtime for the display framebuffer.
class GeBackend {
public:
    virtual ~GeBackend() = default;

    // Start rendering into a framebuffer (address canonicalised, e.g.
    // 0x040cc000), row stride in pixels, PSP pixel format.
    virtual void begin_frame(uint32_t fb_addr, uint32_t fb_stride, PixelFormat format) = 0;
    virtual void end_frame() = 0;

    // Raster state for following draws.
    virtual void set_state(const GeState& state) = 0;
    // As set_state() when only tex_level_word and tex_lod_bias changed (often between any two draws).
    virtual void set_texture_level(const GeState& state) { set_state(state); }

    // Copy an RGBA8888 mip chain into GPU memory; returns the handle used in
    // GeState::texture. Must return kNoTexture on failure.
    virtual TextureHandle upload_texture(const TextureUpload& tex) = 0;
    virtual void release_texture(TextureHandle handle) = 0;
    // Part of a level that upload_texture() got without pixels.
    virtual void upload_rows(TextureHandle handle, uint32_t level, uint32_t first_row, const TextureLevel& rows) {
        (void)handle, (void)level, (void)first_row, (void)rows;
    }
    // Whether the backend can show BC7 textures (TextureUpload::bc7); without it the HD tracks store is not opened.
    virtual bool takes_bc7() const { return false; }

    // Draw one primitive. Vertices are clip-space (see Vertex) with the
    // viewport transform already applied; scissor/state come from the last
    // set_state(). The engine expands strips/fans into triangle lists where
    // needed and converts sprites into 2 triangles (4 vertices), so backends
    // only need Points/Lines/Triangles; primitive is still passed for backends
    // that can consume GE strips/fans natively (ALTERNATING vertex order).
    virtual void draw(Primitive prim, const Vertex* vertices, uint32_t count) = 0;

    // Clear the current render target (see ClearDesc).
    virtual void clear(const ClearDesc& desc) = 0;

    // Copy a decoded texture rectangle into the current framebuffer.
    virtual void copy(const CopyDesc& desc) { (void)desc; }

    // The engine is about to read or write this guest memory (textures, block transfers). A backend that keeps
    // framebuffers to itself puts what it drew there first; true when it did.
    virtual bool guest_access(uint32_t address, uint32_t bytes, bool write) {
        (void)address, (void)bytes, (void)write;
        return false;
    }

    // Raw-vertex path: when wants_ge_vertices() is true the engine calls
    // draw_ge() instead of draw()/clear() for every primitive, with native
    // GE primitives (sprites as raw corner pairs, strips/fans unexpanded) and
    // clear-mode draws as state.clear_mode (write bits folded as for draw()).
    virtual bool wants_ge_vertices() const { return false; }
    virtual void draw_ge(Primitive prim, const GeVertex* vertices, uint32_t count) {
        (void)prim; (void)vertices; (void)count;
    }
    // draw_ge() for vertices the backend may transform later, in parallel. The source lives until
    // end_frame() returns.
    virtual void draw_ge_source(Primitive prim, const GeVertexSource* source, uint32_t count) {
        std::vector<GeVertex> v(count);
        source->decode(v.data());
        draw_ge(prim, v.data(), count);
    }

    // Draws the model of `mark` where the game's car is; false when it cannot, and the game's is drawn. `first` is the
    // first thing the game draws of that car: its matrices to the screen, light and fog are the car's.
    virtual bool draw_car(const CarMark& mark, const GeVertexSource& first) {
        (void)mark; (void)first;
        return false;
    }
    // The car of the last draw_car() is over: what the game draws from here on is not part of it.
    virtual void end_car() {}

    // Present the display framebuffer (called by the runtime/Gfx app; the
    // engine reports the current display source through display_info()).
    virtual void present(uint32_t disp_addr, uint32_t disp_stride, PixelFormat format) {
        (void)disp_addr; (void)disp_stride; (void)format;
    }

    // Software-present hand-off: when present() filled a tightly packed
    // RGBA8888 display buffer (R low byte, 480x272 logical pixels), this
    // returns its pixels for the platform layer to blit; nullptr means the
    // backend presents its own swapchain (GPU backend).
    virtual const uint32_t* present_pixels(uint32_t* width, uint32_t* height) const {
        (void)width; (void)height; return nullptr;
    }
};

} // namespace gt::ge
