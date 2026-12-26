/* GT PSP EBOOT 0x001f90d8 - leaf helper */
#include "b07_proj_03.h"
void fn_str_mexternalnode_001f90d8(u32 value, u32 value2, s32 value3, Arg3Object_680ced *object4)
{
  Frame_001f90d8 frame;
  s32 state;
  LocalView_b07_proj_03_001f90d8_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_001f8c58(frame.slot_28, gt_ptr_from_u32(value2));
    if (frame.slot_28[0] == 0)
    {
      FUN_00257b7c(gen_str_004a478c);
    }
    object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f90d8_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4740);
    }
    GT_LOAD_FN(Vcall_001f90d8_1, GT_LOAD_P(Vtable_001f90d8_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    FUN_650c_001f8a70(frame.slot_28[0], &frame.slot_2c);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
    }
    FUN_4202_002579ec(frame.slot_28);
  }
  return;
}
