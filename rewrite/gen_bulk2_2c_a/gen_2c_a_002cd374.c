/* GT PSP EBOOT 0x002cd374 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cd374(float fvalue, GenObj_2c_a_arg1_81c1b0 *object2)
{
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float ratio;
  if (object2->f_c == 0.0f)
  {
    object2->f_4 = 1.0f;
  }
  else
  {
    fvalue2 = 1.0f;
    if (0.0f <= object2->f_0)
    {
      fvalue2 = gen_callee_00380a2c(object2->f_0, gt_fpu_neg(object2->f_c));
      fvalue2 = gt_fpu_mul(fvalue2, object2->f_8);
      /* c.lt.s + bc1fl: !(value < 1000), so NaN is clamped too. */
      if (!(fvalue2 < 1000.0f))
      {
        fvalue2 = 1000.0f;
      }
      fvalue3 = object2->f_4;
    }
    else
    {
      fvalue3 = object2->f_4;
    }
    if (fvalue3 < fvalue2)
    {
      fvalue3 = object2->f_14;
    }
    else
    {
      fvalue3 = object2->f_10;
    }
    fvalue6 = 20.0f;
    fvalue5 = -120.0f;
    fvalue2 = gen_callee_003807a8(fvalue2);
    fvalue2 = gt_fpu_mul(gt_fpu_mul(fvalue2, 0.30103f), fvalue6);
    if (fvalue2 < fvalue5)
    {
      fvalue2 = fvalue5;
    }
    fvalue4 = gen_callee_003807a8(object2->f_4);
    fvalue6 = gt_fpu_mul(gt_fpu_mul(fvalue4, 0.30103f), fvalue6);
    if (fvalue6 < fvalue5)
    {
      fvalue6 = fvalue5;
    }
    fvalue3 = gt_fpu_mul(fvalue3, fvalue);
    if (!(fvalue3 < 1.0f))
    {
      fvalue3 = 1.0f;
    }
    fvalue2 = gen_callee_00380954(gt_fpu_mul(gt_fpu_mul(gt_fpu_add(fvalue6, gt_fpu_mul(fvalue3, gt_fpu_sub(fvalue2, fvalue6))), 0.05f), 2.3025851f));
    object2->f_4 = fvalue2;
    ratio = gt_fpu_div(object2->f_1c, object2->f_0);
    /* c.lt.s f2,f1 + bc1t + delay store: NaN takes the ratio. */
    if (!(fvalue2 < ratio))
    {
      fvalue2 = ratio;
    }
    object2->f_4 = fvalue2;
  }
  return;
}
