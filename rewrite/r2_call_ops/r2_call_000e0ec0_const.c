/* GT PSP EBOOT 0x000e0ec0 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000e0ec0_const(void)
{
    s32 value;
    u32 value_b;
    value = thunk_FUN_00305314();
    if (value == 0) {
        return 0x5a;
    }
    value_b = r2_ext_003059a4(gt_ptr_from_u32(value), 3);
    return value_b;
}
