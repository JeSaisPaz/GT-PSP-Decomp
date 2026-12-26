/* GT PSP EBOOT 0x000d657c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000d657c_op(u32 value)
{
    r2_ext_000d5bbc(gt_ptr_from_u32(value), 0, 0);
    return;
}
