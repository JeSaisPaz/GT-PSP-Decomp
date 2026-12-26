/* GT PSP EBOOT 0x000eb7ec - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000eb7ec_op(u32 value, GenObj_rem_arg1_244eea *object2)
{
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000eb7ec_1, GT_LOAD_P(GenVt_000eb7ec_object2, object2->f_0)->f_4)(object2, object2);
  return;
}
