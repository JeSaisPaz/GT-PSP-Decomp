/* GT PSP EBOOT 0x003336b4 - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_003336b4(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  GenFrame_003336b4 frame;
  frame.f_1c = value2;
  frame.f_18 = value3;
  frame.f_14 = value4;
  frame.f_10 = value5;
  frame.f_c = value6;
  frame.f_8 = value7;
  frame.f_4 = value8;
  return gen_callee_00336710(value, &frame.f_1c);
}
