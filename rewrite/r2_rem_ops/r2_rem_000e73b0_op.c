/* GT PSP EBOOT 0x000e73b0 - check active state and slot counters */
#include "r2_rem_ops.h"

u32 r2_rem_000e73b0_op(GenSelf_000e73b0 *self, u32 value2, u32 value3)
{
  GenObj_000e73b0 *object = GT_LOAD_P(GenObj_000e73b0, self->f_538);

  if (GT_LOAD_FN(GenVfn_000e73b0_1, GT_LOAD_P(GenVt_000e73b0, object->f_0)->f_bc)(object, value2, gt_ptr_from_u32(value3)) == 0)
    return 0;
  if (self->f_558 == -1)
    return 0;
  if (self->f_530 != 6)
    return 0;
  return 1;
}
