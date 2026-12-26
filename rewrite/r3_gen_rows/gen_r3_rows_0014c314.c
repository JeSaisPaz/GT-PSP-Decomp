/* GT PSP EBOOT 0x0014c314 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0014c314(GenObj_r3_rows_arg0_8b280e *value)
{
  s32 state;
  GenObj_r3_rows_0014c314_tmp2 *entry;
  float fvalue;
  float fvalue2;
  entry = GT_LOAD_P(GenObj_r3_rows_0014c314_tmp2, value->f_8);
  if (entry->f_50c == '\x03')
  {
    fvalue2 = gt_fpu_mul(GT_LOAD_P(GenObj_r3_rows_GenObjNest_0014c314_1, value->f_c)->f_80, entry->f_520);
  }
  else
  {
    fvalue2 = gt_fpu_mul(entry->f_520, 11.25f);
  }
  state = gen_callee2_00154904(value);
  if (state != 0)
  {
    fvalue = (float) gen_callee_00154aa0(value);
    fvalue2 = gt_fpu_div(fvalue2, fvalue);
  }
  fvalue2 = gt_fpu_add(gt_fpu_mul(gt_fpu_sub(fvalue2, entry->f_758), 200.0f), gt_fpu_mul(entry->f_75c, -20.0f));
  entry->f_760 = fvalue2;
  fvalue2 = gt_fpu_add(entry->f_75c, gt_fpu_mul(fvalue2, 0.016683333f));
  entry->f_75c = fvalue2;
  entry->f_758 = gt_fpu_add(entry->f_758, gt_fpu_mul(fvalue2, 0.016683333f));
  return;
}

