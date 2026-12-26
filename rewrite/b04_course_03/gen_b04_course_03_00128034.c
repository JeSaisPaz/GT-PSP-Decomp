/* GT PSP EBOOT 0x00128034 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00128034(Arg0Object_3a43c2 *object)
{
  if (object->s32_4 != 0)
  {
    thunk_FUN_00360654(object->s32_4);
    object->u32_4 = 0;
  }
  if (object->s32_8 != 0)
  {
    thunk_FUN_00360654(object->s32_8);
    object->u32_8 = 0;
  }
  if (object->s32_c != 0)
  {
    thunk_FUN_00360654(object->s32_c);
    object->u32_c = 0;
  }
  if (object->s32_10 != 0)
  {
    thunk_FUN_00360654(object->s32_10);
    object->u32_10 = 0;
  }
  object->u8_0 = 0;
  return;
}
