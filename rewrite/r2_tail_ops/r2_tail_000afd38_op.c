/* GT PSP EBOOT 0x000afd38 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000afd38_op(GenObj_t11_arg0_59ef09 *ctx, void *arg_b)
{
  GenFrame_000afd38 frame;
  u32 outcome;
  s32 index;
  u32 index_b;
  frame.f_20[0] = ctx->f_4;
  r2_fn_003ad5e4(arg_b, frame.f_20);
  if (ctx->f_4 == 0)
  {
    index = ctx->f_c;
  }
  else
  {
    index_b = 0;
    index = ctx->f_0;
    while (1)
    {
      r2_fn_003ad610(arg_b, index + index_b);
      index_b = index_b + 1;
      if ((((u32)( ctx->f_4))) <= index_b)
        break;
      index = ctx->f_0;
    }

    index = ctx->f_c;
  }
  r2_fn_000b6424(arg_b, GT_LOAD_P(u32, ctx->f_8), ((index + 0x1fU) >> 5) << 2);
  outcome = r2_fn_p_003ad610(arg_b, ((u8 *) ctx) + 0x12);
  r2_fn_p_003ad63c(outcome, ((u8 *) ctx) + 0x13);
  return;
}
