// Replays the EBOOT-game-usage VFPU coverage suite captured on hardware:
// game-used vpfxs/vpfxt/vpfxd encodings, conversion opcodes, vfad, ordinary
// scalar lv.s/sv.s register encoding and svl/svr partial-store lowering.
#include "vfpu.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <string>
#include <vector>

#ifndef GT_REPO_ROOT
#define GT_REPO_ROOT "."
#endif

using namespace gt_vfpu;

namespace {

std::uint32_t rd32(const unsigned char *m, std::uint32_t a) {
    a &= 0x1ffu;
    const unsigned char b[4] = {m[a], m[(a + 1u) & 0x1ffu], m[(a + 2u) & 0x1ffu],
                                m[(a + 3u) & 0x1ffu]};
    return static_cast<std::uint32_t>(b[0]) | (static_cast<std::uint32_t>(b[1]) << 8u) |
           (static_cast<std::uint32_t>(b[2]) << 16u) |
           (static_cast<std::uint32_t>(b[3]) << 24u);
}

void wr32(unsigned char *m, std::uint32_t a, std::uint32_t v) {
    a &= 0x1ffu;
    for (int i = 0; i < 4; ++i)
        m[(a + static_cast<std::uint32_t>(i)) & 0x1ffu] =
            static_cast<unsigned char>(v >> (8u * static_cast<unsigned>(i)));
}

std::vector<std::string> split(const std::string &s, char sep) {
    std::vector<std::string> f;
    std::size_t st = 0;
    while (true) {
        const std::size_t q = s.find(sep, st);
        if (q == std::string::npos) {
            f.push_back(s.substr(st));
            break;
        }
        f.push_back(s.substr(st, q - st));
        st = q + 1;
    }
    return f;
}

std::uint32_t base_addr(std::uint32_t base) {
    if (base == 16u) return 0u;
    if (base == 17u) return 256u;
    return 0u;
}

void step_vfpu_memory(State &s, unsigned char *mem, std::uint32_t w) {
    const std::uint32_t prime = w >> 26u;
    const std::uint32_t base = (w >> 21u) & 31u;
    const std::int32_t off = static_cast<std::int16_t>(w & 0xfffcu);
    const std::uint32_t addr = base_addr(base) + static_cast<std::uint32_t>(off);
    if (prime == 0x32u || prime == 0x3au) {
        const std::uint32_t field = ((w >> 16u) & 0x1fu) | ((w & 3u) << 5u);
        if (prime == 0x32u) s.reg[scalar_index(field)] = rd32(mem, addr);
        else wr32(mem, addr, s.reg[scalar_index(field)]);
        return;
    }
    if (prime == 0x36u || prime == 0x3eu) {
        const std::uint32_t field = ((w >> 16u) & 0x1fu) | ((w & 1u) << 5u);
        for (std::uint32_t lane = 0u; lane < 4u; ++lane) {
            const std::uint32_t k = vector_lane_index(field, 4u, lane);
            if (prime == 0x36u) s.reg[k] = rd32(mem, addr + 4u * lane);
            else wr32(mem, addr + 4u * lane, s.reg[k]);
        }
        return;
    }
    // Partial vector load/store: mirrored from patch 0100's emit_vfpu_memory.
    const bool right = ((w >> 1u) & 1u) != 0u;
    const bool store = (prime == 0x3du);
    const std::uint32_t field = ((w >> 16u) & 0x1fu) | ((w & 1u) << 5u);
    const std::uint32_t aligned = addr & ~3u;
    const std::uint32_t wpos = (aligned >> 2u) & 3u;
    if (!store) {
        if (!right)
            for (std::uint32_t i = 0u; i <= wpos; ++i)
                s.reg[vector_lane_index(field, 4u, 3u - i)] =
                    rd32(mem, aligned - 4u * i);
        else
            for (std::uint32_t i = 0u; i <= 3u - wpos; ++i)
                s.reg[vector_lane_index(field, 4u, i)] =
                    rd32(mem, aligned + 4u * i);
    } else {
        if (!right)
            for (std::uint32_t i = 0u; i <= wpos; ++i)
                wr32(mem, aligned - 4u * i,
                     s.reg[vector_lane_index(field, 4u, 3u - i)]);
        else
            for (std::uint32_t i = 0u; i <= 3u - wpos; ++i)
                wr32(mem, aligned + 4u * i,
                     s.reg[vector_lane_index(field, 4u, i)]);
    }
}

} // namespace

