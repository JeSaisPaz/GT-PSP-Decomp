/* GT PSP EBOOT 0x000da9cc - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000da9cc_op(GenObj_t06_arg0_42fc8d *arg)
{
  s32 status;
  u32 slot;
  status = r2_fn_a_000d0c9c((((void *)( arg))) + 4);
  if (((status == 0) || ((slot = 1, arg->f_5bc == '\0'))) || (arg->f_640 == 0))
  {
    slot = 0;
  }
  return slot;
}
