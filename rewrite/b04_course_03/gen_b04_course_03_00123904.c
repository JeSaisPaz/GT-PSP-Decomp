/* GT PSP EBOOT 0x00123904 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00123904(u32 value)
{
  s32 state;
  LocalView_b04_course_03_00123904_ptr *object_ptr;
  state = FUN_f5f9_001237bc(gt_ptr_from_u32(value));
  if (state == 5)
  {
    return FUN_0011c018(value);
  }
  object_ptr = FUN_e85b_001237b4(gt_ptr_from_u32(value));
  return GT_LOAD_FN(Vcall_00123904_1, GT_LOAD_P(Vtable_00123904_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr);
}
