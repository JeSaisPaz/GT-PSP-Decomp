/* GT PSP EBOOT 0x001d4974 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d4974(Arg1Object_8e7d7c *value, Arg1Object_8e7d7c *value2)
{
  u8 word;
  u32 data_word;
  u32 field_value;
  float value_f;
  float scale_f;
  FUN_0020b560(value, value2);
  if (value2 != 0)
  {
    FUN_6c6e_003815e0(((void *) value) + 0x78, ((void *) value2) + 0x78);
    data_word = value2->u32_7c;
    field_value = value2->u32_80;
    scale_f = value2->f32_84;
    value_f = value2->f32_88;
    word = value2->u8_8c;
    value->u8_8d = value2->u8_8d;
    value->u32_7c = data_word;
    value->u32_80 = field_value;
    value->f32_84 = scale_f;
    value->f32_88 = value_f;
    value->u8_8c = word;
  }
  return;
}
