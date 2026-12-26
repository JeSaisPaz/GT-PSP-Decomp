/* GT PSP EBOOT 0x002e29a0 - read a tagged halfword or its default word. */
#include "r6_scene.h"

s32 r6_scene_tag_get(R6SceneTagTable *self, u32 index)
{
    if (index - 0xdu < 0x18u)
        return (s16)self->data[(s32) (index - 2u)];
    if (((s32)(s16)self->set_mask >> (index & 31u)) & 1)
        return (s16)self->data[(s32) (index - 2u)];
    return r6_scene_default_tags_004dbd84[index];
}
