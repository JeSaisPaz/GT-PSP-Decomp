// GT GE software renderer: the Exact-mode GeBackend (default renderer and the
// oracle the Vulkan backend is tested against). Renders the engine's draw
// stream straight into guest VRAM/RAM in the PSP framebuffer format, so
// render-to-texture and DISPLAY readback behave like the hardware.
// MIT licensed; own code. Pixel-pipeline facts: Library answers
// 20261216T133000Z, 20261216T143500Z, 20261216T160000Z, 20261216T163000Z.
#pragma once

#include <array>
#include <cmath>
#include <cstdint>
#include <deque>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "core/guest.hpp"
#include "ge/backend.hpp"

namespace gt::ge {

namespace detail {
struct SpanState;
struct Plane {
    int64_t kx = 0, ky = 0, base = 0;
    int64_t at(int64_t px, int64_t py) const { return (base + kx * px + ky * py) >> 14; }
};
// SharedShift: up to 15 significant bits at the largest of the three values.
struct UvPlane {
    Plane plane;
    int shift = 0;
    double mult = 0.0;
    double at(int64_t px, int64_t py) const {
        return std::ldexp(static_cast<double>(plane.at(px, py)), -shift);
    }
};
struct Edge {
    int64_t dx = 0, dy = 0, px = 0, py = 0, bias = 0;
    int64_t at(int64_t x, int64_t y) const { return dx * (y - py) - dy * (x - px) + bias; }
};
// PSP GE 16-bit depth storage swizzle at ZBUFPTR (measured on hardware):
// physical x block = rol5((x>>4)^1, 1), physical y = y^8; the 0x04600000
// VRAM mirror exposes the logical (unswizzled) layout.
inline uint32_t swizzle_depth_x(uint32_t x) {
    const uint32_t block = x >> 4;
    if (block >= 32u) return x;
    const uint32_t j = block ^ 1u;
    const uint32_t rot = ((j << 1) & 31u) | (j >> 4);
    return (rot << 4) | (x & 15u);
}
inline uint32_t swizzle_depth_y(uint32_t y) { return y ^ 8u; }
} // namespace detail

class SoftRaster : public GeBackend {
public:
    // Loads the GE reciprocal tables on first construction
    // (gt::ge::load_default_recip_tables()).
    explicit SoftRaster(const GuestView& guest);
    ~SoftRaster() override;

    // Raster threads, 0 = one per hardware thread. The picture does not depend on it.
    void set_max_threads(uint32_t n) { max_threads_ = n; }
    // In the child of a fork() only this thread exists: drop the parent's worker pool unjoined.
    void after_fork();

    void begin_frame(uint32_t fb_addr, uint32_t fb_stride, PixelFormat format) override;
    void end_frame() override;
    void set_state(const GeState& state) override;
    void set_texture_level(const GeState& state) override;
    TextureHandle upload_texture(const TextureUpload& tex) override;
    void release_texture(TextureHandle handle) override { textures_.erase(handle); ctx_valid_ = false; }
    void draw(Primitive prim, const Vertex* vertices, uint32_t count) override;
    // Exact path: GE screen-space vertices, native primitives (sprites as corner pairs).
    bool wants_ge_vertices() const override { return true; }
    void draw_ge(Primitive prim, const GeVertex* vertices, uint32_t count) override;
    void draw_ge_source(Primitive prim, const GeVertexSource* source, uint32_t count) override;
    void clear(const ClearDesc& desc) override;
    void copy(const CopyDesc& desc) override;

    // Flushes pending draws into guest memory and copies the display
    // framebuffer (480x272 RGBA8888, R low byte, alpha forced 255).
    void present(uint32_t disp_addr, uint32_t disp_stride, PixelFormat format) override;
    const uint32_t* present_pixels(uint32_t* width, uint32_t* height) const override {
        if (present_buf_.empty()) return nullptr;
        if (width) *width = 480;
        if (height) *height = 272;
        return present_buf_.data();
    }

