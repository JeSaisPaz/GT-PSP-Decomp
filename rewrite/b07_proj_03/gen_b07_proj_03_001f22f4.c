/* GT PSP EBOOT 0x001f22f4 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f22f4(Arg0Object_bd4f62 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  value->u8_98 = value2 ^ 1;
  return;
}
