#include "../fpu_ops.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>

#ifndef GT_REPO_ROOT
#define GT_REPO_ROOT "."
#endif

using namespace gt_vfpu;

std::uint32_t soft_fpu(int op, std::uint32_t a, std::uint32_t b, std::uint32_t fcr31, std::uint32_t *next); // fpu_soft.cpp

namespace {

struct Reader {
    std::vector<std::uint32_t> w;
    std::size_t i = 0;
    std::uint32_t take() { return w.at(i++); }
};

const std::uint32_t kSpecials[] = {
    0x7FC00000u, 0x7F800001u, 0x7F800123u, 0xFFC00000u, 0xFF800001u, 0xFF800123u,
    0x7F800000u, 0xFF800000u, 0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u,
    0x007FFFFFu, 0x00800000u, 0x80800000u, 0x3F800000u, 0xBF800000u, 0x40000000u,
    0x3F000000u, 0x7F7FFFFFu, 0xFF7FFFFFu,
};

const std::uint32_t kConv[] = {
    0x00000000u, 0x80000000u, 0x3F000000u, 0xBF000000u, 0x3FC00000u,
    0xBFC00000u, 0x40000000u, 0xC0000000u, 0x40200000u, 0xC0200000u,
    0x3F7FFFFFu, 0xBF7FFFFFu, 0x40200001u, 0xC0200001u, 0x4F000000u,
    0xCF000000u, 0x4EFFFFFFu, 0xCEFFFFFFu, 0x4F7FFFFFu, 0xCF7FFFFFu,
    0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F800001u, 0xFFC00000u,
    0x00000001u, 0x80000001u, 0x3F800001u, 0x4B000000u, 0xCB000000u,
};

const std::uint32_t kDen[] = {
    0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u, 0x007FFFFFu,
    0x807FFFFFu, 0x00800000u, 0x80800000u, 0x3F800000u, 0xBF800000u,
    0x3F000000u, 0x40000000u, 0x00000002u, 0x00400000u, 0x3F000000u,
};

const std::uint32_t kInts[] = {
    0x00000000u, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u,
    0x01000001u, 0x01000003u, 0x01000005u, 0x7FFFFF80u, 0x7FFFFF81u,
    0x80000080u, 0x80000081u, 0x00FFFFFFu, 0x01000000u,
};

int g_fail = 0;
int g_total = 0;
void check(const char *sec, std::uint32_t in_a, std::uint32_t in_b,
           std::uint32_t got, std::uint32_t want) {
    ++g_total;
    if (got != want) {
        if (g_fail < 40)
            std::printf("%s a=%08x b=%08x got=%08x want=%08x\n", sec, in_a, in_b, got, want);
        ++g_fail;
    }
}

constexpr std::uint32_t kFcrExcMask = 0x0001F07Cu;
void check_fcr(const char *sec, std::uint32_t in_a, std::uint32_t in_b,
               std::uint32_t got, std::uint32_t want) {
    ++g_total;
    if (((got ^ want) & kFcrExcMask) != 0u) {
        if (g_fail < 40)
            std::printf("%s FCR a=%08x b=%08x got=%08x want=%08x\n", sec, in_a, in_b,
                        got, want);
        ++g_fail;
    }
}

} // namespace

