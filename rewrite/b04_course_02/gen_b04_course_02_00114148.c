/* GT PSP EBOOT 0x00114148 - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_00114148(Arg0Object_8c1e43 *value)
{
  LocalView_b04_course_02_00114148_tmp *object_ptr;
  object_ptr = FUN_c601_001237a4(value->u32_c, 3);
  return (u8) (((u8) object_ptr->s8_c0) != '\0');
}
