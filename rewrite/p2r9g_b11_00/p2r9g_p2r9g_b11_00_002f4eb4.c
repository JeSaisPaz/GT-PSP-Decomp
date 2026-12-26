/* GT PSP EBOOT 0x002f4eb4 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002f4eb4(Arg0Object_e335d4 *value, void *value2)
{
  Frame_002f4eb4 frame;
  LocalView_p2r9g_b11_00_002f4eb4_tmp *object_ptr;
  u32 result;
  s32 *aux_ptr;
  u32 call_result;
  void *temp_ptr;
  void *call_ptr;
  s32 offset;
  s32 delta;
  s32 out_value;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value2);
  if (value->s32_48 != 0)
  {
    object_ptr = (void *) FUN_002f2e90(value->s32_48);
    aux_ptr = (void *) frame.slot_30;
    if (((s32) (__INTPTR_TYPE__) ((u32) ((__UINTPTR_TYPE__) (((void *) object_ptr) + (-1))))) <= ((s32) (__INTPTR_TYPE__) (((u32 *) frame.slot_30)[0])))
    {
      aux_ptr = (void *) frame.slot_3c;
    }
    GT_STORE_P(((GT_PTR32(void) *) frame.slot_3c)[0], (void *) (((void *) object_ptr) + (-1)));
    FUN_002f2dcc(value->u32_48, *aux_ptr);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002f4eb4_tmp, value->ptr_84);
  offset = 0;
  frame.slot_40 = object_ptr->u16_6 - 1;
  aux_ptr = (void *) frame.slot_30;
  if (((s32) (__INTPTR_TYPE__) ((u32) frame.slot_40)) <= ((s32) (__INTPTR_TYPE__) ((u32) ((u32 *) frame.slot_30)[0])))
  {
    aux_ptr = &frame.slot_40;
  }
  delta = 0;
  out_value = *aux_ptr;
  if (value->u16_14 != 0)
  {
    while (1)
    {
      call_ptr = ((u8 *) GT_LOAD_P(void, value->voidptr_a8)) + (offset * 0x20);
      if (value->s32_a8 == 0)
      {
        call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) ((((u8 *) GT_LOAD_P(void, value->voidptr_38)) + delta) + 0x2c)))) + 0x30)));
      }
      temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_94);
      result = FUN_002f945c(object_ptr, 0, out_value);
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_48);
      call_result = 0;
      if ((object_ptr != 0) && (object_ptr->s16_14 != 0))
      {
        call_result = object_ptr->u32_18;
      }
      thunk_FUN_0034f258(call_ptr, temp_ptr, result, 0x1c, call_result, 0x98);
      offset = offset + 1;
      delta = delta + 0x30;
      if (((s32) ((u32) value->u16_14)) <= offset)
        break;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002f4eb4_tmp, value->ptr_84);
    }

  }
  return;
}