int main() {
    std::ifstream hf(GT_REPO_ROOT "/work/hw/vfpu/vfpu_cov_hw.txt");
    if (!hf) {
        std::perror(GT_REPO_ROOT "/work/hw/vfpu/vfpu_cov_hw.txt");
        return 2;
    }
    std::map<std::string, std::vector<unsigned char>> hw;
    std::string line;
    while (std::getline(hf, line)) {
        if (line.rfind("END ", 0) != 0) continue;
        const std::size_t p = line.find(':', 4);
        if (p == std::string::npos) continue;
        const std::string id = line.substr(4, p - 4);
        const auto f = split(line.substr(p + 1), ':');
        if (f.size() < 6) continue;
        const std::string &hex = f[5];
        if (hex.size() < 1024) continue;
        std::vector<unsigned char> m(512);
        for (int i = 0; i < 512; ++i) {
            const char b[3] = {hex[static_cast<std::size_t>(2 * i)],
                               hex[static_cast<std::size_t>(2 * i + 1)], 0};
            m[static_cast<std::size_t>(i)] =
                static_cast<unsigned char>(std::strtoul(b, nullptr, 16));
        }
        hw[id] = m;
    }
    std::ifstream cf(GT_REPO_ROOT "/tools/hw/vfpu/cases/vfpu_cov.txt");
    if (!cf) {
        std::perror(GT_REPO_ROOT "/tools/hw/vfpu/cases/vfpu_cov.txt");
        return 2;
    }
    int bad = 0, total = 0;
    while (std::getline(cf, line)) {
        if (line.empty() || line[0] == '#') continue;
        const auto f = split(line, ':');
        if (f.size() < 10) continue;
        const std::string id = f[0];
        const int nw = std::atoi(f[2].c_str());
        std::vector<std::uint32_t> words;
        for (const auto &t : split(f[9], ','))
            if (!t.empty())
                words.push_back(static_cast<std::uint32_t>(std::strtoul(t.c_str(), nullptr, 16)));
        if (static_cast<int>(words.size()) != nw) {
            std::printf("BADWORDS %s\n", id.c_str());
            ++bad;
            continue;
        }
        const auto it = hw.find(id);
        if (it == hw.end()) {
            std::printf("NOHW %s\n", id.c_str());
            ++bad;
            continue;
        }
        std::vector<unsigned char> mem(512);
        for (std::size_t i = 0; i < 512; ++i)
            mem[i] = static_cast<unsigned char>((i * 37u + 11u) & 0xffu);
        const std::string &mh = f[8];
        if (mh != "-" && !mh.empty()) {
            for (std::size_t i = 0; i + 1 < mh.size() && i / 2 < 512; i += 2) {
                const char b[3] = {mh[i], mh[i + 1], 0};
                mem[i / 2] = static_cast<unsigned char>(std::strtoul(b, nullptr, 16));
            }
        }
        State s;
        init_state(s);
        for (auto &r : s.reg) r = 0u;
        for (const std::uint32_t w : words) {
            const std::uint32_t prime = w >> 26u;
            if (prime == 0x32u || prime == 0x3au || prime == 0x36u ||
                prime == 0x3eu || prime == 0x35u || prime == 0x3du) {
                step_vfpu_memory(s, mem.data(), w);
            } else {
                execute_register(s.reg, s.ctrl, w);
            }
        }
        const auto &want = it->second;
        int diffs = 0;
        for (int i = 0; i < 512; ++i)
            if (mem[static_cast<std::size_t>(i)] != want[static_cast<std::size_t>(i)]) {
                if (diffs < 6)
                    std::printf("%s mem[%d] got %02x want %02x\n", id.c_str(), i,
                                mem[static_cast<std::size_t>(i)],
                                want[static_cast<std::size_t>(i)]);
                ++diffs;
            }
        ++total;
        if (diffs) {
            ++bad;
            std::printf("FAIL %s (%d byte diffs)\n", id.c_str(), diffs);
        } else {
            std::printf("PASS %s\n", id.c_str());
        }
    }
    std::printf("vfpu_cov checks: %d total, %d failed\n", total, bad);
    return bad == 0 ? 0 : 1;
}
