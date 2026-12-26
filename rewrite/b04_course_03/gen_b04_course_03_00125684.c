/* GT PSP EBOOT 0x00125684 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00125684(Arg0Object_7d4c92 *value)
{
  return (u8) ((GT_LOAD_P(LocalView_b04_course_03_NestedView_00125684_1, value->ptr_4)->u32_2134 & 0x18) == 0x10);
}
