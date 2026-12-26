/* GT PSP EBOOT 0x0012566c - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_0012566c(Arg0Object_7bb53a *value)
{
  return (u8) ((GT_LOAD_P(LocalView_b04_course_03_NestedView_0012566c_1, value->ptr_4)->u32_2134 & 0x18) == 8);
}
