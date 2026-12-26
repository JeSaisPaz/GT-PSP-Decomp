/* GT PSP EBOOT 0x000e06bc - tail virtual call with timing constants */
#include "r2_rem_ops.h"

void r2_rem_000e06bc_op(GenSelf_000e06bc *value, u32 value2)
{
  GenObj_000e06bc *object = GT_LOAD_P(GenObj_000e06bc, value->f_0);

  GT_LOAD_FN(GenVfn_000e06bc_1, GT_LOAD_P(GenVt_000e06bc, object->f_0)->f_7c)(object, value2, 0, 0, 0, 0xffffffffu);
  return;
}
