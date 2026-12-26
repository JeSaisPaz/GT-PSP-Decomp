#include "mod/script_patches.hpp"

#include <cctype>

namespace gt::mod {
namespace {

bool safe_target(std::string_view target) {
  if (target.empty()) return false;
  if (target.front() == '/' || target.find('\\') != std::string_view::npos) return false;
  if (target.find("..") != std::string_view::npos) return false;
  for (char c : target) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (!(std::isalnum(u) || c == '_' || c == '-' || c == '.' || c == '/')) return false;
  }
  return true;
}

}  // namespace

bool validate_script_patch(const ProfileScriptPatch& patch, std::string* diagnostic) {
  if (patch.target.empty()) {
    if (diagnostic) *diagnostic = "script patch target is empty";
    return false;
  }
  if (!safe_target(patch.target)) {
    if (diagnostic) *diagnostic = "script patch target is malformed: " + patch.target;
    return false;
  }
  if (patch.level != "module" && patch.level != "function" && patch.level != "method") {
    if (diagnostic) *diagnostic = "script patch level must be module, function or method";
    return false;
  }
  if (patch.level == "function" && patch.symbol.empty()) {
    if (diagnostic) *diagnostic = "function patch requires a symbol";
    return false;
  }
  if (patch.level == "method" && (patch.class_name.empty() || patch.symbol.empty())) {
    if (diagnostic) *diagnostic = "method patch requires class and symbol";
    return false;
  }
  if (patch.script.empty()) {
    if (diagnostic) *diagnostic = "script patch requires a script";
    return false;
  }
  if (patch.export_name.empty()) {
    if (diagnostic) *diagnostic = "script patch requires an export";
    return false;
  }
  return true;
}

bool ScriptPatchTable::add(const ProfileScriptPatch& patch, std::string* diagnostic) {
  if (!validate_script_patch(patch, diagnostic)) return false;
  const PatchKey key{patch.target, patch.level, patch.level == "method" ? patch.class_name : std::string{},
                     patch.symbol};
  if (entries_.count(key) != 0) {
    if (diagnostic) {
      *diagnostic = "overlapping script patch target: " + patch.target + " " + patch.level +
                    (patch.symbol.empty() ? "" : " " + patch.class_name + "::" + patch.symbol);
    }
    return false;
  }
  entries_.emplace(key, patch);
  return true;
}

const ProfileScriptPatch* ScriptPatchTable::find(std::string_view target, std::string_view level,
                                                 std::string_view class_name,
                                                 std::string_view symbol) const {
  const PatchKey key{std::string(target), std::string(level),
                     level == "method" ? std::string(class_name) : std::string{},
                     std::string(symbol)};
  auto it = entries_.find(key);
  return it == entries_.end() ? nullptr : &it->second;
}

}  // namespace gt::mod
