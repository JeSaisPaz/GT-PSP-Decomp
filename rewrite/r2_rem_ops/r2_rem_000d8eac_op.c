/* GT PSP EBOOT 0x000d8eac - query virtual state on indexed record */
#include "r2_rem_ops.h"

u32 r2_rem_000d8eac_op(GenSelf_000d8eac *self, s32 index)
{
  GenObj_000d8eac *object = GT_LOAD_P(GenObj_000d8eac, GT_LOAD_P(GenRec_000d8eac, self->f_c0)[index].f_c);

  if (object == 0)
    return 0;
  return GT_LOAD_FN(GenVfn_000d8eac_1, GT_LOAD_P(GenVt_000d8eac, object->f_0)->f_4c)(object, index, *((u32 *) (((void *) self) + 0xc0)));
}
