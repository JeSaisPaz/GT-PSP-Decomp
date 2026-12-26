/* GT PSP EBOOT 0x00164d94 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00164d94(Arg0Object_d4ae63 *value)
{
  s32 state;
  state = FUN_00162168(value);
  if (state != 0)
  {
    if ((value->u32_e0 & 0x4000) != 0)
    {
      return 1;
    }
    if ((value->u32_e0 & 0x80000) != 0)
    {
      return 1;
    }
  }
  return 0;
}
