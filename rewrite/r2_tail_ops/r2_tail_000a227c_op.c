/* GT PSP EBOOT 0x000a227c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a227c_op(GenObj_tail_arg0_dfce6a *ctx)
{
  if (GT_LOAD_P(GenObj_tail_GenObjNest_000a227c_1, ctx->f_0)->f_4cc != '\0')
  {
    GT_LOAD_P(GenObj_tail_GenObjNest_000a227c_1, ctx->f_0)->f_4cc = 0;
    r2_fn_000a1a0c(ctx);
  }
  r2_fn_000a21a4(ctx);
  GT_LOAD_P(GenObj_tail_GenObjNest_000a227c_1, ctx->f_0)->f_4cc = 1;
  return;
}
