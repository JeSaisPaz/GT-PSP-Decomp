/* GT PSP EBOOT 0x00126d90 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00126d90(Arg0Object_4ea313 *object, u32 value2, void *value3)
{
  u8 result;
  u8 call_result;
  u32 out_value;
  LocalView_b04_course_03_00126d90_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_b04_course_03_00126d90_ptr, object->ptr_0);
  if (object_ptr != GT_LOAD_P(void, object->voidptr_4))
  {
    result = object_ptr->u8_1;
    while (1)
    {
      call_result = object_ptr->u8_0;
      out_value = FUN_826d_0031d410(value2, result);
      FUN_00126b78(value3, call_result, out_value);
      if (GT_LOAD_P(void, object->voidptr_4) == (((void *) object_ptr) + 2))
        break;
      result = object_ptr->u8_3;
      object_ptr = ((void *) object_ptr) + 2;
    }

  }
  return;
}
