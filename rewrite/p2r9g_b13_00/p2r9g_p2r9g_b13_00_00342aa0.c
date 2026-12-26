/* GT PSP EBOOT 0x00342aa0 - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_00342aa0(Arg0Object_b6b481 *object, u32 *object2)
{
  Frame_00342aa0 frame;
  u32 result;
  void *aux_ptr;
  s32 offset;
  LocalView_p2r9g_b13_00_00342aa0_ptr *object_ptr;
  s32 state;
  u32 call_result;
  void *temp_ptr;
  FUN_0033ba98(frame.slot_7e);
  call_result = *object2;
  result = FUN_0033b8a0(frame.slot_7e);
  temp_ptr = (void *) sceNetAdhocPtpAccept_00476e38(call_result, result, &frame.slot_80, 0, 1);
  if ((-1) < ((s32) ((__UINTPTR_TYPE__) temp_ptr)))
  {
    if (GT_LOAD_FN(Vcall_00342aa0_3, object->ptr_18) == 0)
    {
      state = GT_LOAD_P(Vtable_00342aa0_object, object->ptr_0);
    }
    else
    {
      FUN_0033ba98(frame.slot_64);
      FUN_0033ba98(frame.slot_4e);
      frame.slot_68 = 0;
      FUN_0033b838(frame.slot_64);
      FUN_0033b838(frame.slot_4e);
      frame.slot_38 = 0;
      frame.slot_37 = 0;
      frame.slot_36 = 0;
      frame.slot_34 = 0;
      frame.slot_30 = 0;
      frame.slot_2c = 0;
      frame.slot_28 = 0;
      frame.slot_68 = (s32) ((__INTPTR_TYPE__) temp_ptr);
      FUN_0033b8c0(frame.slot_64, ((void *) object) + 0x70);
      FUN_6c6e_0033b7cc(frame.slot_4e, frame.slot_7e);
      FUN_0033ba3c(frame.slot_4e, frame.slot_80);
      frame.slot_36 = 0;
      offset = GT_LOAD_FN(Vcall_00342aa0_3, object->ptr_18)(&frame.slot_68, object->s32_1c);
      state = GT_LOAD_P(Vtable_00342aa0_object, object->ptr_0);
      if (offset == 0)
      {
        GT_LOAD_FN(Vcall_00342aa0_1, GT_LOAD_P(Vtable_00342aa0_object, object->ptr_0)->ptr_ac)(object, &frame.slot_68);
        return;
      }
    }
    offset = 0;
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00342aa0_2, GT_LOAD_P(Vtable_00342aa0_object, object->ptr_0)->ptr_a0)(object, 0x2400));
    GT_STORE_P(object_ptr->ptr_0 , (void *) temp_ptr);
    temp_ptr = ((u8 *) object_ptr) + 0x1a;
    FUN_0033b8c0(((void *) object_ptr) + 4, ((void *) object) + 0x70);
    FUN_4934_0033b7cc(temp_ptr, frame.slot_7e);
    FUN_0033ba3c(temp_ptr, frame.slot_80);
    object_ptr->u8_30 = 1;
    object_ptr->u8_32 = 0;
    FUN_00342904(object, object_ptr);
    object_ptr = ((void *) object) + 0x489c;
    do
    {
      state = FUN_0033b964(object_ptr, temp_ptr);
      offset = offset + 1;
      if (state != 0)
      {
        FUN_0033b838(object_ptr);
      }
      object_ptr = (LocalView_p2r9g_b13_00_00342aa0_ptr *) (((u8 *) object_ptr) + 0x16);
    }
    while (offset != 8);
  }
  return;
}
