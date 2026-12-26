/* GT PSP EBOOT 0x000cec30 - lookup and invoke virtual method on result */
#include "r2_rem_ops.h"

u32 r2_rem_000cec30_op(GenSelf_000cec30 *self, u32 value)
{
  GenObjB_000cec30 *object = GT_LOAD_P(GenObjB_000cec30, GT_LOAD_P(GenObjA_000cec30, self->f_0)->f_14c);
  GenObjC_000cec30 *result;

  result = GT_LOAD_FN(GenVfn_000cec30_1, GT_LOAD_P(GenVt_000cec30, object->f_0)->f_2c)(object, gt_ptr_from_u32(value));
  if (result == 0)
    return 0;
  return GT_LOAD_FN(GenVfnC_000cec30_1, GT_LOAD_P(GenVtC_000cec30, result->f_0)->f_18)(result, value);
}
