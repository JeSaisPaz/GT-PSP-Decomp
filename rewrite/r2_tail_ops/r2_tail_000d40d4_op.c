/* GT PSP EBOOT 0x000d40d4 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d40d4_op(GenObj_t07_arg0_0bffd3 *arg, u32 arg_b, u32 arg_c, u32 arg_d)
{
  s32 status;
  status = r2_fn_0015e4fc((((void *)( arg))) + 0x6a4);
  if (status != 0)
  {
    r2_fn_a_000d1ed0((((void *)( arg))) + 4, arg_b, arg_c, arg_d, 0);
    arg->f_6c0 = arg_c;
    arg->f_6c4 = arg_d;
    r2_fn_000fa2b4(arg->f_14);
    r2_fn_00324c74((((void *)( arg))) + 0x6cc);
  }
  return (u8) (status != 0);
}
