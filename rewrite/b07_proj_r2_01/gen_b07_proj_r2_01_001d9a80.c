/* GT PSP EBOOT 0x001d9a80 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d9a80(Arg0Object_04af07 *value, Arg1Object_f30ce2 *value2)
{
  u8 *value2_bytes = (u8 *) value2;
  u8 *value_bytes = (u8 *) value;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  void *work_ptr;
  void *state_ptr;
  void *value_ptr;
  float value_f;
  float scale_f;
  FUN_6c6e_0016a9f4(value, value2);
  value_ptr = 0;
  if (value2 != 0)
  {
    state_ptr = ((void *) value) + 0x11c;
    value->u32_e8 = value2->u32_e8;
    work_ptr = ((void *) value) + 0x104;
    data_ptr = ((void *) value2) + 0xec;
    call_ptr = ((void *) value) + 0xec;
    temp_ptr = ((void *) value2) + 0x11c;
    aux_ptr = ((void *) value2) + 0x104;
    do
    {
      value_ptr = ((u8 *) value_ptr) + 1;
      if (call_ptr != data_ptr)
      {
        FUN_00403e24(call_ptr, data_ptr);
      }
      call_ptr = ((u8 *) call_ptr) + 0xc;
      data_ptr = ((u8 *) data_ptr) + 0xc;
      if (work_ptr != aux_ptr)
      {
        FUN_00403e24(work_ptr, aux_ptr);
      }
      aux_ptr = ((u8 *) aux_ptr) + 0xc;
      work_ptr = ((u8 *) work_ptr) + 0xc;
      if (state_ptr != temp_ptr)
      {
        FUN_004030fc(state_ptr, temp_ptr);
      }
      temp_ptr = ((u8 *) temp_ptr) + 0xc;
      state_ptr = ((u8 *) state_ptr) + 0xc;
    }
    while (value_ptr != ((void *) 2));
    FUN_6c6e_003815e0((Arg0Object_04af07 *) (value_bytes + 0x134), (Arg1Object_f30ce2 *) (value2_bytes + 0x134));
    code_word = value->u32_140;
    aux_ptr = (Arg0Object_04af07 *) (value_bytes + 0x150);
    value_ptr = (Arg1Object_f30ce2 *) (value2_bytes + 0x150);
    token = value2->u32_140 & 1;
    value->u32_140 = (code_word & 0xfffffffe) | token;
    word = value2->u32_140 & 2;
    value->u32_140 = ((code_word & 0xfffffffc) | token) | word;
    data_word = value2->u32_140 & 4;
    value->u32_140 = (((code_word & 0xfffffff8) | token) | word) | data_word;
    field_value = value2->u32_140 & 8;
    value->u32_140 = ((((code_word & 0xfffffff0) | token) | word) | data_word) | field_value;
    raw_word = value2->u32_140 & 0x10;
    value->u32_140 = (((((code_word & 0xffffffe0) | token) | word) | data_word) | field_value) | raw_word;
    bits = value2->u32_140 & 0x20;
    value->u32_140 = ((((((code_word & 0xffffffc0) | token) | word) | data_word) | field_value) | raw_word) | bits;
    token = (((((((code_word & 0xffffff80) | token) | word) | data_word) | field_value) | raw_word) | bits) | (value2->u32_140 & 0x40);
    value->u32_140 = token;
    if (aux_ptr != value_ptr)
    {
      FUN_3978_001601c4(aux_ptr, value_ptr);
      value->u32_160 = value2->u32_160;
      token = value->u32_140;
    }
    value->u32_140 = token & 0xffffe07f;
    value->u32_144 = value2->u32_144;
    if (aux_ptr != value_ptr)
    {
      FUN_3978_001601c4(aux_ptr, value_ptr);
      value->u32_160 = value2->u32_160;
    }
    if (((void *) (value_bytes + 0x170)) != (((Arg1Object_f30ce2 *) ((void *) value2 + 0x170))))
    {
      FUN_001601c4(((Arg0Object_04af07 *) ((void *) value + 0x170)), ((Arg1Object_f30ce2 *) ((void *) value2 + 0x170)));
      value->u32_180 = value2->u32_180;
    }
    if (((void *) (((Arg0Object_04af07 *) ((void *) value + 0x190)))) != (((Arg1Object_f30ce2 *) ((void *) value2 + 0x190))))
    {
      FUN_001601c4(((Arg0Object_04af07 *) ((void *) value + 0x190)), ((Arg1Object_f30ce2 *) ((void *) value2 + 0x190)));
      value->u32_1a0 = value2->u32_1a0;
    }
    value_f = value2->f32_1b4;
    scale_f = value2->f32_1b0;
    value->u32_1b8 = 0;
    value->f32_1b0 = scale_f;
    value->f32_1b4 = value_f;
    value->u32_1bc = 0;
  }
  return;
}
