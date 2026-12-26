/* GT PSP EBOOT 0x002e5e94 - write two fields of entry index in the table at 0x0053ca3c. */
#include "r6_scene.h"

void r6_scene_index_store(s32 index, u32 field_10, u32 field_14)
{
    R6SceneIndexEntry *entry = GT_LOAD_P(R6SceneIndexEntry, r6_scene_entries_0053ca3c) + index;

    entry->field_14 = field_14;
    entry->field_10 = field_10;
}
