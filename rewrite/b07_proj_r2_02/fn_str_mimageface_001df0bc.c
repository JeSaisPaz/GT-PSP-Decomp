/* GT PSP EBOOT 0x001df0bc - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_mimageface_001df0bc(u32 *object, u32 value2, s32 value3, Arg3Object_9cd108 *object4)
{
  Frame_001df0bc frame;
  u32 result;
  s32 state;
  LocalView_b07_proj_r2_02_001df0bc_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_001dd104(&frame.slot_24, value2);
    if (frame.slot_24 == 0)
    {
      FUN_00257b7c(gen_str_004a37a4);
    }
    result = FUN_001dba30(frame.slot_24);
    FUN_cf73_002692d4(&frame.slot_28, result);
    if (object != (&frame.slot_28))
    {
      FUN_70d5_00257ad8(object, frame.slot_28);
    }
    FUN_002579ec(&frame.slot_28);
    FUN_4202_002579ec(&frame.slot_24);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_001dd104(&frame.slot_24, value2);
    if (frame.slot_24 == 0)
    {
      FUN_00257b7c(gen_str_004a37a4);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001df0bc_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001df0bc_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3770);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001df0bc_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001df0bc_1, GT_LOAD_P(Vtable_001df0bc_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    FUN_fix6ded7a_001def88(frame.slot_24, &frame.slot_2c);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
    }
    FUN_4202_002579ec(&frame.slot_24);
  }
  return;
}
