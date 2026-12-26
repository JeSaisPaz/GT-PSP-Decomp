/* GT PSP EBOOT 0x00140484 - clear the preset slots block and average two signed byte tables into six slots. */
#include "r3_leaves.h"

void leaf_00140484_average_preset_slots(R3CarHolder *self)
{
    R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    u32 i;

    r3_fn_00332018(&car->preset_slots_540[0], 0u, 16u);
    for (i = 0u; i < 6u; ++i) {
        s32 sum = (s32)r3_hot_data_004eeaf0[i] + (s32)r3_hot_data_004eeae8[i];
        car->preset_slots_540[i] = (u8)(sum / 2);
    }
}
