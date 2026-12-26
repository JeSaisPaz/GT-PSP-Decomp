/* GT PSP EBOOT 0x0012dbfc - leaf helper */
#include "b04_course_04.h"
void gen_b04_course_04_0012dbfc(Arg0Object_8ec4ba *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c27a8);
  FUN_0012db20(object);
  thunk_FUN_00331254(object->u32_4);
  FUN_00360654(object);
  return;
}
