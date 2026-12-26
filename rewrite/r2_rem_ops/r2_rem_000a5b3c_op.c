/* GT PSP EBOOT 0x000a5b3c - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000a5b3c_op(GenObj_rem_arg0_8931c3 *value, s32 value2)
{
  return GT_LOAD_P(u32, GT_LOAD_P(GenObj_rem_GenObjNest_000a5b3c_1, value->f_8)->f_41c)[value2];
}
