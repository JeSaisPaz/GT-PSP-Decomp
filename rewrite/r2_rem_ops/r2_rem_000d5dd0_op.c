/* GT PSP EBOOT 0x000d5dd0 - dispatch value to slot when state permits */
#include "r2_rem_ops.h"

void r2_rem_000d5dd0_op(GenSelf_000d5dd0 *self, u32 value)
{
  GenObj_000d5dd0 *object;

  if (GT_LOAD_P(GenObj_000d5dd0, self->f_5c8) == 0)
    return;
  if (gen_callee_00113918(GT_LOAD_P(GenObj_000d5dd0, self->f_5c8), 1) == 7)
    return;
  if (gen_callee_00113918(GT_LOAD_P(GenObj_000d5dd0, self->f_5c8), 1) == 6)
    return;
  object = GT_LOAD_P(GenObj_000d5dd0, self->f_5c8);
  GT_LOAD_FN(GenVfn_000d5dd0_1, GT_LOAD_P(GenVt_000d5dd0, object->f_0)->f_30)(object, self, value);
  return;
}
