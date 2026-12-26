/* GT PSP EBOOT 0x000dac58 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000dac58_op(GenObj_t11_arg0_c70b4e *arg, s32 arg_b)
{
  u32 slot;
  s32 status;
  s32 index;
  index = 0;
  if ((((s32)( (((u32)( GT_LOAD_P(GenObj_t11_GenObjNest_000dac58_1, arg->f_130)->f_4)))))) < arg_b)
  {
    do
    {
      status = r2_fn_a_000d0c9c((((void *)( arg))) + 4);
      index = index + 1;
      if ((status != 0) && (arg->f_5bc == '\0'))
      {
        return 0;
      }
      r2_fn_0032a2b8(5000);
      if (arg_b <= (((s32)( (((u32)( GT_LOAD_P(GenObj_t11_GenObjNest_000dac58_1, arg->f_130)->f_4)))))))
      {
        return 1;
      }
      slot = 0;
    }
    while (index != 0x4651);
  }
  else
  {
    slot = 1;
  }
  return slot;
}
