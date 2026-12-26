// Replays hardware-captured VFPU conversion, constant and scalar FPU cases
// (work/hw/vfpu/conv_fpu_hw.txt and fpu_flags_hw.txt).
#include "fpu_ops.hpp"
#include "vfpu.hpp"

#include <array>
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

std::uint32_t rd32(const unsigned char *m, std::uint32_t a) {
    a &= 0x1ffu;
    unsigned char b[4] = {m[a], m[(a + 1u) & 0x1ffu], m[(a + 2u) & 0x1ffu],
                          m[(a + 3u) & 0x1ffu]};
    return static_cast<std::uint32_t>(b[0]) | (static_cast<std::uint32_t>(b[1]) << 8u) |
           (static_cast<std::uint32_t>(b[2]) << 16u) |
           (static_cast<std::uint32_t>(b[3]) << 24u);
}

void wr32(unsigned char *m, std::uint32_t a, std::uint32_t v) {
    a &= 0x1ffu;
    for (int i = 0; i < 4; ++i) m[(a + static_cast<std::uint32_t>(i)) & 0x1ffu] =
        static_cast<unsigned char>(v >> (8u * static_cast<unsigned>(i)));
}

struct Hw {
    std::array<std::uint32_t, 32> fpr{};
    std::uint32_t fcsr = 0u;
    std::vector<unsigned char> mem;
};

bool load_hw(const char *path, std::map<std::string, Hw> &hw) {
    std::ifstream hf(path);
    if (!hf) {
        std::perror(path);
        return false;
    }
    std::string line;
    while (std::getline(hf, line)) {
        if (line.rfind("END ", 0) != 0) continue;
        const std::size_t p = line.find(':', 4);
        if (p == std::string::npos) continue;
        const std::string id = line.substr(4, p - 4);
        const auto f = split(line.substr(p + 1), ':');
        if (f.size() < 6) continue;
        Hw h;
        const auto fprs = split(f[1], ',');
        if (fprs.empty() || fprs.size() > 32) return false;
        for (std::size_t i = 0; i < fprs.size(); ++i)
            h.fpr[i] =
                static_cast<std::uint32_t>(std::strtoul(fprs[i].c_str(), nullptr, 16));
        h.fcsr = static_cast<std::uint32_t>(std::strtoul(f[4].c_str(), nullptr, 16));
        const std::string &hex = f[5];
        if (hex.size() < 1024) return false;
        h.mem.resize(512);
        for (int i = 0; i < 512; ++i) {
            const char b[3] = {hex[static_cast<std::size_t>(2 * i)],
                               hex[static_cast<std::size_t>(2 * i + 1)], 0};
            h.mem[static_cast<std::size_t>(i)] =
                static_cast<unsigned char>(std::strtoul(b, nullptr, 16));
        }
        hw[id] = h;
    }
    return true;
}

