/* GT PSP EBOOT 0x002f1d60 - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002f1d60(Arg0Object_18d249 *value, s32 value2, Arg2Object_dcc0bc *object3, Arg3Object_c76783 *object4, void *value5, void *value6)
{
  Frame_002f1d60 frame;
  LocalView_p2r9s_b11_00_002f1d60_ptr *object_ptr;
  void *aux_ptr;
  LocalView_p2r9s_b11_00_002f1d60_tmp2 *item_ptr;
  u32 word;
  u32 data_word;
  u32 field_value;
  void *temp_ptr;
  s32 state;
  item_ptr = (LocalView_p2r9s_b11_00_002f1d60_tmp2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b11_00_002f1d60_tmp2, value->ptr_9c)) + (value2 * 0x80));
  aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) item_ptr->s16_8));
  if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
  {
    frame.slot_54 = object3->f32_0;
    frame.slot_50 = object3->f32_4;
    frame.slot_4c = object3->f32_8;
    frame.slot_48 = object3->f32_c;
    frame.slot_7c = object4->f32_0;
    frame.slot_78 = object4->f32_4;
    frame.slot_74 = object4->f32_8;
    p2r9s_p2r9s_b11_00_002f1d60(value, (s32) ((__INTPTR_TYPE__) aux_ptr), (void *) (&frame.slot_54), (void *) (&frame.slot_7c), value5, value6);
  }
  object_ptr = (value2 * 0x20) + value6;
  if (object_ptr->s8_1c == '\0')
  {
    frame.slot_68 = object_ptr->u32_18;
    frame.slot_70 = object_ptr->u32_10;
    frame.slot_40 = object_ptr->u32_4;
    frame.slot_3c = object_ptr->u32_8;
    frame.slot_38 = object_ptr->u32_c;
    frame.slot_44 = object_ptr->u32_0;
    frame.slot_6c = object_ptr->u32_14;
    FUN_00347aa8(object3, &frame.slot_70);
    FUN_00346a34(object4, object4, &frame.slot_70);
    FUN_00347858(object3, &frame.slot_44);
  }
  else
  {
    field_value = object_ptr->u32_8;
    word = object_ptr->u32_0;
    data_word = object_ptr->u32_c;
    object3->f32_4 = GenBitsF32((u32) object_ptr->u32_4);
    object3->f32_0 = GenBitsF32((u32) word);
    object3->f32_8 = GenBitsF32((u32) field_value);
    object3->f32_c = GenBitsF32((u32) data_word);
    word = object_ptr->u32_10;
    data_word = object_ptr->u32_14;
    object4->f32_8 = GenBitsF32((u32) object_ptr->u32_18);
    object4->f32_0 = GenBitsF32((u32) word);
    object4->f32_4 = GenBitsF32((u32) data_word);
  }
  temp_ptr = (value2 * 0x20) + value5;
  GT_STORE_P(frame.slot_8c , (void *) object3);
  FUN_0043bbbc(temp_ptr, &frame.slot_8c);
  GT_STORE_P(frame.slot_90 , (void *) object4);
  FUN_0043bb94((void *) (((u8 *) temp_ptr) + 0x10), &frame.slot_90);
  state = (s32) item_ptr->s16_6;
  if ((-1) < state)
  {
    frame.slot_58 = object3->f32_c;
    frame.slot_80 = object4->f32_8;
    frame.slot_64 = object3->f32_0;
    frame.slot_60 = object3->f32_4;
    frame.slot_5c = object3->f32_8;
    frame.slot_88 = object4->f32_0;
    frame.slot_84 = object4->f32_4;
    p2r9s_p2r9s_b11_00_002f1d60(value, state, (void *) (&frame.slot_64), (void *) (&frame.slot_88), value5, value6);
  }
  return;
}
