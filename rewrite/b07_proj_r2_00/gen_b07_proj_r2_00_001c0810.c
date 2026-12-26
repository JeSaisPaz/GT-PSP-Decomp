/* GT PSP EBOOT 0x001c0810 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c0810(u32 value, s32 value2)
{
  u32 result;
  (void) value;
  if (value2 == 1)
  {
    FUN_00354874(0x8002);
    result = 1;
  }
  else
  {
    if (value2 == 2)
    {
      /* a0 still holds 0x8002 from the value2 == 1 test's delay slot. */
      FUN_f5f9_00350fb8(0x8002);
      FUN_00350fb8(0x6f);
      return;
    }
    if (value2 != 0)
    {
      return;
    }
    FUN_00354874(0x8002);
    result = 0x303;
  }
  FUN_003544d0(0x400, 0x302, result);
  FUN_00354744(6, 0, 0xff);
  FUN_00354874(0x6f);
  return;
}
