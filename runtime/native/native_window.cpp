#include "native_window.hpp"

#include "app/save_list_view.hpp"
#include "core/core.hpp"
#include "ge/ge.hpp"
#include "mod/car_models.hpp"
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

// The frame `scale` times larger, each pixel a square, and the host's pictures over it.
std::vector<std::uint32_t> with_layers(const std::uint32_t *frame, std::uint32_t width, std::uint32_t height, std::uint32_t scale,
                                       const std::vector<platform::GpuGe::Layer> &layers)
{
    const std::uint32_t across = width * scale, down = height * scale;
    std::vector<std::uint32_t> out(std::size_t{across} * down);
    for (std::uint32_t y = 0; y < down; ++y)
        for (std::uint32_t x = 0; x < across; ++x) out[std::size_t{y} * across + x] = frame[std::size_t{y / scale} * width + x / scale];
    for (const platform::GpuGe::Layer &l : layers) {
        const auto k = static_cast<float>(scale);
        const auto x0 = static_cast<std::uint32_t>(l.x * k), y0 = static_cast<std::uint32_t>(l.y * k);
        const std::uint32_t w = std::max(static_cast<std::uint32_t>(l.width * k), 1u), h = std::max(static_cast<std::uint32_t>(l.height * k), 1u);
        for (std::uint32_t y = 0; y < h && y0 + y < down; ++y)
            for (std::uint32_t x = 0; x < w && x0 + x < across; ++x) {
                const std::uint32_t s = l.rgba[std::size_t{y * l.down / h} * l.across + x * l.across / w], a = s >> 24;
                std::uint32_t &d = out[std::size_t{y0 + y} * across + x0 + x], v = 0xFF000000u;
                for (int c = 0; c < 24; c += 8) v |= ((s >> c & 255u) * a + (d >> c & 255u) * (255u - a) + 127u) / 255u << c;
                d = v;
            }
    }
    return out;
}

} // namespace

std::filesystem::path pictures_folder()
{
    const char *folder = SDL_GetUserFolder(SDL_FOLDER_PICTURES);
    if (folder == nullptr) folder = SDL_GetUserFolder(SDL_FOLDER_HOME);
    const std::string s = folder != nullptr ? folder : ".";
    return std::filesystem::path(std::u8string(s.begin(), s.end()));
}

void show_folder(const std::filesystem::path &folder)
{
    std::error_code error;
    std::filesystem::create_directories(folder, error);
    std::string url = "file://";  // a drive of Windows needs a third stroke, and what is not plain its code
    const std::u8string path = folder.generic_u8string();
    if (!path.starts_with(u8'/')) url += '/';
    for (const char8_t c : path) {
        const auto b = static_cast<unsigned char>(c);
        char code[4];
        std::snprintf(code, sizeof code, "%%%02X", b);
        if (std::isalnum(b) != 0 || std::string_view("/:-_.~").find(static_cast<char>(b)) != std::string_view::npos) url += static_cast<char>(b);
        else url += code;
    }
    if (!SDL_OpenURL(url.c_str())) gt::core::log_line(std::string("[photo] the folder cannot be shown: ") + SDL_GetError());
}

NativeWindow::NativeWindow(const GuestView *gpu_guest, const platform::GpuGe::Options &options, bool fullscreen,
                           const std::filesystem::path &controls, gt::pc::SettingsHost *pc, bool vsync)
    : pc_(pc)
{
    gt::core::g_open_url = [](const char *url) { return SDL_OpenURL(url); };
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
        backend.vsync = vsync;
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

void NativeWindow::set_title(const std::string &title) { SDL_SetWindowTitle(window_.handle(), title.c_str()); }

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
                               s.bloom != 0, s.vignette != 0, photo ? photo->look() : platform::GpuGe::Look{}});
            gpu_->set_track_detail(s.track_detail != 0 ? platform::TrackDetail::Lower : platform::TrackDetail::Full);
            gt::mod::g_modern_cars = s.car_lighting != 0;
        }
    }
    const platform::Window::Mouse mouse = window_.take_mouse();
    if (photo) {
        const bool open = photo->frame(gt::input_host(), mouse);
        if (gpu_) gpu_->set_scene_only(photo->scene_only());
        if (open) {
            gt::pc::g_menu_mouse.off();
            gt::core::g_ctrl_buttons = 0;
            gt::core::g_ctrl_lx = gt::core::g_ctrl_ly = 128;
            gt::core::g_ctrl_accel = gt::core::g_ctrl_brake = 0;
            return true;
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
        if (photo) gpu_->draw_layers(photo->layers());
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
        if (const auto *over = photo ? &photo->layers() : nullptr; over != nullptr && !over->empty()) {
            covered = with_layers(pixels, width, height, scale(), *over);
            width *= scale();
            height *= scale();
            pixels = covered.data();
        }
        vulkan_.present_softraster(pixels, width, height);
    }
}

} // namespace gt::native
