#include "native_window.hpp"

#include "app/save_list_view.hpp"
#include "core/core.hpp"
#include "ge/ge.hpp"
#include "mod/menu_mouse.hpp"
#include "hle/savedata_list.hpp"
#include "platform/input.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>

namespace gt::native {
namespace {

// Pictures a second worth drawing: what the display shows, and 0 (the game's own frames only) when that is no more
// than the game's 60. A display that does not tell its rate counts as fast enough, up to 240 ("Max" asks for 1000).
std::uint32_t useful_rate(SDL_Window *window, std::uint32_t wanted)
{
    if (wanted <= 60u) return 0u;
    const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window));
    const auto shown = mode != nullptr ? static_cast<std::uint32_t>(std::lround(mode->refresh_rate)) : 0u;
    if (shown == 0u || shown > 60u) return std::min(wanted, shown == 0u ? 240u : shown);
    std::cout << "[window] the display shows " << shown << " pictures a second, so none are drawn between the game's "
              << "60 (WSL: WESTON_RDP_MONITOR_REFRESH_RATE in .wslgconfig raises it)" << std::endl;
    return 0u;
}

} // namespace

NativeWindow::NativeWindow(const GuestView *gpu_guest, const platform::GpuGe::Options &options, bool fullscreen,
                           const std::filesystem::path &controls, gt::pc::SettingsHost *pc)
    : pc_(pc)
{
    if (!SDL_InitSubSystem(SDL_INIT_EVENTS) || !SDL_InitSubSystem(SDL_INIT_VIDEO))
        throw psprecomp::Error(std::string("SDL: ") + SDL_GetError());
    // The window and both renderers need Vulkan: the software one shows its frames through it.
    if (!SDL_Vulkan_LoadLibrary(nullptr)) throw NoGraphics(std::string("Vulkan: ") + SDL_GetError());
    platform::WindowOptions window;
    window.internal_scale = options.scale;
    window.fullscreen = fullscreen;
    if (!window_.create("Gran Turismo", window)) throw psprecomp::Error(std::string("window: ") + SDL_GetError());
    if (gpu_guest != nullptr) {
        platform::GpuGe::Options drawn = options;
        asked_fps_ = options.pictures_per_second;
        stored_fps_ = pc_ != nullptr ? pc_->settings().fps : 0;
        drawn.pictures_per_second = useful_rate(window_.handle(), asked_fps_);
        drawn.require_hardware = true;
        try {
            gpu_ = std::make_unique<platform::GpuGe>(*gpu_guest, &window_, drawn);
            gt::core::log_line(std::string("[window] drawing on ") + gpu_->device_name());
        } catch (const std::exception &e) {
            gt::core::log_line(std::string("[window] drawing the original picture instead of the enhanced one: ") + e.what());
            notice_until_ = std::chrono::steady_clock::now() + std::chrono::seconds(20);
        }
    }
    if (!gpu_) {
        platform::BackendOptions backend;
        backend.internal_scale = options.scale;
        if (!vulkan_.init(&window_, backend)) throw NoGraphics("Vulkan: no device can show a picture");
    }
    if (!gt::input_load_controls(controls.string())) gt::input_use_default_controls();
    gt::core::g_key_hook = gt::input_free_key;
    gt::core::g_rumble_hook = gt::input_rumble;
    if (pc_ != nullptr) {
        if (!fullscreen) window_.apply(pc_->settings());
        pc_->input = platform::input_hooks();
        platform::use_input_settings(pc_->settings());
    }
    gt::core::g_pacer_sleep_hook = [](std::chrono::nanoseconds wait) { SDL_DelayNS(static_cast<Uint64>(wait.count())); };
    if (audio_.open())
        gt::core::g_audio_output_hook = [this](const std::int16_t *samples, std::uint32_t frames) {
            audio_.push(samples, frames);
        };
    else
        gt::core::log_line(std::string("[window] no sound: ") + SDL_GetError());
    if (gpu_) return;
    gt::core::g_display_target_hook = [this](std::uint32_t top) { vulkan_.set_display_target(top); };
    gt::core::g_pacer_skip_hook = [this](bool skip) {
        vulkan_.set_display_target(gt::core::g_display_fb_top);
        vulkan_.set_skip_display_frame(skip);
    };
}

NativeWindow::~NativeWindow()
{
    if (!gpu_) return;
    const auto [shown, between] = gpu_->pictures();
    gt::core::log_line("[window] " + std::to_string(shown) + " pictures shown, " + std::to_string(between) + " between game frames");
}

bool NativeWindow::begin_frame()
{
    window_.pump_events();
    if (window_.quit_requested()) return false;
    if (pc_ != nullptr) {
        const bool screen = pc_->take_screen_change();
        if (screen) window_.apply(pc_->settings());
        // --fps wins until the setting is changed in the game; another monitor may show another rate.
        if (gpu_ && (screen || pc_->settings().fps != stored_fps_)) {
            if (pc_->settings().fps != stored_fps_) asked_fps_ = stored_fps_ = pc_->settings().fps;
            gpu_->set_pictures_per_second(useful_rate(window_.handle(), asked_fps_));
        }
        if (pc_->take_input_change()) platform::use_input_settings(pc_->settings());
        if (gpu_) {
            const auto &s = pc_->settings();
            gpu_->set_effects({static_cast<platform::GpuGe::Antialiasing>(s.antialiasing), s.colour_grade != 0,
                               s.bloom != 0, s.vignette != 0});
        }
    }
    const gt::CtrlState pad = gt::poll();
    gt::core::g_ctrl_buttons = pad.buttons | gt::pc::g_menu_mouse.frame(pad.buttons != 0 || pad.lx != 128 || pad.ly != 128);
    gt::core::g_ctrl_lx = pad.lx;
    gt::core::g_ctrl_ly = pad.ly;
    gt::core::g_ctrl_accel = pad.accel;
    gt::core::g_ctrl_brake = pad.brake;
    return true;
}

void NativeWindow::present(const std::uint32_t *pixels, std::uint32_t width, std::uint32_t height)
{
    using namespace gt::core;
    if (!g_display_fb_valid) return;
    const auto *list = gt::hle::savedata::shown_save_list();
    if (gpu_) {  // showing a late frame too costs it next to nothing, and keeps the picture moving
        platform::GpuGe::Overlay overlay;
        if (list != nullptr)
            overlay = [list](std::uint32_t *rgba, std::uint32_t w, std::uint32_t h) { gt::app::draw_save_list(*list, rgba, w, h); };
        gpu_->set_overlay(std::move(overlay));
        gpu_->present(g_display_fb_top, g_display_fb_stride, static_cast<gt::ge::PixelFormat>(g_ge_engine->context().cmd[0xD2] & 3u));
    } else if (pixels != nullptr && !g_pacer_skip_display) {
        std::vector<std::uint32_t> covered;
        const bool notice = std::chrono::steady_clock::now() < notice_until_;
        if (list != nullptr || notice) {
            covered.assign(pixels, pixels + std::size_t{width} * height);
            if (list != nullptr) gt::app::draw_save_list(*list, covered.data(), width, height);
            if (notice) gt::app::draw_original_notice(g_psp_language, covered.data(), width, height);
            pixels = covered.data();
        }
        vulkan_.present_softraster(pixels, width, height);
    }
}

} // namespace gt::native
