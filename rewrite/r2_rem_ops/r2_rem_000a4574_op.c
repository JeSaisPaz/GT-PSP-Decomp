/* GT PSP EBOOT 0x000a4574 - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a4574_op(GenObj_rem_arg0_431f03 *value)
{
  return (GT_LOAD_P(GenObj_rem_GenObjNest_000a4574_1, value->f_4)->f_48 * value->f_c) + (GT_LOAD_P(GenObj_rem_GenObjNest_000a4574_1, value->f_8)->f_48 * value->f_10);
}
