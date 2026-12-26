/* GT PSP EBOOT 0x000d2d58 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d2d58_op(GenObj_t07_arg0_6eb0f9 *arg, s32 arg_b)
{
  u8 slot;
  s32 status;
  s32 status_b;
  status = r2_fn_b_000d5f80(arg);
  status_b = r2_fn_000d6a8c(arg);
  arg = (((void *)( arg))) + (arg_b * 8);
  slot = 1;
  if (status_b < status)
  {
    slot = (arg->f_58 != 0) || (arg->f_5c != 0);
  }
  return (u8) (slot);
}
