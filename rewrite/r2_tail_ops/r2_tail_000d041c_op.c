/* GT PSP EBOOT 0x000d041c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d041c_op(s32 value)
{
    s32 value_b;
    s32 value_c;
    value_c = 3;
    value_b = value;
    do {
        value_c = value_c + -1;
        r2_ext_00305264(gt_ptr_from_u32(value_b));
        value_b = value_b + 0x28;
    } while (value_c != 0);
    r2_ext_000d03e4(value);
    return;
}
