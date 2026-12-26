/* GT PSP EBOOT 0x000e0b80 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000e0b80_op(GenObj_t04_arg0_ad1b1c *ctx, void *arg_b)
{
  s32 status;
  status = GT_LOAD_P(GenObj_t04_GenObjNest_000e0b80_1, ctx->f_0)->f_124;
  if (status != 0)
  {
    r2_fn_00375a88(arg_b, GT_LOAD_P(GenObj_t04_GenObjNest_000e0b80_1, ctx->f_0)->f_120, status << 1);
  }
  return status;
}
