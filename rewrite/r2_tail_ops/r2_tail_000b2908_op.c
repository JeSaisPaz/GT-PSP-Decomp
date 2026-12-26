/* GT PSP EBOOT 0x000b2908 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000b2908_op(GenObj_t10_arg0_8c90bb *arg, void *arg_b, void *arg_c, u32 arg_d)
{
  s32 status;
  u32 status_b;
  void *ref;
  u32 index;
  status_b = arg->f_188;
  if (status_b != 0)
  {
    index = 0;
    ref = (((void *)( arg))) + 0xa4;
    do
    {
      if (index != arg_d)
      {
        status = r2_fn_000b27dc(arg_b, arg_c, ref);
        if (status != 0)
        {
          return 1;
        }
        status_b = arg->f_188;
      }
      index = index + 1;
      ref = (((void *)( ref))) + 0x48;
    }
    while (index < status_b);
  }
  return 0;
}
