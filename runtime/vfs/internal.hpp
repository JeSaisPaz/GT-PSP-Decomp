// GT native runtime: internal disc backend interface shared by vfs/iso.
// MIT licensed; see THIRD_PARTY.md / LICENSE.
#pragma once

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "bytefile.hpp"

namespace gt::vfs {

enum class DiscFind { kMissing, kNotDir, kFile, kDir };

// Disc filesystem backend. Paths are normalized: lowercase, '/' separated,
// no leading slash, "" is the root. Names returned by list() preserve source
// case but lookups are case-insensitive.
class DiscBackend {
 public:
  virtual ~DiscBackend() = default;
  virtual DiscFind find(const std::string& lower_path, uint64_t& size) const = 0;
  virtual std::unique_ptr<ByteFile> open(const std::string& lower_path) const = 0;
  virtual bool list(const std::string& lower_dir,
                    std::vector<std::pair<std::string, bool>>& out) const = 0;
};

std::shared_ptr<DiscBackend> make_iso_backend(const std::filesystem::path& iso_path);
std::shared_ptr<DiscBackend> make_dir_backend(const std::filesystem::path& dir_path);

}  // namespace gt::vfs
