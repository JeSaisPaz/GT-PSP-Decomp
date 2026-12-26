/* GT PSP EBOOT 0x0012562c - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_0012562c(Arg0Object_e90ab6 *value)
{
  return (u8) ((GT_LOAD_P(LocalView_b04_course_03_NestedView_0012562c_1, value->ptr_4)->u32_2134 & 0x18) == 0x18);
}
