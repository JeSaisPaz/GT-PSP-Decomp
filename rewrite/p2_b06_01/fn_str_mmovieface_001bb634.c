/* GT PSP EBOOT 0x001bb634 - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001bb634(u32 value, u32 value2, s32 value3, Arg3Object_6edabc *object4)
{
  Frame_001bb634 frame;
  LocalView_p2_b06_01_001bb634_ptr *object_ptr;
  u32 result;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_1eba_001bae4c(frame.slot_20, gt_ptr_from_u32(value2));
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
    }
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bb634_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_001bb634_1, GT_LOAD_P(Vtable_001bb634_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    FUN_001bb5d0(gt_fpu_from_bits(result), frame.slot_20[0]);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
