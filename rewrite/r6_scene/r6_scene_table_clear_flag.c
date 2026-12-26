/* GT PSP EBOOT 0x002eb1a8 - clear bit 0 of the entry byte at +4. */
#include "r6_scene.h"

void r6_scene_table_clear_flag(s32 index)
{
    R6SceneIndexEntry *entry = GT_LOAD_P(R6SceneIndexEntry, r6_scene_entries_0053db6c) + index;

    entry->field_04 = (s8)((u8)entry->field_04 & 0xfeu);
}
