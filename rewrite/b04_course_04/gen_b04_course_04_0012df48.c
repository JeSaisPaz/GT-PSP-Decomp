/* GT PSP EBOOT 0x0012df48 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012df48(Arg0Object_a31912 *object, u32 value2, u32 value3, u32 value4)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c27a8);
  FUN_0012d68c(object);
  return FUN_0012dd70(object, value2, value3, value4);
}
