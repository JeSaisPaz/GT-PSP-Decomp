/* GT PSP EBOOT 0x000d48a8 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000d48a8_op(u32 value, u32 value_b, u32 value_c, u32 value_d, u32 value_e, u32 value_f, u32 value_g)
{
    (void)value_f;
    (void)value_c;
    (void)value_d;
    (void)value_e;
    r2_ext_000d476c(gt_ptr_from_u32(value), value_b);
    r2_ext_000d4074(gt_ptr_from_u32(value), value_g, value_c, value_d);
    r2_ext_000d40c0(gt_ptr_from_u32(value));
    return;
}
