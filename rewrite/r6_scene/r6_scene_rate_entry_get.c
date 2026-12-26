/* GT PSP EBOOT 0x0033aa88 - pick a percentage entry from the level table. */
#include "r6_scene.h"

u64 r6_scene_rate_entry_get(R6SceneRateTable *self, s32 value)
{
    s32 count = self->field_644;
    s32 index = (s32)(((float)value / (float)count) * 100.0f);

    if (index < 1)
        index = 1;
    else if (index >= count)
        index = count - 1;
    return ((u64)self->entries[index].hi << 32) | (u64)self->entries[index].lo;
}
