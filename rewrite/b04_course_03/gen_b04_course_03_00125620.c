/* GT PSP EBOOT 0x00125620 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00125620(Arg0Object_dc25db *value)
{
  return (u8) (GT_LOAD_P(LocalView_b04_course_03_NestedView_00125620_1, value->ptr_4)->u8_2114);
}
