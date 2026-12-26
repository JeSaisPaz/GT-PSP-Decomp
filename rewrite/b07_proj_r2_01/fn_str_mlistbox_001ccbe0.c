/* GT PSP EBOOT 0x001ccbe0 - leaf helper */
#include "b07_proj_r2_01.h"
u32 fn_str_mlistbox_001ccbe0(u32 *object, u32 value2, s32 value3, Arg3Object_321a93 *object4)
{
  Frame_001ccbe0 frame;
  s32 state;
  LocalView_b07_proj_r2_01_001ccbe0_ptr *object_ptr;
  (void) value2;
  FUN_001c962c(frame.slot_30, gt_ptr_from_u32(value2));
  if (value3 == 0)
  {
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_004a29b8);
    }
    FUN_001c9884(&frame.slot_38, frame.slot_30[0]);
    FUN_002692d4(&frame.slot_34, &frame.slot_38);
    if (object != (&frame.slot_34))
    {
      FUN_70d5_00257ad8(object, frame.slot_34);
    }
    FUN_002579ec(&frame.slot_34);
    if (((GT_LOAD_P(u8, frame.slot_38) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_38) + (-0xc), frame.slot_3f);
    }
  }
  else
    if (value3 == 1)
  {
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_004a29b8);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001ccbe0_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001ccbe0_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a297c);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ccbe0_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001ccbe0_1, GT_LOAD_P(Vtable_001ccbe0_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_3c, object_ptr);
    FUN_001c9344(frame.slot_30[0], &frame.slot_3c);
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_40);
    }
  }
  return FUN_4202_002579ec(frame.slot_30);
}