    // Reads a framebuffer from guest memory as RGBA8888 (R low byte), alpha
    // forced to 255 (what the display shows). Missing memory reads as black.
    std::vector<uint32_t> read_framebuffer(uint32_t addr, uint32_t stride, PixelFormat format,
                                           uint32_t width = 480, uint32_t height = 272) const;

    struct Stats {
        uint64_t draws = 0, triangles = 0, pixels_written = 0, clears = 0;
    };
    const Stats& stats() const { return stats_; }

private:
    struct Frag {
        int c[4];          // R, G, B, A 0..255 (interpolated, clamped)
        float u, v;        // normalized texture coordinates
        int64_t z;         // window depth (unclamped; 16-bit on store)
        int fog;           // fog factor 0..255
        bool through;
        bool linear;       // selected sampler for this pixel (LOD)
        int level, frac;   // selected mip level and 1/16 blend fraction
    };
    using Plane = detail::Plane;
    using UvPlane = detail::UvPlane;
    using Edge = detail::Edge;
    // Vertex prepared for rasterization: GE screen coords, integer depth/colour/
    // fog, and s/t/q per the GE's float24 rules.
    struct RVert {
        int32_t x, y;
        int64_t z;
        int64_t c[4];
        int64_t fog;
        double s, t, q;
        bool through;
    };
    struct TriVertex {
        RVert r;
        const GeVertex* g;
        bool usable;  // a triangle that is not clipped needs three of these
        bool behind;  // of the near plane, when the GE clips against it
    };
    struct Texture {
        struct Level {
            uint32_t width = 0, height = 0;
            size_t offset = 0;  // in texels
        };
        std::vector<uint32_t> texels;  // every level, one after the other
        uint32_t width = 0, height = 0;  // level 0
        uint32_t level_count = 1;
        std::array<Level, 8> levels;
    };
    // Resolved framebuffer/depth mapping: the fast path is base + offset;
    // out-of-range pixels fall back to guest_.ptr so null behaviour is unchanged.
    struct Surface {
        const GuestView* guest = nullptr;
        uint8_t* base = nullptr;
        uint32_t avail = 0;
        uint32_t addr = 0, stride = 0, bytes = 2;
        bool swizzled = false;
        void init(const GuestView& g, uint32_t a, uint32_t st, uint32_t b, bool depth_swizzle = false);
        uint8_t* at(int x, int y) const {
            uint32_t px = static_cast<uint32_t>(x), py = static_cast<uint32_t>(y);
            if (swizzled) {
                px = detail::swizzle_depth_x(px);
                py = detail::swizzle_depth_y(py);
            }
            const uint32_t off = (py * stride + px) * bytes;
            if (base != nullptr && off + bytes <= avail) return base + off;
            return guest->ptr(addr + off, bytes);
        }
    };
    // Per-level sampler parameters resolved once when the draw context is built.
    struct TexSample {
        const uint32_t* tex = nullptr;
        uint32_t w = 0, h = 0, masku = 0, maskv = 0, maxu = 0, maxv = 0;
    };
    // Per-draw state resolved once (targets, texture, sampler parameters).
    struct DrawCtx {
        GeState state;
        Surface fb, depth;
        std::shared_ptr<Texture> tex_owner;
        const Texture* tex = nullptr;
        uint32_t tex_w = 0, tex_h = 0;
        uint32_t wrap_mask_u = 0, wrap_mask_v = 0;
        uint32_t clamp_max_u = 0, clamp_max_v = 0;
        bool cu = false, cv = false;
        bool min_linear = false, mag_linear = false;
        bool mip_linear = false;
        uint32_t max_level = 0;  // effective mip levels - 1 (0 = no mips)
        int64_t zmin = 0, zmax = 0;
        std::array<TexSample, 8> tex_samples{};
        bool fast_tex0 = false;
        // All RGB bits protected, no alpha test/blend/color test/logic: only the alpha/stencil byte can change,
        // so texture and colour work are unnecessary.
        bool stencil_only = false;
        std::shared_ptr<const detail::SpanState> span;  // set: rows can go through span_avx2.hpp
    };
    // TEXLEVEL: changes between draws that share everything else.
    struct Lod {
        uint32_t mode = 0;
        int bias16 = 0;
    };
    struct TriTask {
        const DrawCtx* ctx = nullptr;
        Lod lod;
        int x0 = 0, x1 = 0, y0 = 0, y1 = 0;
        Edge e0, e1, e2;
        Plane col[4];
        Plane zp;
        Plane fp;
        UvPlane sp, tp, qp;
        bool textured = false, q_const = false, q_pos = true;
        double r_const = 0.0;
        bool through = false;
        float auto_grad = 0.0f;
        bool right_anchored = false;
    };
    struct SpriteTask {
        const DrawCtx* ctx = nullptr;
        Lod lod;
        int x0 = 0, x1 = 0, y0 = 0, y1 = 0;
        Frag f;
        UvPlane sp, tp, qp;
        bool textured = false, q_const = false, q_pos = true;
        double r_const = 0.0;
        bool through = false;
        float auto_grad = 0.0f;
    };
    // A line, or a point when `point` is set (b unused).
    struct LineTask {
        const DrawCtx* ctx = nullptr;
        Lod lod;
        int x0 = 0, x1 = 0, y0 = 0, y1 = 0;
        GeVertex a, b;
        bool point = false;
    };
    struct ClearTask {
        const DrawCtx* ctx = nullptr;
        Lod lod;
        int x0 = 0, x1 = 0, y0 = 0, y1 = 0;
        ClearDesc desc;
    };
    enum class TaskKind : uint32_t { Triangle, Sprite, Line, Clear };
    struct DrawItem {
        enum : uint32_t { kClear = 1u << 31 };
        Primitive prim = Primitive::Triangles;
        uint32_t first = 0;  // in Chunk::raw, unless source is set; kClear | index in Chunk::clears
        uint32_t count = 0;
        const DrawCtx* ctx = nullptr;
        Lod lod;
        const GeVertexSource* source = nullptr;
    };
    // Consecutive draws, set up by one thread: per tile, the tasks touching it in drawing order
    // (index * 4 + TaskKind).
    struct Chunk {
        std::vector<DrawItem> items;
        std::vector<GeVertex> raw;
        std::vector<ClearDesc> clear_descs;
        uint32_t vertices = 0;