bool run_case(const std::string &line, const std::map<std::string, Hw> &hw,
              std::size_t &total, int &bad) {
    if (line.empty() || line[0] == '#') return true;
    const auto f = split(line, ':');
    if (f.size() < 10) return true;
    const std::string id = f[0];
    const int nw = std::atoi(f[2].c_str());
    std::vector<std::uint32_t> words;
    for (const auto &t : split(f[9], ','))
        if (!t.empty())
            words.push_back(static_cast<std::uint32_t>(std::strtoul(t.c_str(), nullptr, 16)));
    if (static_cast<int>(words.size()) != nw) {
        std::printf("BADWORDS %s\n", id.c_str());
        ++bad;
        return false;
    }
    const auto it = hw.find(id);
    if (it == hw.end()) {
        std::printf("NOHW %s\n", id.c_str());
        ++bad;
        return false;
    }

    std::array<unsigned char, 512> mem{};
    for (int i = 0; i < 512; ++i) mem[static_cast<std::size_t>(i)] =
        static_cast<unsigned char>(i * 37 + 11);
    const std::string &mh = f[8];
    if (mh != "-" && !mh.empty()) {
        for (std::size_t i = 0; i + 1 < mh.size() && i / 2 < mem.size(); i += 2) {
            const char b[3] = {mh[i], mh[i + 1], 0};
            mem[i / 2] = static_cast<unsigned char>(std::strtoul(b, nullptr, 16));
        }
    }

    std::array<std::uint32_t, 32> fpr{};
    const auto init_fprs = split(f[4], ',');
    if (init_fprs.size() == 32)
        for (int i = 0; i < 32; ++i)
            fpr[static_cast<std::size_t>(i)] =
                static_cast<std::uint32_t>(std::strtoul(init_fprs[static_cast<std::size_t>(i)].c_str(),
                                                        nullptr, 16));
    std::uint32_t fcr31 = static_cast<std::uint32_t>(std::strtoul(f[7].c_str(), nullptr, 0));

    State s;
    init_state(s);
    for (auto &r : s.reg) r = 0u;

    for (const std::uint32_t w : words) {
        const std::uint32_t prime = w >> 26u;
        if (prime == 0x36u || prime == 0x3Eu || prime == 0x32u || prime == 0x3Au) {
            const int base = static_cast<int>((w >> 21u) & 31u);
            const int imm = static_cast<std::int16_t>(w & 0xFFFFu);
            const std::uint32_t addr =
                static_cast<std::uint32_t>((base == 16 ? 0 : base == 17 ? 256 : 0) + imm);
            const std::uint32_t field = ((w >> 16u) & 0x1Fu) | ((w & 1u) << 5u);
            if (prime == 0x36u || prime == 0x3Eu) {
                for (std::uint32_t i = 0; i < 4u; ++i) {
                    const std::uint32_t idx = vector_lane_index(field, 4u, i);
                    if (prime == 0x36u)
                        s.reg[idx] = rd32(mem.data(), addr + 4u * i);
                    else
                        wr32(mem.data(), addr + 4u * i, s.reg[idx]);
                }
            } else {
                const std::uint32_t idx = scalar_index(field);
                if (prime == 0x32u)
                    s.reg[idx] = rd32(mem.data(), addr);
                else
                    wr32(mem.data(), addr, s.reg[idx]);
            }
            continue;
        }
        if (prime == 0x11u) {
            const std::uint32_t fmt = (w >> 21u) & 0x1Fu;
            const std::uint32_t ft = (w >> 16u) & 0x1Fu;
            const std::uint32_t fs = (w >> 11u) & 0x1Fu;
            const std::uint32_t fd = (w >> 6u) & 0x1Fu;
            const std::uint32_t funct = w & 0x3Fu;
            if (fmt == 16u) {
                switch (funct) {
                case 0: fpr[fd] = fpu_add_bits_fcr(fpr[fs], fpr[ft], fcr31); break;
                case 1: fpr[fd] = fpu_sub_bits_fcr(fpr[fs], fpr[ft], fcr31); break;
                case 2: fpr[fd] = fpu_mul_bits_fcr(fpr[fs], fpr[ft], fcr31); break;
                case 3: fpr[fd] = fpu_div_bits_fcr(fpr[fs], fpr[ft], fcr31); break;
                case 4: fpr[fd] = fpu_sqrt_bits_fcr(fpr[fs], fcr31); break;
                case 5: fpr[fd] = fpu_abs_bits_fcr(fpr[fs], fcr31); break;
                case 6: fpr[fd] = fpu_mov_bits(fpr[fs]); break;
                case 7: fpr[fd] = fpu_neg_bits_fcr(fpr[fs], fcr31); break;
                case 12: fpr[fd] = fpu_round_w_bits_fcr(fpr[fs], fcr31); break;
                case 13: fpr[fd] = fpu_trunc_w_bits_fcr(fpr[fs], fcr31); break;
                case 14: fpr[fd] = fpu_ceil_w_bits_fcr(fpr[fs], fcr31); break;
                case 15: fpr[fd] = fpu_floor_w_bits_fcr(fpr[fs], fcr31); break;
                case 36: fpr[fd] = fpu_cvt_w_bits_fcr(fpr[fs], fcr31); break;
                default: break;
                }
            } else if (fmt == 20u && funct == 32u) {
                fpr[fd] = fpu_cvt_s_w_bits_fcr(fpr[fs], fcr31);
            }
            continue;
        }
        execute_register(s.reg, s.ctrl, w);
    }

    const Hw &want = it->second;
    int errs = 0;
    for (int i = 0; i < 512; ++i)
        if (mem[static_cast<std::size_t>(i)] != want.mem[static_cast<std::size_t>(i)]) {
            if (errs < 4)
                std::printf("%s mem[%d] got %02x want %02x\n", id.c_str(), i,
                            mem[static_cast<std::size_t>(i)],
                            want.mem[static_cast<std::size_t>(i)]);
            ++errs;
        }
    for (std::size_t i = 0; i < 32u; ++i)
        if (fpr[i] != want.fpr[i]) {
            if (errs < 4)
                std::printf("%s fpr[%zu] got %08x want %08x\n", id.c_str(), i, fpr[i],
                            want.fpr[i]);
            ++errs;
        }
    if (fcr31 != want.fcsr) {
        if (errs < 4)
            std::printf("%s fcsr got %08x want %08x\n", id.c_str(), fcr31, want.fcsr);
        ++errs;
    }
    ++total;
    if (errs != 0) {
        ++bad;
        std::printf("FAIL %s (%d field mismatches)\n", id.c_str(), errs);
    } else {
        std::printf("PASS %s\n", id.c_str());
    }
    return errs == 0;
}

} // namespace

int main() {
    std::map<std::string, Hw> hw;
    if (!load_hw(GT_REPO_ROOT "/work/hw/vfpu/conv_fpu_hw.txt", hw)) return 2;
    if (!load_hw(GT_REPO_ROOT "/work/hw/vfpu/fpu_flags_hw.txt", hw)) return 2;
    std::size_t total = 0;
    int bad = 0;
    const char *case_files[] = {
        GT_REPO_ROOT "/tools/hw/vfpu/cases/conv_fpu.txt",
        GT_REPO_ROOT "/tools/hw/vfpu/cases/fpu_flags.txt",
    };
    for (const char *path : case_files) {
        std::ifstream cf(path);
        if (!cf) {
            std::perror(path);
            return 2;
        }
        std::string line;
        while (std::getline(cf, line)) run_case(line, hw, total, bad);
    }
    std::printf("conv/fpu/flags checks: %zu total, %d failed\n", total, bad);
    return bad == 0 ? 0 : 1;
}
