/* GT PSP EBOOT 0x00125d98 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00125d98(Arg0Object_29a010 *object, void *object2)
{
  s32 state;
  u32 word;
  state = FUN_192f_00331fd8(GT_LOAD_P(void, object->voidptr_0), object2);
  word = 0;
  if (state == 0)
  {
    word = object->u32_4;
  }
  return word;
}
