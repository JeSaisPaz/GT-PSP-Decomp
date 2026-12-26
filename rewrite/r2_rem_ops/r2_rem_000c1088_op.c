/* GT PSP EBOOT 0x000c1088 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c1088_op(u32 value, GenObj_rem_arg1_35bede *object2, u32 value3)
{
  GT_LOAD_FN(GenVfn_000c1088_1, GT_LOAD_P(GenVt_000c1088_object2, object2->f_0)->f_50)(object2, value3, value, 8);
  return;
}
