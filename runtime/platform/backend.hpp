// Raw Vulkan implementation of gt::ge::GeBackend.
// MIT licensed; see THIRD_PARTY.md / LICENSE.
#pragma once

#include "ge/backend.hpp"
#include "platform/window.hpp"

#include <cstdint>
#include <memory>
#include <vector>

namespace gt::platform {

struct BackendOptions {
    uint32_t internal_scale = 2;  // render targets are 480x272 * scale
    bool debug = false;
    // Test/fallback switch: force the exact copy-to-texture framebuffer read
    // path even when the device supports rasterization-order attachment access.
    bool force_copy_fallback = false;
    // False: the window shows a frame as soon as it is there (the benchmark); true: at the screen's own pace.
    bool vsync = true;
};

class SdlGeBackend final : public ge::GeBackend {
 public:
    SdlGeBackend();
    ~SdlGeBackend() override;
    SdlGeBackend(const SdlGeBackend &) = delete;
    SdlGeBackend &operator=(const SdlGeBackend &) = delete;

    // Creates the Vulkan device, claims the window (when non-headless) and
    // SDL_Vulkan_CreateSurface. Call on the window-owning thread. window may
    // be null or headless for offscreen rendering.
    bool init(Window *window, const BackendOptions &options = {});
    void shutdown();
    bool ready() const;

    uint32_t internal_width() const;
    uint32_t internal_height() const;
    // "rasterization_order_attachment_access" or "copy_to_texture_fallback".
    const char *framebuffer_read_path() const;

    // Vblank-pacer skip signal (Recomp owns the pacer). set_display_target()
    // names the current display framebuffer address; while skip is true,
    // draw/clear/copy into that address are not rasterised and present() /
    // present_softraster() skip the swapchain. Render-to-texture targets at
    // other addresses still render. Presentation is at most once per call.
    void set_display_target(uint32_t disp_addr);
    void set_skip_display_frame(bool skip);

    // GeBackend
    void begin_frame(uint32_t fb_addr, uint32_t fb_stride, ge::PixelFormat format) override;
    void end_frame() override;
    void set_state(const ge::GeState &state) override;
    ge::TextureHandle upload_texture(const ge::TextureUpload &tex) override;
    void release_texture(ge::TextureHandle handle) override;
    void draw(ge::Primitive prim, const ge::Vertex *vertices, uint32_t count) override;
    void clear(const ge::ClearDesc &desc) override;
    void copy(const ge::CopyDesc &desc) override;
    void present(uint32_t disp_addr, uint32_t disp_stride, ge::PixelFormat format) override;

    // Present the Exact software renderer's display buffer (GEExact
    // SoftRaster::present_pixels(): tightly packed 480x272 RGBA8888, R low
    // byte, alpha 255) through the same swapchain, integer/fit letterboxed.
    bool present_softraster(const uint32_t *rgba8888, uint32_t width, uint32_t height);
    WindowSize swapchain_extent() const;  // of the pictures the window gets; 0x0 before the first

    // Copies a framebuffer target to RGBA8888 CPU memory (top row first).
    bool read_target(uint32_t fb_addr, std::vector<uint8_t> &rgba, uint32_t &width,
                     uint32_t &height);

 private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace gt::platform
