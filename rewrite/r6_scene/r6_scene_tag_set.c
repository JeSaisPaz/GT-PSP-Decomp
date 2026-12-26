/* GT PSP EBOOT 0x002e2920 - store a halfword value and mark its change bit. */
#include "r6_scene.h"

void r6_scene_tag_set(R6SceneTagTable *self, u32 index, s32 value)
{
    u16 bit;

    if (index - 0xdu < 0x18u) {
        self->data[(s32) (index - 2u)] = (u16)value;
        return;
    }
    if (index - 2u < 0xbu) {
        bit = (u16)(1u << (index & 31u));
        if (!(((s32)(s16)self->set_mask >> (index & 31u)) & 1) ||
            (s32)(s16)self->data[(s32) (index - 2u)] != value) {
            self->data[(s32) (index - 2u)] = (u16)value;
            self->set_mask = (u16)(self->set_mask | bit);
            self->changed_mask = (u16)(self->changed_mask | bit);
        }
    }
}
