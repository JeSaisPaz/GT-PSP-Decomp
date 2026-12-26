/* GT PSP EBOOT 0x000e09a0 - virtual call through slot 0x30 */
#include "r2_rem_ops.h"

void *r2_rem_000e09a0_op(GenPtr_000e09a0 *value)
{
  GenObj_000e09a0 *object = GT_LOAD_P(GenObj_000e09a0, value->f_0);

  return GT_LOAD_FN(GenVfn_000e09a0_1, GT_LOAD_P(GenVt_000e09a0, object->f_0)->f_30)(object);
}
