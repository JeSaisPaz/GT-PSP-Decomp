/* GT PSP EBOOT 0x000e4d1c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e4d1c_op(GenObj_t13_arg0_ce8734 *arg)
{
  u16 slot;
  s32 status;
  status = r2_fn_000e45c4(arg);
  if (arg->f_84 == 0)
  {
    if (status == 3)
    {
      r2_fn_000e4a44(arg, 7);
      arg->f_2a2 = 0;
    }
    else
      if (status == 0)
    {
      arg->f_2a2 = 0;
    }
    else
      if ((arg->f_20 + 1) < arg->f_44)
    {
      r2_fn_000e4a44(arg, 0);
      arg->f_2a2 = 0;
    }
    else
    {
      arg->f_2a2 = 0;
    }
    return;
  }
  if (status == 0)
  {
    slot = ((u16)( arg->f_44_u32));
  }
  else
  {
    if (status != 7)
    {
      return;
    }
    slot = ((u16)( arg->f_44_u32));
  }
  arg->f_20_u16 = slot;
  r2_fn_000e4a44(arg, 3);
  return;
}
