/* GT PSP EBOOT 0x000a45c4 - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a45c4_op(GenObj_rem_arg0_03375c *value)
{
  return (GT_LOAD_P(GenObj_rem_GenObjNest_000a45c4_1, value->f_4)->f_50 * value->f_c) + (GT_LOAD_P(GenObj_rem_GenObjNest_000a45c4_1, value->f_8)->f_50 * value->f_10);
}
