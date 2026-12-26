/* GT PSP EBOOT 0x000d2dc0 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d2dc0_op(GenObj_t09_arg0_a8e7d4 *arg)
{
  s32 status;
  u32 slot;
  slot = 0;
  if (arg->f_640 != 0)
  {
    status = r2_fn_a_000d6a84(arg);
    if ((status == 0) || ((status = r2_fn_000d6adc(arg), status == 0)))
    {
      slot = 1;
    }
    else
    {
      arg->f_2c = 0xffffffff;
      slot = 0;
      arg->f_1d = 0;
      arg->f_26 = 0;
      arg->f_1c = 0;
    }
  }
  return slot;
}
