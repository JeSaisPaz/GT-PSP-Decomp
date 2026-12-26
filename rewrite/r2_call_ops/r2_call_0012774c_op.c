/* GT PSP EBOOT 0x0012774c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_0012774c_op(u32 value)
{
    r2_ext_00127724(gt_ptr_from_u32(value), 1, 7);
    return;
}
