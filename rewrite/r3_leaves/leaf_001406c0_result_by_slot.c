/* GT PSP EBOOT 0x001406C0 - clamp a result from the slot table when slot 4 is selectable, else pass value through. */
#include "r3_leaves.h"

float leaf_001406c0_result_by_slot(R3CarHolder *self, float value)
{
    const R3CarPhysics *state = GT_LOAD_P(R3CarPhysics, self->car);

    if (state->mode_03 != 2 && state->byte_0E == 0u) {
        if ((s32)(u32) r3_fn_001405d8(self, 4) > 0) {
            s32 count = (s32)r3_fn_001404f8(self, 4, 0, 0);
            if (count < 0)
                count = 0;
            else if (count > 10)
                count = 10;
            value = r3_hot_data_004eeaf8[count];
        }
    }
    return value;
}
