/* GT PSP EBOOT 0x0020f900 - leaf helper */
#include "p2r2_b08_00.h"
s32 gen_p2r2_b08_00_0020f900(Arg0Object_81f671 *value, u32 value2, u32 value3, u32 value4)
{
  s32 state;
  (void) value2;
  FUN_00330888(((void *) value) + 0x10);
  state = FUN_002c8e9c(((void *) value) + 0x240, 0, value3, value4);
  if (state != 0)
  {
    value->u8_1f8 = 1;
    value->u32_1fc = 0;
    value->u8_1f7 = 1;
    value->u8_1fa = 0;
    value->u8_1fb = 0;
  }
  FUN_00330b24(((void *) value) + 0x10);
  return state;
}
