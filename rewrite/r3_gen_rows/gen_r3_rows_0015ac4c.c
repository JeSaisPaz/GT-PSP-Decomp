/* GT PSP EBOOT 0x0015ac4c - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0015ac4c(GenObj_r3_rows_arg0_1b5ffa *object)
{
  s8 state;
  GenObj_r3_rows_0015ac4c_tmp *entry;
  GenObj_r3_rows_0015ac4c_tmp2 *entry2;
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  offset = 0;
  fvalue = (float) gen_callee2_0015149c(object);
  entry2 = GT_LOAD_P(GenObj_r3_rows_0015ac4c_tmp2, object->f_0);
  state = ((u8) GT_LOAD_P(GenObj_r3_rows_GenObjNest_0015ac4c_1, object->f_8)->f_69d);
  do
  {
    entry = gen_callee2_00151300(object, offset);
    if (entry->f_54 != 0.0f)
    {
      fvalue4 = entry->f_34;
      if (fvalue4 < 0.0f)
      {
        fvalue4 = gt_fpu_neg(fvalue4);
      }
      if (entry->f_ed == '\0')
      {
        fvalue3 = entry->f_a4;
        fvalue2 = 0.0f;
        if (0.0f < fvalue3)
        {
          fvalue2 = gt_fpu_sub(gt_fpu_sub(0.0f, gt_fpu_mul(fvalue4, entry2->f_220)), gt_fpu_mul(entry->f_40, entry2->f_224));
        }
      }
      else
      {
        fvalue4 = gt_fpu_mul(fvalue4, *((float *) ((((void *) entry2) + (((u32) entry->f_e9) * 4)) + 0x1b8)));
        if (state == '\x04')
        {
          fvalue4 = gt_fpu_mul(fvalue4, entry2->f_218);
        }
        fvalue2 = gt_fpu_add(fvalue4, 0.0f);
        fvalue3 = entry->f_a4;
      }
      fvalue3 = gt_fpu_add(fvalue3, gt_fpu_mul(fvalue2, fvalue));
      entry->f_a4 = fvalue3;
      if (1.0f < fvalue3)
      {
        entry->f_a4_u32 = 0x3f800000;
      }
      else
        if (fvalue3 < 0.0f)
      {
        entry->f_a4_u32 = 0;
      }
    }
    offset = offset + 1;
  }
  while (offset != 4);
  return;
}