// Host fast paths against the integer implementation: result and exception flags. Exponents are drawn close
// together half of the time, so sums cancel, products and quotients land on the subnormal and overflow
// borders, and ties occur.
void check_host_paths() {
    std::uint64_t s = 0x9E3779B97F4A7C15ull;
    const auto next = [&s] { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return static_cast<std::uint32_t>(s >> 16); };
    static const char *const kOps[] = {"add", "sub", "mul", "div", "cvt.s.w", "sqrt"};
    for (int i = 0; i < 3000000; ++i) {
        std::uint32_t a = next(), b = next();
        const std::uint32_t kind = next();
        if (kind & 1u) b = (b & 0x807FFFFFu) | ((((a >> 23) + (kind >> 8) % 60u - 30u) & 0xFFu) << 23);
        if (kind & 2u) a &= 0xFFFFF000u, b &= 0xFFFFF000u;
        if (kind & 4u) b = (b & 0x807FFFFFu) | (((126u - ((a >> 23) & 0xFFu) + (kind >> 16) % 6u) & 0xFFu) << 23);
        if ((kind & 0x18u) == 0u) b = (a ^ (kind & 0x80000000u)) + (kind >> 5) % 3u;
        const std::uint32_t fcr = (kind >> 20) % 8u == 0u ? (kind >> 24) & 3u : ((kind >> 24) & 1u) << 24;
        for (int op = 0; op < 6; ++op) {
            std::uint32_t want_fcr = 0, got_fcr = 0, got;
            const std::uint32_t want = soft_fpu(op, a, b, fcr, &want_fcr);
            switch (op) {
            case 0: got = fpu_add_bits(a, b, fcr, &got_fcr); break;
            case 1: got = fpu_sub_bits(a, b, fcr, &got_fcr); break;
            case 2: got = fpu_mul_bits(a, b, fcr, &got_fcr); break;
            case 3: got = fpu_div_bits(a, b, fcr, &got_fcr); break;
            case 4: got = gt_fpu_cvt_s_w_bits(a, fcr, &got_fcr); break;
            default: got = fpu_sqrt_bits(a, fcr, &got_fcr); break;
            }
            check(kOps[op], a, b, got, want);
            check(kOps[op], a, b, got_fcr, want_fcr);
        }
    }
}

