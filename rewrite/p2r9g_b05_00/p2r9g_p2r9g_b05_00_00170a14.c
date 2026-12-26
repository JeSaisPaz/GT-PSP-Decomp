/* GT PSP EBOOT 0x00170a14 - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_00170a14(Arg0Object_677917 *value)
{
  Frame_00170a14 frame;
  s32 state;
  LocalView_p2r9g_b05_00_00170a14_ptr *object_ptr;
  u32 result;
  u32 call_result;
  LocalView_p2r9g_b05_00_00170a14_ptr2 *item_ptr;
  FnPtr_00170a14_ptr3 word;
  FnPtr_00170a14_ptr4 data_word;
  if ((value->s32_b4 != 0) && ((state = FUN_001d65c0(value, &frame.slot_60), state != 0)))
  {
    object_ptr = (void *) FUN_001709a4(value);
    frame.slot_34 = object_ptr->u32_0;
    frame.slot_30 = object_ptr->u32_4;
    FUN_00346560(GenSubF(1.0f, frame.slot_60), &frame.slot_34);
    object_ptr = (void *) FUN_00170718(value);
    frame.slot_3c = object_ptr->u32_0;
    frame.slot_38 = object_ptr->u32_4;
    FUN_00346560(frame.slot_60, &frame.slot_3c);
    frame.slot_2c = frame.slot_34;
    frame.slot_28 = frame.slot_30;
    FUN_00346c0c(&frame.slot_2c, &frame.slot_2c, &frame.slot_3c);
    state = value->s32_7c;
    if (state == 1)
    {
      data_word = (FnPtr_00170a14_ptr4) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00170a14_ptr4, GT_LOAD_P(Vtable_00170a14_obj1, ((LocalView_p2r9g_b05_00_00170a14_obj1 *) GT_LOAD_P(void, value->voidptr_b4))->ptr_0)->ptr_3c));
      result = FUN_0020b8c8(value);
      item_ptr = (void *) GT_LOAD_P(void, value->voidptr_b4);
      word = (FnPtr_00170a14_ptr3) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00170a14_ptr3, GT_LOAD_P(Vtable_00170a14_ptr2, item_ptr->ptr_0)->ptr_38));
      call_result = FUN_0020b8c8(value);
      (*word)(&frame.slot_4c, item_ptr, call_result);
      frame.slot_44 = frame.slot_4c;
      frame.slot_40 = frame.slot_48;
      FUN_00346c0c(&frame.slot_44, &frame.slot_44, &frame.slot_2c);
      (*data_word)(item_ptr, result, &frame.slot_44);
    }
    else
      if (state == 2)
    {
      data_word = (FnPtr_00170a14_ptr4) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00170a14_ptr4, GT_LOAD_P(Vtable_00170a14_obj1, ((LocalView_p2r9g_b05_00_00170a14_obj1 *) GT_LOAD_P(void, value->voidptr_b4))->ptr_0)->ptr_3c));
      result = FUN_0020b8c8(value);
      item_ptr = (void *) GT_LOAD_P(void, value->voidptr_b4);
      word = (FnPtr_00170a14_ptr3) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00170a14_ptr3, GT_LOAD_P(Vtable_00170a14_ptr2, item_ptr->ptr_0)->ptr_38));
      call_result = FUN_0020b8c8(value);
      (*word)(&frame.slot_5c, item_ptr, call_result);
      frame.slot_54 = frame.slot_5c;
      frame.slot_50 = frame.slot_58;
      FUN_00346c54(&frame.slot_54, &frame.slot_54, &frame.slot_2c);
      (*data_word)(item_ptr, result, &frame.slot_54);
    }
    else
      if (state == 0)
    {
      item_ptr = (void *) GT_LOAD_P(void, value->voidptr_b4);
      word = (FnPtr_00170a14_ptr3) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00170a14_ptr3, GT_LOAD_P(Vtable_00170a14_ptr2, item_ptr->ptr_0)->ptr_3c));
      result = FUN_0020b8c8(value);
      (*word)(item_ptr, result, &frame.slot_2c);
    }
  }
  return;
}
