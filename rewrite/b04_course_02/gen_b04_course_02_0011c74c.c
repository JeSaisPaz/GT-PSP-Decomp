/* GT PSP EBOOT 0x0011c74c - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_0011c74c(Arg0Object_851594 *value, s32 value2)
{
  s32 state;
  LocalView_b04_course_02_0011c74c_ptr *object_ptr;
  if ((-1) < value2)
  {
    if (0x22 < value2)
    {
      return 0;
    }
    object_ptr = GT_LOAD_P(LocalView_b04_course_02_0011c74c_ptr, value->ptr_244);
    if (object_ptr == 0)
    {
      return 1;
    }
    if ((value2 < 0x1e) && ((state = GT_LOAD_FN(Vcall_0011c74c_1, GT_LOAD_P(Vtable_0011c74c_ptr, object_ptr->ptr_0)->ptr_c4)(object_ptr, gt_ptr_from_u32(value2)), state == 0)))
    {
      return 0;
    }
    state = FUN_0011c0f4(value, value2);
    if (state != 0)
    {
      return 1;
    }
  }
  return 0;
}
