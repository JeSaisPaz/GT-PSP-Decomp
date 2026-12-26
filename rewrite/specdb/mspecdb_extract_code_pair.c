/* GT PSP EBOOT 0x000363dc - Extract one 64-bit code pair from a resolved table row. */
#include "specdb.h"

u64 mspecdb_extract_code_pair(u32 code_lo, u32 code_hi, s32 variant, s32 which)
{
    u32 out[18];
    u32 base;

    if (!specdb_core_unpack_code(code_lo, code_hi, out))
        return ~(u64)0;
    if (variant == 0)
        base = 0;
    else if (variant > 0 && variant < 3)
        base = 6;
    else
        return ~(u64)0;
    return ((u64)out[base + which * 2 + 1] << 32) | out[base + which * 2];
}
