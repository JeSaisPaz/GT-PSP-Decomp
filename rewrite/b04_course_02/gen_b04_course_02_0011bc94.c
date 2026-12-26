/* GT PSP EBOOT 0x0011bc94 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011bc94(Arg0Object_8f4783 *object, u32 value2, u32 value3)
{
  (void) value2;
  FUN_00121fe4(object, value2);
  object->u32_8 = value3;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1f00);
  object->u8_c = 0;
  return;
}
