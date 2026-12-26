/* GT PSP EBOOT 0x001f7b78 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f7b78(u32 value, s32 value2, void *value3, void *value4)
{
  s32 state;
  while (1)
  {
    if (value2 == 0)
    {
      return;
    }
    state = FUN_2dd3_001fc448(value, value2);
    if (state != 0)
      break;
    value2 = FUN_6e44_00164a38(value2);
  }

  FUN_0016326c(value2, value3, value4);
  return;
}
