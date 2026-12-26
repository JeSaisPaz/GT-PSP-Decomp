/* GT PSP EBOOT 0x000e044c - virtual call through slot 0x20 */
#include "r2_rem_ops.h"

u32 r2_rem_000e044c_op(GenPtr_000e044c *value)
{
  GenObj_000e044c *object = GT_LOAD_P(GenObj_000e044c, value->f_0);

  return GT_LOAD_FN(GenVfn_000e044c_1, GT_LOAD_P(GenVt_000e044c, object->f_0)->f_20)(object);
}
