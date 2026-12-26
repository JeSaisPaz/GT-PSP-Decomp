/* GT PSP EBOOT 0x00137e10 - leaf helper */
#include "b04_course_04.h"
#include "../include/gt_fpu.h"
float gen_b04_course_04_00137e10(Arg0Object_b7a321 *value)
{
  return gt_fpu_from_bits(GT_LOAD_P(LocalView_b04_course_04_NestedView_00137e10_1, value->ptr_8)->u32_738);
}
