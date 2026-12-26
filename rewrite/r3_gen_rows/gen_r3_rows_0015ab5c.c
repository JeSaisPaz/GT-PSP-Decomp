/* GT PSP EBOOT 0x0015ab5c - leaf helper */
#include "r3_gen_rows.h"

u32 gen_r3_rows_0015ab5c(GenObj_r3_rows_arg0_55d3df *object)
{
  GenObj_r3_rows_0015ab5c_tmp *entry;
  GenObj_r3_rows_0015ab5c_tmp2 *entry2;
  s32 offset;
  u32 word;
  float fvalue;
  float fvalue2;
  float fvalue3;
  word = 0;
  offset = 0;
  fvalue3 = 0.0f;
  entry = GT_LOAD_P(GenObj_r3_rows_0015ab5c_tmp, object->f_0);
  do
  {
    entry2 = gen_callee2_00151300(object, offset);
    fvalue2 = 1.0f;
    if (entry2->f_ed == '\0')
    {
      fvalue = gt_fpu_mul(entry2->f_a4, entry->f_21c);
      if (fvalue3 < fvalue)
      {
        fvalue = gt_fpu_sub(1.0f, fvalue);
        goto label_1;
      }
    }
    else
    {
      fvalue = *((float *) ((((void *) entry) + (((u32) entry2->f_e9) * 4)) + 0x158));
      if (fvalue < 1.0f)
      {
        label_1:
        word = 1;

        fvalue2 = fvalue;
      }
    }
    offset = offset + 1;
    entry2->f_a8 = fvalue2;
    if (offset == 4)
    {
      return word;
    }
  }
  while (1);
}

