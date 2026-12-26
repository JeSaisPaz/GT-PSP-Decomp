/* GT PSP EBOOT 0x00301788 - allocate a zeroed slot entry and index. */
#include "r6_scene.h"

s32 r6_scene_alloc_slot_index(R6ScenePool *pool, R6SceneNode *node, u32 value)
{
    s32 idx = node->field_e4;
    u32 alloc;
    R6SceneZeroEntry *entry;

    if (idx >= 0)
        return idx;
    alloc = pool->field_34;
    pool->field_34 = alloc + 1u;
    node->field_e4 = (s16)alloc;
    GT_LOAD_P(u16, pool->field_24)[alloc] = (u16)value;
    entry = GT_LOAD_P(R6SceneZeroEntry, pool->field_0c) + alloc;
    entry->word_0c = 0;
    entry->word_00 = 0;
    entry->word_04 = 0;
    entry->word_08 = 0;
    entry->word_14 = 0;
    entry->word_10 = 0;
    return (s32)alloc;
}
