/* GT PSP EBOOT 0x001c6118 - leaf helper */
#include "b07_proj_r2_00.h"
u32 fn_str_mmanager_001c6118(u32 *object, u32 value2, s32 value3, Arg3Object_4b9ec7 *object4)
{
  Frame_001c6118 frame;
  s32 state;
  LocalView_b07_proj_r2_00_001c6118_ptr *object_ptr;
  u32 result;
  thunk_FUN_d970_00257ab8(&frame.slot_38, gen_arrs32_004f2ed8);
  if (0 < value3)
  {
    FUN_70d5_001c1850(&frame.slot_34, value2);
    result = 1;
    if (value3 == 2)
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c6118_ptr, object4->ptr_4);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a2304);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c6118_ptr, object_ptr->ptr_0);
      }
      result = GT_LOAD_FN(Vcall_001c6118_1, GT_LOAD_P(Vtable_001c6118_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr);
    }
    if (frame.slot_34 == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c6118_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c6118_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c6118_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001c6118_2, GT_LOAD_P(Vtable_001c6118_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_3c, object_ptr);
    fn_str_mproject_22da_001c5f24(frame.slot_34, &frame.slot_38, &frame.slot_3c, result);
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), frame.slot_40);
    }
    if (object != (&frame.slot_38))
    {
      FUN_70d5_00257ad8(object, frame.slot_38);
    }
    FUN_4202_002579ec(&frame.slot_34);
  }
  return FUN_002579ec(&frame.slot_38);
}
