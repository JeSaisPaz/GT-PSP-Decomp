/* GT PSP EBOOT 0x00113d38 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00113d38(Arg0Object_54f1bc *value, Arg1Object_1db263 *value2)
{
  u32 result;
  LocalView_b04_course_02_00113d38_tmp2 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_b04_course_02_00113d38_tmp2, value->ptr_c);
  if (((object_ptr->s8_1fc7 != '\0') && (object_ptr->s8_1fcd == '\x01')) && ((object_ptr = FUN_001237a4(object_ptr, 3), object_ptr->s8_c0 != '\0')))
  {
    object_ptr = FUN_91c7_001237bc(GT_LOAD_P(LocalView_b04_course_02_00113d38_tmp2, value->ptr_c));
    if (object_ptr == ((void *) 3))
    {
      result = FUN_00113c2c(value, value2, 0, 0x1a);
      value2->u32_8 = result;
      GT_LOAD_P(LocalView_b04_course_02_00113d38_tmp2, value->ptr_c)->u8_1fcc = 1;
    }
    else
    {
      object_ptr = FUN_88d2_001237bc(GT_LOAD_P(LocalView_b04_course_02_00113d38_tmp2, value->ptr_c), value2, 0, 0x1a);
      if (object_ptr == 0)
      {
        result = FUN_4756_00113c2c(value, value2, 3, 0);
        value2->u32_8 = result;
        GT_LOAD_P(LocalView_b04_course_02_00113d38_tmp2, value->ptr_c)->u8_1fcc = 0;
      }
    }
    FUN_001234c8(GT_LOAD_P(LocalView_b04_course_02_00113d38_tmp2, value->ptr_c), value2);
    GT_LOAD_P(LocalView_b04_course_02_00113d38_tmp2, value->ptr_c)->u8_1fcd = 0;
  }
  return;
}
