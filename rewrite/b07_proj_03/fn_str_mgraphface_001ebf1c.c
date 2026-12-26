/* GT PSP EBOOT 0x001ebf1c - leaf helper */
#include "b07_proj_03.h"
u32 fn_str_mgraphface_001ebf1c(u32 *object, u32 value2, s32 value3, Arg3Object_b7fddd *object4)
{
  Frame_001ebf1c frame;
  u32 result;
  s32 state;
  LocalView_b07_proj_03_001ebf1c_ptr *object_ptr;
  (void) value2;
  if (value3 < 1)
  {
    FUN_001ea140(&frame.slot_34, value2);
    if (frame.slot_34 == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
    }
    result = FUN_001e9abc(frame.slot_34);
    FUN_cf73_002692d4(frame.slot_30, result);
    if (object != frame.slot_30)
    {
      FUN_8cdc_00257ad8(object, frame.slot_30[0]);
    }
    FUN_002579ec(frame.slot_30);
    return FUN_4202_002579ec(&frame.slot_34);
  }
  else
  {
    FUN_001ea140(&frame.slot_38, value2);
    if (frame.slot_38 == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001ebf1c_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001ebf1c_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3e0c);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ebf1c_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001ebf1c_1, GT_LOAD_P(Vtable_001ebf1c_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_3c, object_ptr);
    FUN_001ebeb4(frame.slot_38, &frame.slot_3c);
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), frame.slot_40);
    }
    return FUN_4202_002579ec(&frame.slot_38);
  }
}
