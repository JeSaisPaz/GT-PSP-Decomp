/* GT PSP EBOOT 0x001b40ac - leaf helper */
#include "p2r4_b06_00.h"
void gen_p2r4_b06_00_001b40ac(Arg0Object_cbffa2 *value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  Frame_001b40ac frame;
  LocalView_p2r4_b06_00_001b40ac_tmp *aux_ptr;
  s32 state;
  u32 result;
  LocalView_p2r4_b06_00_001b40ac_ptr *object_ptr;
  LocalView_p2r4_b06_00_001b40ac_tmp *call_result;
  FUN_00232c3c(&frame.slot_38);
  if (frame.slot_38 == 0)
  {
    FUN_00257b7c(gen_str_004a1910);
  }
  FUN_00230da8(frame.slot_38, gen_str_004a1918);
  FUN_4202_002579ec(&frame.slot_38);
  call_result = (LocalView_p2r4_b06_00_001b40ac_tmp *) FUN_192f_001b94dc(value);
  if (value3 == '\0')
  {
    state = FUN_4fae_001a6910(gt_ptr_from_u32(value2));
    if ((state != 0) && ((call_result->u32_138 & 0x80) != 0))
    {
      result = FUN_5fc1_0019f130(call_result);
      state = FUN_001b1cd4(value, result);
      if ((-1) < state)
      {
        FUN_0031c7a4(((void *) value) + 0x138, state);
      }
    }
    fn_str_selected_item_9e43_001b3a08(value, value2);
    FUN_001b2e88(value, value2);
  }
  else
  {
    FUN_70d5_0031c7a4(((void *) value) + 0x138, value->u32_15c);
  }
  FUN_0019f01c(call_result, value);
  FUN_de2c_001a7114(value2, 0);
  value->u8_158 = 0;
  value->u8_159 = 0;
  if (value->s32_130 != 0)
  {
    FUN_00272aa0(frame.slot_34);
    FUN_00272aa0(frame.slot_30);
    frame.slot_40 = value2;
    thunk_FUN_6c6e_00272aac(&frame.slot_3c, &frame.slot_40);
    if (frame.slot_30 != (&frame.slot_3c))
    {
      FUN_00257ad8(frame.slot_30, frame.slot_3c);
    }
    FUN_002579ec(&frame.slot_3c);
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_130);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1908);
      call_result = 0;
    }
    else
    {
      (void) call_result;
    }
    GT_LOAD_FN(Vcall_001b40ac_1, GT_LOAD_P(Vtable_001b40ac_ptr, object_ptr->ptr_0)->ptr_cc)(object_ptr, frame.slot_34, 1, frame.slot_30);
    FUN_002579ec(frame.slot_30);
    FUN_002579ec(frame.slot_34);
  }
  return;
}
