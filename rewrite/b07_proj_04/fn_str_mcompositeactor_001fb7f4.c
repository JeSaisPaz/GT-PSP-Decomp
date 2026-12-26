/* GT PSP EBOOT 0x001fb7f4 - leaf helper */
#include "b07_proj_04.h"
u32 fn_str_mcompositeactor_001fb7f4(u32 value, u32 value2, s32 value3, s32 value4)
{
  Frame_001fb7f4 frame;
  (void) value;
  (void) value2;
  FUN_001fb65c(&frame.slot_30, gt_ptr_from_u32(value2));
  if (value3 == 2)
  {
    FUN_1eba_001a7370(&frame.slot_2c, gt_ptr_from_u32(value4));
    FUN_0020bd80(frame.slot_28, value4 + 4);
    if (GT_LOAD_P(LocalView_b07_proj_04_001fb7f4_obj1, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a4a30);
    }
    GT_LOAD_FN(Vcall_001fb7f4_1, GT_LOAD_P(Vtable_001fb7f4_obj1, GT_LOAD_P(LocalView_b07_proj_04_001fb7f4_obj1, frame.slot_30)->ptr_0)->ptr_1c8)(GT_LOAD_P(LocalView_b07_proj_04_001fb7f4_obj1, frame.slot_30), frame.slot_2c, frame.slot_28[0]);
    FUN_002579ec(frame.slot_28);
    FUN_002579ec(&frame.slot_2c);
  }
  else
    if (value3 == 1)
  {
    FUN_0020bd80(frame.slot_28, value4);
    if (GT_LOAD_P(LocalView_b07_proj_04_001fb7f4_obj1, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a4a30);
    }
    GT_LOAD_FN(Vcall_001fb7f4_1, GT_LOAD_P(Vtable_001fb7f4_obj1, GT_LOAD_P(LocalView_b07_proj_04_001fb7f4_obj1, frame.slot_30)->ptr_0)->ptr_1c8)(GT_LOAD_P(LocalView_b07_proj_04_001fb7f4_obj1, frame.slot_30), 0, frame.slot_28[0]);
    FUN_002579ec(frame.slot_28);
  }
  return FUN_002579ec(&frame.slot_30);
}
