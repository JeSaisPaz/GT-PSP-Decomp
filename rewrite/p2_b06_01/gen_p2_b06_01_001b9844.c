/* GT PSP EBOOT 0x001b9844 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b9844(u32 value, u32 value2, s32 value3, Arg3Object_05fd11 *object4)
{
  Frame_001b9844 frame;
  LocalView_p2_b06_01_001b9844_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_1eba_001b73a8(frame.slot_1c, gt_ptr_from_u32(value2));
    if (frame.slot_1c[0] == 0)
    {
      FUN_00257b7c(gen_str_004a1cb0);
    }
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b9844_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1ca8);
    }
    GT_LOAD_FN(Vcall_001b9844_1, GT_LOAD_P(Vtable_001b9844_ptr, object_ptr->ptr_0)->ptr_5c)(frame.slot_20, object_ptr);
    fn_str_mexternalnode_382d_001b9694(frame.slot_1c[0], frame.slot_20);
    FUN_00265d68(frame.slot_20);
    FUN_4202_002579ec(frame.slot_1c);
  }
  return;
}
