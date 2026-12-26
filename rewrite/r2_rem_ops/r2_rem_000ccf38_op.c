/* GT PSP EBOOT 0x000ccf38 - query nested virtual status */
#include "r2_rem_ops.h"

u32 r2_rem_000ccf38_op(u32 unused, u32 unused2, GenSelf_000ccf38 *self)
{
  GenObj_000ccf38 *object;
  GenObj2_000ccf38 *mid;

  (void)unused;
  (void)unused2;
  if (GT_LOAD_P(GenOuter_000ccf38, self->f_14c) == 0 || GT_LOAD_P(GenObj_000ccf38, GT_LOAD_P(GenOuter_000ccf38, self->f_14c)->f_40) == 0)
    return 0;
  object = GT_LOAD_P(GenObj_000ccf38, GT_LOAD_P(GenOuter_000ccf38, self->f_14c)->f_40);
  mid = GT_LOAD_FN(GenVfn_000ccf38_1, GT_LOAD_P(GenVt_000ccf38, object->f_0)->f_1c)(object, gt_ptr_from_u32(unused2), self);
  if (mid == 0)
    return 0;
  return GT_LOAD_FN(GenVfn2_000ccf38_1, GT_LOAD_P(GenVt2_000ccf38, mid->f_0)->f_28)(mid);
}
