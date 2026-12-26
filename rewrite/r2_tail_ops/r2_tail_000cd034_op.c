/* GT PSP EBOOT 0x000cd034 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cd034_op(GenObj_t07_arg0_ff3799 *ctx, u8 *ctx_b, u32 arg_c, u32 arg_d)
{
  float fvalue;
  s32 outcome;
  if ((ctx->f_34 != '\0') && (ctx->f_2c != 0))
  {
    fvalue = r2_fn_000f6e64(arg_c, ctx->f_2c - 1, 0);
    fvalue = r2_fn_000f717c(fvalue, ctx->f_4, ctx->f_0, arg_c);
    outcome = r2_fn_000ccc80(fvalue, ctx, ctx_b);
    if ((*ctx_b) != '\0')
    {
      r2_fn_000cc934(ctx, arg_d, outcome);
    }
    ctx->f_140 = GenBitsF32((u32) outcome);
  }
  return;
}
