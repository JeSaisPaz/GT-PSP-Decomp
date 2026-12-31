// GE backend that draws with the GPU's own depth, stencil and blending (Vulkan). Fast and scalable; not bit-exact:
// ge/softraster is the reference. MIT licensed; own code.
#pragma once

#include "platform/photo_fault.hpp"
#include "core/guest.hpp"
#include "ge/backend.hpp"
#include "platform/car_model.hpp"
#include "platform/track_model.hpp"
#include "platform/window.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace gt::platform {

// Of a mod's track. Ready: all its models are on the card, the largest sizes of its pictures may still follow. Failed: it
// cannot be drawn, and nothing is in its place.
enum class TrackState : uint8_t { None, Loading, Ready, Failed };
// Why no race can start on it: this look, card or file cannot show it.
enum class TrackRefusal : uint8_t { None, NeedsEnhanced, NoBlocks, TooLittleMemory, Unreadable, NotInstalled };

struct GpuGeStats {
    uint32_t draws = 0, batches = 0, triangles = 0, uploads = 0;  // since the last submit
};

class GpuGe final : public ge::GeBackend {
public:
    // Applied to the 3D scene, not to what is drawn flat on top of it (HUD, menus). None by default.
    enum class Antialiasing : uint8_t { Off, Fxaa, Smaa };
    // How the photo mode develops the scene; everything at 0 leaves it as it is.
    struct Look {
        float exposure = 0;  // stops
        float colour = 0;    // -1 black and white .. 1 twice as strong
        float warmth = 0;    // -1 blue .. 1 amber
        float vignette = 0, grain = 0, blur = 0;  // 0 .. 1; blur is what lies nearer or farther than what is in focus
        float focus = 0;     // metres from the camera; 0: what is in the middle of the picture
        bool operator==(const Look&) const = default;
    };
    struct Effects {
        Antialiasing antialiasing = Antialiasing::Off;
        bool colour_grade = false, bloom = false, vignette = false;  // only where the scene fills the picture
        Look look = {};                                              // likewise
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
    bool takes_bc7() const override;
    bool wants_ge_vertices() const override { return true; }
    void draw(ge::Primitive, const ge::Vertex*, uint32_t) override {}
    void draw_ge(ge::Primitive prim, const ge::GeVertex* vertices, uint32_t count) override;
    void draw_ge_source(ge::Primitive prim, const ge::GeVertexSource* source, uint32_t count) override;
    bool draw_car(const ge::CarMark& mark, const ge::GeVertexSource& first) override;
    void end_car() override;
    // CarMark::model for this one from now on; 0, and why, when the card cannot hold it. It is copied there over the next
    // frames, and until then no car is drawn for it.
    uint32_t add_car(std::shared_ptr<const CarModel> model, std::string& why);
    void drop_car(uint32_t number);  // nothing is drawn with it any more
    // The mod's track that is drawn where the game's list has its mark (rust/trackmake); null: none. It is read over the
    // next frames in the background, and its memory comes back some frames after it is taken away.
    void set_track(std::shared_ptr<const TrackModel> track);
    TrackRefusal track_refusal(const gt::track::Table& table) const;  // by its sums, before a byte is read
    void set_track_detail(TrackDetail detail);
    TrackState track_state(std::string* why = nullptr) const;
    uint64_t track_bytes() const;  // of the card's memory, those on their way out included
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
    // While on, what is drawn flat on top of the scene (gauges, menus) is left out of the picture.
    void set_scene_only(bool on);
    // Pictures of the host's own on top of the frame the game has just drawn, before present(); no photo() has them.
    // Nothing when it has drawn no scene since the last one: the picture still has those.
    struct Layer {
        float x = 0, y = 0, width = 0, height = 0;  // on the 480x272 screen
        uint32_t across = 0, down = 0;              // pixels
        const uint32_t* rgba = nullptr;             // R in the low byte, not multiplied by alpha
        uint64_t version = 0;                       // another one when the pixels are; not 0
    };
    void draw_layers(std::span<const Layer> layers);
    // The last presented game frame drawn once more, 480x272 times `scale` (up to 32), with the effects that are set.
    // Empty when it cannot be, and why.
    struct Photo {
        uint32_t scale = 1;
        bool display = false;   // with what is drawn flat on top of the scene
        bool original = false;  // as the PSP draws: its pixels made larger, no effects
    };
    std::vector<uint32_t> photo(const Photo& photo, uint32_t& width, uint32_t& height, PhotoFault& fault);
    uint32_t last_target() const;  // the framebuffer the last game frame was drawn into
    WindowSize swapchain_extent() const;  // of the pictures the window gets; 0x0 before the first
    const char* device_name() const;
    // Device-local memory of the card, in bytes; 0 when unknown.
    uint64_t video_memory() const;
    std::string driver_name() const;  // the driver's own name and version
    // For the benchmark: from here on the time the host waits for the card is counted, and the driver is asked how
    // long the card worked on each presented frame. Without pictures between game frames only.
    void start_timing();
    double take_waited_ms();                    // waited since the last call
    std::vector<float> stop_timing();           // the card's ms per presented frame; empty when the driver gives none
    GpuGeStats stats() const;
    std::pair<uint32_t, uint32_t> pictures() const;  // shown in the window; of them, drawn between game frames

private:
    struct Impl;
    std::unique_ptr<Impl> d_;
};

// The names of the cards it can draw on, for Options::device. Throws when there is no Vulkan.
std::vector<std::string> graphics_cards();

} // namespace gt::platform
