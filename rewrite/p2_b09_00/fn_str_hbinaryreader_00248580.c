/* GT PSP EBOOT 0x00248580 - leaf helper */
#include "p2_b09_00.h"
void fn_str_hbinaryreader_00248580(u32 *object, s32 value2, Arg2Object_099609 *object3)
{
  Frame_00248580 frame;
  void *aux_ptr;
  u32 result;
  void *temp_ptr;
  s32 *call_ptr;
  u32 *data_ptr;
  if (0 < value2)
  {
    temp_ptr = GT_LOAD_P(void, object3->voidptr_0);
    if (temp_ptr == 0)
    {
      FUN_00257b7c(gen_str_004aad38);
    }
    aux_ptr = FUN_00281448();
    temp_ptr = FUN_f7b7_00272f20(temp_ptr, aux_ptr);
    call_ptr = GT_LOAD_P(void, object3->voidptr_0);
    if (temp_ptr == 0)
    {
      if (call_ptr == 0)
      {
        FUN_00257b7c(gen_str_004aad38);
      }
      aux_ptr = FUN_0027ea5c();
      temp_ptr = FUN_f7b7_00272f20(call_ptr, aux_ptr);
      call_ptr = GT_LOAD_P(void, object3->voidptr_0);
      if (temp_ptr == 0)
      {
        if (call_ptr == 0)
        {
          FUN_00257b7c(gen_str_004aad38);
          temp_ptr = 0;
        }
        else
        {
          (void) temp_ptr;
        }
        aux_ptr = (void *) GT_LOAD_FN(Vcall_00248580_1, GT_LOAD_P(Vtable_00248580_object3, *(GT_PTR32(Vtable_00248580_object3) *) call_ptr)->ptr_dc)(call_ptr, 0);
        object3 = GT_LOAD_P(void, object3->voidptr_0);
        if (object3 == 0)
        {
          FUN_00257b7c(gen_str_004aad38);
        }
        result = GT_LOAD_FN(Vcall_00248580_2, GT_LOAD_P(Vtable_00248580_object3, object3->ptr_0)->ptr_d8)(object3);
        aux_ptr = FUN_00325e88(0, aux_ptr, result);
        FUN_6c6e_00281b1c(&frame.slot_40, aux_ptr);
        if (object != (&frame.slot_40))
        {
          FUN_00257ad8(object, frame.slot_40);
        }
        FUN_002579ec(&frame.slot_40);
        return;
      }
      if (call_ptr == 0)
      {
        FUN_00257b7c(gen_str_004aad38);
        temp_ptr = 0;
      }
      else
      {
        (void) temp_ptr;
      }
      data_ptr = &frame.slot_3c;
      frame.slot_30 = GT_LOAD_FN(Vcall_00248580_3, GT_LOAD_P(Vtable_00248580_object3, *(GT_PTR32(Vtable_00248580_object3) *) call_ptr)->ptr_40)(call_ptr);
      aux_ptr = FUN_ddcb_00325e88(0, &frame.slot_30, 8);
      FUN_6c6e_00281b1c(data_ptr, aux_ptr);
      if (object != data_ptr)
      {
        FUN_00257ad8(object, frame.slot_3c);
      }
    }
    else
    {
      if (call_ptr == 0)
      {
        FUN_00257b7c(gen_str_004aad38);
        temp_ptr = 0;
      }
      else
      {
        (void) temp_ptr;
      }
      data_ptr = &frame.slot_38;
      frame.slot_34 = GT_LOAD_FN(Vcall_00248580_2, GT_LOAD_P(Vtable_00248580_object3, *(GT_PTR32(Vtable_00248580_object3) *) call_ptr)->ptr_3c)(call_ptr);
      aux_ptr = FUN_ddcb_00325e88(0, &frame.slot_34, 4);
      FUN_6c6e_00281b1c(data_ptr, aux_ptr);
      if (object != data_ptr)
      {
        FUN_00257ad8(object, frame.slot_38);
      }
    }
    FUN_002579ec(data_ptr);
  }
  return;
}
