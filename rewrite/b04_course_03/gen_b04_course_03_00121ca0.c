/* GT PSP EBOOT 0x00121ca0 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00121ca0(Arg0Object_bb4499 *value, u32 value2)
{
  return (u8) (FUN_0031e13c(gt_ptr_from_u32(value->s32_4 + (value->s32_c * 0x268)), value2));
}
