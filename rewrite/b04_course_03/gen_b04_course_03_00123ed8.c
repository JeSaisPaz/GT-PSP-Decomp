/* GT PSP EBOOT 0x00123ed8 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00123ed8(Arg0Object_3c9181 *value)
{
  LocalView_b04_course_03_00123ed8_ptr *object_ptr;
  s32 state;
  u32 result;
  object_ptr = FUN_91c7_001233d8(value);
  state = GT_LOAD_FN(Vcall_00123ed8_1, GT_LOAD_P(Vtable_00123ed8_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 8);
  if (state != 0)
  {
    object_ptr = FUN_91c7_001233d8(value);
    state = GT_LOAD_FN(Vcall_00123ed8_1, GT_LOAD_P(Vtable_00123ed8_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 0x13);
    if (state != 0)
    {
      state = FUN_001237bc(value);
      if (state == 2)
      {
        FUN_70d5_00123148(value, value->u32_1fd0);
      }
      else
      {
        result = FUN_001237bc(value);
        value->u32_1fd0 = result;
        FUN_00123148(value, 2);
      }
      result = FUN_001233d8(value);
      FUN_00121bcc(result, 1);
      return 1;
    }
  }
  return 0;
}
