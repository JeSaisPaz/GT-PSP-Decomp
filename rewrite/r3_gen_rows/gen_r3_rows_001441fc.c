/* GT PSP EBOOT 0x001441fc - leaf helper */
#include "r3_gen_rows.h"
#include "../include/gt_fpu.h"

float gen_r3_rows_001441fc(GenObj_r3_rows_arg0_26feed *value)
{
  u8 result;
  GenObj_r3_rows_001441fc_tmp *entry;
  float *cursor;
  GenObj_r3_rows_001441fc_tmp2 *entry2;
  GenObj_r3_rows_001441fc_tmp3 *entry3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  fvalue2 = 0.0f;
  entry2 = GT_LOAD_P(GenObj_r3_rows_001441fc_tmp2, value->f_8);
  entry3 = GT_LOAD_P(GenObj_r3_rows_001441fc_tmp3, value->f_c);
  fvalue3 = entry2->f_6c4;
  fvalue = (float) gen_callee_00345f68(gt_fpu_from_bits(entry2->f_520_u32));
  fvalue = gt_fpu_mul(gt_fpu_div(gt_fpu_mul(fvalue3, fvalue), entry3->f_18), entry2->f_6c4);
  if (fvalue < fvalue2)
  {
    fvalue = gt_fpu_neg(fvalue);
  }
  result = fvalue2 < entry2->f_520;
  entry = gen_callee2_00151300(value, result);
  cursor = gen_callee2_0013e68c(entry3, result, entry->f_e9);
  fvalue3 = gt_fpu_mul(entry2->f_520, 1.5f);
  if (fvalue3 < fvalue2)
  {
    fvalue3 = gt_fpu_neg(fvalue3);
  }
  fvalue3 = (float) gen_callee_001427ac(fvalue3, cursor + 0x1b);
  fvalue3 = gt_fpu_add(gt_fpu_mul(fvalue3, *cursor), gt_fpu_mul(fvalue3, *cursor));
  if (fvalue3 < fvalue2)
  {
    fvalue3 = gt_fpu_neg(fvalue3);
  }
  if (fvalue3 < fvalue)
  {
    fvalue = fvalue3;
  }
  if (entry2->f_520 < fvalue2)
  {
    fvalue = gt_fpu_neg(fvalue);
  }
  return fvalue;
}

