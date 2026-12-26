/* GT PSP EBOOT 0x002f967c - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002f967c(Arg0Object_a0a087 *object, void *value2, Arg2Object_b293d0 *object3)
{
  Frame_002f967c frame;
  u32 word;
  LocalView_p2r9g_b11_00_002f967c_tmp2 *object_ptr;
  u32 value;
  LocalView_p2r9g_b11_00_002f967c_ptr *item_ptr;
  u32 data_word;
  data_word = object->u32_8;
  word = object->u32_0;
  value = object->u32_c;
  object3->u32_4 = object->u32_4;
  object3->u32_8 = data_word;
  object3->u32_0 = word;
  object3->u32_c = value;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002f967c_tmp2, object->ptr_d8);
  frame.slot_40 = object_ptr->u32_24;
  frame.slot_3c = object_ptr->u32_28;
  frame.slot_38 = object_ptr->u32_2c;
  frame.slot_50 = FUN_003aa278(object, &frame.slot_40);
  frame.slot_20 = frame.slot_50;
  frame.slot_48 = FUN_00441f80(((void *) object) + 0x20, &frame.slot_50);
  item_ptr = (LocalView_p2r9g_b11_00_002f967c_ptr *) ((__INTPTR_TYPE__) (((u64) frame.slot_48) >> 0x20));
  frame.slot_20 = frame.slot_48;
  FUN_003a8284(frame.slot_34, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
  FUN_003a8428(value2, (u32) frame.slot_48, frame.slot_34);
  return;
}
