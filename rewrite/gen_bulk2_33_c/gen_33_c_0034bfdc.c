/* GT PSP EBOOT 0x0034bfdc - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034bfdc(float fvalue, GenObj_33_c_arg1_dcc0bc *object2, void *value3, void *value4)
{
  GenFrame_0034bfdc frame;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue4 = 0.0f;
  gen_callee2_003469d0(&frame.f_48, value3, value4);
  frame.f_54 = frame.f_48;
  frame.f_4c = frame.f_40;
  frame.f_50 = frame.f_44;
  fvalue2 = (float) gen_callee_00346720(&frame.f_54);
  fvalue3 = (float) gen_callee_003469a0(value3, value4);
  if (GenSqrtF(fvalue2) == fvalue4)
  {
    if (fvalue3 < fvalue4)
    {
      frame.f_60 = 0x3f800000;
      frame.f_5c = fvalue4;
      frame.f_58 = fvalue4;
      gen_callee_0034b678(&frame.f_54, value4, &frame.f_60);
      fvalue2 = (float) gen_callee_00346720(&frame.f_54);
      gen_callee_003465e8(1.0f / GenSqrtF(fvalue2), &frame.f_54);
      gen_callee_00347b00(fvalue * 3.1415927f, object2, &frame.f_54);
    }
    else
    {
      object2->f_c = 1.0f;
      object2->f_8 = fvalue4;
      object2->f_0 = fvalue4;
      object2->f_4 = fvalue4;
    }
  }
  else
  {
    fvalue2 = (float) gen_callee_00345d98(GenSqrtF(fvalue2));
    if (fvalue3 < fvalue4)
    {
      fvalue2 = 3.1415927f - fvalue2;
    }
    fvalue3 = (float) gen_callee_00346720(&frame.f_54);
    gen_callee_003465e8(1.0f / GenSqrtF(fvalue3), &frame.f_54);
    gen_callee_00347b00(fvalue2 * fvalue, object2, &frame.f_54);
  }
  return;
}
