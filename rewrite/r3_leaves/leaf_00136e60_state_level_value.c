/* GT PSP EBOOT 0x00136e60 - scaled owner value and level 0/1/2 against the two thresholds. */
#include "r3_leaves.h"

float leaf_00136e60_state_level_value(R3CarHolder *self, u32 *level, float *scale, s32 *x, s32 *y)
{
    R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
    const R3TorqueCurveTable *table = r3_hot_table_004ee990;
    float value;
    if (scale != 0)
        *scale = 1.0f;
    if (x != 0)
        *x = (s32)owner->level_kind_748;
    if (y != 0)
        *y = (s32)owner->level_sub_749;
    value = r3_mul(owner->value_740, table[0].gain_78);
    if (owner->level_kind_748 == 2)
        owner->value_740 = 0.0f;
    if (level != 0) {
        u32 result = 0u;
        if (table[0].threshold_80 < value)
            result = 2u;
        else if (table[0].threshold_7C < value)
            result = 1u;
        *level = result;
    }
    return value;
}
