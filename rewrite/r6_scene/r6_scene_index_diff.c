/* GT PSP EBOOT 0x002e5efc - 64-bit difference of two entry words. */
#include "r6_scene.h"

u64 r6_scene_index_diff(s32 index)
{
    R6SceneIndexEntry *entry = GT_LOAD_P(R6SceneIndexEntry, r6_scene_entries_0053ca3c) + index;
    u32 lo = entry->field_28 - entry->field_30;
    u32 borrow = entry->field_28 < entry->field_30;
    u32 hi = entry->field_2c - entry->field_34 - borrow;

    return ((u64)hi << 32) | lo;
}
