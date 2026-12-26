/* GT PSP EBOOT 0x00122454 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00122454(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_data_004ee8a8 = 0x12345678;
  }
  return;
}
