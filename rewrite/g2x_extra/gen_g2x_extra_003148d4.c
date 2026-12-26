/* GT PSP EBOOT 0x003148d4 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_003148d4(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0031c95c(gen_arru32_005648b0, gen_arru8_0048f130, 7);
    FUN_0031c95c(gen_arru32_005648a8, gen_arru8_0048f0f0, 8);
    FUN_0031c95c(gen_arru32_005648a0, gen_arru8_0048f0d0, 4);
    FUN_0031c95c(gen_arru32_00564898, gen_arru8_0048ef78, 0x2b);
    FUN_0031c95c(gen_arru32_00564890, gen_arru8_0048ed20, 0x4b);
    FUN_0031c95c(gen_arru32_00564888, gen_arru8_0048ecc0, 0xc);
    return;
  }
  return;
}
