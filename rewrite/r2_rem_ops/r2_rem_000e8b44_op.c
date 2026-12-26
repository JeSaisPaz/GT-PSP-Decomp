/* GT PSP EBOOT 0x000e8b44 - submit u16 value through virtual callback slot 0xf4 */
#include "r2_rem_ops.h"

void r2_rem_000e8b44_op(GenSelf_000e8b44 *self, u32 value_word)
{
  u16 value = (u16) value_word;
  GenStack_000e8b44 local;
  GenObj_000e8b44 *object = GT_LOAD_P(GenObj_000e8b44, self->f_538);

  local.f_0 = value;
  GT_LOAD_FN(GenVfn_000e8b44_1, GT_LOAD_P(GenVt_000e8b44, object->f_0)->f_f4)(object, 0, 0xffffffffu, 14, &local, 4);
  return;
}
