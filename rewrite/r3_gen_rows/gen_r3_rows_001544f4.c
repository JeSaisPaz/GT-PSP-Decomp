/* GT PSP EBOOT 0x001544f4 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_001544f4(float fvalue, GenObj_r3_rows_arg1_7407bd *value2, s32 value3)
{
  u32 word;
  GenObj_r3_rows_001544f4_tmp2 *entry;
  GenObj_r3_rows_001544f4_fval *entry2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  fvalue4 = 0.0f;
  fvalue2 = 0.0f;
  entry = GT_LOAD_P(GenObj_r3_rows_001544f4_tmp2, value2->f_c);
  word = (u32) entry->f_140e;
  entry2 = (void *) ((((void *) entry) + ((value3 >> 1) * 0x74)) + 0x360);
  if (gen_arru8_004ef440[word * 0x18] != '\0')
  {
    fvalue2 = gt_fpu_sub(fvalue, entry2->f_0);
    if (fvalue2 < 0.0f)
    {
      fvalue4 = gt_fpu_neg(gt_fpu_mul(gt_fpu_mul(fvalue2, fvalue2), entry2->f_3c));
    }
    fvalue5 = entry2->f_10;
    fvalue3 = (float) gen_callee_00154410(value2, value3);
    fvalue2 = 0.0f;
    fvalue5 = gt_fpu_add(gt_fpu_sub(fvalue, fvalue5), fvalue3);
    if (fvalue5 < 0.0f)
    {
      fvalue2 = ((float *) (void *) gen_arru8_004ef448)[word * 6];
      if (gt_fpu_neg(((float *) (void *) gen_arru8_004ef444)[word * 6]) < fvalue5)
      {
        fvalue2 = gt_fpu_div(gt_fpu_mul(fvalue5, fvalue2), gt_fpu_neg(((float *) (void *) gen_arru8_004ef444)[word * 6]));
      }
      fvalue2 = gt_fpu_mul(gt_fpu_mul(fvalue2, *((float *) ((((void *) entry) + ((value3 >> 1) * 4)) + 0x13d0))), 0.5f);
    }
    fvalue2 = gt_fpu_add(fvalue4, gt_fpu_sub(fvalue2, gt_fpu_mul(fvalue3, entry2->f_14)));
  }
  return fvalue2;
}

