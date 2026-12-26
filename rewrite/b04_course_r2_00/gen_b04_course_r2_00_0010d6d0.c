/* GT PSP EBOOT 0x0010d6d0 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010d6d0(Arg0Object_ebd039 *value)
{
  if (value->u8_29 == '\0')
  {
    value->u8_29 = 1;
    value->u32_48 = value->u32_34;
    value->u32_4c = 0;
    value->u8_50 = 0;
    FUN_002b7984(((void *) value) + 0x44, 0);
    value->u8_51 = 1;
    value->u32_70 = 0;
    value->u32_6c = value->u32_3c;
    value->u8_74 = 0;
    FUN_002b7984(((void *) value) + 0x68, 0);
    value->u8_75 = 1;
    fn_str_roadnoiz_d076_0010d130(value);
    return;
  }
  return;
}
