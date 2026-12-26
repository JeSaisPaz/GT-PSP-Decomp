/* GT PSP EBOOT 0x000b1ed4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b1ed4_op(float fvalue, float fvalue2, GenObj_t18_arg2_ef3e32 *ctx_c, GenObj_t18_arg3_905fb6 *ctx_d)
{
  u8 slot;
  float *ref;
  float *ref_b;
  float *ref_c;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  fvalue7 = ctx_c->f_0;
  fvalue6 = ctx_d->f_20;
  fvalue5 = ctx_d->f_28;
  fvalue4 = GenSubF(GenMulF(GenSubF(ctx_c->f_4, ctx_c->f_c), fvalue6), GenMulF(GenSubF(fvalue7, ctx_c->f_8), fvalue5));
  ref = &ctx_c->f_8;
  fvalue3 = GenAddF(GenMulF(GenSubF(fvalue7, ctx_c->f_8), fvalue6), GenMulF(GenSubF(ctx_c->f_4, ctx_c->f_c), fvalue5));
  ref_c = &ctx_c->f_4;
  ref_b = &ctx_c->f_c;
  if (fvalue4 == 0.0f)
  {
    slot = 4;
    if (!(0.0f < fvalue3))
    {
      slot = 5;
    }
  }
  else
    if (fvalue3 == 0.0f)
  {
    slot = 6;
    if (!(0.0f < fvalue4))
    {
      slot = 7;
    }
  }
  else
  {
    slot = 0;
    if (!(0.0f < fvalue3))
    {
      slot = 2;
    }
    ctx_c->f_40 = 1.12104e-44f;
    slot = slot | (fvalue4 <= 0.0f);
    fvalue6 = ctx_d->f_20;
    fvalue5 = ctx_d->f_28;
  }
  fvalue8 = GenMulF(fvalue5, fvalue2);
  fvalue10 = ctx_d->f_8;
  fvalue5 = GenMulF(fvalue, fvalue5);
  fvalue2 = GenMulF(fvalue6, fvalue2);
  fvalue9 = ctx_d->f_0;
  fvalue6 = GenMulF(fvalue6, fvalue);
  switch (slot)
  {
    case 0:
      ctx_c->f_30 = GenSubF(GenSubF(ctx_c->f_18, fvalue9), fvalue2);
      ctx_c->f_38 = GenAddF(fvalue6, GenSubF(ctx_c->f_18, fvalue9));
      ctx_c->f_3c = GenAddF(fvalue5, GenSubF(ctx_c->f_1c, fvalue10));
      ctx_c->f_34 = GenSubF(GenSubF(ctx_c->f_1c, fvalue10), fvalue8);
      ctx_c->f_28 = GenSubF(GenSubF(ctx_c->f_10, fvalue9), fvalue2);
      ctx_c->f_2c = GenSubF(GenSubF(ctx_c->f_14, fvalue10), fvalue8);
      ctx_c->f_20 = GenSubF(GenAddF(fvalue9, ctx_c->f_10), fvalue2);
      ctx_c->f_24 = GenSubF(GenAddF(fvalue10, ctx_c->f_14), fvalue8);
      ctx_c->f_18 = GenSubF(GenAddF(fvalue9, *ref), fvalue2);
      ctx_c->f_1c = GenSubF(GenAddF(fvalue10, *ref_b), fvalue8);
      ctx_c->f_10 = GenAddF(fvalue6, GenAddF(fvalue9, *ref));
      ctx_c->f_14 = GenAddF(fvalue5, GenAddF(fvalue10, *ref_b));
      *ref = GenAddF(fvalue6, GenAddF(fvalue9, ctx_c->f_0));
      *ref_b = GenAddF(fvalue5, GenAddF(fvalue10, *ref_c));
      ctx_c->f_0 = GenAddF(fvalue6, GenSubF(ctx_c->f_0, fvalue9));
      *ref_c = GenAddF(fvalue5, GenSubF(*ref_c, fvalue10));
      return;

    case 1:
      ctx_c->f_30 = GenAddF(fvalue6, GenSubF(ctx_c->f_18, fvalue9));
      ctx_c->f_38 = GenAddF(fvalue6, GenAddF(fvalue9, ctx_c->f_18));
      ctx_c->f_3c = GenAddF(fvalue5, GenAddF(fvalue10, ctx_c->f_1c));
      ctx_c->f_34 = GenAddF(fvalue5, GenSubF(ctx_c->f_1c, fvalue10));
      ctx_c->f_28 = GenAddF(fvalue6, GenSubF(ctx_c->f_10, fvalue9));
      ctx_c->f_2c = GenAddF(fvalue5, GenSubF(ctx_c->f_14, fvalue10));
      ctx_c->f_20 = GenSubF(GenSubF(ctx_c->f_10, fvalue9), fvalue2);
      ctx_c->f_24 = GenSubF(GenSubF(ctx_c->f_14, fvalue10), fvalue8);
      ctx_c->f_18 = GenSubF(GenSubF(*ref, fvalue9), fvalue2);
      ctx_c->f_1c = GenSubF(GenSubF(*ref_b, fvalue10), fvalue8);
      ctx_c->f_10 = GenSubF(GenAddF(fvalue9, *ref), fvalue2);
      ctx_c->f_14 = GenSubF(GenAddF(fvalue10, *ref_b), fvalue8);
      *ref = GenSubF(GenAddF(fvalue9, ctx_c->f_0), fvalue2);
      *ref_b = GenSubF(GenAddF(fvalue10, *ref_c), fvalue8);
      ctx_c->f_0 = GenAddF(fvalue6, GenAddF(fvalue9, ctx_c->f_0));
      *ref_c = GenAddF(fvalue5, GenAddF(fvalue10, *ref_c));
      return;

    case 2:
      ctx_c->f_30 = GenSubF(GenAddF(fvalue9, ctx_c->f_18), fvalue2);
      ctx_c->f_38 = GenSubF(GenSubF(ctx_c->f_18, fvalue9), fvalue2);
      ctx_c->f_3c = GenSubF(GenSubF(ctx_c->f_1c, fvalue10), fvalue8);
      ctx_c->f_34 = GenSubF(GenAddF(fvalue10, ctx_c->f_1c), fvalue8);
      ctx_c->f_28 = GenSubF(GenAddF(fvalue9, ctx_c->f_10), fvalue2);
      ctx_c->f_2c = GenSubF(GenAddF(fvalue10, ctx_c->f_14), fvalue8);
      ctx_c->f_20 = GenAddF(fvalue6, GenAddF(fvalue9, ctx_c->f_10));
      ctx_c->f_24 = GenAddF(fvalue5, GenAddF(fvalue10, ctx_c->f_14));
      ctx_c->f_18 = GenAddF(fvalue6, GenAddF(fvalue9, *ref));
      ctx_c->f_1c = GenAddF(fvalue5, GenAddF(fvalue10, *ref_b));
      ctx_c->f_10 = GenAddF(fvalue6, GenSubF(*ref, fvalue9));
      ctx_c->f_14 = GenAddF(fvalue5, GenSubF(*ref_b, fvalue10));
      *ref = GenAddF(fvalue6, GenSubF(ctx_c->f_0, fvalue9));
      *ref_b = GenAddF(fvalue5, GenSubF(*ref_c, fvalue10));
      ctx_c->f_0 = GenSubF(GenSubF(ctx_c->f_0, fvalue9), fvalue2);
      *ref_c = GenSubF(GenSubF(*ref_c, fvalue10), fvalue8);
      return;

    case 3:
      ctx_c->f_30 = GenAddF(fvalue6, GenAddF(fvalue9, ctx_c->f_18));
      ctx_c->f_38 = GenSubF(GenAddF(fvalue9, ctx_c->f_18), fvalue2);
      ctx_c->f_3c = GenSubF(GenAddF(fvalue10, ctx_c->f_1c), fvalue8);
      ctx_c->f_34 = GenAddF(fvalue5, GenAddF(fvalue10, ctx_c->f_1c));
      ctx_c->f_28 = GenAddF(fvalue6, GenAddF(fvalue9, ctx_c->f_10));
      ctx_c->f_2c = GenAddF(fvalue5, GenAddF(fvalue10, ctx_c->f_14));
      ctx_c->f_20 = GenAddF(fvalue6, GenSubF(ctx_c->f_10, fvalue9));
      ctx_c->f_24 = GenAddF(fvalue5, GenSubF(ctx_c->f_14, fvalue10));
      ctx_c->f_18 = GenAddF(fvalue6, GenSubF(*ref, fvalue9));
      ctx_c->f_1c = GenAddF(fvalue5, GenSubF(*ref_b, fvalue10));
      ctx_c->f_10 = GenSubF(GenSubF(*ref, fvalue9), fvalue2);
      ctx_c->f_14 = GenSubF(GenSubF(*ref_b, fvalue10), fvalue8);
      *ref = GenSubF(GenSubF(ctx_c->f_0, fvalue9), fvalue2);
      *ref_b = GenSubF(GenSubF(*ref_c, fvalue10), fvalue8);
      ctx_c->f_0 = GenSubF(GenAddF(fvalue9, ctx_c->f_0), fvalue2);
      *ref_c = GenSubF(GenAddF(fvalue10, *ref_c), fvalue8);
      return;

    case 4:
      ctx_c->f_0 = GenAddF(fvalue7, GenAddF(fvalue9, fvalue6));
      *ref_c = GenAddF(*ref_c, GenAddF(fvalue10, fvalue5));
      *ref = GenAddF(*ref, GenSubF(fvalue9, fvalue2));
      *ref_b = GenAddF(*ref_b, GenSubF(fvalue10, fvalue8));
      ctx_c->f_10 = GenAddF(ctx_c->f_10, GenSubF(GenNegF(fvalue9), fvalue2));
      ctx_c->f_1c = GenAddF(ctx_c->f_1c, GenSubF(fvalue5, fvalue10));
      ctx_c->f_14 = GenAddF(ctx_c->f_14, GenSubF(GenNegF(fvalue10), fvalue8));
      ctx_c->f_18 = GenAddF(ctx_c->f_18, GenSubF(fvalue6, fvalue9));
      return;

    case 5:
      ctx_c->f_0 = GenAddF(fvalue7, GenSubF(GenNegF(fvalue9), fvalue2));
      *ref_c = GenAddF(*ref_c, GenSubF(GenNegF(fvalue10), fvalue8));
      *ref = GenAddF(*ref, GenSubF(fvalue6, fvalue9));
      *ref_b = GenAddF(*ref_b, GenSubF(fvalue5, fvalue10));
      ctx_c->f_10 = GenAddF(ctx_c->f_10, GenAddF(fvalue9, fvalue6));
      ctx_c->f_1c = GenAddF(ctx_c->f_1c, GenSubF(fvalue10, fvalue8));
      ctx_c->f_14 = GenAddF(ctx_c->f_14, GenAddF(fvalue10, fvalue5));
      ctx_c->f_18 = GenAddF(ctx_c->f_18, GenSubF(fvalue9, fvalue2));
      return;

    case 6:
      ctx_c->f_0 = GenAddF(fvalue7, GenSubF(fvalue6, fvalue9));
      *ref_c = GenAddF(*ref_c, GenSubF(fvalue5, fvalue10));
      *ref = GenAddF(*ref, GenAddF(fvalue9, fvalue6));
      *ref_b = GenAddF(*ref_b, GenAddF(fvalue10, fvalue5));
      ctx_c->f_10 = GenAddF(ctx_c->f_10, GenSubF(fvalue9, fvalue2));
      ctx_c->f_1c = GenAddF(ctx_c->f_1c, GenSubF(GenNegF(fvalue10), fvalue8));
      ctx_c->f_14 = GenAddF(ctx_c->f_14, GenSubF(fvalue10, fvalue8));
      ctx_c->f_18 = GenAddF(ctx_c->f_18, GenSubF(GenNegF(fvalue9), fvalue2));
      return;

    case 7:
      ctx_c->f_0 = GenAddF(fvalue7, GenSubF(fvalue9, fvalue2));
      *ref_c = GenAddF(*ref_c, GenSubF(fvalue10, fvalue8));
      *ref = GenAddF(*ref, GenSubF(GenNegF(fvalue9), fvalue2));
      *ref_b = GenAddF(*ref_b, GenSubF(GenNegF(fvalue10), fvalue8));
      ctx_c->f_10 = GenAddF(ctx_c->f_10, GenSubF(fvalue6, fvalue9));
      ctx_c->f_1c = GenAddF(ctx_c->f_1c, GenAddF(fvalue10, fvalue5));
      ctx_c->f_14 = GenAddF(ctx_c->f_14, GenSubF(fvalue5, fvalue10));
      ctx_c->f_18 = GenAddF(ctx_c->f_18, GenAddF(fvalue9, fvalue6));

  }

  return;
}
