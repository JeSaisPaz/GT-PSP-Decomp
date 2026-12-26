/* GT PSP EBOOT 0x001bd74c - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bd74c(Arg0Object_b405df *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  value->u8_c8 = value2 ^ 1;
  return;
}
