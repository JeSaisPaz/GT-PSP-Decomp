/* GT PSP EBOOT 0x000b2ac8 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000b2ac8_op(GenObj_t09_arg0_b1eaa2 *arg, void *arg_b)
{
  s32 status;
  void *ref;
  u32 index;
  if (arg->f_188 != 0)
  {
    index = 0;
    ref = (((void *)( arg))) + 0xa4;
    do
    {
      status = r2_fn_000b2a3c(arg_b, ref);
      ref = (((void *)( ref))) + 0x48;
      if (status != 0)
      {
        return index;
      }
      index = index + 1;
    }
    while (index < arg->f_188_u32);
  }
  return 0xffffffff;
}
