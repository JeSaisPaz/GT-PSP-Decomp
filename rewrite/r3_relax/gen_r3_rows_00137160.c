/* GT PSP EBOOT 0x00137160 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00137160(GenObj_r3_rows_arg0_899611 *value, s32 value2, float *object3, float *object4)
{
  GenObj_r3_rows_00137160_tmp *entry;
  float fvalue;
  float fvalue2;
  entry = gen_callee_00151300(value, value2);
  if (entry->f_10c == '\0')
  {
    *object4 = gen_data_004ee9d8;
    *object3 = 0.0f;
  }
  else
  {
    fvalue = GT_LOAD_P(GenObj_r3_rows_00137160_table, value->f_c)->values_328[value2 >> 1];
    if (fvalue < 0.135f)
    {
      fvalue = gen_data_004ee9c4;
    }
    else
      if (0.35500002f < fvalue)
    {
      fvalue = gen_data_004ee9c8;
    }
    else
    {
      fvalue = gt_fpu_add(gen_data_004ee9c4, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(fvalue, 0.135f), gt_fpu_sub(gen_data_004ee9c8, gen_data_004ee9c4)), 0.22000001f));
    }
    fvalue2 = entry->f_34;
    if (fvalue2 < 0.0f)
    {
      fvalue2 = gt_fpu_neg(fvalue2);
    }
    fvalue = gt_fpu_mul(gt_fpu_mul(fvalue, gt_fpu_mul(gt_fpu_div(fvalue2, 100.0f), gt_fpu_div(fvalue2, 100.0f))), gen_data_004ee9cc);
    if (fvalue2 < gen_data_004ee9d0)
    {
      fvalue2 = gen_data_004ee9d8;
    }
    else
      if (gen_data_004ee9d4 < fvalue2)
    {
      fvalue2 = gen_data_004ee9dc;
    }
    else
    {
      fvalue2 = gt_fpu_add(gen_data_004ee9d8, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(fvalue2, gen_data_004ee9d0), gt_fpu_sub(gen_data_004ee9dc, gen_data_004ee9d8)), gt_fpu_sub(gen_data_004ee9d4, gen_data_004ee9d0)));
    }
    if (gen_data_004ee9e0 < fvalue)
    {
      fvalue = gen_data_004ee9e0;
    }
    *object4 = fvalue2;
    *object3 = fvalue;
  }
  return;
}


