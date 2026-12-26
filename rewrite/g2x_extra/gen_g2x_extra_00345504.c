/* GT PSP EBOOT 0x00345504 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00345504(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_003454d8(gen_arru8_0056550c);
    return;
  }
  return;
}
