/* GT PSP EBOOT 0x001513A8 - gear selector value from the car count and gear profile. */
#include "r3_batch.h"

u32 leaf_001513a8_gear_selector_value(R3CarHolder *self)
{
    const s32 count = (s32)(s8)GT_LOAD_P(R3CarPhysics, self->car)->byte_732;
    u32 v = 0x20u;

    if (count > 0) {
        R3GearProfile *profile = &GT_LOAD_P(R3CarSpec, self->spec)->gear_profile;
        if (profile->byte_10 == 1u) {
            v = 0x44u;
        } else if (r3_fn_00157ba4(profile) != 0u) {
            v = 0x44u;
        } else {
            u32 fallback = (u32)count + 0x30u;
            v = r3_fn_0013ab40(profile) == 0u ? fallback : 0x44u;
        }
    }
    return v;
}
