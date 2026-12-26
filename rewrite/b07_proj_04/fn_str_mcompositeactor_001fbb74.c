/* GT PSP EBOOT 0x001fbb74 - leaf helper */
#include "b07_proj_04.h"
void fn_str_mcompositeactor_001fbb74(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_001fbb74 frame;
  (void) value;
  (void) value2;
  if (value3 == 0)
  {
    FUN_001fb65c(&frame.slot_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(LocalView_b07_proj_04_001fbb74_obj1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a4a30);
    }
    FUN_1eba_001b4ba0((LocalView_b07_proj_04_001fbb74_obj1 *) (((u8 *) GT_LOAD_P(LocalView_b07_proj_04_001fbb74_obj1, frame.slot_20)) + 120));
    FUN_002579ec(&frame.slot_20);
  }
  else
    if (value3 == 1)
  {
    FUN_001fb65c(&frame.slot_20, gt_ptr_from_u32(value2));
    FUN_001a7370(frame.slot_1c, value4);
    if (GT_LOAD_P(LocalView_b07_proj_04_001fbb74_obj1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a4a30);
    }
    GT_LOAD_FN(Vcall_001fbb74_1, GT_LOAD_P(Vtable_001fbb74_obj1, GT_LOAD_P(LocalView_b07_proj_04_001fbb74_obj1, frame.slot_20)->ptr_0)->ptr_1d4)(GT_LOAD_P(LocalView_b07_proj_04_001fbb74_obj1, frame.slot_20), frame.slot_1c[0]);
    FUN_002579ec(frame.slot_1c);
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
