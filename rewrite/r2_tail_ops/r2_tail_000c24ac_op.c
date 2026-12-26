/* GT PSP EBOOT 0x000c24ac - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c24ac_op(float fvalue, GenObj_t16_arg1_dcf78a *ctx_b, GenObj_t16_arg2_dcc0bc *arg_c, GenObj_t16_arg3_c76783 *ctx_d, float *ctx_e)
{
  GenFrame_000c24ac frame;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  fvalue3 = ctx_b->f_4;
  fvalue2 = ctx_b->f_8;
  fvalue5 = arg_c->f_4;
  fvalue4 = arg_c->f_8;
  if (((u8) ctx_b->f_0) == '\0')
  {
    if (ctx_d != 0)
    {
      ctx_d->f_0 = GenAddF(fvalue3, GenMulF(fvalue, GenSubF(fvalue5, fvalue3)));
      ctx_d->f_4 = GenAddF(fvalue2, GenMulF(fvalue, GenSubF(fvalue4, fvalue2)));
    }
    if (ctx_e != 0)
    {
      fvalue2 = (float) r2_fn_00346430(GenNegF(GenSubF(fvalue5, fvalue3)), GenSubF(fvalue4, fvalue2));
      *ctx_e = fvalue2;
    }
  }
  else
  {
    fvalue9 = ctx_b->f_24;
    r2_fn_003458ac(fvalue9, &frame.f_60, &frame.f_5c);
    fvalue6 = ctx_b->f_18;
    frame.f_60 = GenNegF(frame.f_60);
    fvalue7 = GenSubF(fvalue3, GenMulF(fvalue6, frame.f_5c));
    fvalue8 = GenAddF(fvalue2, GenMulF(frame.f_60, fvalue6));
    fvalue3 = (float) r2_fn_00346430(GenSubF(fvalue7, fvalue3), GenSubF(fvalue2, fvalue8));
    fvalue2 = (float) r2_fn_00346430(GenSubF(fvalue7, fvalue5), GenSubF(fvalue4, fvalue8));
    if (0.0f < fvalue6)
    {
      if (fvalue2 < fvalue3)
      {
        fvalue2 = GenAddF(fvalue2, 6.2831855f);
      }
    }
    else
      if (fvalue3 < fvalue2)
    {
      fvalue3 = GenAddF(fvalue3, 6.2831855f);
    }
    if (ctx_d != 0)
    {
      fvalue4 = fvalue6;
      if (fvalue6 < 0.0f)
      {
        fvalue4 = GenNegF(fvalue6);
      }
      r2_fn_003458ac(GenAddF(fvalue3, GenMulF(fvalue, GenSubF(fvalue2, fvalue3))), &frame.f_58, &frame.f_54);
      ctx_d->f_0 = GenSubF(fvalue7, GenMulF(fvalue4, frame.f_58));
      ctx_d->f_4 = GenAddF(fvalue8, GenMulF(fvalue4, frame.f_54));
    }
    if ((ctx_e != 0) && ((*ctx_e = fvalue9, fvalue6 != 0.0f)))
    {
      *ctx_e = GenAddF(fvalue9, GenDivF(GenMulF(fvalue, ctx_b->f_2c), fvalue6));
    }
  }
  if (ctx_d != 0)
  {
    ctx_d->f_8 = GenAddF(ctx_b->f_c, GenMulF(GenSubF(arg_c->f_c, ctx_b->f_c), fvalue));
  }
  return;
}
