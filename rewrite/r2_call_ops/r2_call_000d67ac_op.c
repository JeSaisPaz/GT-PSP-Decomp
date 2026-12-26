/* GT PSP EBOOT 0x000d67ac - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000d67ac_op(u32 value, u32 value_b, u32 value_c, u32 value_d_word)
{
    u8 value_d = (u8) value_d_word;
    u32 value_e;
    (void)value;
    (void)value_b;
    value_e = r2_ext_000d6788(gt_ptr_from_u32(value), value_b);
    r2_ext_000cc6ac(gt_ptr_from_u32(value_e), gt_ptr_from_u32(value_c), value_d);
    return;
}
