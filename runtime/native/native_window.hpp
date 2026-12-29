// Window, keyboard/gamepad, sound and presentation of a windowed native run (gt_native --window): the platform
// layer gt_play uses.
#pragma once

#include "app/photo_mode.hpp"
#include "ge/backend.hpp"
#include "platform/audio.hpp"
#include "platform/backend.hpp"
#include "platform/gpu_ge.hpp"
#include "platform/window.hpp"

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

namespace gt::native {

// No graphics driver can put a picture on screen. gt_native then ends with kExitNoGraphics, which the launcher
// puts into the player's words.
struct NoGraphics : std::runtime_error {
    using std::runtime_error::runtime_error;
};
inline constexpr int kExitNoGraphics = 4;

// The player's Pictures, on Linux the XDG folder; the home folder when there is none.
std::filesystem::path pictures_folder();
void show_folder(const std::filesystem::path &folder);  // in the system's file manager

class NativeWindow {
public:
    // Throws NoGraphics when Vulkan cannot show a picture, psprecomp::Error when SDL or the window cannot start.
    // gpu_guest: the GPU draws the lists in that guest memory, as the options say; when it cannot (no device that
    // is good enough, only a software one), gpu_backend() is null and the picture says so for a while. Null: the
    // window shows the exact software rasteriser's frames, options.scale times 480x272 is only its size. pc (with
    // --settings, else null) places the window and takes the PC page's changes; it must outlive the window.
    // vsync false (the benchmark): the software rasteriser's frames do not wait for the screen either.
    NativeWindow(const GuestView *gpu_guest, const platform::GpuGe::Options &options, bool fullscreen,
                 const std::filesystem::path &controls, gt::pc::SettingsHost *pc, bool vsync = true);
    ~NativeWindow();

    SDL_Window *handle() const { return window_.handle(); }
    void set_title(const std::string &title);
    void next_click(std::function<void(int, int)> taker) { window_.next_click(std::move(taker)); }

    // GE backend to render with, or nullptr for the software rasteriser.
    platform::GpuGe *gpu_backend() noexcept { return gpu_.get(); }
    // The photo mode, when there is one: it reads the input first, and draws over the frame.
    std::unique_ptr<gt::app::PhotoMode> photo;
    std::uint32_t scale() const { return window_.options().internal_scale; }
    // Start of a guest frame: window events and the pad state the HLE reads. False once the window closes.
    bool begin_frame();
    // Shows the displayed framebuffer; pixels is the software rasteriser's 480x272 RGBA frame, if used.
    void present(const std::uint32_t *pixels, std::uint32_t width, std::uint32_t height);

private:
    platform::Window window_;
    platform::SdlGeBackend vulkan_; // declared after the window: destroyed before it
    std::unique_ptr<platform::GpuGe> gpu_;
    std::uint32_t asked_fps_ = 0, stored_fps_ = 0;  // pictures a second wanted; the setting it was last taken from
    std::chrono::steady_clock::time_point notice_until_{};  // the GPU could not draw: the frames say so until then
    AudioOutput audio_;
    gt::pc::SettingsHost *pc_;
};

} // namespace gt::native
