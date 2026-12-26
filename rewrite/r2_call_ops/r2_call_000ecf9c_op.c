/* GT PSP EBOOT 0x000ecf9c - call leaf operation */
#include "r2_call_ops.h"
void *r2_call_000ecf9c_op(u32 value, u32 value_b)
{
    return gt_ptr_from_u32(r2_ext_003b4cfc(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value)));
}
