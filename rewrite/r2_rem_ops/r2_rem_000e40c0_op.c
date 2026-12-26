/* GT PSP EBOOT 0x000e40c0 - set option flag and notify virtual listener */
#include "r2_rem_ops.h"

void r2_rem_000e40c0_op(GenSelf_000e40c0 *self, u32 value_word)
{
  u8 value = (u8) value_word;
  GenObj_000e40c0 *object;

  self->f_16 = value;
  if (GT_LOAD_P(GenRec_000e40c0, self->f_2e4) != 0 && self->f_1c == 0)
    GT_LOAD_P(GenRec_000e40c0, self->f_2e4)->f_34 = value;
  object = GT_LOAD_P(GenObj_000e40c0, self->f_c);
  if (self->f_16 == 0)
    GT_LOAD_FN(GenVfn_000e40c0_1, GT_LOAD_P(GenVt_000e40c0, object->f_0)->f_6c)(object);
  else
    GT_LOAD_FN(GenVfn_000e40c0_1, GT_LOAD_P(GenVt_000e40c0, object->f_0)->f_68)(object);
  return;
}
