/* GT PSP EBOOT 0x0031ad2c - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0031ad2c(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_data_00564b2c = 0x12345678;
  }
  return;
}
