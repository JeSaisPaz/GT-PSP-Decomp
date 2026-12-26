/* GT PSP EBOOT 0x002faab8 - leaf helper */
#include "p2r9g_b11_01.h"
void p2r9g_p2r9g_b11_01_002faab8(Arg0Object_8b5e07 *value, u32 value2, void *value3)
{
  Frame_002faab8 frame;
  LocalView_p2r9g_b11_01_002faab8_tmp *object_ptr;
  LocalView_p2r9g_b11_01_002faab8_ptr *item_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002faab8_tmp, value->ptr_d8);
  frame.slot_60 = object_ptr->u32_24;
  frame.slot_5c = object_ptr->u32_28;
  frame.slot_58 = object_ptr->u32_2c;
  frame.slot_70 = FUN_003aa278(value3, &frame.slot_60);
  frame.slot_30 = frame.slot_70;
  frame.slot_68 = FUN_00441f6c(value2, &frame.slot_70);
  item_ptr = (LocalView_p2r9g_b11_01_002faab8_ptr *) ((__INTPTR_TYPE__) (((u64) frame.slot_68) >> 0x20));
  frame.slot_30 = frame.slot_68;
  FUN_348b_003a8284(frame.slot_48, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
  FUN_56fb_003aa2fc(&frame.slot_54, (u32) frame.slot_68, frame.slot_48);
  value->u32_20 = frame.slot_54;
  value->u32_24 = frame.slot_50;
  value->u32_28 = frame.slot_4c;
  FUN_002faa94(value, value3);
  return;
}
