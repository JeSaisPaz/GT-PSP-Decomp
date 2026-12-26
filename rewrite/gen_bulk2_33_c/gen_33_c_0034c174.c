/* GT PSP EBOOT 0x0034c174 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034c174(float fvalue, void *value2, void *value3, u32 value4, void *value5, void *value6)
{
  GenFrame_0034c174 frame;
  float fvalue2;
  float fvalue3;
  (void) value4;
  gen_callee2_003469d0(&frame.f_40, value3, gt_ptr_from_u32(value4));
  frame.f_70 = frame.f_40;
  frame.f_68 = frame.f_38;
  frame.f_6c = frame.f_3c;
  gen_callee_003469d0(&frame.f_40, value5, value6);
  frame.f_64 = frame.f_40;
  frame.f_60 = frame.f_3c;
  frame.f_5c = frame.f_38;
  fvalue2 = (float) gen_callee_00346720(&frame.f_70);
  gen_callee_003465e8(1.0f / GenSqrtF(fvalue2), &frame.f_70);
  fvalue2 = (float) gen_callee_00346720(&frame.f_64);
  gen_callee_003465e8(1.0f / GenSqrtF(fvalue2), &frame.f_64);
  fvalue2 = (float) gen_callee2_003469a0(&frame.f_70, &frame.f_64);
  if ((-0.5f) < fvalue2)
  {
    gen_callee_0034be74(value2, &frame.f_70, &frame.f_64);
  }
  else
  {
    gen_callee2_00347b00(1.5707964f, value2, value3);
    gen_callee_00347a68(value2, &frame.f_58, &frame.f_70);
    gen_callee_0034be74(&frame.f_40, &frame.f_58, &frame.f_64);
    gen_callee_00347864(value2, &frame.f_40);
  }
  gen_callee_00347a68(value2, frame.f_4c, value3);
  fvalue2 = (float) gen_callee3_003469a0(frame.f_4c, value5);
  if ((-1.0f) <= fvalue2)
  {
    if (1.0f <= fvalue2)
    {
      fvalue2 = 1.0f;
    }
  }
  else
  {
    fvalue2 = -1.0f;
  }
  fvalue2 = (float) gen_callee_00345f3c(fvalue2);
  gen_callee3_003469d0(&frame.f_40, frame.f_4c, value5);
  frame.f_58 = frame.f_40;
  frame.f_54 = frame.f_3c;
  frame.f_50 = frame.f_38;
  fvalue3 = (float) gen_callee2_003469a0(&frame.f_64, &frame.f_58);
  if (fvalue3 < 0.0f)
  {
    fvalue2 = 6.2831855f - fvalue2;
  }
  gen_callee_00347cc0(fvalue2 * fvalue, value2, &frame.f_64);
  return;
}
