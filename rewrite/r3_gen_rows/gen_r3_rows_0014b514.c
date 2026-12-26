/* GT PSP EBOOT 0x0014b514 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_0014b514(float fvalue, GenObj_r3_rows_arg1_bcba32 *value2)
{
  GenObj_r3_rows_0014b514_tmp *entry;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  entry = GT_LOAD_P(GenObj_r3_rows_0014b514_tmp, value2->f_8);
  fvalue3 = entry->f_6c4;
  if (entry->f_5f8 == 0)
  {
    fvalue3 = gt_fpu_neg(fvalue3);
  }
  fvalue2 = 1.0f;
  fvalue4 = gt_fpu_add(entry->f_57c, entry->f_580);
  if (0.0f < fvalue4)
  {
    fvalue2 = *((float *) (((((u32) entry->f_5f8) * 4) + GT_LOAD_P(void, value2->f_c)) + 0x2f0));
    fvalue2 = gt_fpu_add(gt_fpu_div(gt_fpu_add(entry->f_6ac, gt_fpu_mul(entry->f_580, fvalue2)), gt_fpu_mul(fvalue4, fvalue2)), gt_fpu_div(gt_fpu_sub(fvalue3, gt_fpu_add(fvalue, 0.1388889f)), -1.388889f));
    if (1.0f < fvalue2)
    {
      fvalue2 = 1.0f;
    }
    else
      if (fvalue2 < 0.0f)
    {
      fvalue2 = 0.0f;
    }
  }
  return fvalue2;
}

