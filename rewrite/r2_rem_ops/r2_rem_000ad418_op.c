/* GT PSP EBOOT 0x000ad418 - dispatch event record through virtual handler */
#include "r2_rem_ops.h"

void *r2_rem_000ad418_op(GenSelf_000ad418 *self)
{
  GenEvent_000ad418 event;
  GenObj_000ad418 *object = GT_LOAD_P(GenObj_000ad418, self->f_0);

  GT_STORE_P(event.data , r2_data_004bf040);
  event.kind = 6;
  event.value = 0xffffffffu;
  return GT_LOAD_FN(GenVfn_000ad418_1, GT_LOAD_P(GenVt_000ad418, object->f_0)->f_30)(object, self->f_4, &event, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x0)))) + 0x0))), self);
}
