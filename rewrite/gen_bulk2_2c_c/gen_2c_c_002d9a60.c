/* GT PSP EBOOT 0x002d9a60 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 gen_2c_c_002d9a60(u32 value, void *value2)
{
  GenFrame_002d9a60 frame;
  u32 word;
  gen_callee_002d98d8(value, value2, frame.f_30);
  word = 0xffffffff;
  if ((frame.f_30[0] & 2) != 0)
  {
    word = frame.f_28;
  }
  return word;
}
