/* GT PSP EBOOT 0x00317620 - compute a0 * 0x15180 + a1 - 0xA8C0 as a 64-bit value. */
#include "r6_scene.h"

s64 r6_scene_time64_bias(s32 a, s32 b)
{
    return (s64)a * 0x15180 + (s64)b - 0xA8C0;
}
