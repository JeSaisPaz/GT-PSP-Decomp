/* GT PSP EBOOT 0x001746d0 - leaf helper */
#include "b05_ui_01.h"
u32 fn_str_mupdatecontext_001746d0(u32 value, u32 value2, s32 value3, Arg3Object_fee9bb *object4)
{
  Frame_001746d0 frame;
  LocalView_b05_ui_01_001746d0_ptr *object_ptr;
  u32 result;
  (void) value;
  result = 0xffffffff;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_001746d0_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    result = GT_LOAD_FN(Vcall_001746d0_1, GT_LOAD_P(Vtable_001746d0_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
  }
  FUN_70d5_00174000(frame.slot_20, value2);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_0049ef94);
  }
  FUN_001745bc(frame.slot_20[0], result);
  return FUN_4202_002579ec(frame.slot_20);
}
