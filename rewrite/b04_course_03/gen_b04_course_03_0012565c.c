/* GT PSP EBOOT 0x0012565c - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_0012565c(Arg0Object_40b15a *value)
{
  return (GT_LOAD_P(LocalView_b04_course_03_NestedView_0012565c_1, value->ptr_4)->u32_2134 & 3) >> 1;
}
