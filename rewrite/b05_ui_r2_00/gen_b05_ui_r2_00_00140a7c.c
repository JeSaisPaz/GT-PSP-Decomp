/* GT PSP EBOOT 0x00140a7c - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00140a7c(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_00142698(gen_arru8_004eebec);
    return;
  }
  return;
}
