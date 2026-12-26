/* GT PSP EBOOT 0x0015d058 - build a slot list: *dest++ = source, source += 48, count times. */
#include "r3_leaves.h"

void leaf_0015d058_slots_build(R3LeafSlotList *self, u32 source, u32 *dest, s32 count)
{
    s32 i;
    self->field_0c = 0u;
    GT_STORE_P(self->dest , dest);
    self->count = count;
    self->field_08 = 0u;
    if (count <= 0)
        return;
    for (i = 0; i < count; ++i) {
        *dest = source;
        dest++;
        source += 48u;
    }
}
