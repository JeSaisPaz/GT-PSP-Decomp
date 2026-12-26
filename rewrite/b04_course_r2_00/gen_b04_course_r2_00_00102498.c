/* GT PSP EBOOT 0x00102498 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00102498(Arg0Object_a1614a *object)
{
  s32 state;
  state = FUN_00102398(object);
  if (state == 0)
  {
    return;
  }
  FUN_001020c8(GT_LOAD_P(LocalView_b04_course_r2_00_NestedView_00102498_2, GT_LOAD_P(LocalView_b04_course_r2_00_NestedView_00102498_1, object->ptr_0)->ptr_14)->u32_48);
  return;
}
