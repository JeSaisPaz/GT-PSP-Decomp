#include "mod/page_files.hpp"

#include <algorithm>
#include <map>
#include <span>
#include <string_view>

namespace gt::mod {
namespace {

using Bytes = std::vector<std::uint8_t>;
using Pictures = std::map<std::string, Bytes>;  // sorted, as the game searches them

bool g_ready = false;

constexpr std::string_view kOptions[] = {"image/component/psp/cursor.png", "image/component/psp/dot.png", "image/component/psp/pulldown_base.png",
                                         "image/component/psp/pulldown_btn.png", "image/component/psp/pulldown_btn_i.png",
                                         "image/component/psp/pulldown_btn_over.png", "image/component/psp/pulldown_flame.png",
                                         "image/component/psp/pulldown_slider.png", "image/component/psp/pulldown_slider_i.png",
                                         "image/component/psp/pulldown_slider_over.png", "image/gt5m/option/dot.png"};
constexpr std::string_view kGarage[] = {"image/gt5m/button/close_S.png", "image/gt5m/panel/arc_head.png", "image/gt5m/test/fr_focus.png"};
constexpr std::string_view kBackground = "image/gt5m/bg/top.png";
constexpr std::string_view kLanguages[] = {"GB", "FR", "ES", "DE", "IT", "NL", "PT", "RU"};

std::uint32_t word(const Bytes& b, std::size_t at) {
  return at + 4 <= b.size() ? std::uint32_t{b[at]} << 24 | std::uint32_t{b[at + 1]} << 16 | std::uint32_t{b[at + 2]} << 8 | b[at + 3] : ~0u;
}

// The named pictures of a .gpb, a container of one menu page. Big-endian: "3bpg", 0, the header's size, the number of
// entries, where they, their names and the pictures start; an entry holds where its name and its picture are, and its size.
bool take(const Bytes& from, std::span<const std::string_view> names, Pictures& out) {
  const std::uint32_t count = word(from, 0x0c), table = word(from, 0x10);
  if (from.size() < 0x20 || count > from.size() / 16 || table > from.size() - count * 16) return false;
  std::size_t found = 0;
  for (std::uint32_t i = 0; i < count; ++i) {
    const std::uint32_t name = word(from, table + 16 * i), data = word(from, table + 16 * i + 4), size = word(from, table + 16 * i + 8);
    if (name >= from.size() || data > from.size() || size > from.size() - data) return false;
    const auto end = std::find(from.begin() + name, from.end(), std::uint8_t{0});
    const std::string text(from.begin() + name, end);
    if (std::find(names.begin(), names.end(), text) == names.end()) continue;
    out[text] = Bytes(from.begin() + data, from.begin() + data + size);
    ++found;
  }
  return found == names.size();
}

Bytes container(const Pictures& pictures) {
  constexpr std::size_t kAlign = 0x80, kHeader = 0x20;
  const auto align = [](std::size_t n) { return (n + kAlign - 1) / kAlign * kAlign; };
  const std::size_t names = kHeader + 16 * pictures.size();
  std::size_t name = names;
  for (const auto& [text, bytes] : pictures) name += text.size() + 1;
  const std::size_t start = align(name);
  Bytes out(start);
  const auto put = [&](std::size_t at, std::size_t v) {
    for (int i = 0; i < 4; ++i) out[at + static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(v >> (24 - 8 * i));
  };
  std::copy_n("3bpg", 4, out.begin());
  put(0x08, kHeader);
  put(0x0c, pictures.size());
  put(0x10, kHeader);
  put(0x14, names);
  put(0x18, start);
  std::size_t entry = kHeader;
  name = names;
  for (const auto& [text, bytes] : pictures) {
    put(entry, name);
    put(entry + 4, out.size());
    put(entry + 8, bytes.size());
    std::copy(text.begin(), text.end(), out.begin() + static_cast<std::ptrdiff_t>(name));
    out.insert(out.end(), bytes.begin(), bytes.end());
    out.resize(align(out.size()));
    name += text.size() + 1;
    entry += 16;
  }
  return out;
}

}  // namespace

bool pages_ready() { return g_ready; }

bool add_page_files(const ReadVolume& read, std::vector<gt::vfs::Vfs::ModOverride>& files) {
  g_ready = false;
  Bytes options, garage, top;
  Pictures shown, background;
  if (!read || !read("projects/gt5m/option/GB/OptionRoot.gpb", &options) || !read("projects/gt5m/arcade/GB/CarRoot.gpb", &garage) ||
      !read("projects/gt5m/arcade/GB/GTTopRoot.gpb", &top) || !take(options, kOptions, shown) || !take(garage, kGarage, shown) ||
      !take(top, std::span(&kBackground, 1), background))
    return false;
  const Bytes page = container(shown);
  const Bytes no_texts{'R', 'T', '0', '3', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  for (std::string_view language : kLanguages) {
    const std::string folder = "projects/gt5m/gtmod/" + std::string(language) + "/";
    files.push_back({folder + "PageRoot.gpb", page});
    files.push_back({folder + "AskRoot.gpb", page});
    files.push_back({folder + "rtext.rt2", no_texts});
  }
  files.push_back({"piece_gt5m/gtmod/gtts_menu.img", background.begin()->second});
  return g_ready = true;
}

}  // namespace gt::mod
