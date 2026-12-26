/* GT PSP EBOOT 0x001c4ee0 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mmanager_001c4ee0(u32 value, u32 value2, s32 value3, Arg3Object_edd1e2 *object4)
{
  Frame_001c4ee0 frame;
  s32 state;
  LocalView_b07_proj_r2_00_001c4ee0_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    FUN_0670_001c1850(gt_u32_from_ptr(&frame.slot_24), value2);
    if (frame.slot_24 == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c4ee0_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c4ee0_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c4ee0_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001c4ee0_1, GT_LOAD_P(Vtable_001c4ee0_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_28, object_ptr);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c4ee0_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c4ee0_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001c4ee0_1, GT_LOAD_P(Vtable_001c4ee0_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    fn_str_mgpbdata_655d_001c4c70(frame.slot_24, &frame.slot_28, &frame.slot_2c);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_2f);
    }
    if (((GT_LOAD_P(u8, frame.slot_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), &frame.slot_30);
    }
    FUN_4202_002579ec(&frame.slot_24);
  }
  return;
}
