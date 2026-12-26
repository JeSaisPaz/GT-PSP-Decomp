// build_sfo must produce the container the PSP firmware writes: same keys, order, types and sizes as a
// real save (4912 bytes), parsed here independently of the builder.
#include "hle/savedata_crypto.hpp"
#include "hle/savedata_sfo.hpp"

#include <cstdio>
#include <cstring>
#include <map>

#define CHECK(x) do { if (!(x)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

int main() {
    gt::hle::savedata::SfoInfo info;
    info.title = "Gran Turismo\xc2\xae";
    info.savedata_title = std::string(200, 'x');  // longer than its field: truncated, still terminated
    info.detail = "- ";
    info.parental_level = 2;
    info.directory = "UCES01245-GAMEDAT";
    info.data_file = "GAME.DAT";
    const auto sfo = gt::hle::savedata::build_sfo(info);
    CHECK(sfo.size() == 4912u);
    CHECK(std::memcmp(sfo.data(), "\0PSF\1\1\0\0", 8) == 0);
    const auto u16 = [&](std::size_t at) { return sfo[at] | sfo[at + 1u] << 8; };
    const auto u32 = [&](std::size_t at) { return static_cast<std::uint32_t>(u16(at) | u16(at + 2u) << 16); };
    CHECK(u32(8) == 148u && u32(12) == 264u && u32(16) == 8u);
    std::map<std::string, std::string> v;
    for (std::uint32_t i = 0; i < u32(16); ++i) {
        const std::size_t row = 20u + 16u * i;
        CHECK(u32(row + 4u) <= u32(row + 8u) && u32(12) + u32(row + 12u) + u32(row + 8u) <= sfo.size());
        const char *key = reinterpret_cast<const char *>(sfo.data()) + u32(8) + u16(row);
        v[key].assign(reinterpret_cast<const char *>(sfo.data()) + u32(12) + u32(row + 12u), u32(row + 4u));
    }
    CHECK(v["CATEGORY"] == std::string("MS\0", 3));
    CHECK(v["PARENTAL_LEVEL"] == std::string("\2\0\0\0", 4));
    CHECK(v["SAVEDATA_DIRECTORY"] == info.directory + '\0');
    CHECK(v["SAVEDATA_TITLE"] == std::string(127, 'x') + '\0');
    CHECK(v["TITLE"] == info.title + '\0');
    CHECK(v["SAVEDATA_FILE_LIST"].size() == 3168u && v["SAVEDATA_FILE_LIST"].starts_with(info.data_file + '\0'));
    CHECK(!gt::hle::savedata::sfo_encrypted(sfo));  // the loader must take the file as plaintext
    CHECK(gt::hle::savedata::sfo_string(sfo, "TITLE") == info.title);
    CHECK(gt::hle::savedata::sfo_string(sfo, "SAVEDATA_DETAIL") == info.detail);
    CHECK(gt::hle::savedata::sfo_string(sfo, "SAVEDATA").empty());
    CHECK(gt::hle::savedata::sfo_string(std::span(sfo).first(100), "TITLE").empty());  // cut off
    std::puts("savedata_sfo_tests: ok");
}
