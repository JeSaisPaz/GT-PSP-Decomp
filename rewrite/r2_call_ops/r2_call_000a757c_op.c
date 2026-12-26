/* GT PSP EBOOT 0x000a757c - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000a757c_op(u32 value, u32 value_b)
{
    return r2_ext_000a74a4(gt_ptr_from_u32(value), gt_ptr_from_u32(value_b), 1);
}
