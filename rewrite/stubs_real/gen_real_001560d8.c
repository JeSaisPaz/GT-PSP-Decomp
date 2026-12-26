/* GT PSP EBOOT 0x001560d8 - leaf helper */
#include "stubs_real.h"
void gen_real_001560d8(Arg0Object_c66d92 *object, Arg1Object_a9a5bf *object2, u32 value3)
{
  Frame_001560d8 frame;
  u32 *aux_ptr;
  u8 word;
  u16 value;
  LocalView_real_001560d8_tmp *object_ptr;
  s32 offset;
  s32 data_word;
  LocalView_real_001560d8_ptr2 *item_ptr;
  float *temp_ptr;
  u8 field_value;
  LocalView_real_001560d8_ptr3 *node_ptr;
  LocalView_real_001560d8_ptr4 *record_ptr;
  float value_f;
  temp_ptr = (void *) frame.slot_30;
  record_ptr = (void *) GT_LOAD_P(LocalView_real_001560d8_ptr4, object->ptr_8);
  object2->u32_0 = value3;
  object_ptr = (void *) FUN_00155180(object->u32_0, record_ptr->u8_0);
  word = object_ptr->u8_76;
  object2->u8_4 = 0;
  object2->u8_7 = word;
  field_value = 0xf;
  if (((u8) record_ptr->u8_5f8) < 0x10)
  {
    field_value = record_ptr->u8_5f8;
  }
  object2->u8_4 = field_value;
  offset = FUN_00151990(object);
  field_value = object2->u8_4;
  if (offset != 0)
  {
    field_value = field_value | 0x10;
    object2->u8_4 = field_value;
  }
  object2->u8_4 = (record_ptr->u8_5f9 << 5) | field_value;
  offset = 0;
  object2->u16_30 = record_ptr->u16_58e;
  object2->u8_5 = ((u8) (gt_fpu_trunc_w(GenMulF(record_ptr->f32_534, 15.0f)) << 4)) | ((u8) gt_fpu_trunc_w(GenMulF(record_ptr->f32_538, 15.0f)));
  object2->s8_6 = (s8) gt_fpu_trunc_w(GenDivF(record_ptr->f32_520, 0.008726646f));
  item_ptr = (void *) object2;
  node_ptr = (void *) record_ptr;
  do
  {
    offset = offset + 1;
    item_ptr->u32_8 = node_ptr->u32_10;
    aux_ptr = ((void *) node_ptr) + 0x6cc;
    node_ptr = ((void *) node_ptr) + 4;
    item_ptr->u32_14 = *aux_ptr;
    item_ptr = ((void *) item_ptr) + 4;
  }
  while (offset != 2);
  offset = 0;
  object2->f32_10 = GenBitsF32((u32) record_ptr->u32_704);
  object2->f32_1c = GenBitsF32((u32) record_ptr->u32_6f8);
  object2->f32_20 = GenBitsF32((u32) object_ptr->u32_7c);
  object2->f32_24 = GenBitsF32((u32) object_ptr->u32_80);
  frame.slot_30[1] = 0.0f;
  object2->f32_28 = GenBitsF32((u32) object_ptr->u32_84);
  frame.slot_30[0] = 0.0f;
  do
  {
    object_ptr = (void *) FUN_00151300(object, offset);
    data_word = offset >> 1;
    offset = offset + 1;
    frame.slot_30[data_word] = GenAddF(frame.slot_30[data_word], GenAddF(object_ptr->f32_88, object_ptr->f32_8c));
  }
  while (offset != 4);
  do
  {
    value = 16000;
    value_f = GenMulF(*temp_ptr, 0.10204081f);
    temp_ptr = (float *) (((u8 *) temp_ptr) + 4);
    if ((!((16000.0f) < (value_f))) && ((value = 0xc180, !((value_f) < ((-16000.0f))))))
    {
      value = (u16) gt_fpu_trunc_w(value_f);
    }
    object2->u16_2c = value;
    object2 = (Arg1Object_a9a5bf *) (((u8 *) object2) + 2);
  }
  while (((float *) (((u8 *) frame.slot_30) + 8)) != temp_ptr);
  return;
}
