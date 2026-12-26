/* GT PSP EBOOT 0x0016ff38 - leaf helper */
#include "b05_ui_01.h"
void fn_str_mwatcher_0016ff38(u32 value, u32 value2, s32 value3, Arg3Object_2acb83 *object4)
{
  Frame_0016ff38 frame;
  u32 result;
  LocalView_b05_ui_01_0016ff38_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_0016fef8(frame.slot_20, gt_ptr_from_u32(value2));
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_0049ebf0);
    }
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_0016ff38_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ebb8);
    }
    result = GT_LOAD_FN(Vcall_0016ff38_1, GT_LOAD_P(Vtable_0016ff38_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_0016fb8c(frame.slot_20[0], result);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
