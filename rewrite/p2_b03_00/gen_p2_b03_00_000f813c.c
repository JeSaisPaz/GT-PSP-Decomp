/* GT PSP EBOOT 0x000f813c - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f813c(float value_float, Arg1Object_dfe2ef *object2)
{
  u32 value = gt_fpu_bits(value_float);
  LocalView_p2_b03_00_000f813c_tmp *object_ptr;
  s32 state;
  object_ptr = (void *) GT_LOAD_FN(Vcall_000f813c_1, GT_LOAD_P(Vtable_000f813c_object2, object2->ptr_0)->ptr_34)(object2, value_float);
  if (((object_ptr == 0) || (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f813c_1, object_ptr->ptr_4)->s32_2c != 0)) || ((state = FUN_00102398(((void *) object_ptr) + 0x34), state == 0)))
  {
    return;
  }
  FUN_0010238c(gt_fpu_from_bits(value), ((void *) object_ptr) + 0x34);
  return;
}
