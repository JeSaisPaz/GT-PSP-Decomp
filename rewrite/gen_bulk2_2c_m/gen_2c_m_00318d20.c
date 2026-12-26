/* GT PSP EBOOT 0x00318d20 - leaf helper */
#include "gen_bulk2_2c_m.h"

void *gen_2c_m_00318d20(GenObj_2c_m_arg0_20387f *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  GenFrame_00318d20 frame;
  frame.f_18 = value3;
  frame.f_14 = value4;
  frame.f_10 = value5;
  frame.f_c = value6;
  frame.f_8 = value7;
  frame.f_4 = value8;
  gen_callee_003335c8(object->f_0 + object->f_8, object->f_4 - object->f_8, value2, &frame.f_18);
  return gen_callee_00318b80(object);
}
