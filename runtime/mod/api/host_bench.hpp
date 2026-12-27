#pragma once

#include "mod/api/gtts_host.hpp"

#include <functional>

namespace gt::mod {

// What `__var("gtts:events::host")("bench", [what, ...])` does; empty: the call answers nil.
extern std::function<Value(std::span<const Value>)> g_bench;

}  // namespace gt::mod
