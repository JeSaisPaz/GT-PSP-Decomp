// SDL3 window and presentation geometry. MIT licensed; see THIRD_PARTY.md / LICENSE.
#pragma once

#include "platform/pc_settings.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

struct SDL_Window;

namespace gt::platform {

// The connected displays with their desktop height in pixels (starts the video subsystem).
std::vector<gt::pc::Display> displays();

// Press-to-set for the PC page: platform/input.hpp's capture and binding texts.
gt::pc::InputHooks input_hooks();
// Stick, pedals and mouse as the settings say; may be called at any time.
void use_input_settings(const gt::pc::PcSettings &settings);

struct WindowOptions {
    // Internal framebuffer scale: render targets are (480*scale) x (272*scale).
    uint32_t internal_scale = 2;
    // Initial window size in native 480x272 multiples; 0 = same scale as
    // internal_scale.
    uint32_t window_scale = 0;
    bool integer_scale = false;
    bool fullscreen = false;
    bool resizable = true;
    bool headless = false;  // no SDL window; GPU device stays windowless
};

struct Rect {
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
};

struct WindowSize {
    uint32_t width = 0;
    uint32_t height = 0;
};

class Window {
 public:
    Window();
    ~Window();
    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;

    bool create(const std::string &title, const WindowOptions &options = {});
    void destroy();
    bool is_open() const;
    SDL_Window *handle() const;

    const WindowOptions &options() const { return options_; }
    void set_integer_scaling(bool enabled);
    void set_fullscreen(bool enabled);
    bool fullscreen() const;
    // Puts the window on the chosen monitor as a window, a borderless screen or an exclusive one,
    // at the chosen resolution (0: the monitor's).
    void apply(const gt::pc::PcSettings &settings);

    // Pumps SDL events, tracks quit and feeds gt::pc::g_menu_mouse. F11 toggles fullscreen on desktop.
    void pump_events();
    // The mouse since the last call, on the 480x272 screen: for a screen of the host's own.
    struct Mouse {
        bool inside = false;                  // it is over the picture
        float x = 0, y = 0, dx = 0, dy = 0;   // where it is and how far it moved
        bool left = false, right = false;     // held
        int left_pressed = 0, wheel = 0;      // presses, and steps up
    };
    Mouse take_mouse();
    // The next left press on the picture goes to `taker`, at a pixel of 480x272, and not to the game; until then the game
    // is not told of the mouse, so that the screen stays as it is. Null: to the game again.
    void next_click(std::function<void(int x, int y)> taker);
    bool quit_requested() const;
    void request_quit();

    // Drawable size in pixels.
    WindowSize drawable_size() const;

    // Destination rectangle for presenting a source_width x source_height image
    // into the current drawable (fit or integer letterboxing, centred).
    Rect present_rect(uint32_t source_width, uint32_t source_height) const;

    // Internal render target dimensions for a given scale (480x272 * scale).
    static WindowSize internal_size(uint32_t scale);

 private:
    SDL_Window *window_ = nullptr;
    WindowOptions options_{};
    bool quit_ = false;
    Mouse mouse_{};
    std::function<void(int, int)> next_click_;
};

// Fit (or integer-scale) source dimensions into destination; centred.
Rect fit_rect(uint32_t source_width, uint32_t source_height,
              uint32_t destination_width, uint32_t destination_height,
              bool integer_scale);

// The game's 480x272 pixel under a pixel of the window; none beside the picture. `internal_scale` as in WindowOptions.
std::optional<std::pair<int, int>> window_to_game(int x, int y, int win_w, int win_h, bool integer_scale,
                                                  uint32_t internal_scale = 1);

} // namespace gt::platform
