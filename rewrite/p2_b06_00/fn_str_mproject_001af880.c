/* GT PSP EBOOT 0x001af880 - leaf helper */
#include "p2_b06_00.h"
void fn_str_mproject_001af880(u32 value, u32 value2, s32 value3, Arg3Object_ef9c0f *object4)
{
  Frame_001af880 frame;
  s32 state;
  LocalView_p2_b06_00_001af880_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_001af840(frame.slot_20, gt_ptr_from_u32(value2));
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a167c);
    }
    object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001af880_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1650);
    }
    state = GT_LOAD_FN(Vcall_001af880_1, GT_LOAD_P(Vtable_001af880_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_001af4b0(frame.slot_20[0], state != 0);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
