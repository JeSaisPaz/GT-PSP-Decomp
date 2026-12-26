/* GT PSP EBOOT 0x00346e1c - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00346e1c(float fvalue, GenObj_33_b_arg1_0e669a *object2, GenObj_33_b_arg2_0e669a *object3, GenObj_33_b_arg2_0e669a *object4)
{
  GenFrame_00346e1c frame;
  frame.f_34 = object3->f_4;
  frame.f_38 = object3->f_0;
  gen_callee_00346560(1.0f - fvalue, &frame.f_38);
  frame.f_3c = object4->f_4;
  frame.f_40 = object4->f_0;
  gen_callee_00346560(fvalue, &frame.f_40);
  frame.f_30 = frame.f_38;
  frame.f_2c = frame.f_34;
  gen_callee_00346c0c(&frame.f_30, &frame.f_30, &frame.f_40);
  object2->f_4 = frame.f_2c;
  object2->f_0 = frame.f_30;
  return;
}
