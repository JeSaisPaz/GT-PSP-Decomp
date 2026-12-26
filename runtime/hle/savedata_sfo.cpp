#include "hle/savedata_sfo.hpp"

#include <algorithm>

namespace gt::hle::savedata {
namespace {
struct Entry {
    const char *key;
    std::uint16_t type;  // 0x0004 raw bytes, 0x0204 string, 0x0404 u32
    std::uint32_t max;
    std::string value;
};
void put16(std::vector<std::uint8_t> &out, std::size_t at, std::uint32_t v) {
    out[at] = static_cast<std::uint8_t>(v);
    out[at + 1u] = static_cast<std::uint8_t>(v >> 8u);
}
void put32(std::vector<std::uint8_t> &out, std::size_t at, std::uint32_t v) {
    put16(out, at, v);
    put16(out, at + 2u, v >> 16u);
}
}  // namespace

std::string sfo_string(std::span<const std::uint8_t> sfo, std::string_view key) {
    const auto le = [&](std::size_t at, int bytes) -> std::uint32_t {
        std::uint32_t v = 0;
        for (int i = 0; i < bytes && at + static_cast<std::size_t>(i) < sfo.size(); ++i)
            v |= static_cast<std::uint32_t>(sfo[at + static_cast<std::size_t>(i)]) << (8 * i);
        return v;
    };
    if (sfo.size() < 20u || le(0, 4) != 0x46535000u) return {};
    const std::size_t keys = le(8, 4), data = le(12, 4);
    for (std::uint32_t i = 0, count = le(16, 4); i < count && 20u + (i + 1u) * 16u <= sfo.size(); ++i) {
        const std::size_t row = 20u + i * 16u, name = keys + le(row, 2);
        if (name + key.size() >= sfo.size() || sfo[name + key.size()] != 0u ||
            std::string_view(reinterpret_cast<const char *>(sfo.data()) + name, key.size()) != key)
            continue;
        const std::size_t at = data + le(row + 12u, 4), size = le(row + 4u, 4);
        if (at > sfo.size() || size > sfo.size() - at) return {};
        std::string value(reinterpret_cast<const char *>(sfo.data()) + at, size);
        return value.substr(0, value.find('\0'));
    }
    return {};
}

std::vector<std::uint8_t> build_sfo(const SfoInfo &info) {
    const auto text = [](const std::string &s, std::uint32_t max) {
        return s.substr(0, max - 1u) + '\0';
    };
    std::string level(4, '\0');
    level[0] = static_cast<char>(info.parental_level);
    // shortcut: SAVEDATA_PARAMS stays zero (file stored unencrypted, no firmware hashes); a real PSP
    // rejects such a save, so exporting to a PSP needs the mode-5 cipher and its MACs.
    const Entry entries[] = {
        {"CATEGORY", 0x0204, 4u, text("MS", 4u)},
        {"PARENTAL_LEVEL", 0x0404, 4u, level},
        {"SAVEDATA_DETAIL", 0x0204, 0x400u, text(info.detail, 0x400u)},
        {"SAVEDATA_DIRECTORY", 0x0204, 0x40u, text(info.directory, 0x40u)},
        {"SAVEDATA_FILE_LIST", 0x0004, 0xC60u, info.data_file.substr(0, 13u)},
        {"SAVEDATA_PARAMS", 0x0004, 0x80u, {}},
        {"SAVEDATA_TITLE", 0x0204, 0x80u, text(info.savedata_title, 0x80u)},
        {"TITLE", 0x0204, 0x80u, text(info.title, 0x80u)},
    };
    constexpr std::uint32_t kCount = static_cast<std::uint32_t>(std::size(entries));
    std::string keys;
    std::uint32_t data_size = 0;
    for (const Entry &e : entries) {
        keys += std::string(e.key) + '\0';
        data_size += e.max;
    }
    keys.resize((keys.size() + 3u) & ~std::size_t{3u});
    const std::uint32_t key_table = 20u + kCount * 16u;
    const std::uint32_t data_table = key_table + static_cast<std::uint32_t>(keys.size());

    std::vector<std::uint8_t> out(data_table + data_size, 0u);
    out[1] = 'P', out[2] = 'S', out[3] = 'F';
    put32(out, 4u, 0x101u);
    put32(out, 8u, key_table);
    put32(out, 12u, data_table);
    put32(out, 16u, kCount);
    std::copy(keys.begin(), keys.end(), out.begin() + key_table);
    std::uint32_t key_at = 0, data_at = 0, row = 20u;
    for (const Entry &e : entries) {
        const bool raw = e.type == 0x0004;
        put16(out, row, key_at);
        put16(out, row + 2u, e.type);
        put32(out, row + 4u, raw ? e.max : static_cast<std::uint32_t>(e.value.size()));
        put32(out, row + 8u, e.max);
        put32(out, row + 12u, data_at);
        std::copy(e.value.begin(), e.value.end(), out.begin() + data_table + data_at);
        key_at += static_cast<std::uint32_t>(std::string_view(e.key).size()) + 1u;
        data_at += e.max;
        row += 16u;
    }
    return out;
}

}  // namespace gt::hle::savedata
