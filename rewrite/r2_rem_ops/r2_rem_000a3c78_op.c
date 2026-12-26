/* GT PSP EBOOT 0x000a3c78 - validate entry then dispatch virtual call */
#include "r2_rem_ops.h"

void r2_rem_000a3c78_op(GenSelf_000a3c78 *self, s32 index)
{
  GenEntry_000a3c78 *entry;
  GenObj_000a3c78 *object;

  if (GT_LOAD_P(GenObj_000a3c78, self->f_30) == 0)
    return;
  entry = gen_callee_002ffbb4(GT_LOAD_P(GenArray_000a3c78, self->f_8), index);
  if (entry->f_e0 != 0x1000)
    return;
  object = GT_LOAD_P(GenObj_000a3c78, self->f_30);
  GT_LOAD_FN(GenVfn_000a3c78_1, GT_LOAD_P(GenVt_000a3c78, object->f_0)->f_8)(object, self->f_2c, (u32)index);
  return;
}
