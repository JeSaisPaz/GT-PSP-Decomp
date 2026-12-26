/* GT PSP EBOOT 0x000e7cbc - store slot value and refresh object state */
#include "r2_rem_ops.h"

void r2_rem_000e7cbc_op(u32 unused, u32 value, GenSelf_000e7cbc *self)
{
  GenObj_000e7cbc *object;
  u32 result;

  (void)unused;
  self->f_558 = value;
  object = GT_LOAD_P(GenObj_000e7cbc, self->f_538);
  result = GT_LOAD_FN(GenVfn_000e7cbc_1, GT_LOAD_P(GenVt_000e7cbc, object->f_0)->f_74)(object, gt_ptr_from_u32(value), self);
  gen_callee_ba592e_000e96f4(self, (s32)result);
  return;
}
