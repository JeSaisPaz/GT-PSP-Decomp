// platform_smoke: clear, draw a textured quad through the raw-Vulkan GeBackend,
// read input, play a tone. Headless mode is used by ctest.
#include "platform/backend.hpp"
#include "platform/input.hpp"
#include "platform/audio.hpp"
#include "platform/window.hpp"

#include <SDL3/SDL.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

namespace {

namespace ge = gt::ge;

constexpr uint32_t kFbAddress = 0x040CC000u;
constexpr uint32_t kNativeWidth = 480;
constexpr uint32_t kNativeHeight = 272;

int run(bool headless, uint32_t scale, uint32_t window_scale, bool integer_scale,
        bool fullscreen, uint32_t frames, const std::string &controls_path, bool audio_enabled) {
    SDL_InitSubSystem(SDL_INIT_EVENTS);
    if (!controls_path.empty()) {
        if (!gt::input_load_controls(controls_path)) return 2;
    } else if (!gt::input_load_controls("controls.ini")) {
        gt::input_use_default_controls();
    }

    gt::platform::Window window;
    gt::platform::WindowOptions window_options;
    window_options.internal_scale = scale;
    window_options.window_scale = window_scale;
    window_options.integer_scale = integer_scale;
    window_options.fullscreen = fullscreen;
    window_options.resizable = true;
    window_options.headless = headless;
    if (!window.create("platform_smoke", window_options)) return 3;

    gt::platform::SdlGeBackend backend;
    gt::platform::BackendOptions backend_options;
    backend_options.internal_scale = scale;
    if (!backend.init(&window, backend_options)) return 4;
    const uint32_t width = backend.internal_width();
    const uint32_t height = backend.internal_height();

    std::vector<uint8_t> pixels(16u * 16u * 4u);
    for (size_t i = 0; i < 16u * 16u; ++i) {
        pixels[i * 4 + 0] = 64;
        pixels[i * 4 + 1] = 128;
        pixels[i * 4 + 2] = 192;
        pixels[i * 4 + 3] = 255;
    }
    ge::TextureLevel level{};
    level.rgba8 = pixels.data();
    level.width = 16;
    level.height = 16;
    ge::TextureUpload upload{};
    upload.levels = &level;
    upload.level_count = 1;
    const ge::TextureHandle texture = backend.upload_texture(upload);
    if (texture == ge::kNoTexture) return 5;

    gt::AudioOutput audio;
    bool audio_ok = false;
    if (audio_enabled) audio_ok = audio.open(44100, 2);
    std::vector<int16_t> tone(8820);
    for (size_t i = 0; i < 4410; ++i) {
        const int16_t s = static_cast<int16_t>(
            std::sin(2.0 * 3.14159265358979323846 * 440.0 * i / 44100.0) * 8000.0);
        tone[i * 2] = s;
        tone[i * 2 + 1] = s;
    }
    bool tone_pushed = false;
    bool validated = false;
    bool depth_range_ok = false;
    std::string failure;
    uint32_t last_buttons = 0;
    uint8_t last_lx = 128;
    uint8_t last_ly = 128;

    for (uint32_t frame = 0; frame < frames; ++frame) {
        window.pump_events();
        const gt::CtrlState input = gt::poll();
        last_buttons = input.buttons;
        last_lx = input.lx;
        last_ly = input.ly;

        backend.begin_frame(kFbAddress, kNativeWidth, ge::PixelFormat::Rgba8888);
        ge::GeState state{};
        state.fb_addr = kFbAddress;
        state.fb_stride = kNativeWidth;
        state.fb_format = ge::PixelFormat::Rgba8888;
        state.scissor_x0 = 0;
        state.scissor_y0 = 0;
        state.scissor_x1 = 480;
        state.scissor_y1 = 272;
        backend.set_state(state);
        ge::ClearDesc clear{};
        clear.color = true;
        clear.alpha = true;
        clear.rgba = 0xFF000000u;
        backend.clear(clear);

        state.texture_enable = true;
        state.texture = texture;
        state.tex_func = 0;
        state.tex_use_alpha = true;
        state.tex_env_color = 0xFFFFFFFFu;
        state.tex_min_filter = 0;
        state.tex_mag_filter = 0;
        state.tex_wrap_u = 1;
        state.tex_wrap_v = 1;
        state.shader_features = ge::kShaderTextureFunction | ge::kShaderTextureEnabled |
                                ge::kShaderAlphaTest | ge::kShaderFog;
        if (frame == 1) {
            state.depth_range_min = 0.6f;
            state.depth_range_max = 0.9f;
        }
        backend.set_state(state);

        ge::Vertex vertices[6]{};
        const float x0 = -0.5f, y0 = -0.5f, x1 = 0.5f, y1 = 0.5f;
        vertices[0] = {x0, y0, 0.5f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f, 1.0f, 1.0f};
        vertices[1] = {x1, y0, 0.5f, 1.0f, 0xFFFFFFFFu, 1.0f, 0.0f, 1.0f, 1.0f};
        vertices[2] = {x1, y1, 0.5f, 1.0f, 0xFFFFFFFFu, 1.0f, 1.0f, 1.0f, 1.0f};
        vertices[3] = {x0, y1, 0.5f, 1.0f, 0xFFFFFFFFu, 0.0f, 1.0f, 1.0f, 1.0f};
        vertices[4] = vertices[0];
        vertices[5] = vertices[2];
        backend.draw(ge::Primitive::Triangles, vertices, 6);
        backend.end_frame();

        if (frame == 0 || frame == 1) {
            std::vector<uint8_t> rgba;
            uint32_t rw = 0;
            uint32_t rh = 0;
            if (!backend.read_target(kFbAddress, rgba, rw, rh)) {
                failure = "read_target failed";
            } else if (rw != width || rh != height) {
                failure = "read_target size mismatch";
            } else {
                const size_t centre = (static_cast<size_t>(rh / 2) * rw + rw / 2) * 4u;
                if (frame == 0) {
                    const bool centre_ok = rgba[centre] == 64 && rgba[centre + 1] == 128 &&
                                           rgba[centre + 2] == 192;
                    const bool corner_ok = rgba[0] == 0 && rgba[1] == 0 && rgba[2] == 0;
                    if (centre_ok && corner_ok) validated = true;
                    else {
                        char buf[128];
                        std::snprintf(buf, sizeof(buf),
                                      "pixel validation failed centre=(%u,%u,%u,%u) corner=(%u,%u,%u,%u)",
                                      rgba[centre], rgba[centre + 1], rgba[centre + 2], rgba[centre + 3],
                                      rgba[0], rgba[1], rgba[2], rgba[3]);
                        failure = buf;
                    }
                } else {
                    const bool discarded = rgba[centre] == 0 && rgba[centre + 1] == 0 &&
                                          rgba[centre + 2] == 0;
                    if (discarded) depth_range_ok = true;
                    else failure = "depth_range discard failed";
                }
            }
        }
        if (!headless) backend.present(kFbAddress, kNativeWidth, ge::PixelFormat::Rgba8888);
        if (!headless && frame == 0) {
            std::vector<uint32_t> soft(static_cast<size_t>(kNativeWidth) * kNativeHeight);
            for (size_t i = 0; i < soft.size(); ++i)
                soft[i] = 0xFF000000u | static_cast<uint32_t>((i * 7u) & 0xFFu) |
                          (static_cast<uint32_t>((i * 3u) & 0xFFu) << 8) |
                          (static_cast<uint32_t>((i * 5u) & 0xFFu) << 16);
            if (!backend.present_softraster(soft.data(), kNativeWidth, kNativeHeight))
                failure = "present_softraster failed";
        }
        if (!tone_pushed && audio_ok) tone_pushed = audio.push(tone.data(), 4410);
        if (window.quit_requested()) break;
        if (frames > 1) SDL_Delay(16);
    }

    std::printf("platform_smoke: %s scale=%u internal=%ux%u driver=vulkan path=%s pixels=%s "
                "depth_range=%s input(buttons=0x%X lx=%u ly=%u) audio=%s tone=%s\n",
                headless ? "headless" : "windowed", scale, width, height,
                backend.framebuffer_read_path(), validated ? "ok" : "FAIL",
                depth_range_ok ? "ok" : (frames < 2 ? "skip" : "FAIL"),
                last_buttons, last_lx, last_ly, audio_ok ? "open" : "off",
                tone_pushed ? "pushed" : "no");
    if (!failure.empty()) std::fprintf(stderr, "platform_smoke failed: %s\n", failure.c_str());
    backend.shutdown();
    audio.close();
    window.destroy();
    return (failure.empty() && validated && (frames < 2 || depth_range_ok)) ? 0 : 6;
}

} // namespace