int main(int argc, char **argv) {
    check_host_paths();
    char default_path[1024];
    const char *root = std::getenv("GT_PSP_DATA");
    if (!root) root = GT_REPO_ROOT "/work/hw/vfpu";
    std::snprintf(default_path, sizeof(default_path), "%s/fpu.bin", root);
    const char *path = argc > 1 ? argv[1] : default_path;
    FILE *f = std::fopen(path, "rb");
    if (!f) {
        std::perror(path);
        return 2;
    }
    std::fseek(f, 0, SEEK_END);
    const long len = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    Reader r;
    r.w.resize(static_cast<std::size_t>(len) / 4u);
    if (std::fread(r.w.data(), 4u, r.w.size(), f) != r.w.size()) return 2;
    std::fclose(f);
    if (r.take() != 0x46505531u) return 2;

    // A: unary ops over specials.
    const int nu = static_cast<int>(r.take());
    const int nspec = static_cast<int>(r.take());
    for (int op = 0; op < nu; ++op) {
        for (int j = 0; j < nspec; ++j) {
            const std::uint32_t x = kSpecials[j];
            const std::uint32_t want = r.take();
            const std::uint32_t want_fs = r.take();
            std::uint32_t got = 0;
            std::uint32_t fcr = 0u;
            switch (op) {
            case 0: got = fpu_abs_bits_fcr(x, fcr); break;
            case 1: got = fpu_neg_bits_fcr(x, fcr); break;
            case 2: got = fpu_mov_bits(x); break;
            case 3: got = fpu_sqrt_bits_fcr(x, fcr); break;
            case 4: got = fpu_round_w_bits_fcr(x, fcr); break;
            case 5: got = fpu_trunc_w_bits_fcr(x, fcr); break;
            case 6: got = fpu_ceil_w_bits_fcr(x, fcr); break;
            case 7: got = fpu_floor_w_bits_fcr(x, fcr); break;
            default: got = fpu_cvt_w_bits_fcr(x, fcr); break;
            }
            check("A", x, 0u, got, want);
            check_fcr("A", x, 0u, fcr, want_fs);
        }
    }

    // B: binary ops over all special pairs.
    const int nb = static_cast<int>(r.take());
    const int nspec_b = static_cast<int>(r.take());
    for (int op = 0; op < nb; ++op) {
        for (int a = 0; a < nspec_b; ++a) {
            for (int b = 0; b < nspec_b; ++b) {
                const std::uint32_t xa = kSpecials[a];
                const std::uint32_t xb = kSpecials[b];
                const std::uint32_t want = r.take();
                const std::uint32_t want_fs = r.take();
                std::uint32_t got = 0;
                std::uint32_t fcr = 0u;
                if (op == 0) got = fpu_add_bits_fcr(xa, xb, fcr);
                else if (op == 1) got = fpu_sub_bits_fcr(xa, xb, fcr);
                else if (op == 2) got = fpu_mul_bits_fcr(xa, xb, fcr);
                else got = fpu_div_bits_fcr(xa, xb, fcr);
                check("B", xa, xb, got, want);
                check_fcr("B", xa, xb, fcr, want_fs);
            }
        }
    }

    // C: conversions over rounding modes.
    const int nrm = static_cast<int>(r.take());
    const int ncop = static_cast<int>(r.take());
    const int nconv = static_cast<int>(r.take());
    for (int rm = 0; rm < nrm; ++rm) {
        for (int op = 0; op < ncop; ++op) {
            for (int j = 0; j < nconv; ++j) {
                const std::uint32_t x = kConv[j];
                const std::uint32_t want = r.take();
                const std::uint32_t want_fs = r.take();
                std::uint32_t got = 0;
                std::uint32_t fcr = static_cast<std::uint32_t>(rm);
                switch (op) {
                case 0: got = fpu_round_w_bits_fcr(x, fcr); break;
                case 1: got = fpu_trunc_w_bits_fcr(x, fcr); break;
                case 2: got = fpu_ceil_w_bits_fcr(x, fcr); break;
                case 3: got = fpu_floor_w_bits_fcr(x, fcr); break;
                default: got = fpu_cvt_w_bits_fcr(x, fcr); break;
                }
                check("C", x, static_cast<std::uint32_t>(rm), got, want);
                check_fcr("C", x, static_cast<std::uint32_t>(rm), fcr, want_fs);
            }
        }
    }

    // D: denormals with FS=0 and FS=1.
    const int nfs = static_cast<int>(r.take());
    const int ndop = static_cast<int>(r.take());
    const int nden = static_cast<int>(r.take());
    (void)r.take();
    for (int fsbit = 0; fsbit < nfs; ++fsbit) {
        const std::uint32_t fcr31 = fsbit ? kFpuFsBit : 0u;
        for (int op = 0; op < ndop; ++op) {
            for (int a = 0; a < nden; ++a) {
                for (int b = 0; b < nden; ++b) {
                    const std::uint32_t want = r.take();
                    const std::uint32_t want_fs = r.take();
                    const std::uint32_t xa = kDen[a];
                    const std::uint32_t xb = kDen[b];
                    std::uint32_t got = 0;
                    std::uint32_t fcr = fcr31;
                    if (op == 0) got = fpu_add_bits_fcr(xa, xb, fcr);
                    else if (op == 1) got = fpu_sub_bits_fcr(xa, xb, fcr);
                    else if (op == 2) got = fpu_mul_bits_fcr(xa, xb, fcr);
                    else got = fpu_div_bits_fcr(xa, xb, fcr);
                    check(fsbit ? "Dfs1" : "Dfs0", xa, xb, got, want);
                    check_fcr(fsbit ? "Dfs1" : "Dfs0", xa, xb, fcr, want_fs);
                }
            }
        }
        for (int j = 0; j < nden; ++j) {
            const std::uint32_t x = kDen[j];
            const std::uint32_t want = r.take();
            const std::uint32_t want_fs = r.take();
            std::uint32_t fcr = fcr31;
            const std::uint32_t got = fpu_sqrt_bits_fcr(x, fcr);
            check(fsbit ? "Dfs1" : "Dfs0", x, 0u, got, want);
            check_fcr(fsbit ? "Dfs1" : "Dfs0", x, 0u, fcr, want_fs);
        }
    }

    // E: random sqrt/div/add/mul sweep at RN.
    const int neop = static_cast<int>(r.take());
    const int necount = static_cast<int>(r.take());
    {
        std::uint32_t seed = 0x12345678u;
        for (int op = 0; op < neop; ++op) {
            for (int i = 0; i < necount; ++i) {
                seed = seed * 1664525u + 1013904223u;
                std::uint32_t m = seed;
                std::uint32_t a = ((m >> 9) & 0x80000000u) | (((m >> 1) & 0xFFu) << 23) | (m & 0x7FFFFFu);
                seed = seed * 1664525u + 1013904223u;
                std::uint32_t n = seed;
                std::uint32_t b = ((n >> 9) & 0x80000000u) | (((n >> 1) & 0xFFu) << 23) | (n & 0x7FFFFFu);
                if (((a >> 23) & 0xFFu) == 0u || ((a >> 23) & 0xFFu) == 0xFFu) a = 0x3F800000u;
                if (((b >> 23) & 0xFFu) == 0u || ((b >> 23) & 0xFFu) == 0xFFu) b = 0x40100000u;
                const std::uint32_t want = r.take();
                const std::uint32_t want_fs = r.take();
                std::uint32_t got = 0;
                std::uint32_t fcr = 0u;
                if (op == 0) got = fpu_sqrt_bits_fcr(a, fcr);
                else if (op == 1) got = fpu_add_bits_fcr(a, b, fcr);
                else if (op == 2) got = fpu_sub_bits_fcr(a, b, fcr);
                else got = fpu_mul_bits_fcr(a, b, fcr);
                check("E", a, b, got, want);
                check_fcr("E", a, b, fcr, want_fs);
            }
        }
    }

    // F: rounding modes on fixed pairs.
    const int nfop = static_cast<int>(r.take());
    const int nfrm = static_cast<int>(r.take());
    const int nfcnt = static_cast<int>(r.take());
    for (int op = 0; op < nfop; ++op) {
        std::uint32_t local = 0x9E3779B9u;
        std::vector<std::uint32_t> fa(nfcnt), fb(nfcnt);
        for (int i = 0; i < nfcnt; ++i) {
            local = local * 1664525u + 1013904223u;
            fa[i] = 0x3F800000u | (local & 0x007FFFFFu);
            local = local * 1664525u + 1013904223u;
            fb[i] = 0x3F800000u | (local & 0x007FFFFFu);
        }
        for (int rm = 0; rm < nfrm; ++rm) {
            for (int i = 0; i < nfcnt; ++i) {
                const std::uint32_t want = r.take();
                const std::uint32_t want_fs = r.take();
                const std::uint32_t fcr31 = static_cast<std::uint32_t>(rm);
                std::uint32_t fcr = fcr31;
                std::uint32_t got = 0;
                if (op == 0) got = fpu_sqrt_bits_fcr(fa[i], fcr);
                else if (op == 1) got = fpu_add_bits_fcr(fa[i], fb[i], fcr);
                else if (op == 2) got = fpu_mul_bits_fcr(fa[i], fb[i], fcr);
                else got = fpu_div_bits_fcr(fa[i], fb[i], fcr);
                check("F", fa[i], fb[i], got, want);
                check_fcr("F", fa[i], fb[i], fcr, want_fs);
            }
        }
    }

    // G: cvt.s.w.
    const int ng = static_cast<int>(r.take());
    for (int i = 0; i < ng; ++i) {
        const std::uint32_t want = r.take();
        const std::uint32_t want_fs = r.take();
        std::uint32_t fcr = 0u;
        const std::uint32_t got = fpu_cvt_s_w_bits_fcr(kInts[i], fcr);
        check("G", kInts[i], 0u, got, want);
        check_fcr("G", kInts[i], 0u, fcr, want_fs);
    }

    std::printf("FPU checks: %d total, %d failed\n", g_total, g_fail);
    return g_fail == 0 ? 0 : 1;
}
