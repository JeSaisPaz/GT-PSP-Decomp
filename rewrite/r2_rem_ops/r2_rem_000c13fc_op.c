/* GT PSP EBOOT 0x000c13fc - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c13fc_op(u32 value, GenObj_rem_arg1_58598e *object2)
{
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000c13fc_1, GT_LOAD_P(GenVt_000c13fc_object2, object2->f_0)->f_4)(object2, object2);
  return;
}
