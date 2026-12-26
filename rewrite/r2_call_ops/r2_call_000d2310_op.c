/* GT PSP EBOOT 0x000d2310 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000d2310_op(u32 value)
{
    s32 value_b;
    value_b = r2_ext_000d0d9c(gt_ptr_from_u32(value));
    if ((value_b == 0) && (value_b = r2_ext_000d22fc(gt_ptr_from_u32(value)), value_b != 2)) {
        return 0;
    }
    return 1;
}
