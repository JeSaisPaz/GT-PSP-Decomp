/* GT PSP EBOOT 0x001404F8 - optional slot byte outputs and signed preset-slot byte lookup. */
#include "r3_batch.h"

u32 leaf_001404f8_slot_byte_lookup(const R3CarHolder *self, s32 slot, u32 *out1, u32 *out2)
{
    const R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    u32 i;

    if (slot <= 0 || slot >= 7)
        return 0xFFFFFFFFu;
    i = (u32)(slot - 1);
    if (i == 1u) {
        const R3GearProfile *profile = &GT_LOAD_P(R3CarSpec, self->spec)->gear_profile;

        if (out1 != 0)
            *out1 = profile->byte_16;
        if (out2 != 0)
            *out2 = profile->byte_17;
    } else {
        if (out1 != 0)
            *out1 = (u32)(s32)r3_hot_data_004eeaf0[(s32) i];
        if (out2 != 0)
            *out2 = (u32)(s32)r3_hot_data_004eeae8[(s32) i];
    }
    return (u32)(s32)(s8)car->preset_slots_540[(s32) i];
}
