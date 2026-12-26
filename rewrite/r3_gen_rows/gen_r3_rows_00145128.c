/* GT PSP EBOOT 0x00145128 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_00145128(float fvalue, GenObj_r3_rows_arg1_5fb09e *value2)
{
  GenObj_r3_rows_00145128_tmp *entry;
  float fvalue2;
  float fvalue3;
  entry = GT_LOAD_P(GenObj_r3_rows_00145128_tmp, value2->f_8);
  if (entry->f_579 == '\0')
  {
    if (((s32) ((u32) GT_LOAD_P(GenObj_r3_rows_GenObjNest_00145128_1, value2->f_c)->f_23c)) <= ((s32) entry->f_58e))
    {
      entry->f_579_u8 = 1;
      fvalue2 = entry->f_580;
      label_1:
      fvalue = 0.0f;

      goto label_2;
    }
    fvalue3 = entry->f_57c;
  }
  else
  {
    if (((s32) (GT_LOAD_P(GenObj_r3_rows_GenObjNest_00145128_1, value2->f_c)->f_23c - 500)) <= ((s32) entry->f_58e))
    {
      fvalue2 = entry->f_580;
      goto label_1;
    }
    entry->f_579_u8 = 0;
    fvalue3 = entry->f_57c;
  }
  fvalue2 = entry->f_580;
  fvalue = gt_fpu_mul(gt_fpu_add(fvalue3, fvalue2), fvalue);
  label_2:
  return gen_callee_00147ff4(gt_fpu_sub(fvalue, fvalue2), entry->f_590_f, (void *) (((u8 *) GT_LOAD_P(GenObj_r3_rows_GenObjNest_00145128_1, value2->f_c)) + 0x170));
}

