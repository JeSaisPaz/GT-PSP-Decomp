/* GT PSP EBOOT 0x0015cbe8 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_0015cbe8(float fvalue, GenObj_r3_rows_arg1_570bc0 *object2, float *object3)
{
  s32 state;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue2 = fvalue;
  if (fvalue < 0.0f)
  {
    fvalue2 = gt_fpu_neg(fvalue);
  }
  state = object2->f_0;
  if (state == 2)
  {
    fvalue3 = (float) gen_callee_00345d7c(gt_fpu_sub(fvalue2, gt_fpu_from_bits(object2->f_4)));
    fvalue2 = gt_fpu_add(gt_fpu_mul(fvalue3, gt_fpu_from_bits(object2->f_c)), gt_fpu_from_bits(object2->f_8));
    if (object3 != 0)
    {
      fvalue4 = 0.02f;
      if (0.01f <= fvalue3)
      {
        fvalue4 = gt_fpu_add(fvalue3, fvalue3);
      }
      *object3 = gt_fpu_div(gt_fpu_from_bits(object2->f_c), fvalue4);
    }
  }
  else
    if (state == 3)
  {
    fvalue3 = gt_fpu_mul(fvalue2, fvalue2);
    fvalue4 = gt_fpu_mul(fvalue3, fvalue3);
    fvalue3 = gt_fpu_mul(fvalue2, fvalue3);
    fvalue2 = gt_fpu_add(gt_fpu_mul(gt_fpu_mul(fvalue4, fvalue4), gt_fpu_from_bits(object2->f_c)), gt_fpu_mul(fvalue2, gt_fpu_from_bits(object2->f_8)));
    if (object3 != 0)
    {
      *object3 = gt_fpu_add(gt_fpu_from_bits(object2->f_8), gt_fpu_mul(gt_fpu_mul(gt_fpu_mul(fvalue3, fvalue4), gt_fpu_from_bits(object2->f_c)), 8.0f));
    }
  }
  else
    if (state == 1)
  {
    fvalue3 = gt_fpu_from_bits(object2->f_c);
    fvalue4 = gt_fpu_sub(fvalue2, gt_fpu_from_bits(object2->f_4));
    fvalue2 = gt_fpu_add(gt_fpu_mul(gt_fpu_mul(fvalue4, fvalue4), fvalue3), gt_fpu_from_bits(object2->f_8));
    if (object3 != 0)
    {
      *object3 = gt_fpu_mul(fvalue4, gt_fpu_add(fvalue3, fvalue3));
    }
  }
  else
    if (object3 != 0)
  {
    *object3 = 1.0f;
  }
  if (fvalue < 0.0f)
  {
    fvalue2 = gt_fpu_neg(fvalue2);
  }
  return fvalue2;
}


