/* GT PSP EBOOT 0x002d586c - fixed-point sine from fine and coarse tables. */
#include "r6_scene.h"

s32 r6_scene_sin_lookup(u32 angle_bits)
{
    s32 angle = (s32)angle_bits;
    s32 mag;
    s32 sign = -1;
    s32 fine;
    s32 coarse;
    u32 product;

    if (angle > 0x1800)
        angle = 0x1800;
    if (angle < -0x1800)
        angle = -0x1800;
    mag = angle < -angle ? -angle : angle;
    if (angle >= 0)
        sign = 1;
    fine = (mag & 0x7f) * sign;
    coarse = (mag >> 7) * sign;
    product = (u32)(s32)r6_scene_sin_fine_004dc09c[fine] *
              (u32)r6_scene_sin_coarse_004dbed8[coarse];
    return (s32)product >> 12;
}
