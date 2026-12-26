/* GT PSP EBOOT 0x001578c4 - leaf helper */
#include "r3_gen_rows.h"
#include "../include/gt_fpu.h"

u32 gen_r3_rows_001578c4(float fvalue, GenObj_r3_rows_arg1_0fee21 *value2)
{
  GenFrame_001578c4 frame;
  GenObj_r3_rows_001578c4_tmp *entry;
  u32 word;
  GenObj_r3_rows_001578c4_tmp3 *entry2;
  float fvalue2;
  float fvalue3;
  entry = gen_callee_0015759c(value2);
  word = 0;
  if (entry != 0)
  {
    entry = GT_LOAD_P(GenObj_r3_rows_001578c4_tmp, value2->f_8);
    entry->f_77c_u32 = 0;
    entry->f_780_u32 = 0;
    entry2 = GT_LOAD_P(GenObj_r3_rows_001578c4_tmp3, value2->f_c);
    gen_callee_003458ac(gt_fpu_from_bits(entry->f_51c), frame.f_3c, &frame.f_40);
    if (gen_data_004ef5cc != 0)
    {
      fvalue2 = fvalue;
      if (gen_data_004ef5d0 == 0)
      {
        fvalue2 = entry->f_6f8;
      }
      fvalue2 = gt_fpu_sub(gt_fpu_sub(gt_fpu_mul(entry->f_5fc, entry2->f_318), gt_fpu_mul(entry->f_600, entry2->f_31c)), gt_fpu_sub(gt_fpu_sub(gt_fpu_mul(entry->f_6c4, frame.f_40), gt_fpu_mul(gt_fpu_sub(entry->f_6c8, gt_fpu_mul(fvalue2, entry2->f_10)), frame.f_3c[0])), entry->f_6c4));
      if (fvalue2 < gen_data_004ef5d8)
      {
        fvalue3 = 0.0f;
        if (gt_fpu_neg(gen_data_004ef5d4) < fvalue2)
        {
          fvalue3 = gt_fpu_div(gt_fpu_add(fvalue2, gen_data_004ef5d4), gt_fpu_add(gen_data_004ef5d8, gen_data_004ef5d4));
        }
        entry->f_77c = fvalue3;
      }
      else
      {
        entry->f_77c_u32 = 0x3f800000;
      }
    }
    word = 1;
    if (gen_data_004ef5dc != 0)
    {
      if (gen_data_004ef5e0 == 0)
      {
        fvalue = entry->f_6f8;
      }
      fvalue3 = gt_fpu_mul(gt_fpu_add(fvalue, fvalue), entry2->f_2c);
      entry2 = gen_callee2_00151300(value2, 2);
      fvalue2 = entry2->f_34;
      entry2 = gen_callee2_00151300(value2, 3);
      fvalue2 = gt_fpu_sub(entry2->f_34, fvalue2);
      if (fvalue3 < 0.0f)
      {
        fvalue3 = gt_fpu_neg(fvalue3);
        fvalue2 = gt_fpu_neg(fvalue2);
      }
      fvalue2 = gt_fpu_sub(fvalue2, fvalue3);
      if (fvalue2 < gen_data_004ef5e8)
      {
        fvalue3 = 0.0f;
        if (gt_fpu_neg(gen_data_004ef5e4) < fvalue2)
        {
          fvalue3 = gt_fpu_div(gt_fpu_add(fvalue2, gen_data_004ef5e4), gt_fpu_add(gen_data_004ef5e8, gen_data_004ef5e4));
        }
        entry->f_780 = fvalue3;
      }
      else
      {
        entry->f_780_u32 = 0x3f800000;
      }
      word = 1;
    }
  }
  return word;
}

