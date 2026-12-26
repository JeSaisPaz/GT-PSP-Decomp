/* GT PSP EBOOT 0x002e5eb8 - read the signed byte at +4 of entry index. */
#include "r6_scene.h"

s32 r6_scene_index_byte(s32 index)
{
    R6SceneIndexEntry *entry = GT_LOAD_P(R6SceneIndexEntry, r6_scene_entries_0053ca3c) + index;

    return entry->field_04;
}
