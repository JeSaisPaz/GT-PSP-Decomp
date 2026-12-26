/* GT PSP EBOOT 0x002f7d44 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_002f7d44(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_u8_005432b8 = 1;
    gen_u8_005432ac = 0;
    gen_data_005432b0 = 0;
    gen_data_005432b4 = 0;
  }
  return;
}
