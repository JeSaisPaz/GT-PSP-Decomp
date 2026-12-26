/* GT PSP EBOOT 0x000b0568 - adapted tail operation */
#include "r2_tail_ops.h"
void *r2_tail_000b0568_op(s32 value, u32 value_b)
{
    u32 value_c;
    u32 value_d[4];
    value_d[0] = value_b;
    value_c = r2_ext_003ad898(value_d, value + 0x3c);
    value_c = r2_ext_003ad8c4(value_c, value + 0xf0);
    value_c = r2_ext_003ad8f0(value_c, value + 0x1b8);
    return gt_ptr_from_u32(r2_ext_003acea4(value_c, value + 0x3fc));
}
