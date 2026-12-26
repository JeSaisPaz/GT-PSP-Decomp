/* GT PSP EBOOT 0x0018049c - leaf helper */
#include "p2_b06_00.h"
Arg0Object_cd2f1e *gen_p2_b06_00_0018049c(Arg0Object_cd2f1e *value, Arg0Object_cd2f1e *value2)
{
  u8 *value2_bytes = (u8 *) value2;
  u8 *value_bytes = (u8 *) value;
  u8 word;
  u8 data_word;
  u8 field_value;
  u8 raw_word;
  u8 bits;
  u32 code_word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  u8 token;
  u32 payload;
  float delta_f;
  if ((((void *) value) + 0x10) != (((void *) value2) + 0x10))
  {
    FUN_001601c4(((void *) value) + 0x10, ((void *) value2) + 0x10);
    value->u32_20 = value2->u32_20;
  }
  FUN_6c6e_003815e0(((void *) value) + 0x30, ((void *) value2) + 0x30);
  word = value2->u8_35;
  data_word = value2->u8_36;
  field_value = value2->u8_37;
  raw_word = value2->u8_39;
  bits = value2->u8_38;
  code_word = value2->u32_3c;
  scale_f = value2->f32_bc;
  value_f = value2->f32_c0;
  factor_f = value2->f32_40;
  ratio_f = value2->f32_44;
  weight_f = value2->f32_48;
  value->u8_34 = value2->u8_34;
  value->u8_35 = word;
  value->u8_36 = data_word;
  value->u8_37 = field_value;
  value->u8_39 = raw_word;
  value->u8_38 = bits;
  value->u32_3c = code_word;
  value->f32_bc = scale_f;
  value->f32_c0 = value_f;
  value->f32_40 = factor_f;
  value->f32_44 = ratio_f;
  value->f32_48 = weight_f;
  if (((Arg0Object_cd2f1e *) (value_bytes + 0x50)) != ((Arg0Object_cd2f1e *) (value2_bytes + 0x50)))
  {
    FUN_001601c4((Arg0Object_cd2f1e *) (value_bytes + 0x50), (Arg0Object_cd2f1e *) (value2_bytes + 0x50));
    value->u32_60 = value2->u32_60;
  }
  value->f32_70 = value2->f32_70;
  if (((Arg0Object_cd2f1e *) (value_bytes + 0x80)) != ((Arg0Object_cd2f1e *) (value2_bytes + 0x80)))
  {
    FUN_001601c4((Arg0Object_cd2f1e *) (value_bytes + 0x80), (Arg0Object_cd2f1e *) (value2_bytes + 0x80));
    value->u32_90 = value2->u32_90;
  }
  delta_f = value2->f32_a4;
  token = value2->u8_a8;
  payload = value2->u32_c8;
  value->f32_a0 = value2->f32_a0;
  value->f32_a4 = delta_f;
  value->u8_a8 = token;
  value->u32_c8 = payload;
  if (((Arg0Object_cd2f1e *) (value_bytes + 0xcc)) != ((Arg0Object_cd2f1e *) (value2_bytes + 0xcc)))
  {
    FUN_003eb574(((void *) value) + 0xcc, ((void *) value2) + 0xcc);
  }
  value->u32_e0 = value2->u32_e0;
  if (((Arg0Object_cd2f1e *) (value_bytes + 0xe4)) != ((Arg0Object_cd2f1e *) (value2_bytes + 0xe4)))
  {
    FUN_003eb574(((void *) value) + 0xe4, ((void *) value2) + 0xe4);
  }
  value->u8_a9 = value2->u8_a9;
  return value;
}
