/* GT PSP EBOOT 0x002cf93c - address of the 48-byte record at index, or null. */
#include "r6_scene.h"

u8 *r6_scene_record_at(R6SceneRecordTable *self, u32 index)
{
    if ((s32)index < 0 || index >= self->count)
        return 0;
    return GT_LOAD_P(u8, self->records) + index * 0x30u;
}
