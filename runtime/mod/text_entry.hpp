// The PC's keyboard writes into a field of a mod's page (gtts:ui, item "input"). The window feeds it while it is
// active, and the game sees no button then.
#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace gt::pc {

// The letters the game's own fonts have, and a field therefore takes.
constexpr bool game_letter(char32_t c) {
  return (c >= 0x20 && c <= 0x7e) || (c >= 0xa0 && c <= 0xff) || c == 0x152 || c == 0x153 || c == 0x160 || c == 0x161 || c == 0x178 ||
         (c >= 0x401 && c <= 0x45f && c != 0x40d && c != 0x450 && c != 0x45d) || c == 0x490 || c == 0x491 || c == 0x2013 || c == 0x2014 ||
         (c >= 0x2018 && c <= 0x201a) || (c >= 0x201c && c <= 0x201e) || c == 0x2026 || c == 0x20ac;
}

class TextEntry {
 public:
  enum class End : std::uint8_t { None, Kept, Dropped };

  void begin(std::string text, int most) {
    text_ = std::move(text);
    most_ = most;
    end_ = End::None;
    active_ = true;
    refused_ = false;
  }
  void type(std::string_view utf8) {
    refused_ = false;
    for (std::size_t i = 0; active_ && i < utf8.size();) {
      const auto lead = static_cast<unsigned char>(utf8[i]);
      const std::size_t size = lead < 0x80 ? 1 : lead < 0xe0 ? 2 : lead < 0xf0 ? 3 : 4;
      if (i + size > utf8.size()) return;
      char32_t c = size == 1 ? lead : lead & (0x7f >> size);
      for (std::size_t k = 1; k < size; ++k) c = c << 6 | (static_cast<unsigned char>(utf8[i + k]) & 0x3f);
      if (game_letter(c) && letters() < most_) text_ += utf8.substr(i, size);
      else refused_ = true;
      i += size;
    }
  }
  void erase() {
    refused_ = false;
    while (active_ && !text_.empty()) {
      const bool lead = (text_.back() & 0xc0) != 0x80;
      text_.pop_back();
      if (lead) return;
    }
  }
  void finish(bool keep) {
    if (active_) end_ = keep ? End::Kept : End::Dropped;
    active_ = false;
  }
  bool active() const { return active_; }
  End end() const { return end_; }
  bool refused() const { return refused_; }  // the last letter was not taken
  const std::string& text() const { return text_; }

 private:
  int letters() const {
    int n = 0;
    for (char c : text_) n += (c & 0xc0) != 0x80;
    return n;
  }
  std::string text_;
  int most_ = 0;
  End end_ = End::None;
  bool active_ = false, refused_ = false;
};

inline TextEntry g_text_entry;

}  // namespace gt::pc
