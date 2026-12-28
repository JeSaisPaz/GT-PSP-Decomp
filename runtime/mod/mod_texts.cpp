#include "mod/mod_texts.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <map>

#include "mod/api/gtts_host.hpp"

namespace gt::mod {
namespace {

constexpr std::string_view kLanguages[][2] = {{"GB", "en"}, {"US", "en"}, {"FR", "fr"}, {"ES", "es"}, {"DE", "de"}, {"IT", "it"},
                                              {"NL", "nl"}, {"PT", "pt"}, {"RU", "ru"}, {"JP", "ja"}, {"KR", "ko"}};
using Texts = std::map<std::string, std::string, std::less<>>;
std::map<std::pair<int, std::string>, Texts> g_texts;

const std::string* find(int mod, std::string_view language, std::string_view key) {
  const auto file = g_texts.find({mod, std::string(language)});
  if (file == g_texts.end()) return nullptr;
  const auto text = file->second.find(key);
  return text != file->second.end() ? &text->second : nullptr;
}

std::string read(std::string_view bytes, Texts& out) {
  std::string error;
  const std::optional<Value> json = json_parse(bytes, error);
  if (!json) return "is no JSON: " + error;
  if (json->map() == nullptr) return "must be an object of texts";
  if (json->map()->size() > kTexts) return "has more than " + std::to_string(kTexts) + " texts";
  for (const auto& [key, value] : *json->map()) {
    if (value.text() == nullptr || value.text()->size() > kTextBytes)
      return "\"" + key + "\" must be a text of at most " + std::to_string(kTextBytes) + " bytes";
    out.emplace(key, *value.text());
  }
  return {};
}

}  // namespace

void add_mod_texts(int mod, const std::string& language, std::string_view json) {
  Texts texts;
  if (read(json, texts).empty()) g_texts[{mod, language}] = std::move(texts);
}

std::string_view language_code(std::string_view game) {
  for (const auto& [theirs, ours] : kLanguages)
    if (theirs == game) return ours;
  return "en";
}

void clear_mod_texts() { g_texts.clear(); }
void clear_mod_texts(int mod) {
  std::erase_if(g_texts, [mod](const auto& t) { return t.first.first == mod; });
}

void load_mod_texts(int mod, const std::filesystem::path& folder, const std::function<void(const std::string&)>& log) {
  std::error_code ec;
  for (std::filesystem::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) {
    const std::string name = it->path().stem().string();
    if (it->path().extension() != ".json" || !std::any_of(std::begin(kLanguages), std::end(kLanguages), [&](const auto& l) { return l[1] == name; })) {
      log("texts/" + it->path().filename().string() + " is no language of the game");
      continue;
    }
    if (std::filesystem::file_size(it->path(), ec) > kTextsBytes || ec) {
      log("texts/" + name + ".json is larger than " + std::to_string(kTextsBytes >> 10) + " KiB");
      ec.clear();
      continue;
    }
    std::ifstream in(it->path(), std::ios::binary);
    const std::string bytes((std::istreambuf_iterator<char>(in)), {});
    Texts texts;
    if (const std::string error = read(bytes, texts); !error.empty()) log("texts/" + name + ".json " + error);
    else g_texts[{mod, name}] = std::move(texts);
  }
}

std::string mod_text(int mod, std::string_view language, std::string_view key, const std::vector<std::string>& values) {
  const std::string* found = find(mod, language, key);
  if (found == nullptr) found = find(mod, "en", key);
  const std::string_view text = found != nullptr ? std::string_view(*found) : key;
  std::string out;
  for (std::size_t i = 0; i < text.size(); ++i) {
    // {1} to {9}
    if (text[i] == '{' && i + 2 < text.size() && text[i + 2] == '}' && text[i + 1] >= '1' && text[i + 1] <= '9' &&
        static_cast<std::size_t>(text[i + 1] - '1') < values.size()) {
      out += values[static_cast<std::size_t>(text[i + 1] - '1')];
      i += 2;
    } else {
      out += text[i];
    }
  }
  return out;
}

}  // namespace gt::mod
