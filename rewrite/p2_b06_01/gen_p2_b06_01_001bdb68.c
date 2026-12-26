/* GT PSP EBOOT 0x001bdb68 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bdb68(Arg0Object_28cbb9 *value, Arg1Object_40c706 *value2)
{
  Frame_001bdb68 frame;
  u8 word;
  u8 data_word;
  u8 field_value;
  u8 raw_word;
  float value_f;
  float scale_f;
  float ratio_f;
  FUN_0020b560(value, value2);
  if (value2 != 0)
  {
    value->u32_78 = 0;
    if ((&value->f32_80) != (&value2->f32_80))
    {
      ratio_f = value2->f32_80;
      scale_f = value2->f32_84;
      value_f = value2->f32_88;
      value->f32_8c = value2->f32_8c;
      value->f32_84 = scale_f;
      value->f32_88 = value_f;
      value->f32_80 = ratio_f;
    }
    if ((&value->f32_90) == (&value2->f32_90))
    {
      value_f = value2->f32_a0;
    }
    else
    {
      ratio_f = value2->f32_90;
      scale_f = value2->f32_94;
      value_f = value2->f32_98;
      value->f32_9c = value2->f32_9c;
      value->f32_94 = scale_f;
      value->f32_98 = value_f;
      value->f32_90 = ratio_f;
      value_f = value2->f32_a0;
    }
    value->f32_a0 = value_f;
    if (((void *) (&value->u32_b0)) != frame.slot_20)
    {
      value->u32_bc = 0;
      value->u32_b4 = 0;
      value->u32_b8 = 0;
      value->u32_b0 = 0;
    }
    word = value2->u8_cb;
    value_f = value2->f32_c4;
    data_word = value2->u8_c8;
    field_value = value2->u8_c9;
    raw_word = value2->u8_ca;
    value->f32_c0 = GenBitsF32((u32) 0x3f800000);
    value->f32_c4 = value_f;
    value->u8_c8 = data_word;
    value->u8_c9 = field_value;
    value->u8_ca = raw_word;
    value->u8_cb = word;
    if (((void *) (&value->u32_d0)) != frame.slot_30)
    {
      value->f32_dc = GenBitsF32((u32) 0xbf800000);
      value->u32_d0 = 0;
      value->u32_d4 = 0;
      value->f32_d8 = GenBitsF32((u32) 0xbf800000);
    }
  }
  return;
}
