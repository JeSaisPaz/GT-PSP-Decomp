/* GT PSP EBOOT 0x000d0570 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d0570_op(s32 value, u32 value_b)
{
    s32 value_c;
    s32 value_d;
    value_d = 3;
    value_c = value;
    do {
        value_d = value_d + -1;
        r2_ext_00305264(gt_ptr_from_u32(value_c));
        value_c = value_c + 0x28;
    } while (value_d != 0);
    r2_ext_000d03e4(value);
    r2_ext_000d04bc(value, value_b);
    return;
}
