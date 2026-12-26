/* GT PSP EBOOT 0x0010ded8 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010ded8(u32 value, Arg1Object_178a2d *object2, Arg2Object_9266ff *value3)
{
  (void) value;
  FUN_0010dd88(value, object2);
  object2 = GT_LOAD_P(void, object2->voidptr_0);
  if ((object2 == 0) || (value3->s32_4 == 0))
  {
    return;
  }
  GT_LOAD_FN(Vcall_0010ded8_1, GT_LOAD_P(Vtable_0010ded8_object2, object2->ptr_0)->ptr_c)(object2, 0, 0, value3->s32_4);
  return;
}
