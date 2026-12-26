/* GT PSP EBOOT 0x0034ba78 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034ba78(float fvalue, GenObj_33_c_arg1_dcc0bc *object2, GenObj_33_c_arg2_dcc0bc *object3, GenObj_33_c_arg2_dcc0bc *object4)
{
  GenFrame_0034ba78 frame;
  if (fvalue == 0.0f)
  {
    object2->f_0 = object3->f_0;
    object2->f_4 = object3->f_4;
    object2->f_8 = object3->f_8;
    object2->f_c = object3->f_c;
  }
  else
    if (fvalue == 1.0f)
  {
    object2->f_0 = object4->f_0;
    object2->f_4 = object4->f_4;
    object2->f_8 = object4->f_8;
    object2->f_c = object4->f_c;
  }
  else
  {
    frame.f_34 = object3->f_c;
    frame.f_40 = object3->f_0;
    frame.f_3c = object3->f_4;
    frame.f_38 = object3->f_8;
    gen_callee_003466a0(1.0f - fvalue, &frame.f_40);
    frame.f_44 = object4->f_c;
    frame.f_48 = object4->f_8;
    frame.f_50 = object4->f_0;
    frame.f_4c = object4->f_4;
    gen_callee_003466a0(fvalue, &frame.f_50);
    frame.f_30 = frame.f_40;
    frame.f_2c = frame.f_3c;
    frame.f_28 = frame.f_38;
    frame.f_24 = frame.f_34;
    gen_callee_00346890(&frame.f_30, &frame.f_30, &frame.f_50);
    object2->f_4 = frame.f_2c;
    object2->f_0 = frame.f_30;
    object2->f_c = frame.f_24;
    object2->f_8 = frame.f_28;
  }
  return;
}
