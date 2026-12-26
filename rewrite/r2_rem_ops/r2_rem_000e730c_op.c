/* GT PSP EBOOT 0x000e730c - check state counter and virtual readiness */
#include "r2_rem_ops.h"

u32 r2_rem_000e730c_op(GenSelf_000e730c *self)
{
  GenObj_000e730c *object;

  if (r2_ext_000e7300(self) == 0)
    return 0;
  object = GT_LOAD_P(GenObj_000e730c, self->f_538);
  if (GT_LOAD_FN(GenVfn_000e730c_1, GT_LOAD_P(GenVt_000e730c, object->f_0)->f_a4)(object) == 0)
    return 0;
  return 1;
}
