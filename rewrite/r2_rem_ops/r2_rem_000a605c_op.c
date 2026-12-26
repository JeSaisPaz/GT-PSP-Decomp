/* GT PSP EBOOT 0x000a605c - leaf helper */
#include "r2_rem_ops.h"

s32 r2_rem_000a605c_op(GenObj_rem_arg0_1b0ede *value)
{
  return (GT_LOAD_P(GenObj_rem_GenObjNest_000a605c_1, value->f_8)->f_330 - GT_LOAD_P(GenObj_rem_GenObjNest_000a605c_1, value->f_8)->f_32c) >> 5;
}
