/* GT PSP EBOOT 0x000fa3c0 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000fa3c0(Arg0Object_f45d74 *object, s32 value2, Arg2Object_c76783 *object3, Arg3Object_595892 *object4)
{
  s32 state;
  LocalView_p2_b03_00_000fa3c0_ptr *object_ptr;
  u32 word;
  float value_f;
  state = FUN_000f6ed4(GT_LOAD_P(LocalView_p2_b03_00_000fa3c0_ptr, object->ptr_0));
  word = 0;
  if (((-1) < value2) && (value2 < state))
  {
    object_ptr = FUN_000f6f3c(GT_LOAD_P(LocalView_p2_b03_00_000fa3c0_ptr, object->ptr_0), value2);
    object3->f32_0 = GenBitsF32((u32) object_ptr->u32_0);
    object3->f32_4 = GenBitsF32((u32) object_ptr->u32_4);
    object3->f32_8 = GenBitsF32((u32) object_ptr->u32_8);
    object4->u32_0 = 0;
    value_f = (float) FUN_000f6efc(GT_LOAD_P(LocalView_p2_b03_00_000fa3c0_ptr, object->ptr_0), value2);
    object4->u32_8 = 0;
    word = 1;
    object4->f32_4 = GenAddF(value_f, 3.1415927f);
  }
  return word;
}
