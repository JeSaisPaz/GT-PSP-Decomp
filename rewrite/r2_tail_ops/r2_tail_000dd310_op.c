/* GT PSP EBOOT 0x000dd310 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000dd310_op(GenObj_t13_arg0_2a1956 *arg)
{
  u32 outcome;
  s32 status;
  s32 index;
  if (arg->f_640 != 0)
  {
    r2_fn_000d7f0c(arg);
    r2_fn_000d7e80(arg);
    r2_fn_000d7c40(arg);
  }
  if (arg->f_20 == '\0')
  {
    if (arg->f_22 == '\0')
    {
      if ((arg->f_23 == '\0') && ((index = 0, (arg->f_30 != 2) || (arg->f_1f == '\0'))))
      {
        while (1)
        {
          status = r2_fn_b_000d5f80(arg);
          if (status <= index)
            break;
          outcome = r2_fn_000d236c((((void *)( arg))) + 4, index);
          r2_fn_000d9144(arg, index, outcome, 0, 0);
          index = index + 1;
        }

      }
      else
      {
        r2_fn_000d9b6c(arg);
      }
    }
    else
    {
      r2_fn_000dccb8(arg);
    }
  }
  else
  {
    r2_fn_000d97d8(arg);
    arg->f_20 = 0;
  }
  r2_fn_000dc6e8(arg);
  r2_fn_000db63c(arg);
  return;
}
