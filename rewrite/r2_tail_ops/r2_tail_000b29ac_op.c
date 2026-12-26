/* GT PSP EBOOT 0x000b29ac - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000b29ac_op(GenObj_t09_arg0_b1eaa2 *arg, void *arg_b, void *arg_c)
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
      status = r2_fn_000b27dc(arg_b, arg_c, ref);
      index = index + 1;
      ref = (((void *)( ref))) + 0x48;
      if (status != 0)
      {
        return 1;
      }
    }
    while (index < arg->f_188_u32);
  }
  return 0;
}
