// The texts of a mod in each language: texts/<language>.json in its folder, {"key": "text"} (gtts:ui text).
#pragma once

#include <filesystem>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace gt::mod {

// The limits of rust/gtmod's check: one file, its keys, the bytes of one text.
inline constexpr std::size_t kTextsBytes = 256u << 10, kTexts = 2000, kTextBytes = 1000;

void clear_mod_texts();
void clear_mod_texts(int mod);
// The texts of the mod with the number `mod`; `log` gets a line for each file that is left out.
void load_mod_texts(int mod, const std::filesystem::path& folder, const std::function<void(const std::string&)>& log);
// The texts of a part of the game, which are in the program.
void add_mod_texts(int mod, const std::string& language, std::string_view json);
// The text of `key` in `language` ("en", "fr", ...), else in English, else the key; {1}, {2} ... are `values`.
std::string mod_text(int mod, std::string_view language, std::string_view key, const std::vector<std::string>& values);
// The two letters of the game's own code for its language ("GB", "FR").
std::string_view language_code(std::string_view game);

}  // namespace gt::mod
