/* GT PSP EBOOT 0x000e8eac - submit byte from source record through callback slot 0xf4 */
#include "r2_rem_ops.h"

void *r2_rem_000e8eac_op(GenSelf_000e8eac *self, u8 *value)
{
  GenStack_000e8eac local;
  GenObj_000e8eac *object = GT_LOAD_P(GenObj_000e8eac, self->f_538);

  local.f_0 = value[0];
  return GT_LOAD_FN(GenVfn_000e8eac_1, GT_LOAD_P(GenVt_000e8eac, object->f_0)->f_f4)(object, 2, value[2], 10, &local, 4);
}
