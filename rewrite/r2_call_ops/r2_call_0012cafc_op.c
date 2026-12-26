/* GT PSP EBOOT 0x0012cafc - call leaf operation */
#include "r2_call_ops.h"
void r2_call_0012cafc_op(u32 value, u32 value_b, u32 value_c)
{
    s32 value_d;
    u64 pair;
    (void)value;
    value_d = (u32) r2_ext_0012c918(value);
    if (value_d == 0) {
        return;
    }
    pair = r2_ext_0012c170(value_d);
    r2_ext_0012ca9c((s32)pair, (s32)((u64)pair >> 0x20), gt_ptr_from_u32(value_b), value_c);
    return;
}
