/* GT PSP EBOOT 0x0011c064 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_0011c064_op(u32 value, u32 value_b, s32 value_c)
{
    s32 value_d;
    u32 value_e;
    (void)value;
    if ((value_c < 0) || (value_d = r2_ext_000d890c(gt_ptr_from_u32(value_b), value_c), value_d != 1)) {
        return 0;
    }
    value_e = r2_ext_000d8d90(gt_ptr_from_u32(value_b), value_c);
    return value_e;
}
