/* GT PSP EBOOT 0x000f5548 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_000f5548(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_data_004e5ecc = 0x43c80000;
  }
  return;
}
