/* GT PSP EBOOT 0x000a4614 - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a4614_op(GenObj_rem_arg0_2b0a1e *value)
{
  return (GT_LOAD_P(GenObj_rem_GenObjNest_000a4614_1, value->f_4)->f_b4 * value->f_c) + (GT_LOAD_P(GenObj_rem_GenObjNest_000a4614_1, value->f_8)->f_b4 * value->f_10);
}
