// Writes a file in one step: a crash or a power cut leaves the old one or the new one, never half of it.
#pragma once

#include <cstdio>
#include <filesystem>
#include <string_view>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <io.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

namespace gt::vfs {

// Sits before every step that changes the disk, so a test can kill the process there.
inline void (*g_save_step_hook)() = nullptr;

inline void save_step() {
  if (g_save_step_hook) g_save_step_hook();
}

inline std::FILE* open_file(const std::filesystem::path& path, bool write) {
#ifdef _WIN32
  return _wfopen(path.c_str(), write ? L"wb" : L"rb");
#else
  return std::fopen(path.c_str(), write ? "wb" : "rb");
#endif
}

// Writes all of `bytes` to the disk itself, not only to the system's cache.
inline bool write_through(const std::filesystem::path& path, std::string_view bytes) {
  save_step();
  std::FILE* f = open_file(path, true);
  if (!f) return false;
  const std::size_t half = bytes.size() / 2;
  save_step();
  bool ok = std::fwrite(bytes.data(), 1, half, f) == half && std::fflush(f) == 0;
  save_step();
  ok = ok && std::fwrite(bytes.data() + half, 1, bytes.size() - half, f) == bytes.size() - half && std::fflush(f) == 0;
  save_step();
#ifdef _WIN32
  ok = ok && _commit(_fileno(f)) == 0;
#else
  ok = ok && ::fsync(::fileno(f)) == 0;
#endif
  return std::fclose(f) == 0 && ok;
}

inline bool replace_file(const std::filesystem::path& from, const std::filesystem::path& to) {
  save_step();
#ifdef _WIN32
  return MoveFileExW(from.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
  if (std::rename(from.c_str(), to.c_str()) != 0) return false;
  if (const int dir = ::open(to.parent_path().c_str(), O_RDONLY); dir >= 0) {  // the new name, on the disk too
    ::fsync(dir);
    ::close(dir);
  }
  return true;
#endif
}

inline bool write_whole(const std::filesystem::path& path, std::string_view bytes) {
  const std::filesystem::path tmp = std::filesystem::path(path) += ".tmp";
  if (write_through(tmp, bytes) && replace_file(tmp, path)) return true;
  std::error_code ec;
  std::filesystem::remove(tmp, ec);
  return false;
}

}  // namespace gt::vfs