int main(int argc, char **argv) {
    bool headless = false;
    uint32_t scale = 2;
    uint32_t window_scale = 0;
    bool integer_scale = false;
    bool fullscreen = false;
    uint32_t frames = 0;
    bool audio_enabled = true;
    std::string controls_path;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--headless") headless = true;
        else if (arg == "--integer-scale") integer_scale = true;
        else if (arg == "--fullscreen") fullscreen = true;
        else if (arg == "--no-audio") audio_enabled = false;
        else if (arg == "--scale" && i + 1 < argc) scale = static_cast<uint32_t>(std::strtoul(argv[++i], nullptr, 10));
        else if (arg == "--window-scale" && i + 1 < argc) window_scale = static_cast<uint32_t>(std::strtoul(argv[++i], nullptr, 10));
        else if (arg == "--frames" && i + 1 < argc) frames = static_cast<uint32_t>(std::strtoul(argv[++i], nullptr, 10));
        else if (arg == "--controls" && i + 1 < argc) controls_path = argv[++i];
        else if (arg == "--help") {
            std::printf("usage: platform_smoke [--headless] [--scale N] [--window-scale N] "
                        "[--integer-scale] [--fullscreen] [--frames N] [--controls FILE] [--no-audio]\n");
            return 0;
        } else {
            std::fprintf(stderr, "unknown argument: %s\n", arg.c_str());
            return 64;
        }
    }
    if (scale == 0 || scale > 8) return 64;
    if (frames == 0) frames = headless ? 2 : 120;
    if (headless) {
        if (SDL_GetEnvironmentVariable(SDL_GetEnvironment(), "SDL_VIDEODRIVER") == nullptr) {
            SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "offscreen", SDL_HINT_OVERRIDE);
        }
        if (audio_enabled &&
            SDL_GetEnvironmentVariable(SDL_GetEnvironment(), "SDL_AUDIO_DRIVER") == nullptr) {
            SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
        }
    }
    return run(headless, scale, window_scale, integer_scale, fullscreen, frames, controls_path,
               audio_enabled);
}
