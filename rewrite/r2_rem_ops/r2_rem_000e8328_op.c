/* GT PSP EBOOT 0x000e8328 - record indexed value and virtual result under lock */
#include "r2_rem_ops.h"

void r2_rem_000e8328_op(s32 index, u32 value, GenSelf_000e8328 *self)
{
  GenObj_000e8328 *object = GT_LOAD_P(GenObj_000e8328, self->f_538);
  u32 result = GT_LOAD_FN(GenVfn_000e8328_1, GT_LOAD_P(GenVt_000e8328, object->f_0)->f_74)(object, gt_ptr_from_u32(value), self);

  gen_callee_a875ed_003304e0(&self->f_ec);
  self->f_598[index] = value;
  self->f_5a8[index] = result;
  gen_callee_bdf83c_0033057c(&self->f_ec);
  r2_ext_00305314();
  return;
}
