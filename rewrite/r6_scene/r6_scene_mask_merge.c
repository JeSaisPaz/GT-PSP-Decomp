/* GT PSP EBOOT 0x002d4e24 - merge the halfword fields marked by src +2 and OR both masks. */
#include "r6_scene.h"

void r6_scene_mask_merge(R6SceneMaskBlock *dst, const R6SceneMaskBlock *src)
{
    s16 mask = (s16)src->field[1];
    u32 i;

    if (mask != 0) {
        for (i = 2; i < 13; i++) {
            if (((s32)mask >> i) & 1)
                dst->field[i] = src->field[i];
        }
        dst->field[1] = (u16)(dst->field[1] | (u16)mask);
    }
    dst->field[0] = (u16)(dst->field[0] | src->field[0]);
}
