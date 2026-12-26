/* GT PSP EBOOT 0x00102160 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00102160(Arg0Object_8cdca0 *value)
{
  FUN_0010210c(value->u32_4);
  FUN_0010210c(value->u32_8);
  FUN_0010210c(value->u32_c);
  FUN_0010210c(value->u32_10);
  FUN_0010210c(value->u32_14);
  FUN_0010210c(value->u32_18);
  if (value->s32_84 == 0)
  {
    return;
  }
  FUN_002f3b0c(GT_LOAD_P(void, value->voidptr_84), 0xffffffff);
  return;
}
