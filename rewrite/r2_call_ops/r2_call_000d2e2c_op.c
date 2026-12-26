/* GT PSP EBOOT 0x000d2e2c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000d2e2c_op(u32 value, u32 value_b, u32 value_c_word)
{
    u8 value_c = (u8) value_c_word;
    u32 value_d;
    (void)value;
    (void)value_b;
    value_d = r2_ext_000d5b9c(gt_ptr_from_u32(value), value_b);
    r2_ext_000e462c(gt_ptr_from_u32(value_d), value_c);
    return;
}
