/* GT PSP EBOOT 0x000b1d24 - call leaf operation */
#include "r2_call_ops.h"
void *r2_call_000b1d24_op(u32 value)
{
    return r2_ext_00332018(gt_ptr_from_u32(value), 0, 0x18c);
}
