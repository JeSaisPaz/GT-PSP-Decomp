// B5: script patch target validation and level-aware registry.
#pragma once

#include <map>
#include <set>
#include <string>
#include <string_view>

#include "mod/profile.hpp"

namespace gt::mod {

struct PatchKey {
  std::string target;
  std::string level;
  std::string class_name;
  std::string symbol;
  bool operator<(const PatchKey& o) const {
    if (target != o.target) return target < o.target;
    if (level != o.level) return level < o.level;
    if (class_name != o.class_name) return class_name < o.class_name;
    return symbol < o.symbol;
  }
};

// Validate a resolved profile script patch. Malformed targets (empty/invalid
// module path, unknown level, missing function/method symbol, missing script or
// export) return false and set *diagnostic. Overlaps are rejected separately by
// the registry resolver and by ScriptPatchTable::add.
bool validate_script_patch(const ProfileScriptPatch& patch, std::string* diagnostic);

class ScriptPatchTable {
 public:
  bool add(const ProfileScriptPatch& patch, std::string* diagnostic);
  bool empty() const { return entries_.empty(); }
  size_t size() const { return entries_.size(); }
  const ProfileScriptPatch* find(std::string_view target, std::string_view level,
                                 std::string_view class_name, std::string_view symbol) const;
  const std::map<PatchKey, ProfileScriptPatch>& entries() const { return entries_; }

 private:
  std::map<PatchKey, ProfileScriptPatch> entries_;
};

}  // namespace gt::mod
