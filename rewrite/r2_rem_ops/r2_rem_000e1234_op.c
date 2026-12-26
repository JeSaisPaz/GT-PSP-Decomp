/* GT PSP EBOOT 0x000e1234 - guarded virtual call with reordered arguments */
#include "r2_rem_ops.h"

void r2_rem_000e1234_op(GenSelf_000e1234 *self, u32 value, u32 value2,
                        u32 value3, u32 value4, u32 value5)
{
  GenObj_000e1234 *object;

  (void)value3;
  if (r2_ext_000e111c(self) != 0)
  {
    object = GT_LOAD_P(GenObj_000e1234, self->f_0);
    GT_LOAD_FN(GenVfn_000e1234_1, GT_LOAD_P(GenVt_000e1234, object->f_0)->f_7c)(object, value, value4, value5, 1, value2);
  }
  return;
}
