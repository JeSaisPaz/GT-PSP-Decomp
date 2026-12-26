/* GT PSP EBOOT 0x0012db74 - leaf helper */
#include "b04_course_04.h"
void gen_b04_course_04_0012db74(Arg0Object_8ec4ba *object)
{
  u32 result;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c27a8);
  result = thunk_FUN_e041_00133af4(0xa0);
  object->u32_4 = result;
  FUN_0012d68c(object);
  FUN_0012db58(object);
  return;
}
