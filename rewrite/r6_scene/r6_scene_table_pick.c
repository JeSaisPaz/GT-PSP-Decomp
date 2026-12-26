/* GT PSP EBOOT 0x0031c008 - pick one of four words from an indexed 16-byte table entry. */
#include "r6_scene.h"

u32 r6_scene_table_pick(R6ScenePickObj *self, u32 index, u32 flags, u32 invert)
{
    u32 flipped = (flags & 0x22u) != 0;
    R6SceneItem16 *entry = &GT_LOAD_P(R6SceneItem16, self->table)[index & 0xffu];

    if ((invert & 2u) != 0)
        flipped = !flipped;
    if (flipped) {
        if ((flags & 0x40u) == 0)
            return entry->word[1];
        return entry->word[3];
    }
    if ((flags & 0x40u) == 0)
        return entry->word[0];
    return entry->word[2];
}
