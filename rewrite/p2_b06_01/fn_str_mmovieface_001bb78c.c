/* GT PSP EBOOT 0x001bb78c - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001bb78c(u32 value, u32 value2, s32 value3, Arg3Object_ba9eb6 *object4)
{
  Frame_001bb78c frame;
  u32 result;
  LocalView_p2_b06_01_001bb78c_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_1eba_001bae4c(frame.slot_20, gt_ptr_from_u32(value2));
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
    }
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bb78c_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
    }
    result = GT_LOAD_FN(Vcall_001bb78c_1, GT_LOAD_P(Vtable_001bb78c_ptr, object_ptr->ptr_0)->ptr_40)(object_ptr);
    FUN_001bb71c(frame.slot_20[0], result);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
