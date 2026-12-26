/* GT PSP EBOOT 0x000ac7b8 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ac7b8_op(GenObj_t05_arg0_007bdd *ctx)
{
  ctx->f_0 = 0;
  ctx->f_4 = 0;
  GT_STORE_P(ctx->f_18 , &ctx->f_c);
  ctx->f_1c = 0;
  ctx->f_c = 0;
  ctx->f_10 = 0;
  GT_STORE_P(ctx->f_14 , &ctx->f_c);
  r2_fn_00324d34((((void *)( ctx))) + 0x20);
  return;
}
