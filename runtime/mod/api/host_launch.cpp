// The races mods launch (gtts:launch).
#include "mod/api/gtts_host.hpp"

namespace gt::mod {
namespace {

// [mod]: the id of a mod by its number, "" for none.
Value owner(HostContext&, std::span<const Value> args) {
  const std::int32_t* mod = arg(args, 0).integer();
  if (mod == nullptr || *mod < 0 || static_cast<std::size_t>(*mod) >= host_mods().size()) return std::string();
  return host_mods()[static_cast<std::size_t>(*mod)].id;
}

}  // namespace

void register_launch_host() { host_register("launch.owner", &owner); }

}  // namespace gt::mod
