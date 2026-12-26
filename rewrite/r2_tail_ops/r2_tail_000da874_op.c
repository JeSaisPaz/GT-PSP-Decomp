/* GT PSP EBOOT 0x000da874 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC optimize ("O1")

u32 r2_tail_000da874_op(GenObj_t08_arg0_2ea288 *arg)
{
  s32 status;
  status = r2_fn_a_000d5e58(arg);
  if (status == 0)
  {
    if (arg->f_20 != '\0')
    {
      r2_fn_000d848c(arg);
    }
  }
  else
    if (arg->f_21 != '\0')
  {
    r2_fn_000da740(arg);
  }
  return r2_fn_a_000d5e58(arg);
}
