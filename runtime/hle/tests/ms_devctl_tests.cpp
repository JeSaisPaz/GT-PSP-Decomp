// The size query follows the pointer in its argument, and the free bytes GT derives from the answer are
// enough for its data install (1005 MB). Bad arguments write nothing.
#include "hle/ms_devctl.hpp"

#include <cstdio>
#include <map>

#define CHECK(x) do { if (!(x)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

struct Memory {
    std::map<std::uint32_t, std::uint32_t> words;
    bool contains(std::uint32_t at, std::size_t len) const { return at >= 0x1000u && at + len <= 0x2000u; }
    std::uint32_t load32(std::uint32_t at) { return words[at]; }
    void store32(std::uint32_t at, std::uint32_t v) { words[at] = v; }
};

int main() {
    Memory m;
    m.words[0x1000u] = 0x1100u;
    CHECK(gt::hle::ms_size_devctl(m, 0x1000u, 4u) == 0u);
    const std::uint64_t free_bytes = std::uint64_t{m.words[0x1104u]} * m.words[0x110cu] * m.words[0x1110u];
    CHECK(free_bytes >= 1005ull << 20 && free_bytes < 1ull << 31);
    CHECK(m.words[0x1104u] <= m.words[0x1100u]);

    m.words = {{0x1000u, 0x1ff0u}}; // the five words would run past the end
    CHECK(gt::hle::ms_size_devctl(m, 0x1000u, 4u) != 0u);
    CHECK(gt::hle::ms_size_devctl(m, 0u, 4u) != 0u);
    CHECK(gt::hle::ms_size_devctl(m, 0x1000u, 3u) != 0u);
    CHECK(m.words.size() == 1u);
    std::puts("ms_devctl_tests: ok");
}
