// Value objects of the game's script engine, read and made through an Engine (pc_natives.hpp).
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

#include "mod/api/gtts_host.hpp"
#include "mod/pc_natives.hpp"

namespace gt::pc {

// Value object vtables and helpers of the EBOOT (ELF VA + kImageBase).
constexpr std::uint32_t at(std::uint32_t va) { return kImageBase + va; }
inline constexpr std::uint32_t kStringVtbl = at(0x004b3328u), kIntVtbl = at(0x004b4578u),
                               kFunctionVtbl = at(0x004baf70u), kMethodVtbl = at(0x004cba70u);

// The text of a string object of at most `max` bytes.
std::optional<std::string> string_arg(Engine& e, std::uint32_t object, std::uint32_t max);

// The entries of the list `array` with all they hold. What is no plain value comes as a GameObject, and so does one
// that is larger or deeper than a call may carry, or a list that holds itself.
gt::mod::Value::List read_args(Engine& e, std::uint32_t array);

// The mod (its number in host_mods()) whose code is running: the innermost of the script's calls that is a mod's, by the
// mark the loader puts on it (script_mods.cpp). -1 when none is: the library works by itself, or a script of the game.
int running_mod(Engine& e);

// Puts `value` into the result holder `out`; nil leaves it as it is, which is nil.
void give_value(Engine& e, std::uint32_t out, const gt::mod::Value& value);
// The same, in the objects of an earlier answer no script holds any more (gtts_host.hpp).
void give_again(Engine& e, std::uint32_t out, gt::mod::Value value, gt::mod::KeptAnswer& kept);

}  // namespace gt::pc
