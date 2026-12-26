// Replays the exhaustive PSP mantissa sweeps in work/hw/vfpu bit for bit.
#include "vfpu.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>

#ifndef GT_REPO_ROOT
#define GT_REPO_ROOT "."
#endif

namespace {

using Bits = std::uint32_t;

std::vector<Bits> load_sweep(const char *name) {
    const char *root = std::getenv("GT_PSP_DATA");
    if (!root) root = GT_REPO_ROOT "/work/hw/vfpu";
    char path[1024];
    std::snprintf(path, sizeof(path), "%s/%s", root, name);
    std::FILE *f = std::fopen(path, "rb");
    if (!f) {
        std::fprintf(stderr, "missing PSP sweep %s\n", path);
        std::exit(2);
    }
    std::vector<Bits> data(1u << 23);
    const std::size_t got = std::fread(data.data(), sizeof(Bits), data.size(), f);
    std::fclose(f);
    if (got != data.size()) {
        std::fprintf(stderr, "short PSP sweep %s (%zu words)\n", path, got);
        std::exit(2);
    }
    return data;
}

bool check(const char *name, const char *sweep_name, Bits (*fn)(Bits), Bits base) {
    const std::vector<Bits> expected = load_sweep(sweep_name);
    std::size_t bad = 0;
    std::uint32_t first = 0;
    for (std::size_t i = 0; i < expected.size(); ++i) {
        const Bits out = fn(base | static_cast<Bits>(i));
        if (out != expected[i]) {
            if (bad == 0) first = static_cast<std::uint32_t>(i);
            ++bad;
        }
    }
    if (bad != 0) {
        std::fprintf(stderr, "FAIL %s: %zu/%zu mismatches, first m=0x%06x got %08x want %08x\n",
                     name, bad, expected.size(), first, fn(base | first), expected[first]);
        return false;
    }
    std::printf("PASS %s: %zu words\n", name, expected.size());
    return true;
}

std::vector<Bits> load_extra(const char *name) {
    const char *root = std::getenv("GT_PSP_DATA");
    if (!root) root = GT_REPO_ROOT "/work/hw/vfpu";
    char path[1024];
    std::snprintf(path, sizeof(path), "%s/%s", root, name);
    std::FILE *f = std::fopen(path, "rb");
    if (!f) {
        std::fprintf(stderr, "missing PSP extra probe %s\n", path);
        std::exit(2);
    }
    std::fseek(f, 0, SEEK_END);
    const long len = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    std::vector<Bits> data(static_cast<std::size_t>(len) / 4u);
    if (std::fread(data.data(), 4u, data.size(), f) != data.size()) {
        std::fprintf(stderr, "short PSP extra probe %s\n", path);
        std::exit(2);
    }
    std::fclose(f);
    return data;
}

struct ExtraSpecials {
    static constexpr Bits values[28] = {
        0x7FC00000u, 0x7F800001u, 0x7F800123u, 0xFFC00000u, 0xFF800001u, 0xFF800123u,
        0x7F800000u, 0xFF800000u, 0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u,
        0x007FFFFFu, 0x807FFFFFu, 0x00800000u, 0x80800000u, 0x3F800000u, 0xBF800000u,
        0x3F000000u, 0xBF000000u, 0x40000000u, 0xC0000000u, 0x7F7FFFFFu, 0xFF7FFFFFu,
        0x3FC00000u, 0x40200000u, 0x4B000000u, 0xCF000000u,
    };
    static constexpr Bits exps[20] = {
        0u, 1u, 2u, 63u, 100u, 104u, 120u, 126u, 127u, 128u,
        129u, 130u, 133u, 134u, 150u, 200u, 252u, 253u, 254u, 255u,
    };
    static constexpr Bits mants[10] = {
        0u, 1u, 2u, 3u, 0x000100u, 0x123456u, 0x2AAAAAu, 0x400000u, 0x555555u, 0x7FFFFFu,
    };
};

Bits extra_unary(int op, Bits x) {
    switch (op) {
    case 0: return gt_vfpu::vrcp_bits(x);
    case 1: return gt_vfpu::vrsq_bits(x);
    case 2: return gt_vfpu::vsqrt_bits(x);
    case 3: return gt_vfpu::vexp2_bits(x);
    case 4: return gt_vfpu::vlog2_bits(x);
    case 5: return gt_vfpu::vsin_bits(x);
    case 6: return gt_vfpu::vcos_bits(x);
    case 7: return gt_vfpu::vrcp_bits(x) ^ 0x80000000u;
    case 8: return gt_vfpu::vsin_bits(x) ^ 0x80000000u;
    default: return gt_vfpu::vexp2_bits(x ^ 0x80000000u);
    }
}

bool check_extra_probes() {
    const std::vector<Bits> s0 = load_extra("extra_s0.bin");
    const std::vector<Bits> s1 = load_extra("extra_s1.bin");
    const std::vector<Bits> s2 = load_extra("extra_s2.bin");
    std::size_t bad = 0;
    std::size_t total = 0;
    std::size_t pos = 3;
    for (int op = 0; op < 10; ++op)
        for (int j = 0; j < 28; ++j) {
            const Bits want = s0.at(pos++);
            const Bits got = extra_unary(op, ExtraSpecials::values[j]);
            ++total;
            if (got != want) {
                if (bad < 5)
                    std::fprintf(stderr, "FAIL extra_s0 op%d in=%08x got=%08x want=%08x\n",
                                 op, ExtraSpecials::values[j], got, want);
                ++bad;
            }
        }
    pos = 4;
    for (int op = 0; op < 10; ++op)
        for (int e = 0; e < 20; ++e)
            for (Bits sign = 0; sign < 2u; ++sign)
                for (int m = 0; m < 10; ++m) {
                    const Bits in = (sign << 31u) | (ExtraSpecials::exps[e] << 23u) |
                                    ExtraSpecials::mants[m];
                    const Bits want = s1.at(pos++);
                    const Bits got = extra_unary(op, in);
                    ++total;
                    if (got != want) {
                        if (bad < 5)
                            std::fprintf(stderr, "FAIL extra_s1 op%d in=%08x got=%08x want=%08x\n",
                                         op, in, got, want);
                        ++bad;
                    }
                }
    pos = 3;
    for (int op = 0; op < 4; ++op)
        for (int a = 0; a < 28; ++a)
            for (int b = 0; b < 28; ++b) {
                const Bits want = s2.at(pos++);
                Bits got;
                if (op == 0) got = gt_vfpu::vadd_bits(ExtraSpecials::values[a], ExtraSpecials::values[b]);
                else if (op == 1) got = gt_vfpu::vsub_bits(ExtraSpecials::values[a], ExtraSpecials::values[b]);
                else if (op == 2) got = gt_vfpu::vmul_bits(ExtraSpecials::values[a], ExtraSpecials::values[b]);
                else got = gt_vfpu::vdiv_bits(ExtraSpecials::values[a], ExtraSpecials::values[b]);
                ++total;
                if (got != want) {
                    if (bad < 5)
                        std::fprintf(stderr, "FAIL extra_s2 op%d a=%08x b=%08x got=%08x want=%08x\n",
                                     op, ExtraSpecials::values[a], ExtraSpecials::values[b], got, want);
                    ++bad;
                }
            }
    if (bad != 0) {
        std::fprintf(stderr, "FAIL extra probes: %zu/%zu mismatches\n", bad, total);
        return false;
    }
    std::printf("PASS extra probes: %zu words\n", total);
    return true;
}

bool check_sincos_pair() {
    const std::vector<Bits> sin_data = load_sweep("sin127_full.bin");
    const std::vector<Bits> cos_data = load_sweep("cos127_full.bin");
    std::size_t bad = 0;
    for (std::size_t i = 0; i < sin_data.size(); i += 4096) {
        Bits s = 0, c = 0;
        gt_vfpu::vsincos_bits(0x3F800000u | static_cast<Bits>(i), s, c);
        if (s != sin_data[i] || c != cos_data[i]) ++bad;
    }
    if (bad != 0) {
        std::fprintf(stderr, "FAIL vsincos_bits sample: %zu mismatches\n", bad);
        return false;
    }
    std::printf("PASS vsincos_bits: %zu sampled words\n", (sin_data.size() + 4095) / 4096);
    return true;
}

} // namespace

