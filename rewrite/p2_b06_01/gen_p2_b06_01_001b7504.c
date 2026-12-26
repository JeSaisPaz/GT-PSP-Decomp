/* GT PSP EBOOT 0x001b7504 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b7504(u32 value, s32 value2, Arg2Object_dad3c1 *object3)
{
  s32 state;
  LocalView_p2_b06_01_001b7504_ptr *object_ptr;
  (void) value;
  if (value2 == 1)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b7504_ptr, object3->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1ca8);
    }
    state = GT_LOAD_FN(Vcall_001b7504_1, GT_LOAD_P(Vtable_001b7504_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    gen_u8_004f0d4c = state != 0;
  }
  return;
}
