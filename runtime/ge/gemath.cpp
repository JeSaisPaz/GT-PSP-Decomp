// GT native runtime: PSP GE arithmetic (see gemath.hpp). MIT; own code.
#include "ge/gemath.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace gt::ge {

RecipTableData g_recip_tables;

float ge_add_slow(float a, float b) {
    const bool a_big = std::fabs(a) >= std::fabs(b);
    const double big = a_big ? a : b, small = a_big ? b : a;
    const double ulp = std::ldexp(1.0, std::ilogb(big) - 15);  // float24 LSB of the larger operand
    return f24(static_cast<float>(big + std::trunc(small / ulp) * ulp));
}

bool load_recip_tables(const std::string& path) {
    FILE* f = std::fopen(path.c_str(), "r");
    if (!f) return false;
    RecipTableData t;
    bool seen_r[128] = {}, seen_s[256] = {};
    char line[256];
    while (std::fgets(line, sizeof line, f)) {
        char kind[16];
        long long i, a, b;
        if (line[0] == '#' || std::sscanf(line, "%15s %lld %lld %lld", kind, &i, &a, &b) != 4) continue;
        if (std::strcmp(kind, "recip") == 0 && i >= 0 && i < 128) {
            t.recip_b[i] = a;
            t.recip_m[i] = b;
            seen_r[i] = true;
        } else if (std::strcmp(kind, "setup") == 0 && i >= 0 && i < 256) {
            t.setup_k[i] = a;
            t.setup_m[i] = b;
            seen_s[i] = true;
        }
    }
    std::fclose(f);
    for (bool s : seen_r)
        if (!s) return false;
    for (bool s : seen_s)
        if (!s) return false;
    t.loaded = true;
    g_recip_tables = t;
    return true;
}

void load_default_recip_tables() {
    static bool tried = false;
    if (tried || g_recip_tables.loaded) return;
    tried = true;
    const char* env = std::getenv("GT_GE_RECIP_TABLES");
    const std::string path = env ? env : "work/hw/ge/recip_tables.txt";
    if (!load_recip_tables(path))
        std::fprintf(stderr, "ge: no GE reciprocal tables at %s; using ideal reciprocals (not exact)\n", path.c_str());
}

} // namespace gt::ge
