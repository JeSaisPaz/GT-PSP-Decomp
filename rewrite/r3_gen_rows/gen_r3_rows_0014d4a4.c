/* GT PSP EBOOT 0x0014d4a4 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_0014d4a4(s32 value, GenObj_r3_rows_arg1_69fb60 *value2, float *object3, float *object4, float *object5)
{
  u8 state;
  u8 word;
  s32 state2;
  float fvalue;
  float fvalue2;
  value2 = ((void *) value2) + value;
  fvalue = 10.0f;
  state2 = ((u32) value2->f_1c8) * 5;
  if (state2 == 0)
  {
    state = value2->f_1cc;
  }
  else
  {
    fvalue = gt_fpu_cvt_s_w(state2);
    state = value2->f_1cc;
  }
  word = value2->f_1ca;
  *object4 = gt_fpu_mul(fvalue, 0.001f);
  fvalue = gt_fpu_mul(gt_fpu_mul(gt_fpu_mul(fvalue, 0.001f), (float) state), 0.05f);
  fvalue2 = gt_fpu_mul(gt_fpu_mul((float) word, 0.0254f), 0.05f);
  *object5 = fvalue;
  *object3 = gt_fpu_add(fvalue2, fvalue);
  if (value2->f_1e2 == 0)
  {
    state = value2->f_1e4;
  }
  else
  {
    fvalue = gt_fpu_mul(gt_fpu_mul(gt_fpu_cvt_s_w((s32) value2->f_1e2), 0.0254f), 0.5f);
    if (gt_fpu_add(fvalue2, fvalue) < 0.0254f)
    {
      fvalue = gt_fpu_sub(0.0254f, fvalue2);
    }
    fvalue2 = *object5;
    *object5 = gt_fpu_sub(fvalue2, fvalue);
    if (gt_fpu_sub(fvalue2, fvalue) < 0.0127f)
    {
      *object5 = 0.0127f;
    }
    state = value2->f_1e4;
  }
  if ((state != 0) && (state != 100))
  {
    *object4 = gt_fpu_mul(*object4, gt_fpu_div((float) state, 100.0f));
  }
  return *object3;
}


