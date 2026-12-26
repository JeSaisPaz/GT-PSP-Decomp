// PARAM.SFO of a savedata directory (PSF container, the same keys and sizes the PSP firmware writes).
// MIT.
#pragma once

#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace gt::hle::savedata {

struct SfoInfo {
    std::string title;           // TITLE
    std::string savedata_title;  // SAVEDATA_TITLE
    std::string detail;          // SAVEDATA_DETAIL
    std::uint32_t parental_level = 0;
    std::string directory;       // SAVEDATA_DIRECTORY
    std::string data_file;       // SAVEDATA_FILE_LIST: the one data file
};

std::vector<std::uint8_t> build_sfo(const SfoInfo &info);

// The string under a key of a PARAM.SFO, without its terminator; empty when the file or the key is not there.
std::string sfo_string(std::span<const std::uint8_t> sfo, std::string_view key);

}  // namespace gt::hle::savedata
