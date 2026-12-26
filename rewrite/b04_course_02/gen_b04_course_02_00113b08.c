/* GT PSP EBOOT 0x00113b08 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00113b08(Arg0Object_28d4d6 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  LocalView_b04_course_02_00113b08_tmp *object_ptr;
  if (value2 == '\0')
  {
    object_ptr = GT_LOAD_P(LocalView_b04_course_02_00113b08_tmp, value->ptr_c);
  }
  else
  {
    object_ptr = FUN_00113af0(value);
    if (object_ptr != 0)
    {
      GT_LOAD_P(LocalView_b04_course_02_00113b08_tmp, value->ptr_c)->u8_2107 = 1;
      return;
    }
    object_ptr = GT_LOAD_P(LocalView_b04_course_02_00113b08_tmp, value->ptr_c);
  }
  object_ptr->u8_2107 = 0;
  return;
}
