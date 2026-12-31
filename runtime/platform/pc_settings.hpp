// gt.settings as the game uses it (rust/gtcore/src/settings.rs owns the format), and the values
// behind the PC page's natives. No SDL: every host links it.
#pragma once

#include "mod/pc_natives.hpp"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace gt::pc {

enum class ScreenMode : std::uint8_t { Windowed, Borderless, Fullscreen };

struct PcSettings {
  bool enhanced = true;  // "renderer": "gpu"
  ScreenMode screen_mode = ScreenMode::Windowed;
  std::uint32_t monitor = 0;
  std::uint32_t resolution = 0;  // picture height on screen; 0 = the monitor's
  bool clear_air = true;  // GPU renderer: the haze of the courses starts farther out
  std::uint8_t antialiasing = 2;  // GPU renderer: 0 off, 1 FXAA, 2 SMAA
  std::uint8_t colour_grade = 0;  // GPU renderer, 0 or 1; so are bloom and vignette
  std::uint8_t bloom = 0;
  std::uint8_t vignette = 0;
  std::uint8_t track_detail = 0;  // GPU renderer, of mods' race tracks: 0 full, 1 lower
  std::uint8_t car_lighting = 0;  // GPU renderer, of the game's own cars: 0 original, 1 modern, as mods' cars always are
  std::string graphics_card;  // GPU renderer: part of the card's name, empty = the fastest kind
  bool hd_art = true;  // GPU renderer: menus, logos, gauges and text from the game's own drawings
  bool hd_tracks = true;  // GPU renderer: sharper track textures from the joined HD tracks store
  std::string hd_textures;  // GPU renderer: UTF-8 path of an HD texture pack (zip or folder), empty = off
  std::uint8_t anisotropy = 1;   // GPU renderer: texture samples along slanted surfaces, 1 = the PSP's
  std::uint8_t upscale_textures = 0;  // GPU renderer: sharp magnified pictures, 1 text and 2D images, 2 all
  std::uint16_t fps = 0;         // GPU renderer: pictures a second, 0 = the game's 60, 1000 = the display's
  bool mouse_menu = true;
  std::uint8_t pad_deadzone = 20;
  std::uint16_t steer_sensitivity = 100;
  std::uint8_t pedal_full_at = 100;  // share of a trigger's way that already gives 100 %
  bool operator==(const PcSettings&) const = default;
};

// The file's values, defaults when there is none. nullopt and *error when it cannot be read or
// holds something else.
std::optional<PcSettings> load_pc_settings(const std::filesystem::path& path, std::string* error);
// Re-reads the file, changes only the members above and replaces it through a temporary file.
// A damaged file is first copied to <name>.bad.
bool save_pc_settings(const std::filesystem::path& path, const PcSettings& settings, std::string* error);

struct Display {
  std::string name;
  std::uint32_t height = 1080;
};

// The multiple of the PSP's 272 lines the GPU renderer draws at for a picture `height` tall.
constexpr std::uint32_t render_scale(std::uint32_t height) {
  const std::uint32_t scale = (height + 271) / 272;
  return scale < 1 ? 1 : scale > 8 ? 8 : scale;
}

// Key capture, given by a host that reads the keyboard itself. States as gt::CaptureState:
// 0 idle, 1 waiting, 2 done, 3 refused, 4 cancelled.
struct InputHooks {
  std::function<bool(std::string_view button)> capture;
  std::function<std::int32_t()> capture_state;
  std::function<std::string(std::string_view button, std::string_view action)> text;
  std::function<bool(std::int32_t what)> bindings;  // gt::Bindings
};

class SettingsHost final : public Host {
 public:
  // An empty path keeps the values for this run only.
  SettingsHost(std::filesystem::path path, std::vector<Display> displays);

  const PcSettings& settings() const { return settings_; }
  // Set by the host from what it draws with; clear air belongs to the GPU renderer.
  bool gpu = false;
  // Set by the host whose memory goes on above the PSP's 32 MB (core::user_mem_init).
  bool spare_memory = false;
  // What the course's fog distances are multiplied by: 1 as the game has them.
  float fog_scale() const { return gpu && settings_.clear_air ? 4.0f : 1.0f; }
  // True once after the game changed the screen mode or monitor, or the stick, pedal or mouse settings.
  bool take_screen_change() { return std::exchange(screen_changed_, false); }
  bool take_input_change() { return std::exchange(input_changed_, false); }
  InputHooks input;
  // The stored resolution, or the chosen monitor's own.
  std::uint32_t picture_height() const { return settings_.resolution ? settings_.resolution : screen_height(); }

  // "Find the best settings", taken: the picture's settings of `chosen` go into the file, the rest stays.
  bool replace(const PcSettings& chosen);

  std::optional<std::int32_t> get(std::string_view key) override;
  bool set(std::string_view key, std::int32_t value) override;
  std::vector<std::string> list(std::string_view key) override;
  bool capture(std::string_view button) override;
  std::int32_t capture_state() override;
  std::string text(std::string_view button, std::string_view action) override;

 private:
  std::uint32_t screen_height() const;
  // The values behind a list's entries, and the stored one among them.
  std::vector<std::uint32_t> choices(std::string_view key) const;
  std::uint32_t stored(std::string_view key) const;

  std::filesystem::path path_;
  std::vector<Display> displays_;
  PcSettings settings_;
  bool screen_changed_ = false;
  bool input_changed_ = false;
};

}  // namespace gt::pc
