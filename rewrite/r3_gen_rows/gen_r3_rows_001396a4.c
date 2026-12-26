/* GT PSP EBOOT 0x001396a4 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_001396a4(float fvalue, GenObj_r3_rows_arg1_6267f1 *value2, s32 value3)
{
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  if (gen_u8_004da655 == '\0')
  {
    if (fvalue < 0.0f)
    {
      fvalue3 = gt_fpu_neg(fvalue);
      if (fvalue < (-1.0f))
      {
        fvalue = -1.0f;
        fvalue3 = 1.0f;
      }
      fvalue5 = value2->f_20;
      fvalue2 = value2->f_1c;
      fvalue3 = (float) gen_callee_00345d7c(gt_fpu_sub(fvalue3, value2->f_18));
      fvalue2 = gt_fpu_add(fvalue2, gt_fpu_mul(fvalue5, fvalue3));
      if (gen_u8_004eea48 != '\0')
      {
        fvalue3 = gt_fpu_neg(((float *) (void *) gen_arru8_004eea40)[value3]);
        if (fvalue3 < fvalue)
        {
          fvalue4 = value2->f_20;
          fvalue6 = value2->f_1c;
          fvalue5 = (float) gen_callee_00345d7c(gt_fpu_sub(((float *) (void *) gen_arru8_004eea40)[value3], value2->f_18));
          fvalue2 = gt_fpu_add(gt_fpu_mul(fvalue2, gt_fpu_sub(1.0f, ((float *) (void *) gen_arru8_004eea38)[value3])), gt_fpu_mul(gt_fpu_div(gt_fpu_mul(gt_fpu_add(fvalue6, gt_fpu_mul(fvalue4, fvalue5)), gt_fpu_mul(fvalue, fvalue)), gt_fpu_mul(fvalue3, fvalue3)), ((float *) (void *) gen_arru8_004eea38)[value3]));
        }
      }
    }
    else
    {
      if (1.0f < fvalue)
      {
        fvalue = 1.0f;
      }
      fvalue5 = value2->f_30;
      fvalue2 = gt_fpu_neg(value2->f_2c);
      fvalue3 = (float) gen_callee_00345d7c(gt_fpu_sub(fvalue, value2->f_28));
      fvalue2 = gt_fpu_sub(fvalue2, gt_fpu_mul(fvalue5, fvalue3));
      if (gen_u8_004eea48 != '\0')
      {
        fvalue3 = ((float *) (void *) gen_arru8_004eea30)[value3];
        if (fvalue < fvalue3)
        {
          fvalue6 = value2->f_2c;
          fvalue4 = value2->f_30;
          fvalue5 = (float) gen_callee_00345d7c(gt_fpu_sub(fvalue3, value2->f_28));
          fvalue2 = gt_fpu_add(gt_fpu_mul(fvalue2, gt_fpu_sub(1.0f, ((float *) (void *) gen_arru8_004eea28)[value3])), gt_fpu_mul(gt_fpu_div(gt_fpu_mul(gt_fpu_sub(gt_fpu_neg(fvalue6), gt_fpu_mul(fvalue4, fvalue5)), gt_fpu_mul(fvalue, fvalue)), gt_fpu_mul(fvalue3, fvalue3)), ((float *) (void *) gen_arru8_004eea28)[value3]));
        }
      }
    }
  }
  else
  {
    fvalue2 = 0.0f;
    if (fvalue < 0.0f)
    {
      if (fvalue <= gt_fpu_neg(value2->f_20))
      {
        fvalue2 = value2->f_24;
      }
      else
      {
        fvalue2 = value2->f_18;
        if (gt_fpu_neg(fvalue2) <= fvalue)
        {
          fvalue2 = gt_fpu_div(gt_fpu_mul(gt_fpu_neg(fvalue), value2->f_1c), fvalue2);
        }
        else
        {
          fvalue2 = gt_fpu_add(value2->f_1c, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(gt_fpu_neg(fvalue), fvalue2), gt_fpu_sub(value2->f_24, value2->f_1c)), gt_fpu_sub(value2->f_20, fvalue2)));
        }
      }
    }
    else
      if (0.0f < fvalue)
    {
      if (value2->f_30 <= fvalue)
      {
        fvalue2 = gt_fpu_neg(value2->f_34);
      }
      else
      {
        fvalue2 = value2->f_28;
        if (fvalue <= fvalue2)
        {
          fvalue2 = gt_fpu_div(gt_fpu_mul(gt_fpu_neg(fvalue), value2->f_2c), fvalue2);
        }
        else
        {
          fvalue2 = gt_fpu_neg(gt_fpu_add(value2->f_2c, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(fvalue, fvalue2), gt_fpu_sub(value2->f_34, value2->f_2c)), gt_fpu_sub(value2->f_30, fvalue2))));
        }
      }
    }
  }
  return fvalue2;
}

