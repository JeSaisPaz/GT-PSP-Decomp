// The player's own music folder and reading sound files from disk: bounded memory and no waiting on FIFOs or devices.
#pragma once

#include "mod/sound_mixer.hpp"

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>

namespace gt::sound {

inline constexpr std::uintmax_t kMaxOwnBytes = 256u << 20;  // the player's file, as music
inline constexpr std::size_t kMaxOwn = 500;                 // tracks listed from the folder
inline constexpr std::uintmax_t kHeadBytes = 1u << 16;      // what listing reads for tags first

struct OwnTrack {
  std::filesystem::path path;
  std::string title, artist;
};

std::string utf8_path(const std::filesystem::path& p);
bool music_name(const std::filesystem::path& p);
// At most `most` bytes of a regular file; nullptr when it cannot be read or is no regular file (a FIFO, a device).
// Never blocks, even if the file was swapped for a FIFO after it was listed.
File read_file(const std::filesystem::path& path, std::uintmax_t most);
// Reads the file once and drops it: it then lies in the system's cache, and playing it does not wait for the disk.
void warm(const std::filesystem::path& path, std::uintmax_t most);
// The files of the music folder, ids "file:<relative path>", with the titles and artists of their tags.
std::map<std::string, OwnTrack> own_music();

}  // namespace gt::sound
