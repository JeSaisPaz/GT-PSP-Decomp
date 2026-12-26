/* GT PSP EBOOT 0x000fc2e8 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000fc2e8(Arg0Object_83e114 *value, void *value2)
{
  u32 result;
  thunk_FUN_0010a75c((u8 *)(void *) value + 0xc, value2);
  result = FUN_002ee93c(value2);
  if ((result & 0x60000) == 0)
  {
    return;
  }
  FUN_0010a3a4(value->f32_4a8, value->f32_4ac, value->f32_4b0, value->u8_4b4);
  return;
}
