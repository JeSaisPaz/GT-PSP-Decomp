/* GT PSP EBOOT 0x00127aa8 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00127aa8(Arg0Object_4fd366 *value, u32 value2, void *value3, u32 value4)
{
  LocalView_b04_course_03_00127aa8_tmp *object_ptr;
  FUN_00127a30(value, value3, value4);
  FUN_0031e1b4(value2, value);
  FUN_0012774c(value->s32_260 + 0x78);
  object_ptr = GT_LOAD_P(void, value->voidptr_260);
  object_ptr->u32_90 = 0;
  object_ptr->u32_94 = 0;
  return;
}
