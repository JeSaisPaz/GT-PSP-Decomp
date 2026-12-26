/* GT PSP EBOOT 0x001532c4 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_001532c4(GenObj_r3_rows_arg0_3fd422 *object)
{
  GenObj_r3_rows_001532c4_tmp *entry;
  GenObj_r3_rows_001532c4_tmp2 *entry2;
  GenObj_r3_rows_001532c4_tmp3 *entry3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  fvalue5 = 1.0f;
  entry2 = GT_LOAD_P(GenObj_r3_rows_001532c4_tmp2, object->f_8);
  entry = GT_LOAD_P(GenObj_r3_rows_001532c4_tmp, object->f_0);
  entry3 = GT_LOAD_P(GenObj_r3_rows_001532c4_tmp3, object->f_c);
  gen_callee_0015149c(object);
  fvalue2 = entry2->f_6c4;
  entry2->f_680 = entry2->f_67c;
  fvalue6 = gt_fpu_sub(fvalue5, entry2->f_67c);
  fvalue3 = (float) gen_callee_00346430(gt_fpu_add(gt_fpu_add(gt_fpu_mul(entry2->f_6cc, entry2->f_34), gt_fpu_mul(entry2->f_6d0, entry2->f_38)), gt_fpu_mul(entry2->f_6d4, entry2->f_3c)), fvalue2);
  fvalue = entry->f_380;
  fvalue = gt_fpu_mul(gt_fpu_mul(gt_fpu_mul(fvalue2, fvalue2), gt_fpu_add(fvalue, gt_fpu_mul(gt_fpu_sub(fvalue5, fvalue), fvalue6))), entry3->f_1400);
  if (entry3->f_52 == '\b')
  {
    fvalue4 = (float) gen_callee_00150ab8(object);
    fvalue = gt_fpu_mul(fvalue, fvalue4);
  }
  if (0.0f <= entry2->f_6c4)
  {
    fvalue = gt_fpu_neg(fvalue);
  }
  entry2->f_684 = fvalue;
  fvalue = entry->f_384;
  fvalue = gt_fpu_add(fvalue, gt_fpu_mul(fvalue6, gt_fpu_sub(fvalue5, fvalue)));
  if (fvalue3 < 0.0f)
  {
    fvalue3 = gt_fpu_neg(fvalue3);
  }
  if (0.17453292f < fvalue3)
  {
    fvalue = 0.0f;
  }
  else
    if (0.08726646f < fvalue3)
  {
    fvalue = gt_fpu_mul(fvalue, gt_fpu_div(gt_fpu_sub(0.17453292f, fvalue3), 0.08726646f));
  }
  {
    float tail_scale = gt_fpu_mul(fvalue, gt_fpu_mul(fvalue2, fvalue2));
    entry2->f_688 = gt_fpu_mul(tail_scale, entry3->values_1404[0]);
    entry2->f_68c = gt_fpu_mul(tail_scale, entry3->values_1404[1]);
    gen_callee_001542ac(tail_scale, object);
  }
  return;
}

