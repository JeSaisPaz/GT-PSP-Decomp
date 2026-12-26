/* GT PSP EBOOT 0x00162050 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00162050(Arg0Object_d4ae63 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  u32 word;
  word = 8;
  if (value2 == '\0')
  {
    word = 0;
  }
  value->u32_e0 = ((value->u32_e0 & 0xfffffff0) | word) | (value->u32_e0 & 7);
  return;
}
