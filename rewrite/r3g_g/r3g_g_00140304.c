/* GT PSP EBOOT 0x00140304 - leaf helper */
#include "r3g_g.h"

void r3g_g_00140304(void)
{
  u8 byte;
  s32 tmp;
  s32 tmp2;
  float fval;
  float fval2;
  tmp2 = 5;
  do
  {
    tmp = tmp2 + (-5);
    byte = tmp2 < 0x32;
    fval = (float) tmp2;
    tmp2 = tmp2 + 5;
    fval2 = 1.0f;
    if (byte)
    {
      fval2 = fval * 0.01f;
    }
    (&r3g_data_004eeab0)[tmp / 5] = fval2;
  }
  while (tmp2 != 0x37);
  return;
}
