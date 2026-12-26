/* GT PSP EBOOT 0x000ca8d4 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC optimize ("O1")

u32 r2_tail_000ca8d4_op(GenObj_t03_arg0_5f5451 *arg)
{
  return r2_fn_000d5e58(gt_ptr_from_u32(arg->f_4));
}
