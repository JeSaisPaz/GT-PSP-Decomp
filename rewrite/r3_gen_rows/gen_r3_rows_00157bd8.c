/* GT PSP EBOOT 0x00157bd8 - leaf helper */
#include "r3_gen_rows.h"

u32 gen_r3_rows_00157bd8(GenObj_r3_rows_arg0_106308 *value, float *object2, float *object3)
{
  s32 state;
  u32 word;
  float fvalue;
  float fvalue2;
  float fvalue3;
  state = gen_callee_00157ba4(value);
  word = 0;
  if (state != 0)
  {
    fvalue3 = *object2;
    fvalue = gt_fpu_mul((float) value->f_48, 0.10471976f);
    word = 1;
    if (fvalue3 < fvalue)
    {
      *object3 = 1.0f;
    }
    else
    {
      fvalue = gt_fpu_div(fvalue, fvalue3);
      *object3 = fvalue;
      fvalue2 = *((float *) ((((void *) value) + (((u32) value->f_10) * 4)) + 0x58));
      if (fvalue < fvalue2)
      {
        *object3 = fvalue2;
      }
      *object2 = gt_fpu_mul(fvalue3, *object3);
    }
  }
  return word;
}

