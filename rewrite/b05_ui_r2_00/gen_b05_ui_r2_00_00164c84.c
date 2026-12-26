/* GT PSP EBOOT 0x00164c84 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00164c84(Arg0Object_d4ae63 *value)
{
  s32 state;
  u32 word;
  state = FUN_00164c38(value);
  word = 1;
  if ((state == 0) || ((value->u32_e0 & 0x20000) == 0))
  {
    word = 0;
  }
  return word;
}
