/* GT PSP EBOOT 0x002dba18 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002dba18(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  GenFrame_002dba18 frame;
  frame.f_18 = value3;
  frame.f_14 = value4;
  frame.f_10 = value5;
  frame.f_c = value6;
  frame.f_8 = value7;
  frame.f_4 = value8;
  gen_callee_003333ec(frame.f_430, value, &frame.f_18);
  gen_callee_002db94c(0.0f, frame.f_430, value2);
  return;
}
