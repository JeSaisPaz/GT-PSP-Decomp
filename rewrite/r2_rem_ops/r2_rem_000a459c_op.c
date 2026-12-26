/* GT PSP EBOOT 0x000a459c - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a459c_op(GenObj_rem_arg0_6628fb *value)
{
  return (GT_LOAD_P(GenObj_rem_GenObjNest_000a459c_1, value->f_4)->f_4c * value->f_c) + (GT_LOAD_P(GenObj_rem_GenObjNest_000a459c_1, value->f_8)->f_4c * value->f_10);
}
