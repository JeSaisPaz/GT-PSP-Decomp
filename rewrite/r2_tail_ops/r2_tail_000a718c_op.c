/* GT PSP EBOOT 0x000a718c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a718c_op(GenObj_t02_arg0_3e00e3 *ctx)
{
  ctx->f_0 = 0;
  ctx->f_4 = 0;
  ctx->f_8 = 0;
  ctx->f_c = 0;
  ctx->f_10 = 0;
  ctx->f_14 = 0;
  ctx->f_18 = 0;
  ctx->f_1c = 0;
  r2_fn_00324dcc((((void *)( ctx))) + 0x20);
  ctx->f_48 = 0xffffffff;
  ctx->f_2dc = 0;
  ctx->f_4c = 0;
  ctx->f_50 = 0;
  ctx->f_54 = 0;
  ctx->f_58 = 0;
  return;
}
