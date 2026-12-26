/* GT PSP EBOOT 0x000ea660 - start or tear down subsystem based on global check */
#include "r2_rem_ops.h"

u32 r2_rem_000ea660_op(GenSelf_000ea660 *self)
{
  void *value = gen_callee_0030579c();

  if (r2_ext_00305818(value) == 0)
  {
    GT_LOAD_FN(GenVfn_000ea660_1, GT_LOAD_P(GenVt_000ea660, self->f_0)->f_10)(self);
    return 0;
  }
  r2_ext_000eaeb8(GT_LOAD_P(void, self->f_118));
  r2_ext_000ea1ec(self);
  return 6;
}
