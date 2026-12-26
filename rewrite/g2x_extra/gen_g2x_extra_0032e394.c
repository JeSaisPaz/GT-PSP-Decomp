/* GT PSP EBOOT 0x0032e394 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0032e394(Arg0Object_e886f4 *value, s32 value2, s32 value3)
{
  if (value3 != 0)
  {
    if (value3 == (-0x7fbef4fd))
    {
      value->u32_4 = 0;
    }
    value->s32_8 = value3;
    value->u32_4 = 0;
  }
  if (value2 == 3)
  {
    value->u32_4 = 2;
  }
  return;
}
