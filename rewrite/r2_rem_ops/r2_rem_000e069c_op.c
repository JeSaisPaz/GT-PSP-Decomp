/* GT PSP EBOOT 0x000e069c - tail virtual call with timing constants */
#include "r2_rem_ops.h"

void *r2_rem_000e069c_op(GenSelf_000e069c *value, u32 value2)
{
  GenObj_000e069c *object = GT_LOAD_P(GenObj_000e069c, value->f_0);

  return GT_LOAD_FN(GenVfn_000e069c_1, GT_LOAD_P(GenVt_000e069c, object->f_0)->f_7c)(object, value2, 0, 0, 1, 0xffffffffu);
}
