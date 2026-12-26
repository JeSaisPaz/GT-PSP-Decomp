/* GT PSP EBOOT 0x001c107c - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c107c(Arg0Object_4288f7 *value)
{
  if (value->s32_12c == value->s32_130)
  {
    return;
  }
  FUN_00354ad0(0, 0, 0, 0);
  FUN_00354874(0x71);
  FUN_001a7bb0(value);
  FUN_00350fb8(0x71);
  FUN_00354ad0(1, 1, 1, 1);
  FUN_00354874(0x71);
  FUN_003543d0(2, 0, 0x80);
  FUN_00354388(0x8000, 0x8000, 0x8000);
  return;
}
