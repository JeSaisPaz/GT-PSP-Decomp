/* GT PSP EBOOT 0x0012e528 - leaf helper */
#include "b04_course_04.h"
void *gen_b04_course_04_0012e528(Arg0Object_cd63f9 *object, u32 value2)
{
  (void) value2;
  u32 result;
  result = FUN_001323fc();
  return FUN_0574_001325f8(result, ((u64) (u32) (object->u32_4) << 32) | (u32) (object->u32_0));
}
