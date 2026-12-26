/* GT PSP EBOOT 0x002cd5fc - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cd5fc(u32 value, GenObj_2c_a_arg2_5f8e73 *object2, GenObj_2c_a_arg2_5f8e73 *object3)
{
  GenFrame_002cd5fc frame;
  frame.f_30 = object3->f_0;
  frame.f_2c = object3->f_4;
  frame.f_28 = object3->f_8;
  frame.f_24 = 0;
  gen_callee_00346774(&frame.f_20, value, &frame.f_30);
  object2->f_8 = frame.f_18;
  object2->f_4 = frame.f_1c;
  object2->f_0 = frame.f_20;
  return;
}
