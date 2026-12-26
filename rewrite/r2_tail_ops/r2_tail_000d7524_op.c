/* GT PSP EBOOT 0x000d7524 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d7524_op(GenObj_t06_arg0_f8a9bb *arg)
{
  s32 status;
  u32 slot;
  status = r2_fn_a_000d5e58(arg);
  slot = 0;
  if (((status != 0) && (arg->f_5b8 == '\0')) && (arg->f_25 == '\0'))
  {
    slot = 1;
  }
  return slot;
}
