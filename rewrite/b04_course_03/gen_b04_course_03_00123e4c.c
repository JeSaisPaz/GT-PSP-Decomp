/* GT PSP EBOOT 0x00123e4c - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00123e4c(Arg0Object_b216be *value)
{
  LocalView_b04_course_03_00123e4c_ptr *object_ptr;
  s32 state;
  u32 word;
  object_ptr = FUN_91c7_001233d8(value);
  state = GT_LOAD_FN(Vcall_00123e4c_1, GT_LOAD_P(Vtable_00123e4c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0x20);
  word = 0;
  if (state != 0)
  {
    word = 1;
    state = value->s32_2050 + 1;
    value->s32_2050 = state;
    if (1 < state)
    {
      value->u32_2050 = 0;
    }
  }
  return word;
}
