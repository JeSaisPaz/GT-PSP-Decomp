/* GT PSP EBOOT 0x000d2e58 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d2e58_op(GenObj_t04_arg0_f0bb92 *arg)
{
  s32 status;
  s32 status_b;
  status = r2_fn_000fa2a4(gt_ptr_from_u32(arg->f_14));
  if ((status != 0) && ((status_b = r2_fn_a_000d5e58(arg), status_b == 0)))
  {
    arg->f_20 = 1;
  }
  return;
}
