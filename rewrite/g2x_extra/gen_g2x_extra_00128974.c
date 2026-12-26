/* GT PSP EBOOT 0x00128974 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00128974(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0031c920(gen_arru32_004ee960, gen_arru8_00486e9c);
    FUN_0031c920(gen_arru32_004ee958, gen_arru8_00486b0c);
    FUN_0031c920(gen_arru32_004ee950, gen_arru8_00486aa4);
    return;
  }
  return;
}
