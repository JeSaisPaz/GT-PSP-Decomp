/* GT PSP EBOOT 0x002fd4bc - derive the time value from the slot's 4-byte index. */
#include "r6_scene.h"

void r6_scene_time_lower(R6SceneTimeObj *self, R6SceneTimeDst *dst)
{
    s16 value = -1;
    const u8 *base;
    s32 diff;


    dst->field_52 = (u16)self->field_6c;
    if (dst != 0) {
        base = GT_LOAD_P(const u8, *GT_LOAD_P(GT_PTR32(const u8) const, self->field_74));
        diff = (s32)((const u8 *)dst - base) >> 2;
        value = (s16)((u32)diff * 0x3cf3cf3du);
    }
    if (self->field_6c == -1)
        self->field_6e = value;
    self->field_6c = value;
    self->field_70 = (u32)(self->field_70 + 1u);
}
