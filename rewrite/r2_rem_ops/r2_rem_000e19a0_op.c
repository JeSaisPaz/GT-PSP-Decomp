/* GT PSP EBOOT 0x000e19a0 - tear down two virtual objects and release storage */
#include "r2_rem_ops.h"

s32 r2_rem_000e19a0_op(GenSelf_000e19a0 *self)
{
  GenObj_000e19a0 *object;

  if (GT_LOAD_P(GenObj_000e19a0, self->f_4) != 0)
  {
    GT_LOAD_FN(GenVfn_000e19a0_1, GT_LOAD_P(GenVt_000e19a0, GT_LOAD_P(GenObj_000e19a0, self->f_4)->f_0)->f_10)(GT_LOAD_P(GenObj_000e19a0, self->f_4));
    GT_LOAD_P(GenObj_000e19a0, self->f_4)->f_530 = 0;
  }
  GT_LOAD_FN(GenVfn_000e19a0_1, GT_LOAD_P(GenVt_000e19a0, GT_LOAD_P(GenObj_000e19a0, self->f_0)->f_0)->f_10)(GT_LOAD_P(GenObj_000e19a0, self->f_0));
  GT_LOAD_P(GenObj_000e19a0, self->f_0)->f_530 = 0;
  r2_ext_00304d54(GT_LOAD_P(void, GT_LOAD_P(GenObj_000e19a0, self->f_0)->f_a8));
  r2_ext_00304d84(GT_LOAD_P(void, GT_LOAD_P(GenObj_000e19a0, self->f_0)->f_a8), 0);
  object = GT_LOAD_P(GenObj_000e19a0, self->f_0);
  return GT_LOAD_FN(GenVfn_000e19a0_2, GT_LOAD_P(GenVt_000e19a0, object->f_0)->f_38)(object) != 0;
}
