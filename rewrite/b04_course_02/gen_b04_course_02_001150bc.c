/* GT PSP EBOOT 0x001150bc - leaf helper */
#include "b04_course_02.h"
void *gen_b04_course_02_001150bc(Arg0Object_952014 *value, u32 value2, u32 value3, float *object4)
{
  LocalView_b04_course_02_001150bc_ptr *object_ptr;
  float value_f;
  object_ptr = FUN_000db13c(value2, value3);
  value_f = FUN_00114fb0(gt_fpu_from_bits(object_ptr->u32_0), value, object_ptr->u32_18);
  *object4 = value_f;
  return gt_ptr_from_u32(FUN_00114c84(value_f, value, value->u32_1f8));
}
