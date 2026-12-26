/* GT PSP EBOOT 0x000b2e08 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float r2_tail_000b2e08_op(GenObj_t14_arg0_99836e *ctx, GenObj_t14_arg1_99836e *ctx_b, GenObj_t14_arg2_6be036 *arg_c)
{
  GenFrame_000b2e08 frame;
  s16 index;
  GenObj_t14_000b2e08_fval *item;
  GenObj_t14_000b2e08_fval *item_b;
  s32 outcome;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  frame.f_2a = ctx_b->f_2;
  frame.f_2b = ctx_b->f_1;
  frame.f_2c = ctx_b->f_0;
  item = r2_fn_a_000b2698(arg_c, &frame.f_2c);
  frame.f_2f = ctx->f_1;
  frame.f_2e = ctx->f_2;
  frame.f_30 = ctx->f_0;
  item_b = r2_fn_a_000b2698(arg_c, &frame.f_30);
  frame.f_28 = GenSubF(item->f_0, item_b->f_0);
  frame.f_24 = GenSubF(item->f_4, item_b->f_4);
  index = r2_fn_000b1e24(&frame.f_28);
  outcome = ((s32)( (((s16)( (index - ctx->f_2))))));
  fvalue2 = (float) r2_fn_00345d7c(GenAddF(GenMulF(frame.f_28, frame.f_28), GenMulF(frame.f_24, frame.f_24)));
  fvalue3 = item->f_0;
  fvalue = GenSubF(GenNegF(arg_c->f_84), fvalue3);
  fvalue6 = GenMulF(fvalue, fvalue);
  if ((fvalue3 < GenNegF(arg_c->f_84)) || ((fvalue5 = GenSubF(fvalue3, arg_c->f_80), fvalue6 = GenMulF(fvalue5, fvalue5), arg_c->f_80 < fvalue3)))
  {
    fvalue2 = GenAddF(fvalue2, GenMulF(fvalue6, 10.0f));
  }
  fvalue7 = (float) r2_fn_003459b8(GenMulF(GenMulF(gt_fpu_cvt_s_w(outcome), 3.1415927f), 3.0517578e-05f));
  return GenMulF(fvalue2, GenAddF(GenMulF(GenSubF(fvalue7, 1.0f), -0.5f), 1.0f));
}
