/* GT PSP EBOOT 0x0011d1d4 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011d1d4(Arg0Object_94f72c *object, u32 value2, u32 value3)
{
  (void) value2;
  FUN_00121fe4(object, value2);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1f20);
  object->u32_8 = value3;
  FUN_0011d1a0(object);
  return;
}
