/* GT PSP EBOOT 0x000e06f0 - tail virtual call with byte-masked final argument */
#include "r2_rem_ops.h"

void *r2_rem_000e06f0_op(GenSelf_000e06f0 *value, u32 value2, u32 value3, u32 value4)
{
  GenObj_000e06f0 *object = GT_LOAD_P(GenObj_000e06f0, value->f_0);

  return GT_LOAD_FN(GenVfn_000e06f0_1, GT_LOAD_P(GenVt_000e06f0, object->f_0)->f_84)(object, value2, value3, value4 & 0xffu);
}
