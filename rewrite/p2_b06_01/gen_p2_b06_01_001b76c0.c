/* GT PSP EBOOT 0x001b76c0 - leaf helper */
#include "p2_b06_01.h"
u32 *gen_p2_b06_01_001b76c0(u32 *object, Arg1Object_65a1a0 *object2, u32 value3, u32 value4)
{
  Frame_001b76c0 frame;
  FUN_1eba_00273444(frame.slot_30, object2);
  FUN_001b73a8(object, frame.slot_30);
  FUN_002579ec(frame.slot_30);
  FUN_001b755c(*object, object2);
  FUN_00272aa0(&frame.slot_2c);
  FUN_00259438(&frame.slot_28);
  GT_LOAD_FN(Vcall_001b76c0_1, GT_LOAD_P(Vtable_001b76c0_object2, object2->ptr_0)->ptr_10c)(object2, &frame.slot_28, gen_arru8_004f2f24);
  if (GT_LOAD_P(LocalView_p2_b06_01_001b76c0_obj1, frame.slot_28) != 0)
  {
    GT_LOAD_FN(Vcall_001b76c0_1, GT_LOAD_P(Vtable_001b76c0_obj1, GT_LOAD_P(LocalView_p2_b06_01_001b76c0_obj1, frame.slot_28)->ptr_0)->ptr_1c)(GT_LOAD_P(LocalView_p2_b06_01_001b76c0_obj1, frame.slot_28), &frame.slot_2c, object);
  }
  if (GT_LOAD_P(LocalView_p2_b06_01_001b76c0_obj2, frame.slot_2c) != 0)
  {
    FUN_00272aa0(frame.slot_24);
    if (GT_LOAD_P(LocalView_p2_b06_01_001b76c0_obj2, frame.slot_2c) == 0)
    {
      FUN_00257b7c(gen_str_004a1ca8);
    }
    GT_LOAD_FN(Vcall_001b76c0_2, GT_LOAD_P(Vtable_001b76c0_obj2, GT_LOAD_P(LocalView_p2_b06_01_001b76c0_obj2, frame.slot_2c)->ptr_0)->ptr_cc)(GT_LOAD_P(LocalView_p2_b06_01_001b76c0_obj2, frame.slot_2c), frame.slot_24, value3, value4);
    FUN_002579ec(frame.slot_24);
  }
  FUN_002579ec(&frame.slot_28);
  FUN_002579ec(&frame.slot_2c);
  return object;
}
