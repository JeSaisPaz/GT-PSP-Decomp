/* GT PSP EBOOT 0x001559f0 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_001559f0(float fvalue, GenObj_r3_rows_arg1_79ad93 *object2)
{
  GenObj_r3_rows_001559f0_tmp *entry;
  GenObj_r3_rows_001559f0_ptr *entry2;
  float fvalue2;
  float fvalue3;
  entry2 = GT_LOAD_P(GenObj_r3_rows_001559f0_ptr, object2->f_8);
  if ((GT_LOAD_P(GenObj_r3_rows_GenObjNest_001559f0_1, object2->f_c)->f_5c < gt_fpu_sub(entry2->f_18, entry2->f_48)) && ((fvalue2 = gt_fpu_add(gt_fpu_add(gt_fpu_mul(entry2->f_6cc, entry2->f_64), gt_fpu_mul(entry2->f_6d0, entry2->f_68)), gt_fpu_mul(entry2->f_6d4, entry2->f_6c)), fvalue3 = gt_fpu_mul(entry2->f_6c, fvalue2), 0.0f < fvalue2)))
  {
    entry = gen_callee2_00155180(object2->f_0, entry2->f_0);
    if (entry->f_77 != '\0')
    {
      fvalue3 = gt_fpu_mul(fvalue3, 5.0f);
    }
    fvalue = gt_fpu_add(fvalue, gt_fpu_mul(gt_fpu_mul(fvalue3, gen_data_004ef540), -0.016683333f));
  }
  return fvalue;
}

