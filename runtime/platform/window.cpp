#include "platform/window.hpp"

#include "mod/menu_mouse.hpp"
#include "mod/text_entry.hpp"
#include "platform/input.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>

namespace gt::platform {
namespace {

constexpr uint32_t kNativeWidth = 480;
constexpr uint32_t kNativeHeight = 272;
bool g_mouse_menu = true;

// A window is never larger than the display's usable area: the size, or else the largest of its
// shape that fits.
WindowSize fitted(SDL_DisplayID display, uint32_t width, uint32_t height) {
    SDL_Rect area;
    if (!SDL_GetDisplayUsableBounds(display, &area) ||
        (width <= static_cast<uint32_t>(area.w) && height <= static_cast<uint32_t>(area.h))) {
        return {width, height};
    }
    const Rect fit = fit_rect(width, height, static_cast<uint32_t>(area.w), static_cast<uint32_t>(area.h), false);
    return {static_cast<uint32_t>(fit.w), static_cast<uint32_t>(fit.h)};
}

} // namespace

Rect fit_rect(uint32_t source_width, uint32_t source_height,
              uint32_t destination_width, uint32_t destination_height,
              bool integer_scale) {
    if (source_width == 0 || source_height == 0 || destination_width == 0 ||
        destination_height == 0) {
        return {};
    }
    const double fit_x = static_cast<double>(destination_width) / source_width;
    const double fit_y = static_cast<double>(destination_height) / source_height;
    double scale = std::min(fit_x, fit_y);
    if (integer_scale && scale >= 1.0) {
        scale = std::floor(scale);
    }
    const int width = std::max(1, static_cast<int>(source_width * scale));
    const int height = std::max(1, static_cast<int>(source_height * scale));
    Rect rect;
    rect.w = width;
    rect.h = height;
    rect.x = (static_cast<int>(destination_width) - width) / 2;
    rect.y = (static_cast<int>(destination_height) - height) / 2;
    return rect;
}

std::optional<std::pair<int, int>> window_to_game(int x, int y, int win_w, int win_h, bool integer_scale,
                                                  uint32_t internal_scale) {
    const Rect picture = fit_rect(kNativeWidth * internal_scale, kNativeHeight * internal_scale,
                                  static_cast<uint32_t>(win_w), static_cast<uint32_t>(win_h), integer_scale);
    x -= picture.x;
    y -= picture.y;
    if (x < 0 || y < 0 || x >= picture.w || y >= picture.h) return std::nullopt;
    return std::pair{x * static_cast<int>(kNativeWidth) / picture.w, y * static_cast<int>(kNativeHeight) / picture.h};
}

WindowSize Window::internal_size(uint32_t scale) {
    if (scale == 0) scale = 1;
    return WindowSize{kNativeWidth * scale, kNativeHeight * scale};
}

std::vector<gt::pc::Display> displays() {
    std::vector<gt::pc::Display> out;
    SDL_InitSubSystem(SDL_INIT_VIDEO);
    int count = 0;
    SDL_DisplayID *ids = SDL_GetDisplays(&count);
    if (ids == nullptr) return out;
    for (int i = 0; i < count; ++i) {
        const char *name = SDL_GetDisplayName(ids[i]);
        const SDL_DisplayMode *mode = SDL_GetDesktopDisplayMode(ids[i]);
        out.push_back({name ? name : "Display " + std::to_string(i + 1),
                       mode ? static_cast<uint32_t>(std::lround(mode->h * mode->pixel_density)) : 1080u});
    }
    SDL_free(ids);
    return out;
}

namespace {

// A binding as a narrow field of the Controls page can hold it.
std::string short_sources(std::string text) {
    constexpr std::pair<std::string_view, std::string_view> kShort[] = {
        {"PadDpad", "D-"},          {"PadLeftShoulder", "L1"}, {"PadRightShoulder", "R1"},
        {"PadLeftTrigger", "L2"},   {"PadRightTrigger", "R2"},   {"PadBack", "Select"},
        {"PadStart", "Start"}};
    for (const auto &[from, to] : kShort)
        for (size_t at = text.find(from); at != std::string::npos; at = text.find(from, at + to.size()))
            text.replace(at, from.size(), to);
    return text;
}

} // namespace

gt::pc::InputHooks input_hooks() {
    return {[](std::string_view button) {
                const uint32_t bit = gt::input_button_bit(button);
                if (bit != 0) gt::input_begin_capture(bit);
                return bit != 0;
            },
            [] { return static_cast<int32_t>(gt::input_capture_state()); },
            [](std::string_view button, std::string_view action) {
                const int pedal = action == "accelerate" ? 1 : action == "brake" ? -1 : 0;
                return short_sources(gt::input_control_text(gt::input_button_bit(button), pedal));
            },
            [](int32_t what) { return gt::input_bindings(static_cast<gt::Bindings>(what)); }};
}

void use_input_settings(const gt::pc::PcSettings &settings) {
    gt::input_set_stick(settings.pad_deadzone, settings.steer_sensitivity);
    gt::input_set_pedals(settings.pedal_full_at);
    g_mouse_menu = settings.mouse_menu;
}

Window::Window() = default;
Window::~Window() { destroy(); }

bool Window::create(const std::string &title, const WindowOptions &options) {
    destroy();
    options_ = options;
    if (options_.internal_scale == 0) options_.internal_scale = 1;
    if (options_.internal_scale > 8) options_.internal_scale = 8;
    quit_ = false;
    if (options_.headless) return true;

    if (!SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) return false;
    const uint32_t initial_scale =
        options_.window_scale != 0 ? options_.window_scale : options_.internal_scale;
    const WindowSize wanted = internal_size(initial_scale);
    const WindowSize initial = fitted(SDL_GetPrimaryDisplay(), wanted.width, wanted.height);
    Uint64 flags = SDL_WINDOW_VULKAN | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (options_.resizable) flags |= SDL_WINDOW_RESIZABLE;
    if (options_.fullscreen) flags |= SDL_WINDOW_FULLSCREEN;
    window_ = SDL_CreateWindow(title.c_str(), static_cast<int>(initial.width),
                               static_cast<int>(initial.height), flags);
    if (window_ == nullptr) return false;
    SDL_ShowWindow(window_);
    return true;
}

void Window::destroy() {
    if (window_ == nullptr) return;
    SDL_DestroyWindow(window_);
    window_ = nullptr;
}

bool Window::is_open() const { return options_.headless || window_ != nullptr; }

SDL_Window *Window::handle() const { return window_; }

void Window::set_integer_scaling(bool enabled) { options_.integer_scale = enabled; }

void Window::set_fullscreen(bool enabled) {
    if (window_ == nullptr) return;
    const bool current =
        (SDL_GetWindowFlags(window_) & SDL_WINDOW_FULLSCREEN) != 0;
    if (current != enabled) SDL_SetWindowFullscreen(window_, enabled);
    options_.fullscreen = enabled;
}

bool Window::fullscreen() const {
    if (window_ != nullptr) {
        return (SDL_GetWindowFlags(window_) & SDL_WINDOW_FULLSCREEN) != 0;
    }
    return options_.fullscreen;
}

void Window::apply(const gt::pc::PcSettings &settings) {
    if (window_ == nullptr) return;
    int count = 0;
    SDL_DisplayID *ids = SDL_GetDisplays(&count);
    if (ids == nullptr || count <= 0) {
        SDL_free(ids);
        return;
    }
    const SDL_DisplayID display = ids[std::min(settings.monitor, static_cast<uint32_t>(count - 1))];
    SDL_free(ids);
    const float density = std::max(SDL_GetWindowPixelDensity(window_), 1.0f);
    // Window sizes and display modes count in the desktop's units, the setting in pixels.
    const int height = static_cast<int>(std::lround(settings.resolution / density));
    const int width = (height * 16 + 8) / 9;
    const int centre = static_cast<int>(SDL_WINDOWPOS_CENTERED_DISPLAY(display));
    SDL_SetWindowFullscreen(window_, false);
    SDL_SyncWindow(window_);
    SDL_RestoreWindow(window_);
    if (settings.screen_mode == gt::pc::ScreenMode::Windowed) {
        // The chosen height, else what the window has: either may be more than the display holds.
        int w = width, h = height;
        if (height != 0 || SDL_GetWindowSize(window_, &w, &h)) {
            const WindowSize size = fitted(display, static_cast<uint32_t>(w), static_cast<uint32_t>(h));
            SDL_SetWindowSize(window_, static_cast<int>(size.width), static_cast<int>(size.height));
        }
        SDL_SetWindowPosition(window_, centre, centre);
        if (height == 0) SDL_MaximizeWindow(window_);
    } else {
        SDL_SetWindowPosition(window_, centre, centre);
        SDL_DisplayMode mode;
        const bool exclusive = settings.screen_mode == gt::pc::ScreenMode::Fullscreen && height != 0 &&
                               SDL_GetClosestFullscreenDisplayMode(display, width, height, 0.0f, false, &mode);
        SDL_SetWindowFullscreenMode(window_, exclusive ? &mode : nullptr);
        SDL_SetWindowFullscreen(window_, true);
    }
    options_.fullscreen = settings.screen_mode != gt::pc::ScreenMode::Windowed;
}

namespace {

// What the keyboard and the pad do while a text is written. True when the event was for it.
bool write_text(const SDL_Event &event, gt::pc::TextEntry &entry) {
    if (event.type == SDL_EVENT_TEXT_INPUT) {
        entry.type(event.text.text);
    } else if (event.type == SDL_EVENT_KEY_DOWN) {
        const SDL_Keycode key = event.key.key;
        if (key == SDLK_BACKSPACE) entry.erase();
        else if (key == SDLK_RETURN || key == SDLK_KP_ENTER) entry.finish(true);
        else if (key == SDLK_ESCAPE) entry.finish(false);
    } else if (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        if (event.gbutton.button == SDL_GAMEPAD_BUTTON_SOUTH) entry.finish(true);
        else if (event.gbutton.button == SDL_GAMEPAD_BUTTON_EAST) entry.finish(false);
    } else {
        return false;
    }
    return true;
}

} // namespace

void Window::pump_events() {
    if (window_ == nullptr) return;
    gt::pc::MenuMouse &mouse = gt::pc::g_menu_mouse;
    gt::pc::TextEntry &entry = gt::pc::g_text_entry;
    if (entry.active() != SDL_TextInputActive(window_))
        entry.active() ? SDL_StartTextInput(window_) : SDL_StopTextInput(window_);
    if (entry.active()) gt::input_mute();
    const float density = SDL_GetWindowPixelDensity(window_);
    const auto in_game = [&](float x, float y) {
        const WindowSize size = drawable_size();
        return window_to_game(static_cast<int>(x * density), static_cast<int>(y * density), static_cast<int>(size.width),
                              static_cast<int>(size.height), options_.integer_scale, options_.internal_scale);
    };
    const auto point = [&](float x, float y, float dx, float dy) {
        const Rect shown = present_rect(480 * options_.internal_scale, 272 * options_.internal_scale);
        if (shown.w > 0 && shown.h > 0) {
            const float per_x = 480.0f / static_cast<float>(shown.w), per_y = 272.0f / static_cast<float>(shown.h);
            mouse_.x = (x * density - static_cast<float>(shown.x)) * per_x;
            mouse_.y = (y * density - static_cast<float>(shown.y)) * per_y;
            mouse_.dx += dx * density * per_x;
            mouse_.dy += dy * density * per_y;
            mouse_.inside = mouse_.x >= 0 && mouse_.y >= 0 && mouse_.x < 480 && mouse_.y < 272;
        }
        mouse.move(in_game(x, y));
    };
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (entry.active() && write_text(event, entry)) continue;
        if (next_click_ && event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            const auto at = in_game(event.button.x, event.button.y);
            if (at && event.button.button == SDL_BUTTON_LEFT) {
                const auto taker = std::exchange(next_click_, nullptr);
                next_click(nullptr);
                taker(at->first, at->second);
            }
            continue;
        }
        if (next_click_ && (event.type == SDL_EVENT_MOUSE_MOTION || event.type == SDL_EVENT_MOUSE_WHEEL)) continue;
        if (event.type == SDL_EVENT_QUIT) quit_ = true;
        else if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) quit_ = true;
        else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat &&
                 event.key.scancode == SDL_SCANCODE_F11) {
            set_fullscreen(!fullscreen());
        } else if (event.type == SDL_EVENT_MOUSE_MOTION) {
            point(event.motion.x, event.motion.y, event.motion.xrel, event.motion.yrel);
        } else if (event.type == SDL_EVENT_WINDOW_MOUSE_LEAVE) {
            mouse.move(std::nullopt);
            mouse_.inside = false;
        } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN || event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
            if (event.button.button == SDL_BUTTON_LEFT || event.button.button == SDL_BUTTON_RIGHT) {
                if (event.button.down) point(event.button.x, event.button.y, 0, 0); // no motion came while next_click_ waited
                mouse.click(event.button.button == SDL_BUTTON_RIGHT, event.button.down);
                (event.button.button == SDL_BUTTON_RIGHT ? mouse_.right : mouse_.left) = event.button.down;
                if (event.button.button == SDL_BUTTON_LEFT && event.button.down) ++mouse_.left_pressed;
            }
        } else if (event.type == SDL_EVENT_MOUSE_WHEEL) {
            mouse.wheel(event.wheel.integer_y);
            mouse_.wheel += event.wheel.integer_y;
        }
    }
    if (!g_mouse_menu || gt::input_capture_state() == gt::CaptureState::Waiting) mouse.off();
    const bool system_pointer = next_click_ || !mouse.in_menu();
    if (SDL_CursorVisible() != system_pointer) system_pointer ? SDL_ShowCursor() : SDL_HideCursor();
}

