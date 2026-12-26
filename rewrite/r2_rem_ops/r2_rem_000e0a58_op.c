/* GT PSP EBOOT 0x000e0a58 - virtual call through slot 0x58 */
#include "r2_rem_ops.h"

u32 r2_rem_000e0a58_op(GenPtr_000e0a58 *value)
{
  GenObj_000e0a58 *object = GT_LOAD_P(GenObj_000e0a58, value->f_0);

  return GT_LOAD_FN(GenVfn_000e0a58_1, GT_LOAD_P(GenVt_000e0a58, object->f_0)->f_58)(object);
}
