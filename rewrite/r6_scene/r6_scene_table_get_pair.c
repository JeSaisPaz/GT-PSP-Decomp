/* GT PSP EBOOT 0x002eb8e4 - fetch the pair at +0x18/+0x1c of a valid table entry. */
#include "r6_scene.h"

u32 r6_scene_table_get_pair(s32 index, u32 *out18, u32 *out1c)
{
    R6SceneIndexEntry *entry;
    s32 limit;

    if (index < 0)
        return 0;
    limit = (s32)((u32)r6_scene_count_0053db70 - 1u);
    if (limit < index)
        return 0;
    entry = GT_LOAD_P(R6SceneIndexEntry, r6_scene_entries_0053db6c) + index;
    *out18 = entry->field_18;
    *out1c = entry->field_1c;
    return 1;
}
