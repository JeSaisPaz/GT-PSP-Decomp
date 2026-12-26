/* GT PSP EBOOT 0x000d6e00 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000d6e00_op(s32 value, u32 value_b_word)
{
    u8 value_b = (u8) value_b_word;
    s32 value_c;
    s32 value_d;
    value_c = r2_ext_000d23d4(gt_ptr_from_u32(value + 4));
    if (value_c == 1) {
        value_d = r2_ext_000d1d88(gt_ptr_from_u32(value + 4));
        value_c = r2_ext_000d6af4(gt_ptr_from_u32(value));
        value_c = (value_d * 60000) - value_c;
        if (value_c < 0) {
            value_c = 0;
        }
    } else {
        if (value_b == '\0') {
            value_c = r2_ext_000d6db4(gt_ptr_from_u32(value));
            if (-1 < (value_c * 1000)) {
                return value_c * 1000;
            }
        }
        value_c = -1;
    }
    return value_c;
}
