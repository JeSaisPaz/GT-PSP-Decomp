/* GT PSP EBOOT 0x00114438 - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_00114438(Arg0Object_42ba04 *object, s32 value2, s32 value3)
{
  s32 state;
  if (GT_LOAD_P(LocalView_b04_course_02_NestedView_00114438_1, object->ptr_8)->s8_2180 != '\0')
  {
    if (((-1) < value3) && (value3 != 0))
    {
      return 0;
    }
    state = GT_LOAD_FN(Vcall_00114438_1, GT_LOAD_P(Vtable_00114438_object, object->ptr_0)->ptr_24)(object, 0, gt_ptr_from_u32(value3), gt_u32_from_ptr(object));
    if (state == value2)
    {
      return 1;
    }
  }
  return 0;
}
