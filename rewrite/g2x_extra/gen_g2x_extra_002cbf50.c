/* GT PSP EBOOT 0x002cbf50 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_002cbf50(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_002cbf00(gen_arru32_004fc440);
    return;
  }
  return;
}
