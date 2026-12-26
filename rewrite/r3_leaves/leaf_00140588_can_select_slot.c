/* GT PSP EBOOT 0x00140588 - whether the car can select a slot (mode not 2, byte 0x0E clear, count > 0). */
#include "r3_leaves.h"

u32 leaf_00140588_can_select_slot(const R3CarHolder *self)
{
    const R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    u32 result = 1u;

    if (car->mode_03 != 2 && car->byte_0E == 0u)
        result = (s32)r3_fn_001404f8(self, 4, 0, 0) > 0 ? 1u : 0u;
    return result;
}
