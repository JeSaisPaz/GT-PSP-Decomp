/* GT PSP EBOOT 0x000b0a70 - refresh controller state and forward notification */
#include "r2_rem_ops.h"

void *r2_rem_000b0a70_op(GenSelf_000b0a70 *self, u32 value)
{
  GenObj_000b0a70 *controller = GT_LOAD_P(GenObj_000b0a70, self->f_4);
  GenObj2_000b0a70 *tail = GT_LOAD_P(GenObj2_000b0a70, self->f_38);
  u32 result;

  result = GT_LOAD_FN(GenVfn_000b0a70_1, GT_LOAD_P(GenVt_000b0a70, controller->f_0)->f_5c)(controller, self->f_3fc);
  r2_ext_000b7178(self->f_3c.bytes,gt_ptr_from_u32(value),gt_ptr_from_u32(result), self->f_8.bytes,gt_ptr_from_u32(self->f_18), self->f_3fc);
  return GT_LOAD_FN(GenVfn2_000b0a70_1, GT_LOAD_P(GenVt2_000b0a70, tail->f_0)->f_10)(tail, &self->f_4);
}