        std::vector<GeVertex> decoded;    // of the draw being set up
        std::vector<TriVertex> prepared;  // the same
        std::vector<TriTask> tris;
        std::vector<SpriteTask> sprites;
        std::vector<LineTask> lines;
        std::vector<ClearTask> clears;
        std::vector<std::vector<uint32_t>> tiles;
        std::vector<uint32_t> used_tiles;
        uint64_t primitives = 0, area = 0;
        void reset();
    };

    static constexpr int kTileW = 32, kTileH = 16;
    static constexpr uint32_t kChunkVertices = 1024;
    static constexpr size_t kMaxChunks = 1024;  // of a batch
    uint32_t thread_count() const;

    DrawCtx make_ctx() const;
    static Lod lod_of(const GeState& s) {
        return {s.tex_level_word & 3u, static_cast<int8_t>(s.tex_level_word >> 16)};
    }
    DrawItem& push_item(Primitive prim, uint32_t count);
    void publish_chunk();
    std::shared_ptr<const detail::SpanState> make_span(const DrawCtx& c) const;
    void lod_select(const DrawCtx& ctx, const Lod& lod, float auto_grad, float qf, bool& linear,
                    int& level, int& frac) const;
    void flush_pending();
    uint32_t tile_columns() const { return (fb_stride_ + kTileW - 1) / kTileW; }
    void set_up(const DrawItem& item, Chunk& out) const;
    void set_up_chunk(Chunk& chunk) const;
    void render_tile(uint32_t tile, uint64_t& pixels) const;
    void render_clear_task(const ClearTask& t, int tx0, int tx1, int ty0, int ty1) const;
    // One primitive's rows for the vector path; false: `row` was not drawn.
    struct RowPainter;
    bool clip_poly(const DrawCtx& ctx, const Vertex& a, const Vertex& b, const Vertex& c,
                   std::array<RVert, 8>& rv, size_t& m) const;
    bool build_tri_task(const DrawCtx& ctx, const RVert& a, const RVert& b, const RVert& c,
                        TriTask& t) const;
    void render_tri_task(const TriTask& t, int tx0, int tx1, int ty0, int ty1,
                         uint64_t& pixels) const;
    bool build_sprite_task(const DrawCtx& ctx, const GeVertex& g0, const GeVertex& g1,
                           SpriteTask& t) const;
    void render_sprite_task(const SpriteTask& t, int tx0, int tx1, int ty0, int ty1,
                            uint64_t& pixels) const;
    void emit_rvert_triangle(const DrawCtx& ctx, const RVert& a, const RVert& b, const RVert& c,
                             std::vector<TriTask>& out, uint64_t& tri_count) const;
    void emit_clip_triangle(const DrawCtx& ctx, const Vertex& a, const Vertex& b, const Vertex& c,
                            std::vector<TriTask>& out, uint64_t& tri_count) const;
    void emit_ge_triangle(const DrawCtx& ctx, const TriVertex& a, const TriVertex& b, const TriVertex& c,
                          std::vector<TriTask>& out, uint64_t& tri_count) const;
    static bool in_guard_band(const GeState& s, const GeVertex& g);
    TriVertex tri_vertex(const DrawCtx& ctx, const GeVertex& g) const;

