/* GT PSP EBOOT 0x000e7644 - forward three fields to virtual listener */
#include "r2_rem_ops.h"

void r2_rem_000e7644_op(GenSelf_000e7644 *self, GenData_000e7644 *data, u32 value3, u32 value4, u32 value5, u32 value6)
{
  GenObj_000e7644 *object = GT_LOAD_P(GenObj_000e7644, self->f_538);

  GT_LOAD_FN(GenVfn_000e7644_1, GT_LOAD_P(GenVt_000e7644, object->f_0)->f_80)(object, data->f_4, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6);
  object = GT_LOAD_P(GenObj_000e7644, self->f_538);
  GT_LOAD_FN(GenVfn_000e7644_1, GT_LOAD_P(GenVt_000e7644, object->f_0)->f_80)(object, data->f_8, 0, 0, 0, 0);
  if (data->f_10 == 0)
    return;
  object = GT_LOAD_P(GenObj_000e7644, self->f_538);
  GT_LOAD_FN(GenVfn_000e7644_1, GT_LOAD_P(GenVt_000e7644, object->f_0)->f_80)(object, data->f_c, 0, 0, 0, 0);
  return;
}
