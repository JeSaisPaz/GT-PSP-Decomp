/* GT PSP EBOOT 0x000ad3a4 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000ad3a4_op(u32 value, GenObj_rem_arg1_4a38a0 *object2)
{
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000ad3a4_1, GT_LOAD_P(GenVt_000ad3a4_object2, object2->f_0)->f_4)(object2, object2);
  return;
}
