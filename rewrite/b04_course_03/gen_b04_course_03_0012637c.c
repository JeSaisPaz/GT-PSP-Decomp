/* GT PSP EBOOT 0x0012637c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_0012637c(u32 *object, Arg1Object_578cf8 *object2)
{
  u8 *object_bytes = (u8 *) object;
  *object = object2->u32_0;
  FUN_001261f4((u32 *) (object_bytes + 4), GT_LOAD_P(u32, object2->ptr_4));
  FUN_001262c0((u32 *) (object_bytes + 16), GT_LOAD_P(u32, object2->ptr_8));
  return;
}
