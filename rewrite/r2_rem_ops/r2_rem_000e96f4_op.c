/* GT PSP EBOOT 0x000e96f4 - set slot delay and refresh timing object */
#include "r2_rem_ops.h"

void r2_rem_000e96f4_op(GenSelf_000e96f4 *self, s32 value)
{
  GenObj_000e96f4 *object = GT_LOAD_P(GenObj_000e96f4, self->f_114);

  if (value == 0)
  {
    object->f_38 = 0;
    r2_ext_000e8b14(self, object);
    return;
  }
  object->f_38 = value;
  GT_LOAD_FN(GenVfn_000e96f4_1, GT_LOAD_P(GenVt_000e96f4, object->f_0)->f_8)(object, gt_ptr_from_u32(value));
  r2_ext_000e8b0c(self, object);
  return;
}
