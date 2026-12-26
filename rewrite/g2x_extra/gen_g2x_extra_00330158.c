/* GT PSP EBOOT 0x00330158 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00330158(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_00329c78(gen_arru32_00565260, gen_code_0033019c, 0);
    return;
  }
  return;
}
