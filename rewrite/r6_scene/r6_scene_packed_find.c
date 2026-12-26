/* GT PSP EBOOT 0x002d733c - find a packed key entry, return its payload pointer or null. */
#include "r6_scene.h"

void * r6_scene_packed_find(R6ScenePackedTable *table, u32 key, u32 *out_size)
{
    u32 offset = 0x10;
    R6ScenePackedEntry *entry = (R6ScenePackedEntry *)(void *)((u8 *)table + offset);

    while ((s32)offset < (s32)table->total_size) {
        u32 entry_key = entry->key;
        u32 entry_size = entry->size;
        if (entry_key == key) {
            if (out_size != 0)
                *out_size = entry_size;
            return (void *)(entry + 1);
        }
        offset += 8u + entry_size;
        entry = (R6ScenePackedEntry *)(void *)((u8 *)table + offset);
    }
    if (out_size != 0)
        *out_size = 0;
    return 0;
}
