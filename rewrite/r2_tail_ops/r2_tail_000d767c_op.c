/* GT PSP EBOOT 0x000d767c - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d767c_op(GenObj_t07_arg0_8d20d6 *arg, s32 arg_b)
{
  s32 status;
  u32 outcome;
  if ((-1) < arg_b)
  {
    status = r2_fn_b_000d5f80(arg);
    if (arg_b < status)
    {
      outcome = r2_fn_000e4474(arg->f_c0 + (arg_b * 0x2f8));
      return outcome;
    }
  }
  return 0;
}
