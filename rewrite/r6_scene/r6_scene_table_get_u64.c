/* GT PSP EBOOT 0x003191bc - return the 64-bit value of entry `index` of the table. */
#include "r6_scene.h"

u64 r6_scene_table_get_u64(R6SceneTableObj *self, u32 index)
{
    if (index < self->count) {
        R6SceneEntryU64 *entry = &GT_LOAD_P(R6SceneEntryU64, self->table)[index];
        return ((u64)entry->field_0c << 32) | (u64)entry->field_08;
    }
    return 0;
}
