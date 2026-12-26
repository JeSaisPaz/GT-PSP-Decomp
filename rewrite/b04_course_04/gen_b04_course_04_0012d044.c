/* GT PSP EBOOT 0x0012d044 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012d044(u32 value)
{
  u32 result;
  LocalView_b04_course_04_0012d044_tmp2 *object_ptr;
  result = FUN_001323fc();
  object_ptr = FUN_001326ec(result, value);
  result = 0xffffffff;
  if (object_ptr != 0)
  {
    result = GT_LOAD_P(LocalView_b04_course_04_NestedView_0012d044_1, object_ptr->ptr_4)->u32_4;
  }
  return result;
}