void Window::next_click(std::function<void(int, int)> taker) {
    static SDL_Cursor *const cross = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_CROSSHAIR);
    next_click_ = std::move(taker);
    SDL_SetCursor(next_click_ ? cross : SDL_GetDefaultCursor());
    // A press that brings the window to the front is not told otherwise, and this one often is.
    SDL_SetHint(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, next_click_ ? "1" : "0");
    if (next_click_ && window_ != nullptr) SDL_RaiseWindow(window_);
}

Window::Mouse Window::take_mouse() {
    const Mouse now = mouse_;
    mouse_.dx = mouse_.dy = 0;
    mouse_.left_pressed = mouse_.wheel = 0;
    return now;
}

bool Window::quit_requested() const { return quit_; }
void Window::request_quit() { quit_ = true; }

WindowSize Window::drawable_size() const {
    if (window_ == nullptr) return {};
    int width = 0;
    int height = 0;
    if (!SDL_GetWindowSizeInPixels(window_, &width, &height)) return {};
    return WindowSize{static_cast<uint32_t>(std::max(width, 0)),
                      static_cast<uint32_t>(std::max(height, 0))};
}

Rect Window::present_rect(uint32_t source_width, uint32_t source_height) const {
    if (window_ == nullptr) return {};
    const WindowSize size = drawable_size();
    return fit_rect(source_width, source_height, size.width, size.height,
                    options_.integer_scale);
}

} // namespace gt::platform
