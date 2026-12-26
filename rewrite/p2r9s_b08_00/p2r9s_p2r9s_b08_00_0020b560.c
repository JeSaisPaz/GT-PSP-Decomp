/* GT PSP EBOOT 0x0020b560 - leaf helper */
#include "p2r9s_b08_00.h"
void p2r9s_p2r9s_b08_00_0020b560(Arg0Object_533db7 *value, Arg1Object_82f8f6 *value2)
{
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  FUN_001b91e0(value, value2);
  if (value2 != 0)
  {
    raw_word = value->u32_60;
    word = (value2->u16_62 & 1) << 0x10;
    value->u32_60 = (raw_word & 0xfffeffff) | word;
    data_word = value2->u32_60 & 0x20000;
    value->u32_60 = ((raw_word & 0xfffcffff) | word) | data_word;
    field_value = value2->u32_60 & 0xf00000;
    value->u32_60 = (((raw_word & 0xff0cffff) | word) | data_word) | field_value;
    value->u32_60 = ((((raw_word & 0xf00cffff) | word) | data_word) | field_value) | ((value2->u8_63 & 0xf) << 0x18);
  }
  return;
}
