/* GT PSP EBOOT 0x000d0768 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d0768_op(GenObj_t09_arg0_c90172 *arg, void *arg_b, s32 arg_c)
{
  s8 slot;
  if (arg_c == (-1))
  {
    slot = arg->f_7a + '\x01';
    arg_c = ((s32)( slot));
    arg->f_7a = slot;
    if (2 < arg_c)
    {
      arg_c = 0;
      arg->f_7a = 0;
    }
  }
  else
  {
    arg->f_7a = ((s8)( arg_c));
  }
  r2_fn_00305298(arg_b, (((void *)( arg))) + ((((s8)( arg_c))) * 0x28));
  return 1;
}
