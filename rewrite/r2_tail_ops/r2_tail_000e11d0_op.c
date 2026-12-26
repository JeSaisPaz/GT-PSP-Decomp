/* GT PSP EBOOT 0x000e11d0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e11d0_op(GenObj_t04_arg0_063e5b *ctx, u32 arg_b)
{
  s32 status;
  status = r2_fn_000e111c(ctx);
  if (status != 0)
  {
    r2_fn_000e8b44(GT_LOAD_P(GenObj_t04_GenObjNest_000e11d0_1, ctx->f_0), arg_b);
  }
  GT_LOAD_P(GenObj_t04_GenObjNest_000e11d0_1, ctx->f_0)->f_514 = 0;
  return;
}
