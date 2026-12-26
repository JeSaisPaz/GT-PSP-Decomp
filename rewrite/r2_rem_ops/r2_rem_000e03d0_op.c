/* GT PSP EBOOT 0x000e03d0 - invoke virtual reset on primary and secondary objects */
#include "r2_rem_ops.h"

void r2_rem_000e03d0_op(GenSelf_000e03d0 *self, u32 value, u32 value2)
{
  GenObj_000e03d0 *primary = GT_LOAD_P(GenObj_000e03d0, self->f_0);
  GenObj2_000e03d0 *secondary = GT_LOAD_P(GenObj2_000e03d0, self->f_4);

  GT_LOAD_FN(GenVfn_000e03d0_1, GT_LOAD_P(GenVt_000e03d0, primary->f_0)->f_1c)(primary, gt_ptr_from_u32(value), gt_ptr_from_u32(value2));
  if (secondary == 0)
    return;
  GT_LOAD_FN(GenVfn2_000e03d0_1, GT_LOAD_P(GenVt2_000e03d0, secondary->f_0)->f_1c)(secondary, value, value2);
  return;
}
