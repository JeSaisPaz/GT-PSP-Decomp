/* GT PSP EBOOT 0x001b19d0 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b19d0(Arg1Object_9659bd *value, Arg1Object_9659bd *value2)
{
  u8 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  FUN_002090cc(value, value2);
  if (value2 != 0)
  {
    data_word = value2->u32_13c;
    field_value = value2->u32_140;
    raw_word = value2->u32_138;
    word = value2->u8_144;
    value->u8_145 = value2->u8_145;
    value->u32_13c = data_word;
    value->u32_140 = field_value;
    value->u8_144 = word;
    value->u32_138 = raw_word;
    value->u8_15a = value2->u8_15a;
  }
  return;
}
