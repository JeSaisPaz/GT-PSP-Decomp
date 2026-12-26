/* GT PSP EBOOT 0x0016c06c - leaf helper */
#include "p2r5_b05_00.h"
u32 fn_str_onfocusenter_0016c06c(Arg0Object_661edb *value, s32 value2, Arg2Object_2e2b29 *object3)
{
  Frame_0016c06c frame;
  u8 word;
  void *aux_ptr;
  u32 data_word;
  u32 result;
  u32 *temp_ptr;
  u32 *call_ptr;
  Vtable_0016c06c_tmp *object_ptr;
  aux_ptr = (void *) GT_LOAD_FN(Vcall_0016c06c_3, GT_LOAD_P(Vtable_0016c06c_object3, object3->ptr_0)->ptr_118)(object3, gt_ptr_from_u32(value2), gt_u32_from_ptr(object3));
  if (aux_ptr == value)
  {
    if (value2 == 0)
    {
      data_word = value->u32_60;
    }
    else
    {
      aux_ptr = FUN_001a6c8c(value2);
      if (aux_ptr != 0)
      {
        FUN_001a0cbc(aux_ptr);
      }
      FUN_00164b9c(value2, value);
      data_word = value->u32_60;
    }
  }
  else
  {
    data_word = value->u32_60;
  }
  if (((data_word & 4) != 0) && ((value->u32_e0 & 0x10000000) != 0))
  {
    FUN_00272aa0(&frame.slot_3c);
    FUN_00265b3c(frame.slot_40, gen_str_0049eb54);
    FUN_00277fd0(value, &frame.slot_3c, frame.slot_40);
    FUN_00265d68(frame.slot_40);
    if (GT_LOAD_P(LocalView_p2r5_b05_00_0016c06c_obj2, frame.slot_3c) == 0)
    {
      value->u32_e0 = value->u32_e0 & 0xefffffff;
    }
    else
    {
      FUN_00272aa0(&frame.slot_38);
      call_ptr = &frame.slot_34;
      do
      {
        temp_ptr = (u32 *) (((u8 *) call_ptr) + 4);
        FUN_00272aa0(call_ptr);
        call_ptr = temp_ptr;
      }
      while (frame.slot_2c != temp_ptr);
      frame.slot_48 = value2;
      thunk_FUN_00257ab8(&frame.slot_44, &frame.slot_48);
      if ((&frame.slot_34) != (&frame.slot_44))
      {
        FUN_00257ad8(&frame.slot_34, frame.slot_44);
      }
      FUN_002579ec(&frame.slot_44);
      GT_STORE_P(frame.slot_50 , object3);
      thunk_FUN_6c6e_00272aac(&frame.slot_4c, &frame.slot_50);
      if ((&frame.slot_30) != (&frame.slot_4c))
      {
        FUN_00257ad8(&frame.slot_30, frame.slot_4c);
      }
      FUN_002579ec(&frame.slot_4c);
      if (GT_LOAD_P(LocalView_p2r5_b05_00_0016c06c_obj2, frame.slot_3c) == 0)
      {
        FUN_00257b7c(gen_str_0049e878);
        aux_ptr = 0;
      }
      else
      {
        object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r5_b05_00_0016c06c_obj2, frame.slot_3c)->voidptr_0);
      }
      GT_LOAD_FN(Vcall_0016c06c_2, object_ptr->ptr_cc)(GT_LOAD_P(LocalView_p2r5_b05_00_0016c06c_obj2, frame.slot_3c), &frame.slot_38, 2, &frame.slot_34);
      if (GT_LOAD_P(LocalView_p2r5_b05_00_0016c06c_obj1, frame.slot_38) != 0)
      {
        call_ptr = &frame.slot_30;
        result = GT_LOAD_FN(Vcall_0016c06c_1, GT_LOAD_P(Vtable_0016c06c_obj1, GT_LOAD_P(LocalView_p2r5_b05_00_0016c06c_obj1, frame.slot_38)->ptr_0)->ptr_3c)(GT_LOAD_P(LocalView_p2r5_b05_00_0016c06c_obj1, frame.slot_38));
        do
        {
          FUN_002579ec(call_ptr);
          word = (&frame.slot_34) != call_ptr;
          call_ptr = (u32 *) (((u8 *) call_ptr) + (-4));
        }
        while (word);
        FUN_002579ec(&frame.slot_38);
        FUN_002579ec(&frame.slot_3c);
        return result;
      }
      for (call_ptr = &frame.slot_30; FUN_73c9_002579ec(call_ptr), call_ptr != (&frame.slot_34); call_ptr = (u32 *) (((u8 *) call_ptr) + (-4)))
      {
      }

      FUN_002579ec(&frame.slot_38);
    }
    FUN_002579ec(&frame.slot_3c);
  }
  return 0;
}
