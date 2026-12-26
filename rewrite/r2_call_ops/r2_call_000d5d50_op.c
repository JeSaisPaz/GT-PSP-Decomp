/* GT PSP EBOOT 0x000d5d50 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000d5d50_op(s32 value)
{
    s32 value_b;
    u32 value_c;
    value_b = r2_ext_000d23d4(gt_ptr_from_u32(value + 4));
    if (value_b == 1) {
        value_b = r2_ext_000d1d88(gt_ptr_from_u32(value + 4));
        if (value_b == 0) {
            value_c = 1;
        } else {
            value_c = 0;
        }
    } else {
        value_c = 1;
        if ((value_b != 2) && (value_c = 0, value_b == 0)) {
            value_b = r2_ext_000d1d98(((void *) gt_ptr_from_u32(value)) + 0x4);
            if (value_b == 0) {
                value_c = 1;
            } else {
                value_c = 0;
            }
        }
    }
    return value_c;
}
