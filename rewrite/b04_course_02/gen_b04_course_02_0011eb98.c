/* GT PSP EBOOT 0x0011eb98 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011eb98(Arg0Object_94f72c *object, u32 value2, u32 value3)
{
  (void) value2;
  FUN_00121fe4(object, value2);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1ea0);
  FUN_00122398(((void *) object) + 0xc);
  object->u32_8 = value3;
  FUN_00122488(((void *) object) + 0xc, gen_arrs32_004d9d20, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  return;
}
