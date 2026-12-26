/* GT PSP EBOOT 0x002d4e84 - merge masks with copy, product, wrapped sum or plain sum per field. */
#include "r6_scene.h"

void r6_scene_mask_merge_combine(R6SceneMaskBlock *dst, const R6SceneMaskBlock *src)
{
    s16 mask = (s16)src->field[1];
    s16 have;
    u32 bit;

    if (mask == 0) {
        dst->field[0] = (u16)(dst->field[0] | src->field[0]);
        return;
    }
    have = (s16)dst->field[1];
    for (bit = 2; bit < 13; bit++) {
        if ((((s32)mask >> bit) & 1) == 0)
            continue;
        if ((((s32)have >> bit) & 1) == 0) {
            dst->field[bit] = src->field[bit];
        } else if (bit == 5) {
            u32 sum = (u32)dst->field[5] + (u32)src->field[5] - 0x1000u;
            dst->field[5] = (u16)(((sum & 0x1fffu) + 0x1000u) & 0xffffu);
        } else if (bit == 11) {
            dst->field[11] = (u16)((dst->field[11] + src->field[11]) & 0xffffu);
        } else {
            s32 product = (s32)(s16)dst->field[bit] * (s32)(s16)src->field[bit];
            dst->field[bit] = (u16)(product >> 12);
        }
    }
    dst->field[1] = (u16)(dst->field[1] | (u16)mask);
    dst->field[0] = (u16)(dst->field[0] | src->field[0]);
}
