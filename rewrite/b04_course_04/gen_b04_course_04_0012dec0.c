/* GT PSP EBOOT 0x0012dec0 - leaf helper */
#include "b04_course_04.h"
s64 gen_b04_course_04_0012dec0(Arg0Object_a31912 *object, u32 value2)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c27a8);
  FUN_0012d68c(object);
  return FUN_0012de54(object, value2);
}
