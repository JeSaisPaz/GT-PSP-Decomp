/* GT PSP EBOOT 0x000d9714 - gate activation then notify and register entry */
#include "r2_rem_ops.h"

void r2_rem_000d9714_op(GenSelf_000d9714 *self, s32 index, u32 value)
{
  GenRec_000d9714 *record;
  GenObj_000d9714 *object;

  if (self->f_5b0 != 0)
    return;
  if (r2_ext_000d890c(self, (u32)index) != 1)
    return;
  if (self->f_22 != 0)
    return;
  record = &GT_LOAD_P(GenRec_000d9714, self->f_c0)[index];
  if (gen_callee_000e45e8(record) != 0)
  {
    object = GT_LOAD_P(GenObj_000d9714, self->f_148);
    GT_LOAD_FN(GenVfn_000d9714_1, GT_LOAD_P(GenVt_000d9714, object->f_0)->f_38)(object, index);
  }
  gen_callee_000d9144(self, (u32)index, value, 1, 1);
  return;
}
