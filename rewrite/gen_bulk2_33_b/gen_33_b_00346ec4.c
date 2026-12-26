/* GT PSP EBOOT 0x00346ec4 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00346ec4(float fvalue, GenObj_33_b_arg1_c76783 *object2, GenObj_33_b_arg2_c76783 *object3, GenObj_33_b_arg2_c76783 *object4)
{
  GenFrame_00346ec4 frame;
  frame.f_3c = object3->f_8;
  frame.f_44 = object3->f_0;
  frame.f_40 = object3->f_4;
  gen_callee_003465e8(1.0f - fvalue, &frame.f_44);
  frame.f_48 = object4->f_8;
  frame.f_50 = object4->f_0;
  frame.f_4c = object4->f_4;
  gen_callee_003465e8(fvalue, &frame.f_50);
  frame.f_38 = frame.f_44;
  frame.f_34 = frame.f_40;
  frame.f_30 = frame.f_3c;
  gen_callee_00346a34(&frame.f_38, &frame.f_38, &frame.f_50);
  object2->f_4 = frame.f_34;
  object2->f_0 = frame.f_38;
  object2->f_8 = frame.f_30;
  return;
}
