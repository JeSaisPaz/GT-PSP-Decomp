/* GT PSP EBOOT 0x0011eb04 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011eb04(Arg0Object_a31912 *object, u32 value2, u32 value3)
{
  FUN_0011c25c(object, value2, value3);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1f80);
  return;
}
