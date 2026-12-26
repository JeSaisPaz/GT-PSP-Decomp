/* GT PSP EBOOT 0x003879e8 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_003879e8(Arg0Object_cd63f9 *object, u8 *value2)
{
  Frame_003879e8 frame;
  void *aux_ptr;
  void *temp_ptr;
  u32 word;
  void *call_ptr;
  void *data_ptr;
  Arg0Object_cd63f9 *object_ptr;
  void *cursor;
  void *scan_ptr;
  void *value_ptr;
  void *context_ptr;
  cursor = (void *) ((__INTPTR_TYPE__) (value2 - ((u8 *) object)));
  scan_ptr = cursor + (-0x18);
  object_ptr = (void *) (value2 + (-0x18));
  while (1)
  {
    value_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) >> 3));
    data_ptr = value2 + (-0x18);
    cursor = cursor + (-0x18);
    if ((((s32) ((__INTPTR_TYPE__) value_ptr)) * (-0x55555555)) < 2)
      break;
    frame.slot_50 = object_ptr->u32_0;
    frame.slot_4c = object_ptr->u32_4;
    GT_STORE_P(frame.slot_40 , 0);
    GT_STORE_P(frame.slot_44 , 0);
    context_ptr = (void *) ((__INTPTR_TYPE__) (((*((s32 *) (value2 + (-0xc)))) - (*((s32 *) (value2 + (-0x10))))) & 0xfffffffe));
    GT_STORE_P(frame.slot_48 , 0);
    GT_STORE_P(frame.slot_48 , (void *) FUN_23e6_00257c20(context_ptr, 4));
    GT_STORE_P(frame.slot_40 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, frame.slot_48)) + (u32) (__UINTPTR_TYPE__) context_ptr))));
    GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(void, frame.slot_48));
    GT_STORE_P(frame.slot_44 , (void *) FUN_ea2f_c25d_00386654(*((u32 *) (value2 + (-0x10))), *((u32 *) (value2 + (-0xc))), GT_LOAD_P(void, frame.slot_48), frame.slot_6d));
    word = object->u32_4;
    object_ptr->u32_0 = object->u32_0;
    object_ptr->u32_4 = word;
    object_ptr = ((void *) object_ptr) + (-24);
    if ((value2 + (-0x10)) != (((void *) object) + 8))
    {
      FUN_00386d88(value2 + (-0x10), ((void *) object) + 8);
    }
    call_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) scan_ptr)) >> 3));
    context_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, frame.slot_44)) - ((u8 *) GT_LOAD_P(void, frame.slot_48))) & 0xfffffffe));
    frame.slot_64 = frame.slot_4c;
    scan_ptr = scan_ptr + (-0x18);
    frame.slot_68 = frame.slot_50;
    GT_STORE_P(frame.slot_60 , 0);
    GT_STORE_P(frame.slot_5c , 0);
    GT_STORE_P(frame.slot_58 , 0);
    GT_STORE_P(frame.slot_60 , (void *) FUN_23e6_00257c20(context_ptr, 4));
    temp_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, frame.slot_60)) + (u32) (__UINTPTR_TYPE__) context_ptr));
    GT_STORE_P(frame.slot_5c , (void *) GT_LOAD_P(void, frame.slot_60));
    GT_STORE_P(frame.slot_58 , (void *) temp_ptr);
    GT_STORE_P(frame.slot_5c , (void *) FUN_2613_00386654(GT_LOAD_P(void, frame.slot_48), GT_LOAD_P(void, frame.slot_44), GT_LOAD_P(void, frame.slot_60), &frame.slot_6e));
    FUN_003877b4(object, 0, ((s32) ((__INTPTR_TYPE__) call_ptr)) * (-0x55555555), &frame.slot_68, temp_ptr);
    FUN_00386644(GT_LOAD_P(void, frame.slot_60), GT_LOAD_P(void, frame.slot_5c), &frame.slot_6f);
    if (GT_LOAD_P(void, frame.slot_60) != 0)
    {
      thunk_FUN_2d65_00257c54(GT_LOAD_P(void, frame.slot_60), ((((u8 *) GT_LOAD_P(void, frame.slot_58)) - ((u8 *) GT_LOAD_P(void, frame.slot_60))) >> 1) << 1, 4);
    }
    FUN_00386644(GT_LOAD_P(void, frame.slot_48), GT_LOAD_P(void, frame.slot_44), &frame.slot_70);
    value2 = data_ptr;
    if (GT_LOAD_P(void, frame.slot_48) != 0)
    {
      thunk_FUN_2d65_00257c54(GT_LOAD_P(void, frame.slot_48), ((((u8 *) GT_LOAD_P(void, frame.slot_40)) - ((u8 *) GT_LOAD_P(void, frame.slot_48))) >> 1) << 1, 4);
    }
  }

  return;
}
