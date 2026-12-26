/* GT PSP EBOOT 0x000a7868 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a7868_op(GenObj_t02_arg2_0e669a *ctx, u32 arg_b, GenObj_t02_arg2_0e669a *ctx_c)
{
  float fvalue;
  fvalue = ctx_c->f_0;
  ctx->f_0 = ctx_c->f_4;
  ctx->f_4 = GenNegF(fvalue);
  r2_fn_00346d90(ctx, arg_b, ctx);
  return;
}
