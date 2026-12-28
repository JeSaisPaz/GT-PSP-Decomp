// The one rule for a path a mod names, the same as the launcher's (gtcore archive::validate_entry_name): a mod that
// passes there passes here.
#pragma once

#include <cctype>
#include <cstddef>
#include <string>
#include <string_view>

namespace gt::mod {

inline bool safe_relative_path(std::string_view path) {
  if (path.empty() || path.size() > 512) return false;
  for (const char c : path) {
    const auto u = static_cast<unsigned char>(c);
    if (u < 0x20 || u == 0x7f || std::string_view("\\:<>\"|?*").find(c) != std::string_view::npos) return false;
  }
  for (std::size_t from = 0;;) {
    const std::size_t slash = path.find('/', from);
    const std::string_view part = path.substr(from, slash - from);
    if (part.empty() || part.find("..") != std::string_view::npos || part.back() == '.' || part.back() == ' ')
      return false;
    // A device of Windows, with or without an extension.
    std::string_view stem = part.substr(0, part.find('.'));
    while (!stem.empty() && stem.back() == ' ') stem.remove_suffix(1);
    std::string upper(stem.substr(0, 6));  // longer than any device's name
    for (char& c : upper) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if (upper == "CON" || upper == "PRN" || upper == "AUX" || upper == "NUL") return false;
    if (upper.starts_with("COM") || upper.starts_with("LPT")) {
      const std::string_view n = std::string_view(upper).substr(3);
      // 1 to 9, or a superscript 1, 2 or 3.
      if ((n.size() == 1 && n[0] >= '1' && n[0] <= '9') || n == "\xC2\xB9" || n == "\xC2\xB2" || n == "\xC2\xB3")
        return false;
    }
    if (slash == std::string_view::npos) return true;
    from = slash + 1;
  }
}

}  // namespace gt::mod
