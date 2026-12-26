/* GT PSP EBOOT 0x00103a60 - leaf helper */
#include "b04_course_r2_00.h"
float gen_b04_course_r2_00_00103a60(Arg0Object_3b226c *value)
{
  float value_f;
  value_f = value->f32_14;
  return GenMulF(value_f, (float) ((gt_fpu_trunc_w(GenDivF(value->f32_18, value_f)) - gt_fpu_trunc_w(GenDivF(GT_LOAD_P(LocalView_b04_course_r2_00_NestedView_00103a60_1, value->ptr_24)->f32_4, value_f))) + (-1)));
}
