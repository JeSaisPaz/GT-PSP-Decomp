/* GT PSP EBOOT 0x0033cb48 - store a non-negative halfword by signed index. */
#include "r6_scene.h"

u32 r6_scene_half_table_set(R6SceneHalfTable *self, s32 raw_index, s32 raw_value)
{
    s16 index = (s16)raw_index;
    s16 value = (s16)raw_value;

    if (index < 0x20 && value >= 0) {
        self->table[index] = value;
        return 1;
    }
    return 0;
}
