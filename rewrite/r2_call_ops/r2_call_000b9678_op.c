/* GT PSP EBOOT 0x000b9678 - call leaf operation */
#include "r2_call_ops.h"
float r2_call_000b9678_op(u32 value, u32 value_b)
{
    s32 value_c;
    float value_d;
    (void)value;
    value_c = r2_ext_000b7c40(value_b);
    if (value_c == 0) {
        return 0.0f;
    }
    value_d = r2_ext_000b9574(gt_ptr_from_u32(value_b));
    return value_d;
}
