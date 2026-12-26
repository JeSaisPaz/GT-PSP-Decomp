/* GT PSP EBOOT 0x0011c0f4 - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_0011c0f4(Arg0Object_674470 *value, s32 value2)
{
  LocalView_b04_course_02_0011c0f4_ptr *object_ptr;
  s32 state;
  object_ptr = GT_LOAD_P(LocalView_b04_course_02_0011c0f4_ptr, value->ptr_244);
  if (object_ptr != 0)
  {
    if ((value2 - 0x1aU) < 4)
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0011c0f4_ptr, object_ptr->ptr_0);
    }
    else
    {
      if ((value2 != 0x1f) && (value2 != 0x20))
      {
        return 1;
      }
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0011c0f4_ptr, object_ptr->ptr_0);
    }
    state = GT_LOAD_FN(Vcall_0011c0f4_1, GT_LOAD_P(Vtable_0011c0f4_ptr, object_ptr->ptr_0)->ptr_c0)(object_ptr, gt_ptr_from_u32(value2));
    if (state != 0)
    {
      return 1;
    }
  }
  return 0;
}
