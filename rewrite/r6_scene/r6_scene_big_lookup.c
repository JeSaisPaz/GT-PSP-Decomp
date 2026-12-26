/* GT PSP EBOOT 0x00307294 - find the big-endian id in the table and return its byte-swapped value, else 0. */
#include "r6_scene.h"

u32 r6_scene_big_lookup(R6SceneBigHolder *self, u32 key)
{
    R6SceneBigTable *table = GT_LOAD_P(R6SceneBigTable, self->table);
    R6SceneBigEntry *entry;
    s32 count;
    s32 i;

    if (table == 0)
        return 0;
    count = (s32)(((table->count_be) << 24) | (((table->count_be) >> 8) & 0xffu) << 16 | (((table->count_be) >> 16) & 0xffu) << 8 | ((table->count_be) >> 24));
    entry = &table->entry[0];
    for (i = 0; i < count; i++) {
        u32 id = (((entry[i].id_be) << 24) | (((entry[i].id_be) >> 8) & 0xffu) << 16 | (((entry[i].id_be) >> 16) & 0xffu) << 8 | ((entry[i].id_be) >> 24));
        if (id == key) {
            u32 value = entry[i].value_be;
            return (((value) << 24) | (((value) >> 8) & 0xffu) << 16 | (((value) >> 16) & 0xffu) << 8 | ((value) >> 24));
        }
    }
    return 0;
}
