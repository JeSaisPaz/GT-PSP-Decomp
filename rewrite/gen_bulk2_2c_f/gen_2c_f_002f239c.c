/* GT PSP EBOOT 0x002f239c - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f239c(u32 value, void *value2, GenObj_2c_f_arg2_5f8e73 *object3, void *value4, void *value5, u32 value6)
{
  GenFrame_002f239c frame;
  gen_callee2_002f16d8(frame.f_34, value4, value5, value6);
  frame.f_40 = object3->f_0;
  frame.f_3c = object3->f_4;
  frame.f_38 = object3->f_8;
  gen_callee2_00347aa8(value, &frame.f_40);
  gen_callee_00346a34(value2, value2, &frame.f_40);
  gen_callee2_00347858(value, frame.f_34);
  return;
}
