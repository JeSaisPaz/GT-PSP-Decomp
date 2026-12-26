// --car-portrait OUT.png: one car on the game's own car stage, drawn by the GPU on a transparent background.
#pragma once

#include "core/guest.hpp"
#include "ge/backend.hpp"
#include "vfs/vfs.hpp"

#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace gt::platform {
class GpuGe;
}

namespace gt::app {

inline constexpr const char *kPortraitWritten = "car portrait written";

// The files that make the game start on that stage, without logos, menus or a save. car: a label of car/thumbnail_L,
// "r34_gtr_v_99" or with a colour "r34_gtr_v_99.01"; empty result when it is not of that form.
std::vector<gt::vfs::Vfs::ModOverride> car_portrait_page(const std::string &car);

// GE backend of such a run. Draws only the 3D scene, two frames on black, two on white: the difference of two pictures
// of a car standing still is how much each pixel lets through, whatever the car's glass and shadow blend with. Only
// every second frame counts: the game shifts the ones between by half a pixel.
class CarPortrait final : public gt::ge::GeBackend {
public:
    CarPortrait(const GuestView &guest, std::filesystem::path out); // throws without a usable Vulkan device
    ~CarPortrait() override;
    const char *device() const;
    // Once a vblank, with the framebuffer on display. Not empty: why the run is over (kPortraitWritten or a failure).
    std::string displayed(std::uint32_t framebuffer, gt::ge::PixelFormat format, std::uint64_t now_us);

    void begin_frame(std::uint32_t fb_addr, std::uint32_t fb_stride, gt::ge::PixelFormat format) override;
    void end_frame() override;
    void set_state(const gt::ge::GeState &state) override;
    bool guest_access(std::uint32_t address, std::uint32_t bytes, bool write) override;
    gt::ge::TextureHandle upload_texture(const gt::ge::TextureUpload &tex) override;
    void release_texture(gt::ge::TextureHandle handle) override;
    bool wants_ge_vertices() const override { return true; }
    void draw(gt::ge::Primitive, const gt::ge::Vertex *, std::uint32_t) override {}
    void draw_ge_source(gt::ge::Primitive prim, const gt::ge::GeVertexSource *source, std::uint32_t count) override;
    void clear(const gt::ge::ClearDesc &desc) override;

private:
    struct Frame {
        bool started = false, drawn = false;
        std::uint32_t number = 0;
        std::uint32_t vertices = 0; // of the 3D scene
    };
    static bool white(const Frame &frame) { return (frame.number & 2) != 0; }
    std::string write_picture(const std::vector<std::uint32_t> &black, const std::vector<std::uint32_t> &white,
                              std::uint32_t width, std::uint32_t height) const;

    std::unique_ptr<gt::platform::GpuGe> gpu_;
    std::filesystem::path out_;
    std::map<std::uint32_t, Frame> frames_; // by framebuffer; the ones on display only
    Frame *frame_ = nullptr;                // drawn into now; null: a picture the game uses as a texture
    gt::ge::GeState state_;
    std::uint32_t started_ = 0, shown_ = ~0u, vertices_ = 0, still_ = 0;
    std::vector<std::uint32_t> pictures_[2]; // on black, on white
};

} // namespace gt::app
