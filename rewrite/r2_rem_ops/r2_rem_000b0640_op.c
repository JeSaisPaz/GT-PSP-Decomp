/* GT PSP EBOOT 0x000b0640 - advance timer and notify virtual listener */
#include "r2_rem_ops.h"

void r2_rem_000b0640_op(GenSelf_000b0640 *self)
{
  GenRec_000b0640 *record = GT_LOAD_P(GenRec_000b0640, self->f_28);
  GenObj_000b0640 *object = GT_LOAD_P(GenObj_000b0640, self->f_38);

  if (record->f_8 < 180000)
    record->f_8 += 50;
  else
    record->f_8 = 180000;
  GT_LOAD_FN(GenVfn_000b0640_1, GT_LOAD_P(GenVt_000b0640, object->f_0)->f_14)(object, (u8 *)(void *) self + 4, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x38)))) + 0x0)))) + 0x14))));
  record->f_97 = 0;
  return;
}
