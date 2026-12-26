/* GT PSP EBOOT 0x000d064c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d064c_op(u32 value, u32 value_b, u32 value_c)
{
    u8 flag[48];
    r2_ext_00305264(flag);
    r2_ext_00305660(flag, value_b);
    r2_ext_003056a4(flag, value_c);
    r2_ext_000d05d8(value, flag);
    r2_ext_00305290();
    return;
}
