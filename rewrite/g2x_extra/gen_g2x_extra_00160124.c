/* GT PSP EBOOT 0x00160124 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00160124(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0015fd84(gen_arru32_004ef668);
    return;
  }
  return;
}
