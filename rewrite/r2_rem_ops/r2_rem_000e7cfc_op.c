/* GT PSP EBOOT 0x000e7cfc - store slot value and cache object value */
#include "r2_rem_ops.h"

void r2_rem_000e7cfc_op(u32 unused, u32 value, GenSelf_000e7cfc *self)
{
  GenObj_000e7cfc *object;

  (void)unused;
  self->f_55c = value;
  object = GT_LOAD_P(GenObj_000e7cfc, self->f_538);
  self->f_11c = GT_LOAD_FN(GenVfn_000e7cfc_1, GT_LOAD_P(GenVt_000e7cfc, object->f_0)->f_74)(object, gt_ptr_from_u32(value), self);
  return;
}
