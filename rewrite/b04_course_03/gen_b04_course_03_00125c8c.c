/* GT PSP EBOOT 0x00125c8c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00125c8c(Arg0Object_8ec4ba *object, u32 value2)
{
  object->u32_4 = value2;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c22f8);
  return;
}
