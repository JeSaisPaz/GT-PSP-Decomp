/* GT PSP EBOOT 0x000e7754 - resolve index through virtual call and read table */
#include "r2_rem_ops.h"

u32 r2_rem_000e7754_op(GenSelf_000e7754 *self, s32 index, u32 value3, u32 value4)
{
  (void) value3;
  (void) value4;
  GenObj_000e7754 *object = GT_LOAD_P(GenObj_000e7754, self->f_538);

  if (index == -1)
  {
    index = GT_LOAD_FN(GenVfn_000e7754_1, GT_LOAD_P(GenVt_000e7754, object->f_0)->f_90)(object);
    if (index == -1)
      return 0;
  }
  return self->f_5a8[index];
}
