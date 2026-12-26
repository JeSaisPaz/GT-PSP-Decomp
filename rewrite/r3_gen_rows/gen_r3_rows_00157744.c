/* GT PSP EBOOT 0x00157744 - leaf helper */
#include "r3_gen_rows.h"

u32 gen_r3_rows_00157744(GenObj_r3_rows_arg0_4f80fc *value, float *object2, float *object3)
{
  GenObj_r3_rows_00157744_tmp *entry;
  float fvalue;
  float fvalue2;
  entry = gen_callee_0015759c(value);
  if ((entry != 0) && (gen_data_004ef5a0 != 0))
  {
    entry = GT_LOAD_P(GenObj_r3_rows_00157744_tmp, value->f_8);
    if (entry->f_3 == '\x02')
    {
      return 0;
    }
    if (entry->f_e == '\0')
    {
      entry->f_784_u32 = 0;
      entry->f_788_u32 = 0;
      if (entry->f_778 != 0)
      {
        fvalue = entry->f_564;
        fvalue2 = gt_fpu_sub(fvalue, 1.0f);
        if (1.0f < fvalue)
        {
          if (1.0f < fvalue2)
          {
            fvalue2 = 1.0f;
          }
          if (gen_data_004ef5a4 == 0)
          {
            entry->f_788 = fvalue2;
          }
          else
          {
            entry->f_788 = gt_fpu_mul(fvalue2, fvalue2);
          }
          fvalue = 0.0f;
          entry->f_788 = gt_fpu_mul(entry->f_788, gen_data_004ef5a8);
          fvalue2 = gt_fpu_sub(fvalue2, gen_data_004ef5ac);
          if (fvalue2 < 0.0f)
          {
            fvalue2 = 0.0f;
          }
          fvalue2 = gt_fpu_mul(fvalue2, gen_data_004ef5b0);
        }
        else
        {
          fvalue = gt_fpu_sub(1.0f, fvalue);
          if (gen_data_004ef5b4 == 0)
          {
            entry->f_784 = fvalue;
          }
          else
          {
            entry->f_784 = gt_fpu_mul(fvalue, fvalue);
          }
          entry->f_784 = gt_fpu_mul(entry->f_784, gen_data_004ef5b8);
          fvalue = gt_fpu_sub(fvalue, gen_data_004ef5bc);
          if (fvalue < 0.0f)
          {
            fvalue = 0.0f;
          }
          fvalue2 = 0.0f;
          fvalue = gt_fpu_mul(fvalue, gen_data_004ef5c0);
        }
        if (entry->f_3 == '\x02')
        {
          return 0;
        }
        if (entry->f_e == '\0')
        {
          *object2 = fvalue;
          *object3 = fvalue2;
          return 1;
        }
      }
    }
  }
  return 0;
}

