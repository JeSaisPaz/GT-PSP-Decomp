/* GT PSP EBOOT 0x0032e1c8 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032e1c8(void)
{
  s32 state;
  u32 word;
  word = 1;
  if (gen_u8_0056516c == '\0')
  {
    state = gen_callee_00476df8(0x40000, 0x11, 0, 0x11, 0);
    word = 0;
    if ((-1) < state)
    {
      gen_u8_0056516c = '\x01';
      word = 1;
    }
  }
  return word;
}
