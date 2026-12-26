/* GT PSP EBOOT 0x0010d130 - leaf helper */
#include "b04_course_r2_00.h"
void fn_str_roadnoiz_0010d130(Arg0Object_64f4d6 *value)
{
  u8 word;
  LocalView_b04_course_r2_00_0010d130_tmp *object_ptr;
  u32 data_word;
  object_ptr = FUN_002b7924(gen_str_0049d8d8);
  if (object_ptr != 0)
  {
    word = object_ptr->u8_d;
    data_word = object_ptr->u32_8;
    value->u32_90 = object_ptr->u32_4;
    value->u8_99 = word;
    value->u32_94 = data_word;
  }
  return;
}
