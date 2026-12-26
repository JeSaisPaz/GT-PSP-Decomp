/* GT PSP EBOOT 0x0031a00c - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0031a00c(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_00319d50(gen_arru32_00564ac4);
    return;
  }
  return;
}
