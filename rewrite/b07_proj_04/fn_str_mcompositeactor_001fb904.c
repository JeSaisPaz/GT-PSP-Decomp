/* GT PSP EBOOT 0x001fb904 - leaf helper */
#include "b07_proj_04.h"
void fn_str_mcompositeactor_001fb904(u32 value, u32 value2, s32 value3, s32 value4)
{
  Frame_001fb904 frame;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_001fb65c(&frame.slot_1c, gt_ptr_from_u32(value2));
    FUN_0020bd80(&frame.slot_20, value4);
    if (GT_LOAD_P(LocalView_b07_proj_04_001fb904_obj1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_004a4a30);
    }
    GT_LOAD_FN(Vcall_001fb904_1, GT_LOAD_P(Vtable_001fb904_obj1, GT_LOAD_P(LocalView_b07_proj_04_001fb904_obj1, frame.slot_1c)->ptr_0)->ptr_1cc)(GT_LOAD_P(LocalView_b07_proj_04_001fb904_obj1, frame.slot_1c), 0, GT_LOAD_P(LocalView_b07_proj_04_001fb904_obj2, frame.slot_20));
    FUN_002579ec(&frame.slot_20);
    FUN_002579ec(&frame.slot_1c);
  }
  else
    if (value3 == 2)
  {
    FUN_001fb65c(&frame.slot_20, gt_ptr_from_u32(value2));
    FUN_001a7370(&frame.slot_1c, value4);
    FUN_0020bd80(frame.slot_18, value4 + 4);
    if (GT_LOAD_P(LocalView_b07_proj_04_001fb904_obj2, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a4a30);
    }
    GT_LOAD_FN(Vcall_001fb904_2, GT_LOAD_P(Vtable_001fb904_obj2, GT_LOAD_P(LocalView_b07_proj_04_001fb904_obj2, frame.slot_20)->ptr_0)->ptr_1cc)(GT_LOAD_P(LocalView_b07_proj_04_001fb904_obj2, frame.slot_20), GT_LOAD_P(LocalView_b07_proj_04_001fb904_obj1, frame.slot_1c), frame.slot_18[0]);
    FUN_002579ec(frame.slot_18);
    FUN_002579ec(&frame.slot_1c);
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
