/* GT PSP EBOOT 0x001d714c - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d714c(Arg0Object_200cdb *value, u32 value2_word, u32 value3_word, u32 value4_word)
{
  u8 value2 = (u8) value2_word;
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  FUN_003304e0(gen_arru8_004f1400);
  if (value2 != '\0')
  {
    value->u32_140 = value->u32_140 | 0x400;
  }
  if (value3 != '\0')
  {
    value->u32_140 = value->u32_140 | 0x800;
  }
  if (value4 != '\0')
  {
    value->u32_140 = value->u32_140 | 0x1000;
  }
  if (((value2 != '\0') || (value3 != '\0')) || (value4 != '\0'))
  {
    value->u32_1bc = 1;
  }
  return FUN_0033057c(gen_arru8_004f1400);
}
