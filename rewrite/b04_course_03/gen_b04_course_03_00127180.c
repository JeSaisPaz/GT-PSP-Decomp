/* GT PSP EBOOT 0x00127180 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00127180(void *value, Arg1Object_5fcde1 *object2, s32 value3, u32 value4)
{
  u8 result;
  u32 call_result;
  u32 out_value;
  LocalView_b04_course_03_00127180_ptr *object_ptr;
  u32 status_value;
  call_result = FUN_0031d894(value3);
  status_value = FUN_001270a0(object2, call_result);
  object_ptr = GT_LOAD_P(LocalView_b04_course_03_00127180_ptr, object2->ptr_0);
  if (object_ptr != GT_LOAD_P(void, object2->voidptr_4))
  {
    do
    {
      result = object_ptr->u8_0;
      out_value = FUN_3ea7_0031d590(value3 + 4, object_ptr->u8_1);
      FUN_00126e14(status_value, value, value4, result, out_value, 0);
      object_ptr = ((void *) object_ptr) + 2;
    }
    while (GT_LOAD_P(void, object2->voidptr_4) != object_ptr);
  }
  return;
}
