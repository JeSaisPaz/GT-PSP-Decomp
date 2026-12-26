/* GT PSP EBOOT 0x002ce108 - rotate two bytes of each entry in the 0x7c-strided chain. */
#include "r6_scene.h"

void r6_scene_rotate_chain(R6SceneRotateEntry *base)
{
    s16 index;

    /* the chain array starts 0x2a4 bytes into the object the caller passes */
    base = (R6SceneRotateEntry *)(void *)((u8 *)base + 0x2a4);
    index = base->field_06;

    if (index < 0)
        return;
    for (;;) {
        R6SceneRotateEntry *entry = base + (u32)index;
        s16 next = entry->field_1a;
        u8 low = entry->field_64;
        u8 high = entry->field_65;
        entry->field_64 = (u8)(low << 1);
        entry->field_65 = (u8)((high << 1) | (high & 1u));
        if (next < 0)
            return;
        index = next;
    }
}
