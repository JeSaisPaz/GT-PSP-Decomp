/* GT PSP EBOOT 0x002ece9c - interpolated quarter-wave table lookup. */
#include "r6_scene.h"

s32 r6_scene_angle_interp(u32 angle_bits)
{
    u32 angle = angle_bits & 0xfffu;
    s32 idx = (s32)angle >> 3;
    s32 next;
    s32 cur;
    u32 product;

    if (((s32) angle) < 0x400) {
        next = (s32)r6_scene_table_004dc19c[idx + 1];
        cur = (s32)r6_scene_table_004dc19c[idx];
    } else if (((s32) angle) < 0x800) {
        cur = (s32)r6_scene_table_004dc19c[0x100 - idx];
        next = (s32)r6_scene_table_004dc19c[0xff - idx];
    } else if (((s32) angle) < 0xc00) {
        next = -(s32)r6_scene_table_004dbf9c[idx + 1];
        cur = -(s32)r6_scene_table_004dbf9c[idx];
    } else {
        cur = -(s32)r6_scene_table_004dc19c[0x200 - idx];
        next = -(s32)r6_scene_table_004dc19c[0x1ff - idx];
    }
    product = (u32)(next - cur) * (u32)((s32)angle_bits & 7);
    return cur + ((s32)product >> 3);
}
