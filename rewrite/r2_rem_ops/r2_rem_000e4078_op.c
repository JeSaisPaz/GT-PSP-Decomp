/* GT PSP EBOOT 0x000e4078 - set option flag and notify virtual listener */
#include "r2_rem_ops.h"

void r2_rem_000e4078_op(GenSelf_000e4078 *self, u32 value_word)
{
  u8 value = (u8) value_word;
  GenObj_000e4078 *object;

  self->f_17 = value;
  if (GT_LOAD_P(GenRec_000e4078, self->f_2e4) != 0 && self->f_1c == 0)
    GT_LOAD_P(GenRec_000e4078, self->f_2e4)->f_35 = value;
  object = GT_LOAD_P(GenObj_000e4078, self->f_c);
  if (self->f_17 == 0)
    GT_LOAD_FN(GenVfn_000e4078_1, GT_LOAD_P(GenVt_000e4078, object->f_0)->f_60)(object);
  else
    GT_LOAD_FN(GenVfn_000e4078_1, GT_LOAD_P(GenVt_000e4078, object->f_0)->f_5c)(object);
  return;
}
