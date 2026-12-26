/* GT PSP EBOOT 0x000d6fbc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d6fbc_op(GenObj_rem_arg0_7c5480 *value, GenObj_rem_arg1_d9de0d *object2)
{
  GT_STORE_P(value->f_134_ptr1 , object2);
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000d6fbc_1, GT_LOAD_P(GenVt_000d6fbc_object2, object2->f_0)->f_8)(object2, value);
  return;
}
