/* GT PSP EBOOT 0x001c1d80 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mmanager_001c1d80(u32 value, u32 value2, s32 value3, Arg3Object_609d78 *value4)
{
  Frame_001c1d80 frame;
  LocalView_b07_proj_r2_00_001c1d80_ptr *object_ptr;
  u32 result;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    result = 1;
    FUN_001c1850(&frame.slot_30, gt_ptr_from_u32(value2));
    FUN_001af840(frame.slot_2c, value4);
    if (value3 == 2)
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c1d80_ptr, value4->ptr_4);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a2304);
      }
      result = GT_LOAD_FN(Vcall_001c1d80_1, GT_LOAD_P(Vtable_001c1d80_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr);
    }
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
    }
    fn_str_mproject_5898_001c1a28(frame.slot_30, frame.slot_2c, result);
    FUN_002579ec(frame.slot_2c);
    FUN_4202_002579ec(&frame.slot_30);
  }
  return;
}
