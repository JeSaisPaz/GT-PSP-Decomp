/* GT PSP EBOOT 0x000ce774 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000ce774_op(GenObj_t10_arg0_60886f *arg, void *arg_b)
{
  s32 status;
  s32 slot;
  slot = 0;
  status = r2_fn_a_000ce6a0((((void *)( arg))) + 0x20c, arg_b);
  if (status == 0)
  {
    arg->f_218_u32 = 0;
    arg->f_21c_u32 = 0;
  }
  else
    if (status == 1)
  {
    slot = arg->f_218 + 1;
    arg->f_218 = slot;
  }
  else
  {
    slot = -1;
    if ((arg->f_218 == 0) && (arg->f_21c == 0))
    {
      slot = 1;
      arg->f_21c_u32 = 1;
    }
  }
  r2_fn_b_000cddac((((void *)( arg))) + 0x220, arg_b);
  return slot;
}
