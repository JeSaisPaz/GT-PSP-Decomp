/* GT PSP EBOOT 0x00151540 - return the car gear state when not 1, else ready/not-ready marker from the profile. */
#include "r3_leaves.h"

u32 leaf_00151540_gear_state_ready(R3CarHolder *self)
{
    const u32 state = (u32)(s32)(s8)GT_LOAD_P(R3CarPhysics, self->car)->byte_732;

    if (state != 1u)
        return state;
    {
        R3GearProfile *profile = &GT_LOAD_P(R3CarSpec, self->spec)->gear_profile;
        if (profile->byte_10 != state && r3_fn_00157ba4(profile) == 0u &&
            r3_fn_0013ab40(profile) == 0u)
            return state;
    }
    return 0xFFFFFFFFu;
}
