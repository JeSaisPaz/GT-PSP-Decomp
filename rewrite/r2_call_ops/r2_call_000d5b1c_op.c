/* GT PSP EBOOT 0x000d5b1c - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000d5b1c_op(u32 value, u32 value_b_word)
{
    u8 value_b = (u8) value_b_word;
    u8 flag;
    u8 flag_b;
    u32 value_c;
    u32 value_d;
    value_c = r2_ext_000d4918(gt_ptr_from_u32(value), value_b);
    value_d = r2_ext_000d5178(gt_ptr_from_u32(value), value_b);
    flag = r2_ext_000d5588(gt_ptr_from_u32(value), value_b);
    flag_b = r2_ext_000d3f94();
    return (((value_c & value_d) != 0) & flag) & flag_b;
}
