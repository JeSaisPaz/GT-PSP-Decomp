/* GT PSP EBOOT 0x00123b84 - leaf helper */
#include "b04_course_03.h"
void *gen_b04_course_03_00123b84(float value_float, float value2_float, u32 value3)
{
  /* a0 is forwarded untouched to 0x123120; $f12/$f13 stay live into the vtable call */
  LocalView_b04_course_03_00123b84_ptr *object_ptr;
  object_ptr = FUN_d37e_00123120(value3);
  return GT_LOAD_FN(Vcall_00123b84_1, GT_LOAD_P(Vtable_00123b84_ptr, object_ptr->ptr_0)->ptr_38)(value_float, value2_float, object_ptr);
}
