/* GT PSP EBOOT 0x0031ca54 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031ca54(void *value, u32 value2, u32 value3)
{
  GenFrame_0031ca54 frame;
  frame.f_20[0] = value3;
  gen_callee_0031c9c4(value, value2, frame.f_20);
  return frame.f_20[0];
}
