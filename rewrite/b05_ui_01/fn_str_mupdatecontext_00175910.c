/* GT PSP EBOOT 0x00175910 - leaf helper */
#include "b05_ui_01.h"
void fn_str_mupdatecontext_00175910(u32 value, u32 value2, s32 value3, Arg3Object_4b9589 *object4)
{
  Frame_00175910 frame;
  u32 result;
  LocalView_b05_ui_01_00175910_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_00174000(frame.slot_20, gt_ptr_from_u32(value2));
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
    }
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00175910_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    result = GT_LOAD_FN(Vcall_00175910_1, GT_LOAD_P(Vtable_00175910_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_001758c0(frame.slot_20[0], result);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
