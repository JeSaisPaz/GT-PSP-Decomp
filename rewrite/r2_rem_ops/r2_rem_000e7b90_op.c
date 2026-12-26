/* GT PSP EBOOT 0x000e7b90 - check virtual predicates with value */
#include "r2_rem_ops.h"

u32 r2_rem_000e7b90_op(GenSelf_000e7b90 *self, u32 value, u32 value3)
{
  GenObj_000e7b90 *object = GT_LOAD_P(GenObj_000e7b90, self->f_538);

  if (GT_LOAD_FN(GenVfn_000e7b90_2, GT_LOAD_P(GenVt_000e7b90, object->f_0)->f_9c)(object, gt_ptr_from_u32(value), gt_ptr_from_u32(value3)) == 0)
    return 0;
  if (GT_LOAD_FN(GenVfn_000e7b90_1, GT_LOAD_P(GenVt_000e7b90, object->f_0)->f_4c)(object, value) == 0)
    return 0;
  return 1;
}
