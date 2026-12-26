/* GT PSP EBOOT 0x000d6964 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d6964_op(GenObj_t07_arg0_e3034c *arg, s32 arg_b)
{
  s32 status;
  status = r2_fn_b_000d5f80(arg);
  if (status != 0)
  {
    r2_fn_000e49e4(arg->f_c0 + (arg_b * 0x2f8));
    status = r2_fn_000f4d58(arg->f_14c, arg_b);
    if (status != 0)
    {
      r2_fn_000f4924(status);
      return;
    }
  }
  return;
}
