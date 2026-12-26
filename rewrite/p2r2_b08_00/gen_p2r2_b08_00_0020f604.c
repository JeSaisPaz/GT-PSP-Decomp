/* GT PSP EBOOT 0x0020f604 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020f604(Arg0Object_eaa265 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  FUN_00330888(((void *) value) + 0x10);
  value->s8_1f4 = value2;
  if (value2 == '\0')
  {
    value->u8_1f5 = 0;
  }
  FUN_00330b24(((void *) value) + 0x10);
  return;
}
