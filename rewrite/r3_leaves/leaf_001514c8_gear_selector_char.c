/* GT PSP EBOOT 0x001514C8 - gear selector character 82 / 68 / '0'+gear from car gear and gear profile. */
#include "r3_leaves.h"

u32 leaf_001514c8_gear_selector_char(R3CarHolder *self)
{
    const u32 gear = (u32)GT_LOAD_P(R3CarPhysics, self->car)->gear_5F8;

    if (gear == 0u)
        return 82u;
    {
        R3GearProfile *profile = &GT_LOAD_P(R3CarSpec, self->spec)->gear_profile;
        if (!(profile->byte_10 != 1u && r3_fn_00157ba4(profile) == 0u &&
              r3_fn_0013ab40(profile) == 0u))
            return 68u;
    }
    return (u32)(s32)(s8)(gear + 48u);
}
