/* GT PSP EBOOT 0x000a5570 - forward virtual call and store byte result */
#include "r2_rem_ops.h"

void r2_rem_000a5570_op(GenSelf_000a5570 *self, u8 *out, u32 value3)
{
  GenObj_000a5570 *object = GT_LOAD_P(GenObj_000a5570, self->f_8);

  *out = GT_LOAD_FN(GenVfn_000a5570_1, GT_LOAD_P(GenVt_000a5570, object->f_0)->f_bc)(object, gt_u32_from_ptr(out), gt_ptr_from_u32(value3));
  return;
}
