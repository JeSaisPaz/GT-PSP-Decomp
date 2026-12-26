/* GT PSP EBOOT 0x000ebd48 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000ebd48_op(GenObj_rem_GenObjNest_000ebd48_1 *value)
{
  return gen_callee_2588fd_000eb8c4(GT_LOAD_P(GenObj_rem_GenObjNest_000ebd48_2, value->f_cc)->f_4);
}