int main() {
    bool ok = true;
    ok &= check("vrcp exp127", "rcp127_full.bin", &gt_vfpu::vrcp_bits, 0x3F800000u);
    ok &= check("vsqrt exp127", "sqrt127_full.bin", &gt_vfpu::vsqrt_bits, 0x3F800000u);
    ok &= check("vsqrt exp128", "sqrt128_full.bin", &gt_vfpu::vsqrt_bits, 0x40000000u);
    ok &= check("vrsq exp127", "rsq127_full.bin", &gt_vfpu::vrsq_bits, 0x3F800000u);
    ok &= check("vrsq exp128", "rsq128_full.bin", &gt_vfpu::vrsq_bits, 0x40000000u);
    ok &= check("vexp2 pos exp127", "exp2pos127_full.bin", &gt_vfpu::vexp2_bits, 0x3F800000u);
    ok &= check("vexp2 neg exp127", "exp2neg127_full.bin", &gt_vfpu::vexp2_bits, 0xBF800000u);
    ok &= check("vlog2 exp127", "log2127_full.bin", &gt_vfpu::vlog2_bits, 0x3F800000u);
    ok &= check("vsin exp127", "sin127_full.bin", &gt_vfpu::vsin_bits, 0x3F800000u);
    ok &= check("vcos exp127", "cos127_full.bin", &gt_vfpu::vcos_bits, 0x3F800000u);
    ok &= check_sincos_pair();
    ok &= check_extra_probes();
    return ok ? 0 : 1;
}
