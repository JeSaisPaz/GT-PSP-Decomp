/* GT PSP EBOOT 0x002d4db4 - copy halfword fields selected by both src masks and OR both masks. */
#include "r6_scene.h"

void r6_scene_mask_merge_both(R6SceneMaskBlock *dst, const R6SceneMaskBlock *src)
{
    s16 first = (s16)src->field[0];
    s16 second;
    u32 i;

    if (first == 0)
        return;
    second = (s16)src->field[1];
    for (i = 2; i < 13; i++) {
        if ((((s32)first >> i) & 1) && (((s32)second >> i) & 1))
            dst->field[i] = src->field[i];
    }
    dst->field[1] = (u16)(dst->field[1] | (u16)second);
    dst->field[0] = (u16)(dst->field[0] | (u16)first);
}
