/* GT PSP EBOOT 0x003172f4 - convert a Gregorian date to its day number. */
#include "r6_scene.h"

s32 r6_scene_date_to_days(s32 year, s32 month, s32 day)
{
    s32 m = (s32)((u32)month - 1u);
    s32 q = m / 12;
    s32 rem = m % 12;
    s32 yy;
    s32 t0;
    s32 cent;
    s32 u2;
    s32 u4;
    s32 u3;
    u32 total;

    if (rem < 0) {
        rem += 12;
        q -= 1;
    }
    yy = (s32)((u32)year + (u32)q);
    t0 = (s32)((u32)yy - 1u);
    cent = t0 / 100;
    u2 = t0;
    if (t0 % 100 == 99)
        u2 = cent;
    u4 = (s32)((u32)yy + 2u);
    if (t0 >= 0)
        u4 = t0;
    u3 = cent + 3;
    if (cent >= 0)
        u3 = cent;
    total = (u32)day;
    total += (u32)(u3 >> 2);
    total += ((u32)(u4 >> 2) + (u32)t0 * 365u) - (u32)cent;
    total += (u32)r6_scene_date_table_0048f26c[((((u32)u2 & 3u) == 3u) ? 13u : 0u) + (u32)rem];
    total += 0x1a4451u;
    return (s32)total;
}
