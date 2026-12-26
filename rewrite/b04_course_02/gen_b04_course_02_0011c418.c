/* GT PSP EBOOT 0x0011c418 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011c418(Arg0Object_64a20a *object, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  FUN_00121fe4(object, value2);
  object->u32_8 = value4;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1fe0);
  object->u32_c = value3;
  return;
}
