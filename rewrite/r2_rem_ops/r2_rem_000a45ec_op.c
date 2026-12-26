/* GT PSP EBOOT 0x000a45ec - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a45ec_op(GenObj_rem_arg0_1e6c4a *value)
{
  return (GT_LOAD_P(GenObj_rem_GenObjNest_000a45ec_1, value->f_4)->f_b0 * value->f_c) + (GT_LOAD_P(GenObj_rem_GenObjNest_000a45ec_1, value->f_8)->f_b0 * value->f_10);
}
