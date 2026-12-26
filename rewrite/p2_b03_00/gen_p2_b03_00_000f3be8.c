/* GT PSP EBOOT 0x000f3be8 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f3be8(Arg0Object_04df22 *value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  if (value3 != '\0')
  {
    value->u8_fd = 0;
  }
  FUN_000f4734(value, ((void *) value) + 0xec, value2);
  value->u32_100 = value->u32_100 | 0x800;
  return;
}
