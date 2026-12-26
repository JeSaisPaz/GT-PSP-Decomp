/* GT PSP EBOOT 0x00113e90 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00113e90(Arg0Object_e99081 *value)
{
  FUN_001231e8(value->u32_8, value);
  GT_LOAD_P(LocalView_b04_course_02_NestedView_00113e90_1, value->ptr_c)->u8_1fcf = 0;
  return;
}
