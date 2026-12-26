/* GT PSP EBOOT 0x0037dd1c - scale value derived from a double's high word */
#include "r7_audio.h"

u64 audio_double_exponent_scale_0037dd1c(u32 unused, u32 high_word)
{
    u32 base;
    u32 shift;

    (void)unused;
    base = (high_word & 0x7ff00000u) + 0xfcc00000u;
    shift = (u32)((s32)(-base) >> 20);
    if (0 < (s32)base)
        return (u64)base << 32;
    base = 1;
    if ((s32)shift < 0x14)
        return (u64)(0x80000u >> (shift & 0x1fu)) << 32;
    if ((s32)(shift - 0x14) < 0x1f)
        base = 1u << (~(shift - 0x14) & 0x1fu);
    return (u64)base;
}
