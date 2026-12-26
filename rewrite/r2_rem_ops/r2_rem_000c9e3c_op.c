/* GT PSP EBOOT 0x000c9e3c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000c9e3c_op(GenObj_rem_arg0_322769 *value, GenObj_rem_arg1_3c24db *object2)
{
  s32 state;
  GT_LOAD_FN(GenVfn_000c9e3c_1, GT_LOAD_P(GenVt_000c9e3c_object2, object2->f_0)->f_14)(object2, value, 0);
  GT_LOAD_FN(GenVfn_000c9e3c_1, GT_LOAD_P(GenVt_000c9e3c_object2, object2->f_0)->f_10)(object2, ((void *) value) + 0x10, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  GT_LOAD_FN(GenVfn_000c9e3c_1, GT_LOAD_P(GenVt_000c9e3c_object2, object2->f_0)->f_18)(object2, ((void *) value) + 0x1c, 0);
  GT_LOAD_FN(GenVfn_000c9e3c_1, GT_LOAD_P(GenVt_000c9e3c_object2, object2->f_0)->f_1c)(object2, ((void *) value) + 0x28, 0);
  state = GT_LOAD_FN(GenVfn_000c9e3c_2, GT_LOAD_P(GenVt_000c9e3c_object2, object2->f_0)->f_20)(object2, &value->f_34);
  if (state == 0)
  {
    value->f_34 = 0;
    value->f_40 = 0;
    value->f_38 = 0;
    value->f_3c = 0;
  }
  return;
}
