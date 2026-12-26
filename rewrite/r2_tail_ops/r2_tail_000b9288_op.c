/* GT PSP EBOOT 0x000b9288 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wcast-align"

float r2_tail_000b9288_op(float fvalue, float fvalue2, GenObj_tailfin_arg2_40ac7e *arg_c, GenObj_tailfin_arg3_fb038d *ctx_d, GenObj_tailfin_arg4_dc4913 *arg_e, GenObj_tailfin_arg5_92cdaf *arg_f, u32 arg_g)
{
  GenObj_tailfin_000b9288_tmp *item;
  GenObj_tailfin_000b9288_tmp2 *item_b;
  s32 outcome;
  s32 index;
  s32 count;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  if (fvalue <= fvalue2)
  {
    return 0.0f;
  }
  outcome = ((s32)( arg_c->f_12));
  item = r2_fn_0013e68c(GT_LOAD_P(GenObj_tailfin_000b9288_tmp, ctx_d->f_0), 0, outcome);
  item_b = ((void *)( GT_LOAD_P(GenObj_tailfin_000b9288_tmp, ctx_d->f_0)));
  fvalue5 = *(((float *)( ((((void *)(((u8 *)((((void *)( item))) + (outcome * 4))) + (8))))))));
  fvalue4 = GenDivF(GenMulF(item_b->f_13cc, 0.5f), item_b->f_328);
  item = r2_fn_0013e68c(item_b, 0, outcome);
  fvalue4 = (float) r2_fn_001428c0(fvalue4, (((void *)( item))) + 0x224);
  item = r2_fn_0013e68c(GT_LOAD_P(GenObj_tailfin_000b9288_tmp, ctx_d->f_0), 0, outcome);
  fvalue4 = GenMulF(GenMulF(GenMulF(GenMulF(fvalue5, fvalue4), item->f_16c), GT_LOAD_P(GenObj_tailfin_000b9288_tmp, ctx_d->f_0)->f_137c), GT_LOAD_P(GenObj_tailfin_000b9288_tmp, ctx_d->f_0)->f_1350);
  item = r2_fn_c_000db13c(ctx_d->f_8, ctx_d->f_c);
  if (item->f_54 == 0)
  {
    fvalue5 = 0.0f;
    index = 0;
    count = 0;
    do
    {
      count = count + 1;
      fvalue5 = GenAddF(fvalue5, *(((float *)( (((u8 *)( GT_LOAD_P(void, ctx_d->f_4))) + index * 0x118 + 0xcc)))));
      do
      {
        index = index + 1;
        if (3 < index)
        {
          if (count != 0)
          {
            fvalue4 = GenDivF(GenMulF(fvalue4, fvalue5), (float) count);
          }
          goto label_1;
        }
      }
      while (1 < index);
    }
    while (1);
  }
  label_1:
  item = GT_LOAD_P(GenObj_tailfin_000b9288_tmp, ctx_d->f_0);

  if (0.0f < arg_f->f_4)
  {
    if (item->f_1360 < 55.555557f)
    {
      fvalue5 = arg_f->f_1a8;
      goto label_2;
    }
    if (499 < item->f_13e0)
    {
      fvalue5 = arg_f->f_1a8;
      goto label_2;
    }
    fvalue4 = GenMulF(fvalue4, arg_f->f_4);
  }
  fvalue5 = arg_f->f_1a8;
  label_2:
  if (0.0f < fvalue5)
  {
    fvalue3 = (float) r2_fn_000b74b8(fvalue, outcome, arg_f, arg_g);
    fvalue5 = GenAddF(GenSubF(1.0f, fvalue5), GenMulF(fvalue5, fvalue3));
    if (fvalue5 < 0.1f)
    {
      fvalue5 = 0.1f;
    }
    fvalue4 = GenMulF(fvalue4, fvalue5);
  }

  fvalue5 = arg_e->f_48;
  if (arg_c->f_28 == '\x01')
  {
    fvalue5 = 0.0f;
  }
  fvalue4 = GenMulF(GenMulF(GenMulF(fvalue4, 9.8f), GenAddF(GenAddF(fvalue5, GenAddF(GenMulF(fvalue, GenMulF(fvalue, arg_e->f_44)), 1.0f)), GenAddF(fvalue5, GenAddF(GenMulF(fvalue2, GenMulF(fvalue2, arg_e->f_44)), 1.0f)))), 0.5f);
  fvalue5 = GenDivF(1.0f, GenAddF(fvalue4, fvalue4));
  fvalue4 = item->f_13ac;
  if (item->f_13ac < fvalue5)
  {
    fvalue4 = fvalue5;
  }
  fvalue5 = (float) r2_fn_00345cc8(gt_fpu_from_bits(arg_c->f_1c));
  return GenAddF(GenMulF(GenMulF(fvalue4, GenSubF(1.0f, fvalue5)), GenMulF(GenAddF(fvalue, fvalue2), GenSubF(fvalue, fvalue2))), 0.0f);
}
