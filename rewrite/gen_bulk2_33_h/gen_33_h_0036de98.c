/* GT PSP EBOOT 0x0036de98 - leaf helper */
#include "gen_bulk2_33_h.h"

s64 gen_33_h_0036de98(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  GenFrame_0036de98 frame;
  (void) value4;
  frame.f_30 = value;
  frame.f_2c = value2;
  frame.f_28 = value3;
  frame.f_20 = value5;
  frame.f_1c = value6;
  return gen_callee_0036e030(&frame.f_30);
}
