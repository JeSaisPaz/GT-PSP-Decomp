/* GT PSP EBOOT 0x00154ad8 - leaf helper */
#include "r3_gen_rows.h"
#include "../include/gt_fpu.h"

void gen_r3_rows_00154ad8(float value_float, GenObj_r3_rows_arg1_4e7cc9 *value2)
{
  u32 value = gt_fpu_bits(value_float);
  GenObj_r3_rows_00154ad8_tmp *entry;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  entry = gen_callee3_00154904(value2);
  if (entry != 0)
  {
    entry = GT_LOAD_P(GenObj_r3_rows_00154ad8_tmp, value2->f_8);
    fvalue2 = (float) gen_callee_001428c0(gt_fpu_from_bits(value), gen_arrs16_004ef514);
    fvalue4 = gen_data_004ef4d0;
    fvalue2 = gt_fpu_div(1.0f, fvalue2);
    fvalue3 = (float) gen_callee_0015149c(value2);
    fvalue = entry->f_778;
    fvalue5 = gt_fpu_add(gt_fpu_mul(fvalue4, fvalue3), fvalue);
    fvalue4 = gt_fpu_sub(fvalue, gt_fpu_mul(fvalue4, fvalue3));
    if (fvalue < fvalue2)
    {
      entry->f_778 = fvalue5;
      if (fvalue5 <= fvalue2)
      {
        return;
      }
    }
    else
    {
      entry->f_778 = fvalue4;
      if (fvalue2 <= fvalue4)
      {
        return;
      }
    }
    entry->f_778 = fvalue2;
  }
  return;
}

