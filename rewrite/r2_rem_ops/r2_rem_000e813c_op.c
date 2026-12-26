/* GT PSP EBOOT 0x000e813c - query state and reset when inactive */
#include "r2_rem_ops.h"

u32 r2_rem_000e813c_op(GenSelf_000e813c *self, u32 value2, u32 value3)
{
  GenObj_000e813c *object;

  GT_LOAD_FN(GenVfn_000e813c_1, GT_LOAD_P(GenVt_000e813c, self->f_0)->f_a4)(self, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  object = GT_LOAD_P(GenObj_000e813c, self->f_538);
  if (GT_LOAD_FN(GenVfn2_000e813c_1, GT_LOAD_P(GenVt2_000e813c, object->f_0)->f_44)(object) == 0)
  {
    GT_LOAD_FN(GenVfn_000e813c_1, GT_LOAD_P(GenVt_000e813c, self->f_0)->f_10)(self, 0, 0);
    return 0;
  }
  self->f_56c = 0;
  return 5;
}
