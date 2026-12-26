/* GT PSP EBOOT 0x000ecf24 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000ecf24_op(u32 value, u32 value_b, u32 value_c, u32 value_d, u32 value_e_word)
{
    u8 value_e = (u8) value_e_word;
    (void)value;
    return r2_ext_000d66a8(gt_ptr_from_u32(value_b), value_c, value_d, value_e);
}
