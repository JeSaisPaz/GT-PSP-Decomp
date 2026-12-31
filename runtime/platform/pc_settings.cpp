#include "platform/pc_settings.hpp"

#include "mod/tables/json.hpp"
#include "vfs/whole_file.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <system_error>

namespace gt::pc {
namespace {

using gt::mod::tables::Json;

constexpr std::string_view kSchema = "gt.settings.v3";
constexpr std::string_view kModes[] = {"windowed", "borderless", "fullscreen"};
constexpr std::uint32_t kLadder[] = {720, 900, 1080, 1440, 2160};
constexpr std::uint32_t kAnisotropy[] = {1, 2, 4, 8, 16};
constexpr std::uint32_t kFps[] = {0, 120, 144, 240, 1000};  // 1000: as many as the display shows
constexpr std::uint32_t kDeadzones[] = {0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50};
constexpr std::uint32_t kSensitivities[] = {50, 75, 100, 125, 150, 175, 200};
constexpr std::uint32_t kPedals[] = {100, 90, 80, 70, 60, 50, 40, 30};

bool fail(std::string* error, std::string what) {
  if (error) *error = std::move(what);
  return false;
}

// The file as a JSON object whose schema we know.
bool read_object(const std::filesystem::path& path, Json* out, std::string* error) {
  std::ifstream file(path, std::ios::binary);
  if (!file) return fail(error, path.string() + ": cannot be read");
  std::ostringstream text;
  text << file.rdbuf();
  std::string why;
  if (!gt::mod::tables::parse_json(text.str(), out, &why)) return fail(error, path.string() + ": " + why);
  const Json* schema = out->get("schema");
  if (!schema || !schema->is_string() ||
      (schema->string != "gt.settings.v1" && schema->string != "gt.settings.v2" && schema->string != kSchema))
    return fail(error, path.string() + ": not a gt.settings file");
  return true;
}

bool take(const Json& object, const char* key, bool* out) {
  const Json* v = object.get(key);
  if (!v) return true;
  if (!v->is_bool()) return false;
  *out = v->boolean;
  return true;
}

template <typename T>
bool take(const Json& object, const char* key, std::uint32_t lo, std::uint32_t hi, T* out) {
  const Json* v = object.get(key);
  if (!v) return true;
  bool ok = false;
  const std::uint64_t n = gt::mod::tables::json_uint(*v, &ok);
  if (!ok || n < lo || n > hi) return false;
  *out = static_cast<T>(n);
  return true;
}

bool parse(const Json& object, PcSettings* s) {
  if (const Json* v = object.get("renderer")) {
    if (!v->is_string() || (v->string != "exact" && v->string != "gpu")) return false;
    s->enhanced = v->string == "gpu";
  }
  if (const Json* v = object.get("screen_mode")) {
    const auto it = std::find(std::begin(kModes), std::end(kModes), v->string);
    if (!v->is_string() || it == std::end(kModes)) return false;
    s->screen_mode = static_cast<ScreenMode>(it - std::begin(kModes));
  }
  if (!take(object, "resolution", 0, 4320, &s->resolution) || (s->resolution && s->resolution < 272)) return false;
  if (const Json* v = object.get("clear_air")) {
    // Older files hold a level: 0 as the game, 1 far, 2 farthest.
    if (v->is_bool()) s->clear_air = v->boolean;
    else if (!take(object, "clear_air", 0, 2, &s->clear_air)) return false;
  }
  if (const Json* v = object.get("track_detail")) {
    if (!v->is_string() || (v->string != "full" && v->string != "lower")) return false;
    s->track_detail = v->string == "lower";
  }
  if (const Json* v = object.get("car_lighting")) {
    if (!v->is_string() || (v->string != "original" && v->string != "modern")) return false;
    s->car_lighting = v->string == "modern";
  }
  if (const Json* v = object.get("graphics_card")) {
    if (!v->is_string()) return false;
    s->graphics_card = v->string;
  }
  if (const Json* v = object.get("hd_textures")) {
    if (!v->is_string()) return false;
    s->hd_textures = v->string;
  }
  return take(object, "monitor", 0, 15, &s->monitor) && take(object, "antialiasing", 0, 2, &s->antialiasing) &&
         take(object, "colour_grade", 0, 1, &s->colour_grade) && take(object, "bloom", 0, 1, &s->bloom) &&
         take(object, "vignette", 0, 1, &s->vignette) &&
         take(object, "anisotropy", 1, 16, &s->anisotropy) && take(object, "fps", 0, 1000, &s->fps) &&
         take(object, "upscale_textures", 0, 2, &s->upscale_textures) &&
         take(object, "hd_art", &s->hd_art) && take(object, "hd_tracks", &s->hd_tracks) &&
         take(object, "mouse_menu", &s->mouse_menu) && take(object, "pad_deadzone", 0, 50, &s->pad_deadzone) &&
         take(object, "steer_sensitivity", 50, 200, &s->steer_sensitivity) &&
         take(object, "pedal_full_at", 30, 100, &s->pedal_full_at);
}

void write_json(const Json& value, int indent, std::string* out) {
  const auto quoted = [&](std::string_view text) {
    out->push_back('"');
    for (const char c : text) {
      if (c == '"' || c == '\\') {
        out->push_back('\\');
        out->push_back(c);
      } else if (static_cast<unsigned char>(c) < 0x20) {
        char escape[8];
        std::snprintf(escape, sizeof escape, "\\u%04x", c);
        *out += escape;
      } else {
        out->push_back(c);
      }
    }
    out->push_back('"');
  };
  const auto items = [&](char open, char close, std::size_t n, auto&& item) {
    out->push_back(open);
    for (std::size_t i = 0; i < n; ++i) {
      *out += i ? ",\n" : "\n";
      out->append(static_cast<std::size_t>(indent) + 2, ' ');
      item(i);
    }
    if (n) {
      out->push_back('\n');
      out->append(static_cast<std::size_t>(indent), ' ');
    }
    out->push_back(close);
  };
  switch (value.type) {
    case Json::Type::Null: *out += "null"; break;
    case Json::Type::Bool: *out += value.boolean ? "true" : "false"; break;
    case Json::Type::Number: {
      if (value.number_is_uint) {
        *out += std::to_string(value.uint_value);
      } else {
        char number[32];
        std::snprintf(number, sizeof number, "%.17g", value.number);
        *out += number;
      }
      break;
    }
    case Json::Type::String: quoted(value.string); break;
    case Json::Type::Array:
      items('[', ']', value.array.size(), [&](std::size_t i) { write_json(value.array[i], indent + 2, out); });
      break;
    case Json::Type::Object:
      items('{', '}', value.object.size(), [&](std::size_t i) {
        quoted(value.object[i].first);
        *out += ": ";
        write_json(value.object[i].second, indent + 2, out);
      });
      break;
  }
}

Json string(std::string_view text) {
  Json v;
  v.type = Json::Type::String;
  v.string = text;
  return v;
}
Json boolean(bool b) {
  Json v;
  v.type = Json::Type::Bool;
  v.boolean = b;
  return v;
}
Json number(std::uint64_t n) {
  Json v;
  v.type = Json::Type::Number;
  v.number_is_uint = true;
  v.uint_value = n;
  return v;
}

void put(Json& object, std::string_view key, Json value) {
  for (auto& [k, v] : object.object) {
    if (k == key) {
      v = std::move(value);
      return;
    }
  }
  object.object.emplace_back(std::string(key), std::move(value));
}

}  // namespace

std::optional<PcSettings> load_pc_settings(const std::filesystem::path& path, std::string* error) {
  std::error_code ec;
  if (!std::filesystem::exists(path, ec) && !ec) return PcSettings{};
  Json object;
  PcSettings settings;
  if (!read_object(path, &object, error)) return std::nullopt;
  if (!parse(object, &settings)) {
    fail(error, path.string() + ": a setting has a value it cannot have");
    return std::nullopt;
  }
  return settings;
}

bool save_pc_settings(const std::filesystem::path& path, const PcSettings& s, std::string* error) {
  std::error_code ec;
  Json object;
  object.type = Json::Type::Object;
  if (std::filesystem::exists(path, ec)) {
    PcSettings ignored;
    if (!read_object(path, &object, nullptr) || !parse(object, &ignored)) {
      std::filesystem::path bad = path;
      bad += ".bad";
      std::filesystem::copy_file(path, bad, std::filesystem::copy_options::overwrite_existing, ec);
      if (ec) return fail(error, path.string() + ": damaged and cannot be copied aside: " + ec.message());
      object = Json{};
      object.type = Json::Type::Object;
    }
  }
  put(object, "schema", string(kSchema));
  put(object, "renderer", string(s.enhanced ? "gpu" : "exact"));
  // The launcher refuses enhancements in Original.
  if (!s.enhanced && object.get("enhancements")) put(object, "enhancements", boolean(false));
  std::erase_if(object.object, [](const auto& member) { return member.first == "resolution_scale"; });
  put(object, "screen_mode", string(kModes[static_cast<int>(s.screen_mode)]));
  put(object, "monitor", number(s.monitor));
  put(object, "resolution", number(s.resolution));
  put(object, "clear_air", boolean(s.clear_air));
  put(object, "antialiasing", number(s.antialiasing));
  put(object, "colour_grade", number(s.colour_grade));
  put(object, "bloom", number(s.bloom));
  put(object, "vignette", number(s.vignette));
  put(object, "track_detail", string(s.track_detail != 0 ? "lower" : "full"));
  put(object, "car_lighting", string(s.car_lighting != 0 ? "modern" : "original"));
  put(object, "graphics_card", string(s.graphics_card));
  put(object, "hd_art", boolean(s.hd_art));
  put(object, "hd_tracks", boolean(s.hd_tracks));
  put(object, "hd_textures", string(s.hd_textures));
  put(object, "anisotropy", number(s.anisotropy));
  put(object, "fps", number(s.fps));
  put(object, "upscale_textures", number(s.upscale_textures));
  put(object, "mouse_menu", boolean(s.mouse_menu));
  put(object, "pad_deadzone", number(s.pad_deadzone));
  put(object, "steer_sensitivity", number(s.steer_sensitivity));
  put(object, "pedal_full_at", number(s.pedal_full_at));
  std::string text;
  write_json(object, 0, &text);
  text.push_back('\n');

  if (path.has_parent_path()) std::filesystem::create_directories(path.parent_path(), ec);
  return gt::vfs::write_whole(path, text) || fail(error, path.string() + ": cannot be written");
}

SettingsHost::SettingsHost(std::filesystem::path path, std::vector<Display> displays)
    : path_(std::move(path)), displays_(std::move(displays)) {
  if (path_.empty()) return;
  std::string error;
  if (const auto loaded = load_pc_settings(path_, &error))
    settings_ = *loaded;
  else
    std::fprintf(stderr, "[settings] %s; using the defaults\n", error.c_str());
}

std::uint32_t SettingsHost::screen_height() const {
  if (displays_.empty()) return 1080;
  return displays_[std::min<std::size_t>(settings_.monitor, displays_.size() - 1)].height;
}

std::uint32_t SettingsHost::stored(std::string_view key) const {
  if (key == "resolution") return settings_.resolution;
  if (key == "anisotropy") return settings_.anisotropy;
  if (key == "fps") return settings_.fps;
  if (key == "pad_deadzone") return settings_.pad_deadzone;
  if (key == "pedal_full_at") return settings_.pedal_full_at;
  return settings_.steer_sensitivity;
}

std::vector<std::uint32_t> SettingsHost::choices(std::string_view key) const {
  std::vector<std::uint32_t> all;
  if (key == "resolution") {
    // Heights below the tallest monitor, whichever is chosen: the page's list stays right.
    std::uint32_t tallest = displays_.empty() ? screen_height() : 0;
    for (const Display& d : displays_) tallest = std::max(tallest, d.height);
    all.push_back(0);
    for (const std::uint32_t h : kLadder)
      if (h < tallest) all.push_back(h);
  } else if (key == "anisotropy") {
    all.assign(std::begin(kAnisotropy), std::end(kAnisotropy));
  } else if (key == "fps") {
    all.assign(std::begin(kFps), std::end(kFps));
  } else if (key == "pad_deadzone") {
    all.assign(std::begin(kDeadzones), std::end(kDeadzones));
  } else if (key == "steer_sensitivity") {
    all.assign(std::begin(kSensitivities), std::end(kSensitivities));
  } else if (key == "pedal_full_at") {
    all.assign(std::begin(kPedals), std::end(kPedals));
  } else {
    return all;
  }
  // A value chosen elsewhere keeps its place.
  if (const std::uint32_t current = stored(key); std::find(all.begin(), all.end(), current) == all.end())
    all.push_back(current);
  return all;
}

std::optional<std::int32_t> SettingsHost::get(std::string_view key) {
  if (key == "screen_mode") return static_cast<std::int32_t>(settings_.screen_mode);
  if (key == "monitor")
    return displays_.empty() ? 0 : static_cast<std::int32_t>(std::min<std::size_t>(settings_.monitor, displays_.size() - 1));
  if (key == "renderer") return settings_.enhanced;
  if (key == "clear_air") return settings_.clear_air;
  if (key == "mouse_menu") return settings_.mouse_menu;
  if (key == "spare_memory") return spare_memory;
  if (key == "antialiasing") return settings_.antialiasing;
  if (key == "colour_grade") return settings_.colour_grade;
  if (key == "bloom") return settings_.bloom;
  if (key == "vignette") return settings_.vignette;
  if (key == "track_detail") return settings_.track_detail;
  if (key == "car_lighting") return settings_.car_lighting;
  if (key == "hd_art") return settings_.hd_art;
  if (key == "hd_tracks") return settings_.hd_tracks;
  if (key == "upscale_textures") return settings_.upscale_textures;
  if (const auto all = choices(key); !all.empty())
    return static_cast<std::int32_t>(std::find(all.begin(), all.end(), stored(key)) - all.begin());
  return std::nullopt;
}

bool SettingsHost::set(std::string_view key, std::int32_t value) {
  // pc_natives has checked the key and the range.
  if (key == "bindings") return input.bindings && input.bindings(value);  // controls.ini, not gt.settings
  const auto all = choices(key);
  const std::uint32_t chosen = all.empty() ? 0u : all.at(static_cast<std::size_t>(value));
  const auto change = [&](PcSettings& s) {
    if (key == "screen_mode") s.screen_mode = static_cast<ScreenMode>(value);
    else if (key == "monitor") s.monitor = static_cast<std::uint32_t>(value);
    else if (key == "resolution") s.resolution = chosen;
    else if (key == "anisotropy") s.anisotropy = static_cast<std::uint8_t>(chosen);
    else if (key == "fps") s.fps = static_cast<std::uint16_t>(chosen);
    else if (key == "renderer") s.enhanced = value != 0;
    else if (key == "clear_air") s.clear_air = value != 0;
    else if (key == "mouse_menu") s.mouse_menu = value != 0;
    else if (key == "antialiasing") s.antialiasing = static_cast<std::uint8_t>(value);
    else if (key == "colour_grade") s.colour_grade = static_cast<std::uint8_t>(value);
    else if (key == "bloom") s.bloom = static_cast<std::uint8_t>(value);
    else if (key == "vignette") s.vignette = static_cast<std::uint8_t>(value);
    else if (key == "track_detail") s.track_detail = static_cast<std::uint8_t>(value);
    else if (key == "car_lighting") s.car_lighting = static_cast<std::uint8_t>(value);
    else if (key == "hd_art") s.hd_art = value != 0;
    else if (key == "hd_tracks") s.hd_tracks = value != 0;
    else if (key == "upscale_textures") s.upscale_textures = static_cast<std::uint8_t>(value);
    else if (key == "pad_deadzone") s.pad_deadzone = static_cast<std::uint8_t>(chosen);
    else if (key == "steer_sensitivity") s.steer_sensitivity = static_cast<std::uint16_t>(chosen);
    else if (key == "pedal_full_at") s.pedal_full_at = static_cast<std::uint8_t>(chosen);
  };
  const PcSettings before = settings_;
  change(settings_);
  if (settings_ == before) return true;
  if (key == "screen_mode" || key == "monitor") screen_changed_ = true;
  if (key == "pad_deadzone" || key == "steer_sensitivity" || key == "pedal_full_at" || key == "mouse_menu") input_changed_ = true;
  if (path_.empty()) return true;
  // Only this value goes into the file: what was written there meanwhile stays.
  std::string error;
  auto stored = load_pc_settings(path_, &error);
  if (!stored) stored = before;
  change(*stored);
  if (save_pc_settings(path_, *stored, &error)) return true;
  std::fprintf(stderr, "[settings] %s\n", error.c_str());
  return false;
}

bool SettingsHost::replace(const PcSettings& chosen) {
  const auto change = [&](PcSettings& s) {
    s.enhanced = chosen.enhanced;
    s.resolution = chosen.resolution;
    s.antialiasing = chosen.antialiasing;
    s.anisotropy = chosen.anisotropy;
    s.upscale_textures = chosen.upscale_textures;
    s.hd_art = chosen.hd_art;
    s.hd_tracks = chosen.hd_tracks;
    s.hd_textures = chosen.hd_textures;
    s.colour_grade = chosen.colour_grade;
    s.bloom = chosen.bloom;
    s.vignette = chosen.vignette;
    s.track_detail = chosen.track_detail;
    s.car_lighting = chosen.car_lighting;
  };
  const PcSettings before = settings_;
  change(settings_);
  if (path_.empty()) return true;
  std::string error;
  auto stored = load_pc_settings(path_, &error);
  if (!stored) stored = before;
  change(*stored);
  if (save_pc_settings(path_, *stored, &error)) return true;
  std::fprintf(stderr, "[settings] %s\n", error.c_str());
  return false;
}

std::vector<std::string> SettingsHost::list(std::string_view key) {
  std::vector<std::string> names;
  if (key == "monitor") {
    for (const Display& d : displays_) names.push_back(d.name);
    return names;
  }
  const auto size = [](std::uint32_t h) { return std::to_string((h * 16 + 8) / 9) + " x " + std::to_string(h); };
  for (const std::uint32_t v : choices(key)) {
    if (key == "pad_deadzone" || key == "steer_sensitivity" || key == "pedal_full_at") names.push_back(std::to_string(v) + "%");
    else if (key == "resolution") names.push_back(v ? size(v) : "Same as screen");
    else if (key == "anisotropy") names.push_back(v == 1 ? "Off" : std::to_string(v) + "x");
    else if (key == "fps" && v == 1000) names.push_back("Max");
    else names.push_back(v ? std::to_string(v) : "60");
  }
  return names;
}

bool SettingsHost::capture(std::string_view button) { return input.capture && input.capture(button); }
std::int32_t SettingsHost::capture_state() { return input.capture_state ? input.capture_state() : 0; }
std::string SettingsHost::text(std::string_view button, std::string_view action) {
  return input.text ? input.text(button, action) : std::string();
}

}  // namespace gt::pc
