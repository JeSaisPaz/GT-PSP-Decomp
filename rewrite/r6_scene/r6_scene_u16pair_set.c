/* GT PSP EBOOT 0x0033b7b4 - split a word into two halfwords at +4 and +6. */
#include "r6_scene.h"

void r6_scene_u16pair_set(R6SceneU16Pair *self, u32 value)
{
    self->field_06 = (u16)(value >> 16);
    self->field_04 = (u16)value;
}
