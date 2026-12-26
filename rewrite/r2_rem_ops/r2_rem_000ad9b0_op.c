/* GT PSP EBOOT 0x000ad9b0 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000ad9b0_op(GenObj_rem_arg0_e8dff9 *value, u32 value2)
{
  GT_LOAD_P(GenObj_rem_GenObjNest_000ad9b0_1, value->f_4)->f_2fc = value2;
  return;
}
