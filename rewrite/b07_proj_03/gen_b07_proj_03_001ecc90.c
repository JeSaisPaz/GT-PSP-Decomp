/* GT PSP EBOOT 0x001ecc90 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001ecc90(Arg0Object_74f0fd *value)
{
  Frame_001ecc90 frame;
  LocalView_b07_proj_03_001ecc90_ptr *object_ptr;
  if (value->s32_1c != 0)
  {
    FUN_00272aa0(frame.slot_20);
    object_ptr = GT_LOAD_P(void, value->voidptr_1c);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a400c);
    }
    GT_LOAD_FN(Vcall_001ecc90_1, GT_LOAD_P(Vtable_001ecc90_ptr, object_ptr->ptr_0)->ptr_cc)(object_ptr, frame.slot_20, (value->s32_24 - value->s32_20) >> 2, *((u32 *) (((void *) value) + 0x20)));
    FUN_002579ec(frame.slot_20);
  }
  return 1;
}
