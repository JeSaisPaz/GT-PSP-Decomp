/* GT PSP EBOOT 0x003455f8 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_003455f8(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_003455c8(gen_arru32_00565524);
    return;
  }
  return;
}
