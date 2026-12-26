/* GT PSP EBOOT 0x000cd858 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cd858_op(GenObj_t16_arg0_2e2108 *ctx, GenObj_t16_arg1_dcc0bc *ctx_b, void *arg_c, u32 arg_d, u32 arg_e, u32 arg_f)
{
  GenFrame_000cd858 frame;
  s32 status;
  u32 outcome;
  ctx->f_1ac = ctx->f_19c;
  ctx->f_10 = ctx->f_14;
  ctx->f_4 = ctx->f_0;
  ctx->f_1b0 = ctx->f_1a0;
  ctx->f_1b4 = ctx->f_1a4;
  ctx->f_1b8 = ctx->f_1a8;
  ctx->f_24 = 0;
  ctx->f_34 = 0;
  ctx->f_28 = 0;
  ctx->f_5a = 0;
  ctx->f_5b = 0;
  ctx->f_5c = 0;
  outcome = ctx->f_2c;
  ctx->f_19c = ctx_b->f_0;
  frame.f_3c = ctx_b->f_4;
  ctx->f_1a0 = frame.f_3c;
  frame.f_38 = ctx_b->f_8;
  ctx->f_1a4 = frame.f_38;
  frame.f_34 = ctx_b->f_c;
  ctx->f_1a8 = frame.f_34;
  frame.f_40 = ctx->f_19c;
  r2_fn_003468d4(&frame.f_40, &frame.f_40, &ctx->f_1ac);
  ctx->f_1bc = frame.f_40;
  ctx->f_1c4 = frame.f_38;
  ctx->f_1c8 = frame.f_34;
  ctx->f_1c0 = frame.f_3c;
  frame.f_44 = ctx_b->f_c;
  frame.f_50 = ctx_b->f_0;
  frame.f_4c = ctx_b->f_4;
  frame.f_48 = ctx_b->f_8;
  r2_fn_000ccb0c(ctx, &frame.f_50, arg_d);
  r2_fn_000cca14(ctx, arg_d);
  r2_fn_000cca60(ctx, arg_d);
  r2_fn_000cd2ac(ctx, arg_e, arg_f, arg_d);
  status = r2_fn_000ccab4(ctx);
  if (status != 0)
  {
    r2_fn_000d70ac(arg_e, arg_f);
  }
  r2_fn_000cd3e0(ctx, arg_f, arg_e, arg_d);
  r2_fn_000ccd78(ctx, arg_f, arg_e);
  r2_fn_000ccdc4(ctx, arg_f, arg_e, arg_c, arg_d);
  r2_fn_000ccccc(ctx, arg_f, arg_e);
  if ((ctx->f_27 != '\x01') && (ctx->f_25 != '\x01'))
  {
    r2_fn_000cd0e4(ctx, arg_c, arg_e, arg_f, outcome);
    r2_fn_000cd034(ctx, arg_c, arg_d, outcome);
    r2_fn_000ccad8(ctx);
  }
  return;
}
