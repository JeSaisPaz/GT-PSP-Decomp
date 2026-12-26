/* GT PSP EBOOT 0x0012c0cc - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_0012c0cc_op(u32 value, u32 value_b)
{
    u32 value_c;
    value_c = r2_ext_001323fc();
    value_c = r2_ext_001326ec(gt_ptr_from_u32(value_c), value);
    return r2_ext_001340d8(gt_ptr_from_u32(value_c), gt_ptr_from_u32(value_b));
}
