/* GT PSP EBOOT 0x000c1740 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000c1740_op(GenObj_rem_GenObjNest_000c1740_1 *value)
{
  return GT_LOAD_P(GenObj_rem_arg0_5f5451, value->f_4)->f_4;
}
