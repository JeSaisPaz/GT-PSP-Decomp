/* GT PSP EBOOT 0x00205f84 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00205f84(Arg1Object_0cc7a3 *value, Arg1Object_0cc7a3 *value2)
{
  u8 *value2_bytes = (u8 *) value2;
  u8 *value_bytes = (u8 *) value;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  float value_f;
  float scale_f;
  FUN_6c6e_0016a9f4(value, value2);
  if (value2 != 0)
  {
    if ((value2->u32_1a0 & 0x20) != 0)
    {
      if ((((void *) value) + 0xe8) != (((void *) value2) + 0xe8))
      {
        FUN_003eb574(((void *) value) + 0xe8, ((void *) value2) + 0xe8);
      }
      if ((((void *) value) + 0xf4) != (((void *) value2) + 0xf4))
      {
        FUN_003eb574(((void *) value) + 0xf4, ((void *) value2) + 0xf4);
      }
      if ((((void *) value) + 0x100) != (((void *) value2) + 0x100))
      {
        FUN_0040ee58(((void *) value) + 0x100, ((void *) value2) + 0x100);
      }
    }
    FUN_f2f9_001f7570((Arg1Object_0cc7a3 *) (value_bytes + 0x10c), (Arg1Object_0cc7a3 *) (value2_bytes + 0x10c));
    value->f32_11c = value2->f32_11c;
    value->u32_1a0 = (value->u32_1a0 & 0xffffff3f) | (value2->u32_1a0 & 0xc0);
    value->f32_120 = value2->f32_120;
    if (((Arg1Object_0cc7a3 *) (value_bytes + 0x130)) != ((Arg1Object_0cc7a3 *) (value2_bytes + 0x130)))
    {
      FUN_001601c4((Arg1Object_0cc7a3 *) (value_bytes + 0x130), (Arg1Object_0cc7a3 *) (value2_bytes + 0x130));
      value->u32_140 = value2->u32_140;
    }
    value_f = value2->f32_154;
    scale_f = value2->f32_158;
    value->f32_150 = value2->f32_150;
    value->f32_154 = value_f;
    value->f32_158 = scale_f;
    if (((Arg1Object_0cc7a3 *) (value_bytes + 0x160)) != ((Arg1Object_0cc7a3 *) (value2_bytes + 0x160)))
    {
      FUN_001601c4((Arg1Object_0cc7a3 *) (value_bytes + 0x160), (Arg1Object_0cc7a3 *) (value2_bytes + 0x160));
      value->u32_170 = value2->u32_170;
    }
    if (((Arg1Object_0cc7a3 *) (value_bytes + 0x180)) != ((Arg1Object_0cc7a3 *) (value2_bytes + 0x180)))
    {
      FUN_001601c4(((Arg1Object_0cc7a3 *) ((void *) value + 0x180)), ((Arg1Object_0cc7a3 *) ((void *) value2 + 0x180)));
      value->u32_190 = value2->u32_190;
    }
    code_word = value->u32_1a0;
    word = value2->u32_1a0 & 1;
    value->u32_1a0 = (code_word & 0xfffffffe) | word;
    data_word = value2->u32_1a0 & 2;
    value->u32_1a0 = ((code_word & 0xfffffffc) | word) | data_word;
    field_value = value2->u32_1a0 & 4;
    value->u32_1a0 = (((code_word & 0xfffffff8) | word) | data_word) | field_value;
    raw_word = value2->u32_1a0 & 8;
    value->u32_1a0 = ((((code_word & 0xfffffff0) | word) | data_word) | field_value) | raw_word;
    bits = value2->u32_1a0 & 0x10;
    value->u32_1a0 = (((((code_word & 0xffffffe0) | word) | data_word) | field_value) | raw_word) | bits;
    value->u32_1a0 = ((((((code_word & 0xffffffc0) | word) | data_word) | field_value) | raw_word) | bits) | (value2->u32_1a0 & 0x20);
  }
  return;
}
