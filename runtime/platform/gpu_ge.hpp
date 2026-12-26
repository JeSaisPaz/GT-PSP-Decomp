// GE backend that draws with the GPU's own depth, stencil and blending (Vulkan). Fast and scalable; not bit-exact:
// ge/softraster is the reference. MIT licensed; own code.
#pragma once

#include "core/guest.hpp"
#include "ge/backend.hpp"
#include "platform/window.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace gt::platform {

struct GpuGeStats {
    uint32_t draws = 0, batches = 0, triangles = 0, uploads = 0;  // since the last submit
};

class GpuGe final : public ge::GeBackend {
public:
    // Applied to the 3D scene, not to what is drawn flat on top of it (HUD, menus). None by default.
    enum class Antialiasing : uint8_t { Off, Fxaa, Smaa };
    struct Effects {
        Antialiasing antialiasing = Antialiasing::Off;
        bool colour_grade = false, bloom = false, vignette = false;  // only where the scene fills the picture
        bool operator==(const Effects&) const = default;
    };
    struct Options {
        uint32_t scale = 1;                // render targets are 480x272 times this, up to 8. At 1 vertices snap to the GE's
                                           // 1/16 pixel and colours are quantised, closest to the exact renderer
        uint32_t anisotropy = 1;           // up to this many texture samples along a slanted surface; 1: as the PSP
        uint32_t pictures_per_second = 0;  // 0: the game's frames. Else up to that many, those between two game frames
                                           // with everything where it was at that moment; the game is not affected
        uint32_t upscale_textures = 0;     // magnified pictures keep sharp edges: 1 text and 2D images, 2 all; 0: as the PSP
        Effects effects = {};
        std::string device;                // a card whose name contains this (any case); empty or unknown: by type
        bool require_hardware = false;     // a software device (llvmpipe, WARP) is refused unless `device` names it
    };
    // window: null or headless draws off screen. Throws std::runtime_error when there is no usable Vulkan device.
    GpuGe(const GuestView& guest, Window* window, const Options& options);
    ~GpuGe() override;

    void set_effects(const Effects& effects);  // from the frame being drawn on
    void set_pictures_per_second(uint32_t rate);  // as Options::pictures_per_second, at any time
    // While set, present() reads the frame back, lets this draw on it (RGBA8888 at the render size) and shows the
    // result: for the host's own screens, which the game waits behind. Empty: off.
    using Overlay = std::function<void(uint32_t* rgba, uint32_t width, uint32_t height)>;
    void set_overlay(Overlay overlay);

    void begin_frame(uint32_t fb_addr, uint32_t fb_stride, ge::PixelFormat format) override;
    void end_frame() override {}
    void set_state(const ge::GeState& state) override;
    void set_texture_level(const ge::GeState& state) override;
    bool guest_access(uint32_t address, uint32_t bytes, bool write) override;
    ge::TextureHandle upload_texture(const ge::TextureUpload& tex) override;
    void release_texture(ge::TextureHandle handle) override;
    void upload_rows(ge::TextureHandle handle, uint32_t level, uint32_t first_row, const ge::TextureLevel& rows) override;
    bool wants_ge_vertices() const override { return true; }
    void draw(ge::Primitive, const ge::Vertex*, uint32_t) override {}
    void draw_ge(ge::Primitive prim, const ge::GeVertex* vertices, uint32_t count) override;
    void draw_ge_source(ge::Primitive prim, const ge::GeVertexSource* source, uint32_t count) override;
    void clear(const ge::ClearDesc& desc) override;
    void copy(const ge::CopyDesc& desc) override;
    // Submits everything drawn since the last call and shows the framebuffer at disp_addr. Does not wait for the
    // GPU unless it is two frames behind.
    void present(uint32_t disp_addr, uint32_t disp_stride, ge::PixelFormat format) override;

    // Submits, waits and returns a framebuffer's 480x272 pixels times the scale, RGBA8888, top row first.
    std::vector<uint32_t> read_framebuffer(uint32_t fb_addr, ge::PixelFormat format, uint32_t& width, uint32_t& height);
    // The picture at t between the last two presented game frames, in the size of read_framebuffer(); empty when it
    // cannot be drawn.
    struct Between {
        bool whole = false, cut = false;
        uint32_t batches = 0, matched = 0;
        float angle = 0.0f, distance = 0.0f;  // the camera's motion
    };
    std::vector<uint32_t> read_between(float t, Between& info);
    uint32_t last_target() const;  // the framebuffer the last game frame was drawn into
    const char* device_name() const;
    GpuGeStats stats() const;
    std::pair<uint32_t, uint32_t> pictures() const;  // shown in the window; of them, drawn between game frames

private:
    struct Impl;
    std::unique_ptr<Impl> d_;
};

// The names of the cards it can draw on, for Options::device. Throws when there is no Vulkan.
std::vector<std::string> graphics_cards();

} // namespace gt::platform