    bool culled(const DrawCtx& ctx, const RVert* p, size_t n) const;
    bool depth_ok(const DrawCtx& ctx, RVert* p, size_t n, bool through) const;
    RVert prepare(const GeVertex& g) const;
    GeVertex reconstruct(const Vertex& v) const;
    LineTask build_line_task(const DrawCtx& ctx, const GeVertex& a, const GeVertex& b) const;
    LineTask build_point_task(const DrawCtx& ctx, const GeVertex& a) const;
    void render_line_task(const LineTask& t, int tx0, int tx1, int ty0, int ty1, uint64_t& pixels) const;
    template <class FragFn>
    void shade_fast(const DrawCtx& ctx, int x, int y, uint8_t* px, int z16, FragFn&& frag, uint64_t& pixels) const;
    void shade(const DrawCtx& ctx, int x, int y, const Frag& f, uint64_t& pixels) const;
    // Rows of a stencil-only rectangle without a depth test, 5551 (one stencil bit).
    void stencil_rect(const DrawCtx& ctx, int x0, int x1, int y0, int y1, uint64_t& pixels) const;
    uint32_t sample(const DrawCtx& c, bool linear, int level, int frac, float u, float v) const;
    uint32_t read_pixel(const uint8_t* p) const;           // RGBA8888
    void write_pixel(uint8_t* p, uint32_t rgba, uint32_t channel_mask) const;  // bit0..3 = R,G,B,A
    // MASKRGB/MASKALPHA raw registers: set bits protect the destination bit.
    void write_pixel_protect(uint8_t* p, uint32_t rgba, uint32_t mask_rgb, uint32_t mask_alpha) const;
    bool in_scissor(const GeState& s, int x, int y) const;

    const GuestView& guest_;
    GeState state_{};
    uint32_t fb_addr_ = 0, fb_stride_ = 512;
    PixelFormat fb_format_ = PixelFormat::Rgba8888;
    std::unordered_map<TextureHandle, std::shared_ptr<Texture>> textures_;
    struct Pool;
    std::unique_ptr<Pool> pool_;
    uint32_t max_threads_ = 0;
    // The batch being collected. Chunks are set up by the pool while later ones are still filled.
    std::vector<Chunk> chunks_ = std::vector<Chunk>(kMaxChunks);  // never resized: workers index it
    size_t chunk_count_ = 0;    // the last one may still be open
    bool chunk_open_ = false;
    std::deque<DrawCtx> ctx_pool_;
    bool ctx_valid_ = false;  // ctx_pool_.back() is the current state's
    std::vector<uint32_t> present_buf_;
    TextureHandle next_handle_ = 1;
    Stats stats_{};
};

} // namespace gt::ge
