// GT native runtime: the PSP GE's own arithmetic (float24 pipeline and its
// piecewise-linear reciprocals), shared by GeEngine and the software
// reference renderer. MIT licensed; own code. Algorithms: Library answer
// 20261216T163000Z (as modelled by PPSSPP from hardware probes); the two
// reciprocal tables are measured on the owner's PSP (tools/hw/ge, file
// work/hw/ge/recip_tables.txt) and loaded at run time.
#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>

namespace gt::ge {

// float32 with the low 8 mantissa bits cleared (15-bit mantissa, truncation).
inline float f24(float f) {
    uint32_t b;
    std::memcpy(&b, &f, 4);
    b &= 0xFFFFFF00u;
    std::memcpy(&f, &b, 4);
    return f;
}

inline float truncate_to_float(double d, int keep_bits) {
    uint64_t b;
    std::memcpy(&b, &d, 8);
    if (((b >> 52) & 0x7FF) != 0x7FF) b &= ~((uint64_t{1} << (52 - keep_bits)) - 1);
    std::memcpy(&d, &b, 8);
    return static_cast<float>(d);
}
// Exact double product truncated to 15 mantissa bits (the GE multiplier).
inline float product_to_f24(double d) { return truncate_to_float(d, 15); }
// Exact double product truncated to 23 mantissa bits (texture coordinate product).
inline float uv_product(double d) { return truncate_to_float(d, 23); }

// Reciprocal lookup tables (text loaded by load_recip_tables).
struct RecipTableData {
    bool loaded = false;
    int64_t recip_b[128] = {}, recip_m[128] = {};
    int64_t setup_k[256] = {}, setup_m[256] = {};
};
extern RecipTableData g_recip_tables;

// GE reciprocal of a normal float24 (sign carried); at most 17 significant bits.
inline float ge_recip(float w) {
    uint32_t bits;
    std::memcpy(&bits, &w, 4);
    const uint32_t i = (bits >> 8) & 0x7FFFu;
    const int e = static_cast<int>((bits >> 23) & 0xFFu) - 127;
    int64_t q;
    if (g_recip_tables.loaded) {
        const uint32_t seg = i >> 8;
        q = (64 * g_recip_tables.recip_b[seg] + 63 + g_recip_tables.recip_m[seg] * static_cast<int64_t>(i & 255u)) >> 7;
    } else {
        // shortcut: ideal reciprocal until the measured table is loaded (Exactness Ledger EX-39).
        q = (int64_t{1} << 31) / (32768 + i);
    }
    const float v = static_cast<float>(q);
    const int exp2 = -16 - e;
    uint32_t vb;
    std::memcpy(&vb, &v, 4);
    const int ne = static_cast<int>((vb >> 23) & 0xFFu) + exp2;
    float r;
    if (ne > 0 && ne < 255) {
        const uint32_t rb = (vb & 0x807FFFFFu) | (static_cast<uint32_t>(ne) << 23);
        std::memcpy(&r, &rb, 4);
    } else {
        r = std::ldexp(v, exp2);
    }
    return (bits >> 31) ? -r : r;
}

// float24 add without guard bits: the smaller operand is truncated to the
// larger one's float24 precision, the exact sum truncated to float24.
float ge_add_slow(float a, float b);
inline float ge_add(float a, float b) {
    if (a == 0.0f || b == 0.0f) return f24(a + b);
    uint32_t ab, bb;
    std::memcpy(&ab, &a, 4);
    std::memcpy(&bb, &b, 4);
    const uint32_t ae = (ab >> 23) & 0xFFu, be = (bb >> 23) & 0xFFu;
    if (ae == 0 || ae == 255 || be == 0 || be == 255 || (ab & 0xFFu) || (bb & 0xFFu))
        return ge_add_slow(a, b);
    const bool a_big = (ab & 0x7FFFFFFFu) >= (bb & 0x7FFFFFFFu);
    const uint32_t bigb = a_big ? ab : bb, smallb = a_big ? bb : ab;
    const int e_big = static_cast<int>((bigb >> 23) & 0xFFu) - 127;
    const int e_small = static_cast<int>((smallb >> 23) & 0xFFu) - 127;
    const int64_t mb = 0x8000 | static_cast<int64_t>((bigb >> 8) & 0x7FFFu);
    const int64_t ms = 0x8000 | static_cast<int64_t>((smallb >> 8) & 0x7FFFu);
    const int shift = e_big - e_small;
    const int64_t term = shift >= 16 ? 0 : (ms >> shift);
    const int64_t big_s = (bigb >> 31) ? -mb : mb;
    const int64_t small_s = (smallb >> 31) ? -term : term;
    const int64_t sum = big_s + small_s;
    if (sum == 0) return 0.0f;
    const uint64_t mag = static_cast<uint64_t>(sum < 0 ? -sum : sum);
    const int k = 63 - __builtin_clzll(mag);
    const uint64_t mant = k >= 15 ? (mag >> (k - 15)) : (mag << (15 - k));
    const int exp = e_big + k - 15;
    const int field = exp + 127;
    if (field <= 0 || field >= 255) return ge_add_slow(a, b);
    const uint32_t outb = (sum < 0 ? 0x80000000u : 0u) | (static_cast<uint32_t>(field) << 23) |
                          (static_cast<uint32_t>(mant & 0x7FFFu) << 8);
    float out;
    std::memcpy(&out, &outb, 4);
    return out;
}

// Triangle-setup reciprocal: returns q ~ 2^(e+16) / abs_det, writes e = floor(log2(abs_det)).
// abs_det must be non-zero and below 2^47.
inline int64_t ge_setup_recip(uint64_t abs_det, int& e) {
    e = 63 - __builtin_clzll(abs_det);
    const int64_t index = static_cast<int64_t>((abs_det << 16) >> e) - 65536;
    if (g_recip_tables.loaded) {
        const int64_t seg = index >> 8;
        return (2 * g_recip_tables.setup_k[seg] + g_recip_tables.setup_m[seg] * (index & 255)) >> 8;
    }
    return static_cast<int64_t>((uint64_t{1} << (e + 16)) / abs_det);  // shortcut: ideal (EX-39)
}

// Loads the measured tables: text, '#' comments, 128 lines `recip <seg> <b> <m>`
// (q = (64*b + 63 + m*(mant15 & 255)) >> 7, seg = mant15 >> 8) and 256 lines
// `setup <seg> <k> <m>` (q = (2*k + m*(idx & 255)) >> 8, seg = idx >> 8).
// Returns false (tables unchanged) unless all 384 entries are present.
// Without tables both reciprocals are ideal values, not the GE's.
bool load_recip_tables(const std::string& path);
inline bool recip_tables_loaded() { return g_recip_tables.loaded; }
// Loads $GT_GE_RECIP_TABLES or work/hw/ge/recip_tables.txt once; warns on stderr if missing.
void load_default_recip_tables();

} // namespace gt::ge
