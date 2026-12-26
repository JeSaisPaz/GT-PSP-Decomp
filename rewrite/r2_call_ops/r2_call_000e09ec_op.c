/* GT PSP EBOOT 0x000e09ec - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000e09ec_op(u32 value, u32 value_b)
{
    u32 value_c;
    (void)value;
    value_c = thunk_FUN_00305314();
    r2_ext_003063a4(value_c, value_b);
    return 1;
}
