/* GT PSP EBOOT 0x00267160 - leaf helper */
#include "g3_missing.h"
void fn_str_hstringstream_00267160(u32 value, u32 value2, s32 value3, Arg3Object_f0542e *object4)
{
  Frame_00267160 frame;
  s32 state;
  u32 result;
  u32 call_result;
  LocalView_g3_missing_00267160_ptr *object_ptr;
  (void) value;
  if (value3 == 1)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00267160_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac504);
      state = gen_data_00000000;
    }
    else
    {
      state = object_ptr->s32_0;
    }
    state = GT_LOAD_FN(Vcall_00267160_1, GT_LOAD_P(Vtable_00267160_ptr, object_ptr->ptr_0)->ptr_d4)(object_ptr);
    if (state != 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00267160_ptr, object4->ptr_0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ac504);
        state = gen_data_00000000;
      }
      else
      {
        state = object_ptr->s32_0;
      }
      result = GT_LOAD_FN(Vcall_00267160_2, GT_LOAD_P(Vtable_00267160_ptr, object_ptr->ptr_0)->ptr_dc)(object_ptr, 0);
      object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00267160_ptr, object4->ptr_0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ac504);
      }
      call_result = GT_LOAD_FN(Vcall_00267160_3, GT_LOAD_P(Vtable_00267160_ptr, object_ptr->ptr_0)->ptr_d8)(object_ptr);
      FUN_003fcad4(frame.slot_28, result, call_result, frame.slot_2f);
      FUN_00266f48(&frame.slot_2c, value2);
      if (frame.slot_2c == 0)
      {
        FUN_00257b7c(gen_str_004ac584);
      }
      FUN_fix6ded7a_00266d7c(frame.slot_2c, frame.slot_28);
      FUN_4202_002579ec(&frame.slot_2c);
      if (((GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_28[0]) + (-4), 0xffffffff), state < 1)))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc), &frame.slot_30);
      }
    }
  }
  return;
}
