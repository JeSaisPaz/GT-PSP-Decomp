/* GT PSP EBOOT 0x000e8f3c - conditional virtual release under lock */
#include "r2_rem_ops.h"

void r2_rem_000e8f3c_op(GenSelf_000e8f3c *self, s32 index)
{
  gen_callee_a875ed_003304e0(&self->f_1c8);
  if (self->f_210[index] != 0)
  {
    GT_LOAD_FN(GenVfn_000e8f3c_1, GT_LOAD_P(GenVt_000e8f3c, self->f_0)->f_74)(self, index);
    self->f_210[index] = 0;
  }
  gen_callee_bdf83c_0033057c(&self->f_1c8);
  return;
}
