/* GT PSP EBOOT 0x002e0a7c - merge (byte at +0xb + 1) into the top byte. */
#include "r6_scene.h"

u32 r6_scene_pack_tag(u32 unused_a0, R6SceneTagObj *self, u32 word)
{
    u32 hi;

    (void)unused_a0;
    hi = ((u32)self->field_0b + 1u) << 24;
    return word | hi;
}
