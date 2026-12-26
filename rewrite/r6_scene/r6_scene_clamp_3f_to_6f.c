/* GT PSP EBOOT 0x0032a2c0 - add 0x3f and clamp into 0x10..0x6f. */
#include "r6_scene.h"

s32 r6_scene_clamp_3f_to_6f(s32 value)
{
    s32 sum = value + 0x3f;

    if (sum > 0x70)
        sum = 0x6f;
    if (sum < 0x10)
        sum = 0x10;
    return sum;
}
