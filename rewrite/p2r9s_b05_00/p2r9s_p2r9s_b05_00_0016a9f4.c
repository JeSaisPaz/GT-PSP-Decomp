/* GT PSP EBOOT 0x0016a9f4 - leaf helper */
#include "p2r9s_b05_00.h"
void p2r9s_p2r9s_b05_00_0016a9f4(Arg0Object_f0b83a *value, Arg1Object_d524f0 *value2)
{
  Frame_0016a9f4 frame;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 state;
  u32 token;
  u32 payload;
  LocalView_p2r9s_b05_00_0016a9f4_ptr *object_ptr;
  u32 *aux_ptr;
  LocalView_p2r9s_b05_00_0016a9f4_tmp10 *item_ptr;
  LocalView_p2r9s_b05_00_0016a9f4_ptr3 *node_ptr;
  LocalView_p2r9s_b05_00_0016a9f4_ptr4 *record_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  u32 raw_value;
  u32 cell;
  u32 slot_value;
  u32 entry_value;
  u32 quantity;
  u32 number;
  u32 number_1;
  FUN_001b91e0(value, value2);
  if (value2 == 0)
  {
    return;
  }
  if ((&value->f32_70) != (&value2->f32_70))
  {
    value_f = value2->f32_70;
    ratio_f = value2->f32_74;
    scale_f = value2->f32_78;
    value->f32_7c = value2->f32_7c;
    value->f32_70 = value_f;
    value->f32_74 = ratio_f;
    value->f32_78 = scale_f;
  }
  FUN_001b4ba0(((void *) value) + 0x84);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b05_00_0016a9f4_tmp10, value2->ptr_90);
  value_f = GenBitsF32((u32) value->u32_90);
  if (item_ptr != 0)
  {
    do
    {
      FUN_00273444(frame.slot_30, item_ptr);
      FUN_0020bd80(frame.slot_2c, frame.slot_30);
      FUN_002579ec(frame.slot_30);
      FUN_001b4c6c(((void *) value) + 0x84, frame.slot_2c[0], gt_fpu_bits(value_f));
      FUN_002579ec(frame.slot_2c);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b05_00_0016a9f4_tmp10, item_ptr->ptr_54);
    }
    while (item_ptr != 0);
  }
  value->f32_a4 = value2->f32_a4;
  value->f32_a8 = value2->f32_a8;
  value->f32_ac = value2->f32_ac;
  value->f32_b0 = value2->f32_b0;
  value->f32_b4 = value2->f32_b4;
  value->f32_b8 = value2->f32_b8;
  value->f32_bc = value2->f32_bc;
  value->f32_c0 = value2->f32_c0;
  value_f = value2->f32_c8;
  value->f32_c4 = value2->f32_c4;
  value->f32_c8 = value_f;
  FUN_003815e0(((void *) value) + 0xcc, ((void *) value2) + 0xcc);
  code_word = value->u32_e0;
  payload = value2->u32_e0 & 0xf;
  value->u32_e0 = (code_word & 0xfffffff0) | payload;
  word = value2->u32_e0 & 0xf0;
  value->u32_e0 = ((code_word & 0xffffff00) | payload) | word;
  data_word = value2->u32_e0 & 0xf00;
  value->u32_e0 = (((code_word & 0xfffff000) | payload) | word) | data_word;
  field_value = value2->u32_e0 & 0x1000;
  value->u32_e0 = ((((code_word & 0xffffe000) | payload) | word) | data_word) | field_value;
  token = value2->u32_e0 & 0x2000;
  value->u32_e0 = (((((code_word & 0xffffc000) | payload) | word) | data_word) | field_value) | token;
  raw_word = value2->u32_e0 & 0x4000;
  value->u32_e0 = ((((((code_word & 0xffff8000) | payload) | word) | data_word) | field_value) | token) | raw_word;
  bits = (value2->u16_e2 & 1) << 0x10;
  value->u32_e0 = (((((((code_word & 0xfffe8000) | payload) | word) | data_word) | field_value) | token) | raw_word) | bits;
  state = (value2->u32_e0 & 0x3ffff) >> 0x11;
  payload = ((((((((code_word & 0xfffc8000) | payload) | word) | data_word) | field_value) | token) | raw_word) | bits) | (state << 0x11);
  value->u32_e0 = payload;
  if (state != 0)
  {
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b05_00_0016a9f4_ptr4, value2->ptr_d0);
    if (record_ptr == 0)
    {
      value_f = value2->f32_d4;
      goto label_1;
    }
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b05_00_0016a9f4_ptr3, value->ptr_d0);
    if (node_ptr == 0)
    {
      node_ptr = (void *) FUN_00164fe4();
      GT_STORE_P(value->ptr_d0 , (void *) node_ptr);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b05_00_0016a9f4_ptr4, value2->ptr_d0);
    }
    if (((void *) node_ptr) != record_ptr)
    {
      value_f = GenBitsF32((u32) record_ptr->u32_4);
      ratio_f = GenBitsF32((u32) record_ptr->u32_8);
      scale_f = GenBitsF32((u32) record_ptr->u32_c);
      node_ptr->u32_0 = record_ptr->u32_0;
      node_ptr->f32_4 = value_f;
      node_ptr->f32_8 = ratio_f;
      node_ptr->f32_c = scale_f;
    }
    if (((void *) (((u8 *) node_ptr) + 16)) == ((LocalView_p2r9s_b05_00_0016a9f4_ptr4 *) (((u8 *) record_ptr) + 16)))
    {
      value_f = GenBitsF32((u32) record_ptr->u32_20);
    }
    else
    {
      value_f = GenBitsF32((u32) record_ptr->u32_10);
      ratio_f = GenBitsF32((u32) record_ptr->u32_14);
      scale_f = GenBitsF32((u32) record_ptr->u32_18);
      node_ptr->u32_1c = record_ptr->u32_1c;
      node_ptr->f32_10 = value_f;
      node_ptr->f32_14 = ratio_f;
      node_ptr->f32_18 = scale_f;
      value_f = GenBitsF32((u32) record_ptr->u32_20);
    }
    node_ptr->f32_20 = value_f;
    if (((void *) (((u8 *) node_ptr) + 36)) != ((LocalView_p2r9s_b05_00_0016a9f4_ptr4 *) (((u8 *) record_ptr) + 36)))
    {
      FUN_00257ad8((LocalView_p2r9s_b05_00_0016a9f4_ptr3 *) (((u8 *) node_ptr) + 36), record_ptr->u32_24);
    }
    state = record_ptr->u32_28;
    payload = node_ptr->u32_28;
    node_ptr->u32_28 = (payload & 0xfffffffe) | (state & 1);
    node_ptr->u32_28 = ((payload & 0xfffffffc) | (state & 1)) | (record_ptr->u32_28 & 2);
    payload = value->u32_e0;
  }
  value_f = value2->f32_d4;
  label_1:
  scale_f = value2->f32_d8;

  ratio_f = value2->f32_dc;
  value->f32_d4 = value_f;
  value->f32_d8 = scale_f;
  value->f32_dc = ratio_f;
  quantity = value->u32_e4;
  state = value2->u32_e0 & 0x40000;
  value->u32_e0 = (payload & 0xfffbffff) | state;
  raw_value = value2->u32_e0 & 0x80000;
  value->u32_e0 = ((payload & 0xfff3ffff) | state) | raw_value;
  cell = value2->u32_e0 & 0x100000;
  value->u32_e0 = (((payload & 0xffe3ffff) | state) | raw_value) | cell;
  slot_value = value2->u32_e4 & 1;
  value->u32_e4 = (quantity & 0xfffffffe) | slot_value;
  value->u32_e4 = (((quantity & 0xffffffe4) | slot_value) | (value2->u32_e4 & 2)) | 4;
  entry_value = value2->u32_e0 & 0x600000;
  value->u32_e0 = ((((payload & 0xff83ffff) | state) | raw_value) | cell) | entry_value;
  number = value2->u32_e0 & 0x800000;
  value->u32_e0 = (((((payload & 0xff03ffff) | state) | raw_value) | cell) | entry_value) | number;
  number_1 = (value2->u8_e3 & 1) << 0x18;
  value->u32_e0 = ((((((payload & 0xfe03ffff) | state) | raw_value) | cell) | entry_value) | number) | number_1;
  value->u32_e0 = (((((((payload & 0xfc03ffff) | state) | raw_value) | cell) | entry_value) | number) | number_1) | (value2->u32_e0 & 0x2000000);
  FUN_0016490c(value);
  if ((GT_LOAD_P(LocalView_p2r9s_b05_00_0016a9f4_ptr3, value->ptr_80) != 0) && ((record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b05_00_0016a9f4_ptr4, value2->ptr_80), record_ptr != 0)))
  {
    aux_ptr = (void *) (((u8 *) record_ptr) + 48);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b05_00_0016a9f4_ptr3, value->ptr_80);
    do
    {
      value_f = GenBitsF32((u32) record_ptr->u32_4);
      scale_f = GenBitsF32((u32) record_ptr->u32_8);
      ratio_f = GenBitsF32((u32) record_ptr->u32_c);
      node_ptr->u32_0 = record_ptr->u32_0;
      record_ptr = (LocalView_p2r9s_b05_00_0016a9f4_ptr4 *) (((u8 *) record_ptr) + 16);
      object_ptr = (LocalView_p2r9s_b05_00_0016a9f4_ptr *) (((u8 *) node_ptr) + 16);
      node_ptr->f32_4 = value_f;
      node_ptr->f32_8 = scale_f;
      node_ptr->f32_c = ratio_f;
      node_ptr = (void *) object_ptr;
    }
    while (((void *) record_ptr) != aux_ptr);
    object_ptr->u16_0 = record_ptr->u16_0;
  }
  return;
}
