/* GT PSP EBOOT 0x00113ee4 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00113ee4(Arg0Object_56f5b2 *value)
{
  FUN_6c6e_001231e8(GT_LOAD_P(LocalView_b04_course_02_NestedView_00113ee4_1, value->ptr_8), value);
  FUN_00123350(GT_LOAD_P(LocalView_b04_course_02_NestedView_00113ee4_1, value->ptr_8), 0, gen_arru8_004d9ad0);
  FUN_00123350(GT_LOAD_P(LocalView_b04_course_02_NestedView_00113ee4_1, value->ptr_8), 1, gen_arru8_004d9af8);
  GT_LOAD_P(LocalView_b04_course_02_NestedView_00113ee4_1, value->ptr_8)->u8_2180 = 1;
  return;
}
