/* GT PSP EBOOT 0x000caf14 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000caf14_op(GenObj_t06_arg0_c247c9 *ctx, u32 arg_b, u32 arg_c, u32 arg_d, u32 arg_e)
{
  ctx->f_0 = arg_b;
  ctx->f_4 = arg_c;
  ctx->f_8 = arg_d;
  ctx->f_c = arg_e;
  ctx->f_124 = 0;
  ctx->f_a0 = 0;
  ctx->f_a4 = 0;
  ctx->f_a5 = 0;
  r2_fn_a_000caa34(ctx);
  return;
}
