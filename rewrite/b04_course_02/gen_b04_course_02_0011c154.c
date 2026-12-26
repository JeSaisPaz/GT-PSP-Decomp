/* GT PSP EBOOT 0x0011c154 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011c154(Arg0Object_24fe13 *object, u32 value2, u32 value3, u32 value4, u32 value5)
{
  (void) value2;
  FUN_00121fe4(object, value2);
  object->u32_c = value5;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1e80);
  object->u32_8 = value4;
  object->u32_10 = value3;
  return;
}
