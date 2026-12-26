/* GT PSP EBOOT 0x001b9e34 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b9e34(u32 value, u32 value2, s32 value3, Arg3Object_945dca *object4)
{
  Frame_001b9e34 frame;
  LocalView_p2_b06_01_001b9e34_ptr *object_ptr;
  (void) value;
  if (value3 == 1)
  {
    FUN_00259438(frame.slot_28);
    FUN_70d5_001b73a8(&frame.slot_2c, value2);
    if (frame.slot_2c == 0)
    {
      FUN_00257b7c(gen_str_004a1cb0);
    }
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b9e34_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1ca8);
    }
    GT_LOAD_FN(Vcall_001b9e34_1, GT_LOAD_P(Vtable_001b9e34_ptr, object_ptr->ptr_0)->ptr_5c)(frame.slot_30, object_ptr);
    fn_str_mmanager_6377_001b98ec(frame.slot_2c, frame.slot_28, frame.slot_30);
    FUN_00265d68(frame.slot_30);
    FUN_4202_002579ec(&frame.slot_2c);
    FUN_002579ec(frame.slot_28);
  }
  return;
}
